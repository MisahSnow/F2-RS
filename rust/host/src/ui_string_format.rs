//! Gameface Lua format grammar, quoting, and bytecode buffer records.

use crate::ui_patterns::fable2_ui_pattern_class_flags;
use crate::ui_records::RecordStorage;
use crate::ui_script_values::fable2_ui_script_step_top;
use crate::ui_string_library::{fable2_ui_string_buffer_put, spill_integer};

const QUOTE_JUMPS: u32 = (-2101542912_i64 + 17772) as u32;
const FORMAT_JUMPS: u32 = (-2101542912_i64 + 19096) as u32;

#[repr(C)]
pub struct FormatRun {
    cursor: u64,
    previous: u32,
    next: u64,
    last: u32,
    written: bool,
    full: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_literal_run(
    base: *mut u8,
    buffer: u32,
    mut cursor: u64,
    limit: u32,
) -> FormatRun {
    let memory = RecordStorage(base);
    let mut run = FormatRun {
        cursor,
        previous: 0,
        next: 0,
        last: 0,
        written: false,
        full: false,
    };
    while (cursor as u32) < limit {
        let byte = memory.byte(cursor as u32, 0);
        if byte == b'%' {
            break;
        }
        if memory.word(buffer, 0) >= buffer.wrapping_add(524) {
            run.full = true;
            break;
        }
        run.last = u32::from(byte);
        run.next = fable2_ui_string_buffer_put(base, buffer, run.last);
        run.previous = run.next.wrapping_sub(1) as u32;
        run.written = true;
        cursor = cursor.wrapping_add(1);
    }
    run.cursor = cursor;
    run
}

#[repr(C)]
pub struct FormatToken {
    index: u64,
    jump: u32,
    kind: u8,
}

fn byte_index(byte: u32) -> u64 {
    byte as i8 as i64 as u64
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_quote_token(base: *mut u8, byte: u32) -> FormatToken {
    let index = byte_index(byte);
    let jump = if index as u32 <= 92 {
        RecordStorage(base).word(QUOTE_JUMPS, index as u32 * 4)
    } else {
        0
    };
    let kind = match byte as u8 {
        b'\n' | b'"' | b'\\' => 1,
        b'\r' => 2,
        0 => 3,
        _ => 0,
    };
    FormatToken { index, jump, kind }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_specifier(base: *mut u8, byte: u32) -> FormatToken {
    let index = byte_index(byte).wrapping_sub(u64::from(b'E'));
    let jump = if index as u32 <= 51 {
        RecordStorage(base).word(FORMAT_JUMPS, index as u32 * 4)
    } else {
        0
    };
    let kind = match byte as u8 {
        b'c' => 1,
        b'd' | b'i' => 2,
        b'o' | b'u' | b'x' | b'X' => 3,
        b'E' | b'G' | b'e' | b'f' | b'g' => 4,
        b'q' => 5,
        b's' => 6,
        _ => 0,
    };
    FormatToken { index, jump, kind }
}

#[repr(C)]
pub struct FormatDigit {
    next: u64,
    byte: u32,
    flags: u32,
    digit: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_digit(
    base: *mut u8,
    cursor: u64,
    locale: u32,
) -> FormatDigit {
    let byte = u32::from(RecordStorage(base).byte(cursor as u32, 0));
    let flags = fable2_ui_pattern_class_flags(base, locale, byte);
    let digit = flags & 4 != 0;
    FormatDigit {
        next: cursor.wrapping_add(u64::from(digit)),
        byte,
        flags,
        digit,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_cstring_length(base: *mut u8, text: u32) -> u32 {
    let memory = RecordStorage(base);
    let mut length = 0_u32;
    while memory.byte(text, length) != 0 {
        length = length.wrapping_add(1);
    }
    length
}

#[repr(C)]
pub struct IntegerModifier {
    length: u32,
    bytes: u16,
    specifier: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_integer_modifier(
    base: *mut u8,
    format: u32,
    modifier: u32,
) -> IntegerModifier {
    let memory = RecordStorage(base);
    let length = fable2_ui_format_cstring_length(base, format);
    let prefix = memory.byte(modifier, 0);
    let rest = memory.byte(modifier, 1);
    let specifier = memory.byte(format, length.wrapping_sub(1));
    memory
        .field(format, length.wrapping_sub(1))
        .write_volatile(prefix);
    memory.field(format, length).write_volatile(specifier);
    memory
        .field(format, length.wrapping_add(1))
        .write_volatile(0);
    IntegerModifier {
        length,
        bytes: u16::from_be_bytes([prefix, rest]),
        specifier: u32::from(specifier),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_format_integer_argument(
    base: *mut u8,
    spill: u32,
    value: f64,
    wide: bool,
) -> u64 {
    let bits = if wide {
        if value.is_nan() || value == i64::MAX as f64 {
            i64::MIN as u64
        } else {
            value as i64 as u64
        }
    } else if value.is_nan() {
        0x8000_0000
    } else {
        value as i32 as i64 as u64
    };
    spill_integer(RecordStorage(base), spill, bits);
    bits
}

#[repr(C)]
pub struct DumpStack {
    first: u32,
    original_top: u32,
    next: u64,
    padded: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_dump_prepare_stack(base: *mut u8, state: u32) -> DumpStack {
    let memory = RecordStorage(base);
    let first = memory.word(state, 12);
    let original_top = memory.word(state, 8);
    let next = u64::from(first) + 8;
    let mut position = original_top;
    while position < next as u32 {
        memory.store(position, 4, 0);
        position = fable2_ui_script_step_top(base, state, 8) as u32;
    }
    memory.store(state, 8, next as u32);
    DumpStack {
        first,
        original_top,
        next,
        padded: original_top < next as u32,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_dump_header(
    base: *mut u8,
    frame: u32,
    state: u32,
    buffer: u32,
    writer: u32,
    signature: u32,
) {
    let memory = RecordStorage(base);
    memory.store(frame, 96, state);
    memory.store(frame, 100, writer);
    memory.store(frame, 104, buffer);
    memory.store(frame, 108, 0);
    memory.store(frame, 112, 0);
    memory.store(frame, 80, signature);
    // Lua 5.1 bytecode, with the console's byte order and four-byte scalar types.
    for (index, value) in [81, 0, 0, 4, 4, 4, 4, 0].into_iter().enumerate() {
        memory.field(frame, 84 + index as u32).write_volatile(value);
    }
}
