//! Gameface Lua string search ranges, results, and iterator state.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::{fable2_ui_script_step_top, fable2_ui_write_script_value};
use crate::ui_string_library::{fable2_ui_string_position, push_number, spill_integer};

#[repr(C)]
pub struct SearchPosition {
    position: u64,
    raw_offset: u64,
    offset: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_string_find_start(position: u64, length: u32) -> SearchPosition {
    let position = fable2_ui_string_position(position, length);
    let raw_offset = position.wrapping_sub(1);
    let offset = if (raw_offset as i32) < 0 {
        0
    } else if raw_offset as u32 > length {
        u64::from(length)
    } else {
        raw_offset
    };
    SearchPosition {
        position,
        raw_offset,
        offset,
    }
}

#[repr(C)]
pub struct LiteralTail {
    subject: u64,
    pattern: u64,
    end: u64,
    difference: i64,
    last_pattern_byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_find_tail(
    base: *mut u8,
    mut subject: u64,
    mut pattern: u64,
    bytes: u32,
) -> LiteralTail {
    let memory = RecordStorage(base);
    let end = subject.wrapping_add(u64::from(bytes));
    let mut difference = 0;
    let mut last_pattern_byte = 0;
    for _ in 0..bytes {
        last_pattern_byte = u32::from(memory.byte(pattern as u32, 0));
        difference = i64::from(memory.byte(subject as u32, 0)) - i64::from(last_pattern_byte);
        if difference != 0 {
            break;
        }
        pattern = pattern.wrapping_add(1);
        subject = subject.wrapping_add(1);
    }
    LiteralTail {
        subject,
        pattern,
        end,
        difference,
        last_pattern_byte,
    }
}

#[repr(C)]
pub struct PatternSearch {
    limit: u64,
    start: u64,
    pattern: u64,
    marker: u32,
    anchored: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_search_init(
    base: *mut u8,
    frame: u32,
    state: u32,
    subject: u64,
    length: u64,
    start: u64,
    pattern: u64,
    find_anchor: bool,
) -> PatternSearch {
    let memory = RecordStorage(base);
    let limit = subject.wrapping_add(length);
    let marker = if find_anchor {
        u32::from(memory.byte(pattern as u32, 0))
    } else {
        0
    };
    let anchored = marker == u32::from(b'^');
    memory.store(frame, 8, state);
    memory.store(frame, 0, subject as u32);
    memory.store(frame, 4, limit as u32);
    PatternSearch {
        limit,
        start: subject.wrapping_add(start),
        pattern: pattern.wrapping_add(u64::from(anchored)),
        marker,
        anchored,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_search_reset(base: *mut u8, frame: u32) {
    RecordStorage(base).store(frame, 12, 0);
}

#[repr(C)]
pub struct OffsetStep {
    next: u64,
    has_next: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_string_search_advance(
    cursor: u64,
    end: u32,
    anchored: bool,
) -> OffsetStep {
    OffsetStep {
        next: cursor.wrapping_add(1),
        has_next: !anchored && (cursor as u32) < end,
    }
}

#[repr(C)]
pub struct SearchBounds {
    slot: u32,
    next: u64,
    first: i64,
    last: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_search_results(
    base: *mut u8,
    state: u32,
    scratch: u32,
    first_offset: u64,
    end_offset: u64,
    separate_spills: bool,
) -> SearchBounds {
    let memory = RecordStorage(base);
    let last = i64::from(end_offset as i32);
    let first = i64::from(first_offset.wrapping_add(1) as i32);
    let slot = memory.word(state, 8);
    spill_integer(memory, scratch, last as u64);
    spill_integer(
        memory,
        scratch.wrapping_add(u32::from(separate_spills) * 8),
        first as u64,
    );
    push_number(memory, state, first as f64, true);
    let next = push_number(memory, state, last as f64, false);
    SearchBounds {
        slot,
        next,
        first,
        last,
    }
}

#[repr(C)]
pub struct IteratorUpvalue {
    frame: u32,
    closure_slot: u32,
    closure: u32,
    count: u32,
    tag: u32,
    value: u32,
    address: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_iterator_value(
    base: *mut u8,
    state: u32,
    index: u32,
    missing: u64,
) -> IteratorUpvalue {
    let memory = RecordStorage(base);
    let frame = memory.word(state, 20);
    let closure_slot = memory.word(frame, 4);
    let closure = memory.word(closure_slot, 0);
    let count = u32::from(memory.byte(closure, 7));
    let address = if index <= count {
        u64::from(closure) + u64::from(12 + index * 8)
    } else {
        missing
    };
    IteratorUpvalue {
        frame,
        closure_slot,
        closure,
        count,
        tag: memory.word(address as u32, 4),
        value: memory.word(address as u32, 0),
        address,
    }
}

#[repr(C)]
pub struct IteratorUpdate {
    integer: i64,
    top: u64,
    bits: u32,
    tag: u32,
    destination: IteratorUpvalue,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_iterator_advance(
    base: *mut u8,
    state: u32,
    scratch: u32,
    offset: u64,
    empty: bool,
    missing: u64,
) -> IteratorUpdate {
    let memory = RecordStorage(base);
    // Empty matches consume one position so iteration always terminates.
    let integer = i64::from(offset.wrapping_add(u64::from(empty)) as i32);
    spill_integer(memory, scratch, integer as u64);
    let top = push_number(memory, state, integer as f64, false);
    let destination = fable2_ui_string_iterator_value(base, state, 3, missing);
    let bits = memory.word(top.wrapping_sub(8) as u32, 0);
    let tag = memory.word(top.wrapping_sub(4) as u32, 0);
    fable2_ui_write_script_value(base, destination.address as u32, bits, tag);
    IteratorUpdate {
        integer,
        top,
        bits,
        tag,
        destination,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_string_iterator_init(
    base: *mut u8,
    state: u32,
    counter_bits: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let first = memory.word(state, 12);
    let mut top = memory.word(state, 8);
    let arguments = first.wrapping_add(16);
    while top < arguments {
        memory.store(top, 4, 0);
        top = fable2_ui_script_step_top(base, state, 8) as u32;
    }
    memory.store(state, 8, arguments);
    fable2_ui_write_script_value(base, arguments, counter_bits, 3);
    fable2_ui_script_step_top(base, state, 8);
    arguments
}
