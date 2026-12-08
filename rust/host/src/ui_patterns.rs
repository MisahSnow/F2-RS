//! Lua pattern atoms, bracket sets, greedy spans, and capture records.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::fable2_ui_script_step_top;
use crate::ui_string_library::spill_integer;

const STATE: u32 = 8;
const LIMIT: u32 = 4;
const LEVEL: u32 = 12;
const CAPTURES: u32 = 16;
const RECORD_BYTES: u32 = 8;
const JUMP_TABLE: i64 = -2101542912 + 11112;

#[repr(C)]
pub struct AtomStart {
    byte: u32,
    cursor: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_atom(base: *mut u8, address: u64) -> AtomStart {
    let memory = RecordStorage(base);
    AtomStart {
        byte: u32::from(memory.byte(address as u32, 0)),
        cursor: address.wrapping_add(1),
    }
}

#[repr(C)]
pub struct ClassEnd {
    cursor: u64,
    closed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_set_end(
    base: *mut u8,
    mut cursor: u64,
    mut after_error: bool,
) -> ClassEnd {
    let memory = RecordStorage(base);
    loop {
        let value = memory.byte(cursor as u32, 0);
        if value == 0 && !after_error {
            return ClassEnd {
                cursor,
                closed: false,
            };
        }
        after_error = false;
        cursor = cursor.wrapping_add(1);
        if value == b'%' && memory.byte(cursor as u32, 0) != 0 {
            cursor = cursor.wrapping_add(1);
        }
        if memory.byte(cursor as u32, 0) == b']' {
            return ClassEnd {
                cursor,
                closed: true,
            };
        }
    }
}

#[repr(C)]
pub struct ClassType {
    index: u64,
    jump: u32,
    mask: u16,
    resume: u32,
    zero_class: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_class_type(base: *mut u8, code: u64) -> ClassType {
    let lower = if (65..=90).contains(&(code as i32)) {
        code.wrapping_add(32)
    } else {
        code
    };
    let index = lower.wrapping_sub(u64::from(b'a'));
    let jump = if index as u32 <= 25 {
        RecordStorage(base).word(JUMP_TABLE as u32, (index as u32) * 4)
    } else {
        0
    };
    let (mask, resume) = match lower as u32 {
        97 => (0x103, 0x82bd2bd4),  // %a
        99 => (0x20, 0x82bd2bec),   // %c
        100 => (0x04, 0x82bd2c00),  // %d
        108 => (0x02, 0x82bd2c14),  // %l
        112 => (0x10, 0x82bd2c28),  // %p
        115 => (0x08, 0x82bd2c3c),  // %s
        117 => (0x01, 0x82bd2c50),  // %u
        119 => (0x107, 0x82bd2c64), // %w
        120 => (0x80, 0x82bd2c7c),  // %x
        _ => (0, 0),
    };
    ClassType {
        index,
        jump,
        mask,
        resume,
        zero_class: lower as u32 == 122,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_class_flags(
    base: *mut u8,
    table: u32,
    value: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let offset = value.wrapping_mul(2);
    u32::from(u16::from_be_bytes([
        memory.byte(table, offset),
        memory.byte(table, offset.wrapping_add(1)),
    ]))
}

#[repr(C)]
pub struct SetMatch {
    cursor: u64,
    peek: u32,
    compared_left: i32,
    compared_right: i32,
    peeked: bool,
    action: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_set_match(
    base: *mut u8,
    mut cursor: u64,
    end: u32,
    value: i32,
) -> SetMatch {
    let memory = RecordStorage(base);
    let mut peek = 0;
    let mut peeked = false;
    while (cursor as u32) < end {
        let item = memory.byte(cursor as u32, 0);
        if item == b'%' {
            return SetMatch {
                cursor: cursor.wrapping_add(1),
                peek,
                compared_left: 0,
                compared_right: 0,
                peeked,
                action: 2,
            };
        }
        peek = u32::from(memory.byte(cursor as u32, 1));
        peeked = true;
        if peek == u32::from(b'-') && (cursor.wrapping_add(2) as u32) < end {
            cursor = cursor.wrapping_add(2);
            let maximum = i32::from(memory.byte(cursor as u32, 0));
            if i32::from(item) <= value && value <= maximum {
                return SetMatch {
                    cursor,
                    peek,
                    compared_left: value,
                    compared_right: maximum,
                    peeked,
                    action: 1,
                };
            }
        } else if i32::from(item) == value {
            return SetMatch {
                cursor,
                peek,
                compared_left: i32::from(item),
                compared_right: value,
                peeked,
                action: 1,
            };
        }
        cursor = cursor.wrapping_add(1);
    }
    SetMatch {
        cursor,
        peek,
        compared_left: 0,
        compared_right: 0,
        peeked,
        action: 0,
    }
}

#[repr(C)]
pub struct PatternSpan {
    next: u64,
    difference: i64,
    last: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_limited_span(
    base: *mut u8,
    start: u64,
    end: u32,
    atom: u8,
) -> PatternSpan {
    let memory = RecordStorage(base);
    let mut next = start;
    let mut last = 0;
    let mut difference = 0;
    while (next as u32) < end {
        last = u32::from(memory.byte(next as u32, 0));
        difference = i64::from(last) - i64::from(atom);
        if atom != b'.' && difference != 0 {
            break;
        }
        next = next.wrapping_add(1);
    }
    PatternSpan {
        next,
        difference,
        last,
    }
}

#[repr(C)]
pub struct Capture {
    level: u32,
    position: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_capture(
    base: *mut u8,
    state: u32,
    index: u32,
) -> Capture {
    let memory = RecordStorage(base);
    let record = CAPTURES.wrapping_add(index.wrapping_mul(RECORD_BYTES));
    Capture {
        level: memory.word(state, LEVEL),
        position: memory.word(state, record),
        length: memory.word(state, record + 4),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_begin_capture(
    base: *mut u8,
    state: u32,
    index: u32,
    source: u32,
    marker: u32,
) {
    let memory = RecordStorage(base);
    let record = CAPTURES.wrapping_add(index.wrapping_mul(RECORD_BYTES));
    memory.store(state, record + 4, marker);
    memory.store(state, record, source);
    memory.store(state, LEVEL, index.wrapping_add(1));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_pop_capture(base: *mut u8, state: u32) -> u64 {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(state, LEVEL)).wrapping_sub(1);
    memory.store(state, LEVEL, count as u32);
    count
}

#[repr(C)]
pub struct CaptureMatch {
    position: u64,
    source: u64,
    end: u64,
    difference: i64,
    source_byte: u32,
    length: u32,
    limit: u32,
    fits: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_match_capture(
    base: *mut u8,
    state: u32,
    source: u64,
    index: u32,
) -> CaptureMatch {
    let memory = RecordStorage(base);
    let capture = fable2_ui_pattern_capture(base, state, index);
    let limit = memory.word(state, LIMIT);
    let available = limit.wrapping_sub(source as u32);
    let mut result = CaptureMatch {
        position: u64::from(capture.position),
        source,
        end: u64::from(capture.position) + u64::from(capture.length),
        difference: 0,
        source_byte: 0,
        length: capture.length,
        limit,
        fits: available >= capture.length,
    };
    if result.fits {
        for _ in 0..capture.length {
            result.source_byte = u32::from(memory.byte(result.source as u32, 0));
            result.difference =
                i64::from(memory.byte(result.position as u32, 0)) - i64::from(result.source_byte);
            if result.difference != 0 {
                break;
            }
            result.source = result.source.wrapping_add(1);
            result.position = result.position.wrapping_add(1);
        }
    }
    result
}

#[repr(C)]
pub struct CapturePosition {
    origin: u32,
    lua: u32,
    top: u32,
    index: i64,
    next: u64,
    number: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_push_position(
    base: *mut u8,
    state: u32,
    capture: u32,
    spill: u32,
) -> CapturePosition {
    let memory = RecordStorage(base);
    let origin = memory.word(state, 0);
    let lua = memory.word(state, STATE);
    let top = memory.word(lua, 8);
    let index = i64::from(capture.wrapping_sub(origin).wrapping_add(1) as i32);
    memory.store(top, 4, 3);
    spill_integer(memory, spill, index as u64);
    let number = index as f64;
    memory.store(top, 0, (number as f32).to_bits());
    let next = fable2_ui_script_step_top(base, lua, 8);
    CapturePosition {
        origin,
        lua,
        top,
        index,
        next,
        number,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pattern_result_count(
    base: *mut u8,
    state: u32,
    start: u32,
) -> u32 {
    let count = RecordStorage(base).word(state, LEVEL);
    if count == 0 && start != 0 {
        1
    } else {
        count
    }
}
