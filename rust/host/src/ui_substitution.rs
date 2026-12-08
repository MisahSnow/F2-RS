//! Gameface Lua replacement templates and substitution buffers.

use crate::ui_patterns::fable2_ui_pattern_class_flags;
use crate::ui_records::RecordStorage;
use crate::ui_script_values::fable2_ui_script_step_top;
use crate::ui_string_library::{fable2_ui_string_buffer_put, push_number, spill_integer};

const BUFFER_END: u64 = 524;
const JUMP_TABLE: u32 = (-2101542912_i64 + 16448) as u32;

#[repr(C)]
pub struct BufferPlacement {
    cursor: u32,
    available: u64,
    fits: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_space(
    base: *mut u8,
    buffer: u64,
    length: u32,
) -> BufferPlacement {
    let cursor = RecordStorage(base).word(buffer as u32, 0);
    let available = buffer
        .wrapping_sub(u64::from(cursor))
        .wrapping_add(BUFFER_END);
    BufferPlacement {
        cursor,
        available,
        fits: length <= available as u32,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_accept_top(
    base: *mut u8,
    buffer: u32,
    state: u32,
    copied: u64,
) -> u32 {
    let memory = RecordStorage(base);
    let cursor = u64::from(memory.word(buffer, 0)).wrapping_add(copied);
    memory.store(buffer, 0, cursor as u32);
    let top = memory.word(state, 8);
    fable2_ui_script_step_top(base, state, -8);
    top
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_count_run(base: *mut u8, buffer: u32) -> u64 {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(buffer, 4)) + 1;
    memory.store(buffer, 4, count as u32);
    count
}

#[repr(C)]
pub struct TemplateRun {
    index: u64,
    next: u64,
    previous: u32,
    last: u32,
    written: bool,
    // End of template, percent escape, or full buffer.
    stop: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_literals(
    base: *mut u8,
    buffer: u64,
    template: u32,
    mut index: u64,
    length: u32,
) -> TemplateRun {
    let memory = RecordStorage(base);
    let mut result = TemplateRun {
        index,
        next: 0,
        previous: 0,
        last: 0,
        written: false,
        stop: 0,
    };
    while (index as u32) < length {
        let byte = memory.byte(template, index as u32);
        if byte == b'%' {
            result.stop = 1;
            break;
        }
        if memory.word(buffer as u32, 0) >= buffer.wrapping_add(BUFFER_END) as u32 {
            result.stop = 2;
            break;
        }
        result.next = fable2_ui_string_buffer_put(base, buffer as u32, u32::from(byte));
        result.previous = result.next.wrapping_sub(1) as u32;
        result.last = u32::from(byte);
        result.written = true;
        index = index.wrapping_add(1);
    }
    result.index = index;
    result
}

#[repr(C)]
pub struct ReplacementEscape {
    flags: u32,
    kind: u8,
    capture: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_escape(
    base: *mut u8,
    locale: u32,
    byte: u32,
) -> ReplacementEscape {
    let flags = fable2_ui_pattern_class_flags(base, locale, byte);
    let kind = if flags & 4 == 0 {
        0
    } else if byte == u32::from(b'0') {
        1
    } else {
        2
    };
    ReplacementEscape {
        flags,
        kind,
        capture: i64::from(byte as i8) - i64::from(b'1'),
    }
}

#[repr(C)]
pub struct ReplacementKind {
    top: u32,
    argument: u64,
    tag_index: u64,
    jump: u32,
    kind: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_kind(
    base: *mut u8,
    state: u32,
    missing: u32,
) -> ReplacementKind {
    let memory = RecordStorage(base);
    let argument = u64::from(memory.word(state, 12)) + 16;
    let top = memory.word(state, 8);
    let slot = argument as u32;
    let tag_index = if slot < top && slot != missing {
        u64::from(memory.word(slot, 4)).wrapping_sub(3)
    } else {
        u64::MAX - 3
    };
    let (jump, kind) = match tag_index as u32 {
        0..=3 => {
            let jump = memory.word(JUMP_TABLE, (tag_index as u32) * 4);
            let kind = match tag_index as u32 {
                2 => 1,
                3 => 2,
                _ => 0,
            };
            (jump, kind)
        }
        _ => (0, 3),
    };
    ReplacementKind {
        top,
        argument,
        tag_index,
        jump,
        kind,
    }
}

#[repr(C)]
pub struct CallbackValue {
    payload: u32,
    tag: u32,
    top: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_push_callback(
    base: *mut u8,
    state: u32,
    address: u32,
) -> CallbackValue {
    let memory = RecordStorage(base);
    let top = memory.word(state, 8);
    let payload = memory.word(address, 0);
    memory.store(top, 0, payload);
    let tag = memory.word(address, 4);
    memory.store(top, 4, tag);
    let next = fable2_ui_script_step_top(base, state, 8);
    CallbackValue {
        payload,
        tag,
        top,
        next,
    }
}

#[repr(C)]
pub struct SubstitutionStep {
    subject: u64,
    action: u8,
}

#[no_mangle]
pub extern "C" fn fable2_ui_substitution_step(
    subject: u64,
    limit: u32,
    match_end: u64,
) -> SubstitutionStep {
    if match_end as u32 != 0 && match_end as u32 > subject as u32 {
        SubstitutionStep {
            subject: match_end,
            action: 0,
        }
    } else if (subject as u32) < limit {
        // After a zero-width match, preserve one byte and try the next position.
        SubstitutionStep {
            subject: subject.wrapping_add(1),
            action: 1,
        }
    } else {
        SubstitutionStep { subject, action: 2 }
    }
}

#[repr(C)]
pub struct SubstitutionResult {
    slot: u32,
    next: u64,
    count: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_substitution_result(
    base: *mut u8,
    state: u32,
    count: i32,
    spill: u32,
) -> SubstitutionResult {
    let memory = RecordStorage(base);
    let count = i64::from(count);
    let slot = memory.word(state, 8);
    spill_integer(memory, spill, count as u64);
    let next = push_number(memory, state, count as f64, false);
    SubstitutionResult { slot, next, count }
}

#[repr(C)]
pub struct LiteralReplacementSlice {
    prefix: u64,
    remainder: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_literal_replacement_slice(
    subject: u64,
    matched: u64,
    needle_length: u32,
) -> LiteralReplacementSlice {
    LiteralReplacementSlice {
        prefix: matched.wrapping_sub(subject),
        remainder: matched.wrapping_add(u64::from(needle_length)),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_literal_replacement(
    base: *mut u8,
    buffer: u32,
    slot: u32,
) -> u32 {
    let memory = RecordStorage(base);
    memory.store(buffer, 4, 1);
    memory.word(slot, 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_literal_replacement_text(base: *mut u8, slot: u32) -> u64 {
    u64::from(RecordStorage(base).word(slot, 0)) + 16
}
