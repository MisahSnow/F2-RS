//! Typed values, diagnostic context, and transfer modes for widget options.

use crate::ui_records::RecordStorage;

const TYPES: i64 = -2113863680;
const EMPTY: i64 = -2113339392 + 63;

#[repr(C)]
pub struct OptionInput {
    source: u32,
    value: u32,
    handle: u32,
    length: i32,
    state: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_input(base: *mut u8, widget: u32) -> OptionInput {
    let memory = RecordStorage(base);
    let source = memory.word(widget, 36);
    let mut input = OptionInput {
        source,
        value: 0,
        handle: 0,
        length: 0,
        state: 0,
    };
    if source != 0 {
        input.state = 1;
        input.value = memory.word(source, 8);
        if input.value != 0 {
            input.state = 2;
            input.handle = memory.word(input.value, 4);
            if input.handle != 0 {
                input.length = memory.word(input.handle, 4) as i32;
                if input.length != 0 {
                    input.state = 3;
                }
            }
        }
    }
    input
}

#[repr(C)]
pub struct Diagnostic {
    source: u32,
    value: u32,
    sink: u32,
    table: u32,
    method: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_diagnostic(
    base: *mut u8,
    widget: u32,
    include_value: bool,
) -> Diagnostic {
    let memory = RecordStorage(base);
    let mut error = Diagnostic {
        source: 0,
        value: 0,
        sink: memory.word(widget, 20),
        table: 0,
        method: 0,
    };
    if error.sink != 0 {
        if include_value {
            error.source = memory.word(widget, 36);
        }
        error.table = memory.word(widget, 0);
        if include_value {
            error.value = memory.word(error.source, 8);
        }
        error.method = memory.word(error.table, 64);
    }
    error
}

#[repr(C)]
pub struct NumericText {
    empty: i64,
    format: i64,
    invalid: i64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_option_numeric_text(kind: u32) -> NumericText {
    let (empty, format, invalid) = match kind {
        0 => (-23356, -23364, -23384),
        1 => (-23272, -23280, -23308),
        2 => (-23184, -23192, -23216),
        3 => (-23184, -23280, -23132),
        4 => (-23108, 0, 0),
        _ => (-23356, -23432, -22932),
    };
    NumericText {
        empty: TYPES + empty,
        format: TYPES + format,
        invalid: TYPES + invalid,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_clear_short(base: *mut u8, address: u32) {
    let memory = RecordStorage(base);
    memory.field(address, 0).write_volatile(0);
    memory.field(address, 1).write_volatile(0);
}

#[repr(C)]
pub struct ByteValue {
    raw: u32,
    byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_store_small_number(
    base: *mut u8,
    address: u32,
    output: u32,
) -> ByteValue {
    let memory = RecordStorage(base);
    let raw = u16::from_be_bytes([memory.byte(address, 0), memory.byte(address, 1)]);
    let byte = raw.min(u16::from(u8::MAX)) as u8;
    memory.field(output, 0).write_volatile(byte);
    ByteValue {
        raw: u32::from(raw),
        byte: u32::from(byte),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_store_scalar(base: *mut u8, output: u32, value: f32) {
    RecordStorage(base).store(output, 0, value.to_bits());
}

#[repr(C)]
pub struct BooleanKey {
    input: u64,
    empty_base: i64,
    empty: i64,
    pool: i64,
    key: i64,
    handle: u32,
    result: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_boolean_key(
    base: *mut u8,
    value: u32,
    index: u32,
) -> BooleanKey {
    let memory = RecordStorage(base);
    let handle = memory.word(value, 0);
    let input = if handle == 0 {
        EMPTY as u64
    } else {
        u64::from(memory.word(handle, 0))
    };
    let (pool, offset) = match index {
        0 => (-2112946176, -24944),
        1 => (TYPES, -22980),
        2 => (-2112946176, -24940),
        _ => (TYPES, -22988),
    };
    BooleanKey {
        input,
        empty_base: EMPTY - 63,
        empty: EMPTY,
        pool,
        key: pool + offset,
        handle,
        result: u32::from(index < 2),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_store_byte(base: *mut u8, address: u32, value: u8) {
    RecordStorage(base).field(address, 0).write_volatile(value);
}

#[no_mangle]
pub extern "C" fn fable2_ui_option_transfer(source: u32, target: u32) -> u32 {
    match (source, target) {
        (0, 0) => 1,
        (0, 1) => 2,
        (1, 0) => 3,
        (1, 1) => 4,
        _ => 0,
    }
}

#[repr(C)]
pub struct OptionWords {
    first: u32,
    second: u32,
    third: u32,
    fourth: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_transfer_words(
    base: *mut u8,
    source: u32,
    target: u32,
) -> OptionWords {
    let memory = RecordStorage(base);
    let words = OptionWords {
        first: memory.word(source, 0),
        second: memory.word(source, 4),
        third: memory.word(source, 8),
        fourth: memory.word(source, 12),
    };
    memory.store(target, 0, words.first);
    memory.store(target, 4, words.second);
    memory.store(target, 8, words.third);
    memory.store(target, 12, words.fourth);
    words
}

#[repr(C)]
pub struct ReadCall {
    receiver: u32,
    table: u32,
    method: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_read_bytes(
    base: *mut u8,
    widget: u32,
    length_address: u32,
    buffer: u32,
    arguments: u32,
) -> ReadCall {
    let memory = RecordStorage(base);
    let receiver = memory.word(widget, 16);
    let bytes = memory.word(length_address, 0);
    memory.store(arguments, 0, buffer);
    memory.store(arguments, 4, 0);
    let table = memory.word(receiver, 0);
    ReadCall {
        receiver,
        table,
        method: memory.word(table, 12),
        bytes,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_terminate(
    base: *mut u8,
    buffer: u32,
    length_address: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let length = memory.word(length_address, 0);
    memory.field(buffer, length).write_volatile(0);
    length
}
