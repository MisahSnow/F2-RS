//! Construction, text options, and command data for the game's text widgets.

use crate::ui_records::RecordStorage;

const INITIAL_TYPE_BASE: i64 = -2113929216;
const TEXT_TYPE_BASE: i64 = -2113863680;

#[repr(C)]
pub struct WidgetType {
    pool: i64,
    descriptor: i64,
    interface: i64,
    payload_size: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_construct(
    base: *mut u8,
    widget: u32,
    kind: u8,
) -> WidgetType {
    let (pool, descriptor_offset, interface_offset, payload_size) = match kind {
        0 => (INITIAL_TYPE_BASE, 7744, 4528, 16),
        1 => (TEXT_TYPE_BASE, -23596, -23564, 12),
        _ => (TEXT_TYPE_BASE, -23572, -21476, 8),
    };
    let descriptor = pool + descriptor_offset;
    let interface = pool + interface_offset;
    let memory = RecordStorage(base);
    memory.store(widget, 0, descriptor as u32);
    memory.store(widget, 8, 0);
    memory.store(widget, 4, interface as u32);
    memory.store(widget, 12, 0);
    memory.store(widget, 8, widget);
    WidgetType {
        pool,
        descriptor,
        interface,
        payload_size,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_attach_payload(
    base: *mut u8,
    widget: u32,
    payload: u32,
    size: u32,
) {
    let memory = RecordStorage(base);
    if payload != 0 {
        let fields = size - if size > 8 { 4 } else { 0 };
        for offset in (0..fields).step_by(4) {
            memory.store(payload, offset, 0);
        }
        if fields != size {
            memory.field(payload, fields).write_volatile(0);
        }
    }
    memory.store(widget, 16, payload);
}

#[repr(C)]
pub struct WidgetMethod {
    object: u32,
    table: u32,
    method: u32,
}

unsafe fn method(memory: RecordStorage, object: u32, slot: u32) -> WidgetMethod {
    let table = memory.word(object, 0);
    WidgetMethod {
        object,
        table,
        method: memory.word(table, slot),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_method(
    base: *mut u8,
    object: u32,
    slot: u32,
) -> WidgetMethod {
    method(RecordStorage(base), object, slot)
}

#[repr(C)]
pub struct OptionQuery {
    value: u32,
    report: u32,
    error: WidgetMethod,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_option(base: *mut u8, widget: u32) -> OptionQuery {
    let memory = RecordStorage(base);
    let source = memory.word(widget, 36);
    let value = if source != 0 {
        memory.word(source, 8)
    } else {
        0
    };
    let report = if source != 0 && value == 0 {
        memory.word(widget, 20)
    } else {
        0
    };
    let error = if report != 0 {
        method(memory, widget, 64)
    } else {
        WidgetMethod {
            object: 0,
            table: 0,
            method: 0,
        }
    };
    OptionQuery {
        value,
        report,
        error,
    }
}

#[repr(C)]
pub struct TextReport {
    source: u32,
    text: u32,
    sink: u32,
    sink_before: u32,
    initial_length: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_report(base: *mut u8, widget: u32) -> TextReport {
    let memory = RecordStorage(base);
    let source = memory.word(widget, 36);
    let text = memory.word(source, 8);
    let sink_before = memory.word(widget, 20);
    let initial_length = if text == 0 { 0 } else { memory.word(text, 16) };
    memory.store(sink_before, 8, initial_length);
    let sink = memory.word(widget, 20);
    let length = if text == 0 { 0 } else { memory.word(sink, 8) };
    TextReport {
        source,
        text,
        sink,
        sink_before,
        initial_length,
        length,
    }
}

#[repr(C)]
pub struct TextLocation {
    line: u64,
    column: u64,
    last: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_text_location(
    base: *mut u8,
    text: u32,
    length: u32,
) -> TextLocation {
    let memory = RecordStorage(base);
    let mut location = TextLocation {
        line: 1,
        column: 1,
        last: 0,
    };
    for offset in 0..length {
        location.last = i32::from(memory.byte(text, offset) as i8);
        match location.last {
            13 => {
                location.line += 1;
                location.column = 1;
            }
            10 => {}
            _ => location.column += 1,
        }
    }
    location
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_option_flag(base: *mut u8, option: u32) -> u32 {
    RecordStorage(base).word(option, 12)
}

#[repr(C)]
pub struct OptionPrefix {
    copied: u32,
    last: u32,
    rest: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_copy_prefix(
    base: *mut u8,
    option: u32,
    text: u32,
) -> OptionPrefix {
    const PREFIX_LENGTH: u32 = 12;
    let memory = RecordStorage(base);
    let mut last = 0;
    for offset in 0..PREFIX_LENGTH {
        let byte = memory.byte(text, offset);
        if byte == 0 {
            return OptionPrefix {
                copied: offset,
                last: 0,
                rest: 0,
            };
        }
        memory.field(option, offset).write_volatile(byte);
        last = u32::from(byte);
    }
    OptionPrefix {
        copied: PREFIX_LENGTH,
        last,
        rest: u32::from(memory.byte(text, PREFIX_LENGTH)),
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_widget_option_span(start: u32, end: u32) -> u64 {
    u64::from(end).wrapping_sub(u64::from(start))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_query_payload(
    base: *mut u8,
    widget: u32,
    arguments: u32,
    value: u32,
) -> WidgetMethod {
    let memory = RecordStorage(base);
    let object = memory.word(widget, 16);
    memory.store(arguments, 0, value);
    memory.store(arguments, 4, 0);
    method(memory, object, 12)
}

#[repr(C)]
pub struct QueryStatus {
    input_zeros: u32,
    count_zeros: u32,
    succeeded: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_widget_query_status(value: u32) -> QueryStatus {
    let input_zeros = value.leading_zeros();
    QueryStatus {
        input_zeros,
        count_zeros: input_zeros.leading_zeros(),
        succeeded: u32::from(value & 0x8000_0000 == 0),
    }
}

#[repr(C)]
pub struct ResizeCopy {
    source: u32,
    last: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_widget_copy_buffer(
    base: *mut u8,
    record: u32,
    destination: u32,
    length: u32,
) -> ResizeCopy {
    let memory = RecordStorage(base);
    let mut result = ResizeCopy { source: 0, last: 0 };
    // Re-read the source each time, as the destination may alias the buffer record.
    for offset in 0..length {
        result.source = memory.word(record, 0);
        let byte = memory.byte(result.source, offset);
        memory.field(destination, offset).write_volatile(byte);
        result.last = u32::from(byte);
    }
    result
}
