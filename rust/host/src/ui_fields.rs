//! Gameface property names, matrix indices, and tagged userdata field results.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::{copy_value, fable2_ui_script_step_top, ScriptValue};
use crate::ui_vectors::{load, store};

#[repr(C)]
pub struct FieldSlot {
    candidate: u64,
    selected: u64,
    top: u32,
    bottom: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_field_slot(
    base: *mut u8,
    state: u32,
    missing: u64,
) -> FieldSlot {
    let memory = RecordStorage(base);
    let bottom = memory.word(state, 12);
    let top = memory.word(state, 8);
    let candidate = u64::from(bottom) + 8;
    let selected = if (candidate as u32) < top {
        candidate
    } else {
        missing
    };
    FieldSlot {
        candidate,
        selected,
        top,
        bottom,
        tag: memory.word(selected as u32, 4),
    }
}

#[repr(C)]
pub struct FieldName {
    object: u32,
    text: u64,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_field_name(base: *mut u8, slot: u32) -> FieldName {
    let object = RecordStorage(base).word(slot, 0);
    let text = u64::from(object) + 16;
    FieldName {
        object,
        text,
        carry: text > u64::from(u32::MAX),
    }
}

const COLOR_NAMES: [i64; 4] = [
    -2113273856 + 11932,
    -2112880640 - 9656,
    -2112880640 - 9652,
    -2112946176 - 20172,
];
const VECTOR_NAMES: [i64; 3] = [-2112880640 - 9824, -2112880640 - 9820, -2112880640 - 9816];

#[repr(C)]
pub struct NamedField {
    text_cursor: u64,
    label_cursor: u64,
    difference: i64,
    label_byte: u32,
    component: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_named_field(
    base: *mut u8,
    text: u64,
    color: bool,
) -> NamedField {
    let memory = RecordStorage(base);
    let names: &[i64] = if color { &COLOR_NAMES } else { &VECTOR_NAMES };
    for (component, &label) in names.iter().enumerate() {
        let mut input = text;
        let mut expected = label as u64;
        loop {
            let input_byte = memory.byte(input as u32, 0);
            let label_byte = memory.byte(expected as u32, 0);
            let difference = i64::from(input_byte) - i64::from(label_byte);
            if input_byte != 0 {
                input = input.wrapping_add(1);
                expected = expected.wrapping_add(1);
            }
            if input_byte == 0 || difference != 0 {
                let found = difference == 0;
                if found || component == names.len() - 1 {
                    return NamedField {
                        text_cursor: input,
                        label_cursor: expected,
                        difference,
                        label_byte: u32::from(label_byte),
                        component: component as u32,
                        found,
                    };
                }
                break;
            }
        }
    }
    unreachable!()
}

#[repr(C)]
pub struct MatrixField {
    length: u32,
    row: i32,
    column: i32,
    offset: u32,
    coordinates: bool,
    found: bool,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_field(base: *mut u8, text: u32) -> MatrixField {
    let memory = RecordStorage(base);
    // The third character is a column and the second is a row, both 1-based.
    let length = crate::ui_pool::fable2_ui_measure_pool_string(base, text);
    let coordinates = length == 3 && memory.byte(text, 0) == b'_';
    let mut result = MatrixField {
        length,
        row: -1,
        column: -1,
        offset: 0,
        coordinates,
        found: false,
        carry: false,
    };
    if coordinates {
        let row = i32::from(memory.byte(text, 1) as i8);
        result.row = row - i32::from(b'1');
        result.column = i32::from(memory.byte(text, 2) as i8) - i32::from(b'1');
        result.carry = (row as u32) > 48;
        result.found = (0..4).contains(&result.row) && (0..4).contains(&result.column);
        if result.found {
            result.offset = (result.row * 16 + result.column * 4) as u32;
        }
    }
    result
}

#[repr(C)]
pub struct FieldRead {
    number: f64,
    next: u64,
    destination: u32,
    byte_value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_field(
    base: *mut u8,
    state: u32,
    object: u32,
    offset: u32,
    byte_field: bool,
    tag_first: bool,
    scratch: u32,
) -> FieldRead {
    const NUMBER: u32 = 3;
    let memory = RecordStorage(base);
    let destination = memory.word(state, 8);
    let byte_value = if byte_field {
        u32::from(memory.byte(object, offset))
    } else {
        0
    };
    let number = if byte_field {
        memory.store(scratch, 0, 0);
        memory.store(scratch, 4, byte_value);
        f64::from(byte_value)
    } else {
        load(memory, object, offset)
    };
    if tag_first {
        memory.store(destination, 4, NUMBER);
        store(memory, destination, 0, number);
    } else {
        store(memory, destination, 0, number);
        memory.store(destination, 4, NUMBER);
    }
    FieldRead {
        number,
        next: fable2_ui_script_step_top(base, state, 8),
        destination,
        byte_value,
    }
}

#[repr(C)]
pub struct FieldFallback {
    source: u64,
    value: ScriptValue,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_field_key(
    base: *mut u8,
    state: u32,
    missing: u64,
) -> FieldFallback {
    let memory = RecordStorage(base);
    let slot = fable2_ui_field_slot(base, state, missing);
    let value = copy_value(memory, slot.top, slot.selected as u32);
    FieldFallback {
        source: slot.selected,
        value,
        next: fable2_ui_script_step_top(base, state, 8),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_field_fill(base: *mut u8, object: u32, initializer: u32) -> f64 {
    let memory = RecordStorage(base);
    let number = load(memory, initializer, 0);
    for offset in [0, 4, 8] {
        store(memory, object, offset, number);
    }
    number
}
