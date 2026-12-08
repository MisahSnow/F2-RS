//! Text object descriptors, ordered record lookup, and render state.

use crate::ui_records::{
    fable2_ui_copy_vector, fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage,
};

const RENDER_CONSTANTS: u32 = 0x8200_0000;
const RENDER_DEFAULT: u32 = 3084;
const RENDER_MAXIMUM: u32 = 3080;
const EMPTY_NAME: u32 = 0x8209_003f;
const DESCRIPTOR_BASE: i64 = -2_113_863_680;

#[repr(C)]
pub struct TextChild {
    parent: u32,
    child: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_child(
    base: *mut u8,
    object: u32,
    offset: u32,
    optional: bool,
) -> TextChild {
    let memory = RecordStorage(base);
    let parent = memory.word(object, offset);
    let child = if optional && parent == 0 {
        0
    } else {
        memory.word(parent, 4)
    };
    TextChild { parent, child }
}

#[repr(C)]
pub struct MethodParams {
    receiver: u64,
    resource: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_method(
    base: *mut u8,
    object: u64,
    indexed: bool,
) -> MethodParams {
    MethodParams {
        receiver: object.wrapping_add(96),
        resource: if indexed {
            RecordStorage(base).word(object as u32, 648)
        } else {
            0
        },
    }
}

#[repr(C)]
pub struct DefaultResource {
    registry: u32,
    position: u64,
    default: f64,
    x: f64,
    y: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_default_resource(
    base: *mut u8,
    object: u32,
    provider: u32,
    frame: u32,
    lanes: *mut u8,
) -> DefaultResource {
    let memory = RecordStorage(base);
    memory.store(frame, 96, u32::MAX);
    memory.store(frame, 100, u32::MAX);
    let default = fable2_ui_expand_float(memory.word(RENDER_CONSTANTS, RENDER_DEFAULT));
    let value = fable2_ui_float_bits(default);
    memory.store(frame, 124, 0);
    for offset in [104, 108, 112, 116, 120] {
        memory.store(frame, offset, value);
    }

    let registry = memory.word(provider, 52);
    let vector = memory.field(object.wrapping_add(592) & !15, 0);
    let position = memory.field(frame.wrapping_add(80) & !15, 0);
    fable2_ui_copy_vector(vector, position, lanes);
    let y = fable2_ui_expand_float(memory.word(frame, 88));
    let x = fable2_ui_expand_float(memory.word(frame, 80));
    memory.store(frame, 80, fable2_ui_float_bits(x));
    memory.store(frame, 84, fable2_ui_float_bits(y));
    DefaultResource {
        registry,
        position: memory.wide(frame, 80),
        default,
        x,
        y,
    }
}

#[repr(C)]
pub struct SearchProbe {
    middle: i64,
    half: i64,
    array: u32,
    offset: u32,
    item: u32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_search_probe(
    base: *mut u8,
    container: u32,
    first: u64,
    last: u64,
) -> SearchProbe {
    let memory = RecordStorage(base);
    let sum = first.wrapping_add(last) as i32;
    let half = i64::from(sum >> 1);
    let middle = i64::from(sum / 2);
    let offset = (middle as u32).wrapping_mul(4);
    let array = memory.word(container, 0);
    let item = memory.word(array, offset);
    SearchProbe {
        middle,
        half,
        array,
        offset,
        item,
        carry: (middle as u32) < half as u32,
    }
}

#[repr(C)]
pub struct SearchOrder {
    record_key: u32,
    sought_key: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_search_order(
    base: *mut u8,
    record: u32,
    key: u32,
) -> SearchOrder {
    let memory = RecordStorage(base);
    SearchOrder {
        record_key: memory.word(record, 0),
        sought_key: memory.word(key, 0),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_find_record(
    base: *mut u8,
    container: u32,
    index: u32,
) -> SearchProbe {
    let memory = RecordStorage(base);
    let array = memory.word(container, 0);
    let offset = index.wrapping_mul(4);
    let item = memory.word(array, offset);
    SearchProbe {
        middle: 0,
        half: 0,
        array,
        offset,
        item,
        carry: false,
    }
}

#[repr(C)]
pub struct ObjectDescriptor {
    base: i64,
    table: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_destroy_descriptor(
    base: *mut u8,
    object: u32,
) -> ObjectDescriptor {
    let table = DESCRIPTOR_BASE - 21_792;
    RecordStorage(base).store(object, 0, table as u32);
    ObjectDescriptor {
        base: DESCRIPTOR_BASE,
        table,
    }
}

#[repr(C)]
pub struct NameKey {
    reference: u32,
    address: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_name(base: *mut u8, item: u32) -> NameKey {
    let memory = RecordStorage(base);
    let reference = memory.word(item, 24);
    let address = if reference == 0 {
        u64::from(EMPTY_NAME) | 0xffff_ffff_0000_0000
    } else {
        u64::from(memory.word(reference, 0))
    };
    NameKey { reference, address }
}

#[repr(C)]
pub struct NameOrder {
    first: u32,
    second: u32,
    result: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_compare_keys(
    base: *mut u8,
    left: u32,
    right: u32,
) -> NameOrder {
    let memory = RecordStorage(base);
    let first = memory.word(left, 28);
    let second = memory.word(right, 28);
    NameOrder {
        first,
        second,
        result: first.cmp(&second) as i32,
    }
}

#[repr(C)]
pub struct ClampedValue {
    previous: f64,
    bound: f64,
    value: f64,
    tested_maximum: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_clamp(base: *mut u8, value: f64) -> ClampedValue {
    let memory = RecordStorage(base);
    let minimum = fable2_ui_expand_float(memory.word(RENDER_CONSTANTS, RENDER_DEFAULT));
    if value < minimum {
        return ClampedValue {
            previous: value,
            bound: minimum,
            value: minimum,
            tested_maximum: false,
        };
    }
    let maximum = fable2_ui_expand_float(memory.word(RENDER_CONSTANTS, RENDER_MAXIMUM));
    ClampedValue {
        previous: value,
        bound: maximum,
        value: if value > maximum { maximum } else { value },
        tested_maximum: true,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_set_vector(
    base: *mut u8,
    object: u32,
    lanes: *const u8,
) -> u32 {
    let memory = RecordStorage(base);
    let child = memory.word(object, 36);
    let mut guest = lanes.cast::<[u8; 16]>().read();
    guest.reverse();
    memory
        .field(object.wrapping_add(48) & !15, 0)
        .cast::<[u8; 16]>()
        .write(guest);
    child
}

#[repr(C)]
pub struct ChildCursor {
    owner: u32,
    next: u32,
    next_owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_object_advance(
    base: *mut u8,
    node: u32,
    list: u32,
) -> ChildCursor {
    let memory = RecordStorage(base);
    let owner = memory.word(node, 64);
    let next = if owner == list {
        memory.word(node, 56)
    } else {
        0
    };
    let next_owner = if next == 0 { 0 } else { memory.word(next, 64) };
    ChildCursor {
        owner,
        next,
        next_owner,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_object_noop() {}
