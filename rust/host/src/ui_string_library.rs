//! Byte-oriented standard-library operations for Gameface's Lua strings.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::{fable2_ui_script_step_top, fable2_ui_write_script_value};

const STRING: u32 = 4;
const NUMBER: u32 = 3;

#[repr(C)]
pub struct OptionalArgument {
    address: u64,
    top: u32,
    tag: u32,
    present: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_optional_argument(
    base: *mut u8,
    state: u32,
    one_based: u32,
    missing: u32,
) -> OptionalArgument {
    let memory = RecordStorage(base);
    let address = u64::from(memory.word(state, 12)) + u64::from(one_based - 1) * 8;
    let top = memory.word(state, 8);
    let index = address as u32;
    let exists = index < top && index != missing;
    let tag = if exists { memory.word(index, 4) } else { 0 };
    OptionalArgument {
        address,
        top,
        tag,
        present: exists && (tag as i32) > 0,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_string_position(position: u64, length: u32) -> u64 {
    if (position as i32) < 0 {
        position.wrapping_add(u64::from(length) + 1)
    } else {
        position
    }
}

#[repr(C)]
pub struct StringRange {
    first: u64,
    last: u64,
    count: u64,
    valid: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_string_range(
    first: u64,
    last: u64,
    length: u32,
    bytes: bool,
) -> StringRange {
    let first = if (first as i32) < 1 { 1 } else { first };
    // The byte function uses an unsigned comparison for its stopping index.
    let end_too_large = if bytes {
        last as u32 > length
    } else {
        last as i32 > length as i32
    };
    let last = if end_too_large {
        u64::from(length)
    } else {
        last
    };
    StringRange {
        first,
        last,
        count: last.wrapping_sub(first).wrapping_add(1),
        valid: (first as i32) <= (last as i32),
    }
}

pub(crate) unsafe fn spill_integer(memory: RecordStorage, address: u32, number: u64) {
    memory.store(address, 0, (number >> 32) as u32);
    memory.store(address, 4, number as u32);
}

pub(crate) unsafe fn push_number(
    memory: RecordStorage,
    state: u32,
    number: f64,
    tag_first: bool,
) -> u64 {
    let slot = memory.word(state, 8);
    let bits = (number as f32).to_bits();
    if tag_first {
        memory.store(slot, 4, NUMBER);
        memory.store(slot, 0, bits);
    } else {
        fable2_ui_write_script_value(memory.0, slot, bits, NUMBER);
    }
    fable2_ui_script_step_top(memory.0, state, 8)
}

#[repr(C)]
pub struct StringLength {
    length: u32,
    integer: i64,
    number: f64,
    slot: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_length_result(
    base: *mut u8,
    state: u32,
    scratch: u32,
) -> StringLength {
    let memory = RecordStorage(base);
    let length = memory.word(scratch, 0);
    let slot = memory.word(state, 8);
    let integer = i64::from(length as i32);
    spill_integer(memory, scratch, integer as u64);
    let number = integer as f64;
    let next = push_number(memory, state, number, false);
    StringLength {
        length,
        integer,
        number,
        slot,
        next,
    }
}

#[repr(C)]
pub struct ByteResults {
    group: [u32; 4],
    last_byte: u32,
    first_slot_of_group: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_byte_results(
    base: *mut u8,
    state: u32,
    address: u32,
    count: u32,
    scratch: u32,
) -> ByteResults {
    let memory = RecordStorage(base);
    let mut result = ByteResults {
        group: [0; 4],
        last_byte: 0,
        first_slot_of_group: 0,
        next: 0,
    };
    for index in 0..count {
        let lane = index % 4;
        let in_group = index < count & !3;
        let value = u32::from(memory.byte(address, index));
        if in_group {
            result.group[lane as usize] = value;
            if lane == 0 {
                result.first_slot_of_group = memory.word(state, 8);
            }
        }
        let spill = if in_group { lane } else { 3 };
        spill_integer(memory, scratch.wrapping_add(spill * 8), u64::from(value));
        result.last_byte = value;
        result.next = push_number(memory, state, f64::from(value), !in_group);
    }
    result
}

#[repr(C)]
pub struct StringBuffer {
    cursor: u32,
    runs: u32,
    state: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_buffer_init(
    base: *mut u8,
    buffer: u32,
    state: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let cursor = buffer.wrapping_add(12);
    memory.store(buffer, 0, cursor);
    memory.store(buffer, 4, 0);
    memory.store(buffer, 8, state);
    cursor
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_buffer_state(base: *mut u8, buffer: u32) -> StringBuffer {
    let memory = RecordStorage(base);
    StringBuffer {
        cursor: memory.word(buffer, 0),
        runs: memory.word(buffer, 4),
        state: memory.word(buffer, 8),
    }
}

#[repr(C)]
pub struct StringRun {
    previous_cursor: u32,
    cursor: u64,
    written: u32,
    input_byte: u32,
    output_byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_buffer_write(
    base: *mut u8,
    buffer: u32,
    source: u32,
    length: u32,
    operation: u8,
) -> StringRun {
    let memory = RecordStorage(base);
    let cursor = memory.word(buffer, 0);
    let limit = buffer.wrapping_add(524);
    let remaining = limit.saturating_sub(cursor);
    let count = length.min(remaining);
    let mut result = StringRun {
        previous_cursor: cursor,
        cursor: u64::from(cursor),
        written: count,
        input_byte: 0,
        output_byte: 0,
    };
    for index in 0..count {
        let offset = if operation == 3 {
            length - 1 - index
        } else {
            index
        };
        let input = memory.byte(source, offset);
        let output = match operation {
            1 => input.to_ascii_lowercase(),
            2 => input.to_ascii_uppercase(),
            _ => input,
        };
        let cursor = memory.word(buffer, 0);
        memory.field(cursor, 0).write_volatile(output);
        // The original re-reads the cursor after writing, including on aliasing.
        result.previous_cursor = memory.word(buffer, 0);
        result.cursor = u64::from(result.previous_cursor) + 1;
        memory.store(buffer, 0, result.cursor as u32);
        result.input_byte = u32::from(input);
        result.output_byte = u32::from(output);
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_buffer_put(
    base: *mut u8,
    buffer: u32,
    value: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let cursor = memory.word(buffer, 0);
    memory.field(cursor, 0).write_volatile(value as u8);
    let next = u64::from(memory.word(buffer, 0)) + 1;
    memory.store(buffer, 0, next as u32);
    next
}

#[repr(C)]
pub struct PushedString {
    previous_top: u32,
    next_top: u64,
    previous_runs: u32,
    next_runs: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_push_run(
    base: *mut u8,
    state: u32,
    slot: u32,
    interned: u32,
    buffer: u32,
) -> PushedString {
    let memory = RecordStorage(base);
    fable2_ui_write_script_value(base, slot, interned, STRING);
    let next_top = fable2_ui_script_step_top(base, state, 8);
    let previous_runs = if buffer != 0 {
        memory.word(buffer, 4)
    } else {
        0
    };
    let next_runs = if buffer != 0 {
        u64::from(previous_runs) + 1
    } else {
        0
    };
    if buffer != 0 {
        memory.store(buffer, 0, buffer.wrapping_add(12));
        memory.store(buffer, 4, next_runs as u32);
    }
    PushedString {
        previous_top: next_top.wrapping_sub(8) as u32,
        next_top,
        previous_runs,
        next_runs,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_merge_top(base: *mut u8, state: u32, pieces: u32) -> u64 {
    let memory = RecordStorage(base);
    let top = memory.word(state, 8);
    let next = u64::from(top)
        .wrapping_sub(u64::from(pieces.wrapping_mul(8)))
        .wrapping_add(8);
    memory.store(state, 8, next as u32);
    next
}

#[no_mangle]
pub extern "C" fn fable2_ui_string_combine_runs(
    pending: u32,
    combined: u32,
    combined_length: u32,
    next_length: u32,
) -> bool {
    (pending.wrapping_sub(combined).wrapping_add(1) as i32) >= 10 || combined_length > next_length
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_record_merge(
    base: *mut u8,
    buffer: u32,
    combined: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let remaining = u64::from(memory.word(buffer, 4))
        .wrapping_sub(u64::from(combined))
        .wrapping_add(1);
    memory.store(buffer, 4, remaining as u32);
    remaining
}
