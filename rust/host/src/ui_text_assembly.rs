//! Text renderer assembly, retained resources, and style option selection.

use crate::ui_records::{
    fable2_ui_append_link, fable2_ui_expand_float, fable2_ui_float_bits, fable2_ui_unlink_node,
    RecordStorage,
};
use crate::ui_text_resources::fable2_ui_text_resources_write_vector;

const DESCRIPTORS: i64 = -2_113_863_680;
const DEFAULTS: i64 = -2_113_929_216;

#[repr(C)]
pub struct ContainerTables {
    object: i64,
    reference: i64,
    registry: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_open_container(
    base: *mut u8,
    object: u32,
) -> ContainerTables {
    let memory = RecordStorage(base);
    let tables = ContainerTables {
        object: DESCRIPTORS - 21_176,
        reference: DEFAULTS + 4528,
        registry: DESCRIPTORS - 21_216,
    };
    memory.store(object, 0, tables.object as u32);
    memory.store(object, 8, 0);
    memory.store(object, 4, tables.reference as u32);
    for field in (12..=36).step_by(4) {
        memory.store(object, field, 0);
    }
    memory.store(object, 40, tables.registry as u32);
    tables
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_init_container(
    base: *mut u8,
    object: u32,
    table: u32,
) {
    let memory = RecordStorage(base);
    memory.store(object, 40, table);
    for field in [52, 56, 60] {
        memory.store(object, field, 0);
    }
    memory.store(object, 64, 1);
}

#[repr(C)]
pub struct ContainerLayout {
    value: f64,
    registers: [[u32; 4]; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_layout(
    base: *mut u8,
    object: u32,
    scratch: u32,
) -> ContainerLayout {
    let memory = RecordStorage(base);
    memory.store(object, 8, object);
    let value = fable2_ui_expand_float(memory.word(DEFAULTS as u32, 3084));
    let scalar = fable2_ui_float_bits(value);
    memory.store(scratch, 0, scalar);
    let initial_y = memory.word(scratch, 4);
    let initial_z = memory.word(scratch, 8);
    let initial_w = memory.word(scratch, 12);
    memory.store(scratch, 4, scalar);
    let registers = [
        [initial_w, initial_z, initial_y, scalar],
        [0, initial_w, scalar, scalar],
        [0, initial_w, initial_z, scalar],
        [scalar; 4],
    ];
    fable2_ui_text_resources_write_vector(
        base,
        object.wrapping_add(80),
        registers[3].as_ptr().cast(),
    );
    ContainerLayout { value, registers }
}

#[repr(C)]
pub struct Resource {
    value: u32,
    reference: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_copy_resource(
    base: *mut u8,
    out: u32,
    pair: u32,
) -> Resource {
    let memory = RecordStorage(base);
    let value = memory.word(pair, 0);
    memory.store(out, 0, value);
    let reference = memory.word(pair, 4);
    memory.store(out, 4, reference);
    Resource { value, reference }
}

#[repr(C)]
pub struct AssetCount {
    remaining: u64,
    had_reference: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_count_resource(
    base: *mut u8,
    object: u32,
    retain: bool,
) -> AssetCount {
    let memory = RecordStorage(base);
    let count = memory.word(object, 4);
    let remaining = if retain {
        u64::from(count) + 1
    } else {
        u64::from(count).wrapping_sub(1)
    };
    memory.store(object, 4, remaining as u32);
    AssetCount {
        remaining,
        had_reference: count != 0,
    }
}

#[repr(C)]
pub struct SearchResult {
    status: u32,
    offset: u32,
    record: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_result(
    base: *mut u8,
    registry: u32,
    scratch: u32,
    index: u32,
) -> SearchResult {
    let memory = RecordStorage(base);
    let status = u32::from(memory.byte(scratch, 0));
    let offset = index.wrapping_mul(4);
    let record = if status == 0 {
        0
    } else {
        memory.word(memory.word(registry, 0), offset)
    };
    SearchResult {
        status,
        offset,
        record,
    }
}

#[repr(C)]
pub struct Defaults {
    available: u32,
    retained: u32,
    capacity: u32,
    used: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_default_status(
    base: *mut u8,
    record: u32,
) -> Defaults {
    let memory = RecordStorage(base);
    let available = u32::from(memory.byte(record, 15));
    let (retained, capacity) = if available == 0 {
        (0, 0)
    } else {
        (
            u32::from(memory.byte(record, 11)),
            u32::from(memory.byte(record, 10)),
        )
    };
    Defaults {
        available,
        retained,
        capacity,
        used: available != 0 && retained < capacity,
    }
}

#[repr(C)]
pub struct StyleOption {
    index: u64,
    array: u32,
    offset: u32,
    record: u32,
    key: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_style_option(
    base: *mut u8,
    resource: u32,
    scratch: u32,
    index: u64,
) -> StyleOption {
    let memory = RecordStorage(base);
    let index = index.wrapping_add(u64::from(memory.word(scratch, 4)));
    let array = memory.word(resource, 140);
    let offset = (index as u32).wrapping_mul(4);
    let record = memory.word(array, offset);
    let key = memory.word(record, 4);
    memory.store(scratch, 0, key);
    StyleOption {
        index,
        array,
        offset,
        record,
        key,
    }
}

#[repr(C)]
pub struct StyleLink {
    first_test: u32,
    last_test: u32,
    last_tail: u32,
    can_attach: bool,
    reused_tail: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_attach_option(
    base: *mut u8,
    node: u32,
    list: u32,
    value: u32,
    source: u32,
    key: u32,
) -> StyleLink {
    let memory = RecordStorage(base);
    if node != 0 {
        for field in (0..=20).step_by(4) {
            memory.store(node, field, 0);
        }
    }
    memory.store(node, 0, value);
    let source = memory.word(source, 4);
    memory.store(node, 16, source);
    memory.store(node, 20, key);
    let owner = memory.word(node, 12);
    let mut result = StyleLink {
        first_test: owner,
        last_test: source,
        last_tail: owner,
        can_attach: false,
        reused_tail: false,
    };
    if owner == 0 {
        let previous = memory.word(node, 8);
        let remaining = if previous == 0 {
            memory.word(node, 4)
        } else {
            previous
        };
        result.last_test = remaining;
        if remaining == 0 {
            let linked = fable2_ui_append_link(base, list, node, 4, false);
            result.can_attach = true;
            result.reused_tail = linked.used_existing_tail;
            result.last_test = if linked.used_existing_tail {
                linked.previous_tail
            } else {
                linked.tested
            };
            result.last_tail = linked.tail_after_link;
        }
    }
    result
}

#[repr(C)]
pub struct ChildStatus {
    flags: u32,
    active: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_child_status(
    base: *mut u8,
    child: u32,
) -> ChildStatus {
    let flags = RecordStorage(base).word(child, 16);
    ChildStatus {
        flags,
        active: flags & 4 == 0,
    }
}

#[repr(C)]
pub struct Retirement {
    visited: bool,
    changed_tail: bool,
    tail: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_retire_children(
    base: *mut u8,
    list: u32,
    pending: u32,
) -> Retirement {
    let memory = RecordStorage(base);
    let mut node = memory.word(list, 0);
    let mut result = Retirement {
        visited: node != 0,
        changed_tail: false,
        tail: 0,
    };
    while node != 0 {
        let removed = fable2_ui_unlink_node(base, list, node, 4);
        if removed.owner == list {
            result.tail = removed.previous;
            result.changed_tail = true;
        }
        let appended = fable2_ui_append_link(base, pending, node, 4, false);
        if appended.used_existing_tail {
            result.tail = appended.tail_after_link;
            result.changed_tail = true;
        }
        node = memory.word(list, 0);
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_assembly_event(
    base: *mut u8,
    out: u32,
    source: u32,
    destination: u32,
    value: u32,
    flags: u32,
) -> i64 {
    let memory = RecordStorage(base);
    let table = DESCRIPTORS - if flags == 0 { 21_344 } else { 21_792 };
    if flags == 0 {
        memory.store(out, 0, table as u32);
        memory.store(out, 4, source);
        memory.store(out, 8, destination);
        memory.store(out, 12, 0);
        memory.store(out, 16, 0);
    } else {
        memory.store(out, 16, source);
        memory.store(out, 8, value);
        memory.store(out, 12, destination);
        memory.store(out, 4, table as u32);
        memory.store(out, 0, 0);
    }
    table
}
