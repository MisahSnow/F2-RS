//! Text resource ownership, child lists, and default geometry.

use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};

const DESCRIPTORS: i64 = -2_113_863_680;
const CONSTRUCTION_TABLE: i64 = DESCRIPTORS - 21_452;
const DESTRUCTION_TABLE: i64 = DESCRIPTORS - 21_496;
const CHILD_TABLE: i64 = DESCRIPTORS - 21_488;
const RENDER_CONSTANTS: u32 = 0x8200_0000;

#[repr(C)]
pub struct ChildPosition {
    pub(crate) owner: u32,
    pub(crate) next: u32,
    pub(crate) next_owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_next(
    base: *mut u8,
    item: u32,
    list: u32,
    link: u32,
) -> ChildPosition {
    let memory = RecordStorage(base);
    let owner = memory.word(item, link + 8);
    let next = if owner == list {
        memory.word(item, link)
    } else {
        0
    };
    let next_owner = if next != 0 {
        memory.word(next, link + 8)
    } else {
        0
    };
    ChildPosition {
        owner,
        next,
        next_owner,
    }
}

#[repr(C)]
pub struct Retirement {
    flags: u32,
    first: u32,
    release: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_retirement(
    base: *mut u8,
    child: u32,
) -> Retirement {
    let memory = RecordStorage(base);
    let flags = memory.word(child, 16);
    let release = flags & 4 != 0;
    let first = if release { memory.word(child, 36) } else { 0 };
    Retirement {
        flags,
        first,
        release,
    }
}

#[repr(C)]
pub struct Descriptor {
    base: i64,
    table: i64,
    owned: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_descriptor(
    base: *mut u8,
    object: u32,
    destroying: bool,
) -> Descriptor {
    let memory = RecordStorage(base);
    let (table, owned) = if destroying {
        (DESTRUCTION_TABLE, memory.word(object, 4))
    } else {
        (CONSTRUCTION_TABLE, 0)
    };
    memory.store(object, 0, table as u32);
    Descriptor {
        base: DESCRIPTORS,
        table,
        owned,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_construct(
    base: *mut u8,
    object: u32,
) -> Descriptor {
    let memory = RecordStorage(base);
    for offset in (72..=132).step_by(4) {
        memory.store(
            object,
            offset,
            if offset == 108 { CHILD_TABLE as u32 } else { 0 },
        );
    }
    memory.store(object, 160, 0);
    memory.store(object, 164, 0);
    memory.field(object, 168).write_volatile(1);
    memory.store(object, 112, object);
    Descriptor {
        base: DESCRIPTORS,
        table: CHILD_TABLE,
        owned: 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_finish_registry(base: *mut u8, object: u32) {
    let memory = RecordStorage(base);
    memory.store(object, 28, 0);
    memory.store(object, 32, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_set_node(
    base: *mut u8,
    node: u32,
    tag: u32,
    payload: u32,
) {
    let memory = RecordStorage(base);
    memory.store(node, 28, tag);
    memory.store(node, 20, payload);
}

#[repr(C)]
pub struct ResourcePair {
    value: u32,
    reference: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_copy_pair(
    base: *mut u8,
    target: u32,
    source: u32,
    offset: u32,
) -> ResourcePair {
    let memory = RecordStorage(base);
    let value = memory.word(source, offset);
    memory.store(target, 0, value);
    let reference = memory.word(source, offset + 4);
    memory.store(target, 4, reference);
    ResourcePair { value, reference }
}

#[repr(C)]
pub struct ChildVector {
    active: u8,
    receiver: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_child_vector(
    base: *mut u8,
    child: u32,
    lanes: *const u8,
) -> ChildVector {
    let memory = RecordStorage(base);
    let active = memory.byte(child, 69);
    let receiver = if active != 0 {
        let receiver = memory.word(child, 76);
        fable2_ui_text_resources_write_vector(base, child.wrapping_add(144), lanes);
        receiver
    } else {
        0
    };
    ChildVector { active, receiver }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_write_vector(
    base: *mut u8,
    address: u32,
    lanes: *const u8,
) {
    let mut guest = lanes.cast::<[u8; 16]>().read();
    guest.reverse();
    RecordStorage(base)
        .field(address & !15, 0)
        .cast::<[u8; 16]>()
        .write(guest);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_read_vector(
    base: *mut u8,
    address: u32,
    lanes: *mut u8,
) {
    let mut native = RecordStorage(base)
        .field(address & !15, 0)
        .cast::<[u8; 16]>()
        .read();
    native.reverse();
    lanes.cast::<[u8; 16]>().write(native);
}

#[repr(C)]
pub struct Bounds {
    low: f64,
    high: f64,
    registers: [[u32; 4]; 12],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_bounds(
    base: *mut u8,
    stack: u32,
    first: u32,
    second: u32,
    third: u32,
) -> Bounds {
    let memory = RecordStorage(base);
    let scratch = stack.wrapping_sub(48);
    let low = fable2_ui_expand_float(memory.word(RENDER_CONSTANTS, 3084));
    let high = fable2_ui_expand_float(memory.word(RENDER_CONSTANTS, 3080));
    let lo = fable2_ui_float_bits(low);
    let hi = fable2_ui_float_bits(high);
    let initial_z = memory.word(scratch, 8);
    let initial_w = memory.word(scratch, 12);
    // Registers 52 through 63 carry three four-lane defaults and their inputs.
    let registers = [
        [lo, lo, lo, lo],
        [0, 0, 0, lo],
        [0, 0, lo, lo],
        [0, 0, 0, lo],
        [0, 0, lo, hi],
        [0, 0, hi, lo],
        [lo, lo, lo, lo],
        [0, lo, lo, lo],
        [lo, lo, hi, lo],
        [0, initial_w, initial_z, hi],
        [lo, hi, lo, lo],
        [initial_w, initial_z, lo, lo],
    ];
    for offset in [0, 4, 8, 12] {
        memory.store(scratch, offset, lo);
    }
    for (destination, vector) in [(first, 0), (second, 10), (third, 8)] {
        fable2_ui_text_resources_write_vector(base, destination, registers[vector].as_ptr().cast());
    }
    Bounds {
        low,
        high,
        registers,
    }
}

#[repr(C)]
pub struct ChildStatus {
    output: u32,
    force_active: bool,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_child_status(
    base: *mut u8,
    child: u32,
) -> ChildStatus {
    let memory = RecordStorage(base);
    let output = memory.word(child, 60);
    let count = if output == 0 {
        0
    } else {
        memory.word(output, 8)
    };
    ChildStatus {
        output,
        force_active: (count as i32) > 0,
        count,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_resources_write_status(
    base: *mut u8,
    owner: u32,
    field: u32,
    offset: u32,
    value: u8,
) -> u32 {
    let memory = RecordStorage(base);
    let output = memory.word(owner, field);
    memory.field(output, offset).write_volatile(value);
    output
}
