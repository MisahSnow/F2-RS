//! Copy and reconnect widget records and rebuild their associated binding blocks.

use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct WidgetCollection {
    items: u32,
    count: u32,
    bytes: u32,
    end: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_collection(
    base: *mut u8,
    collection: u32,
) -> WidgetCollection {
    let storage = RecordStorage(base);
    let count = storage.word(collection, 40);
    let bytes = count.wrapping_mul(4);
    let items = storage.word(collection, 32);
    WidgetCollection {
        items,
        count,
        bytes,
        end: u64::from(items) + u64::from(bytes),
    }
}

#[repr(C)]
pub struct NodeCloneSize {
    extras: u32,
    payload: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_measure_widget_clone(
    base: *mut u8,
    source: u32,
    qualified: bool,
) -> NodeCloneSize {
    let extras = u32::from(RecordStorage(base).byte(source, 31));
    NodeCloneSize {
        extras,
        payload: 32 + extras * 8 + if qualified { 36 } else { 0 },
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_widget_clone(base: *mut u8, block: u32, size: u32) {
    let storage = RecordStorage(base);
    storage.store(block, 0, 0);
    storage.store(block, 4, size.wrapping_add(8));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_chain_widget_allocation(
    base: *mut u8,
    owner: u32,
    offset: u32,
    tail: u32,
) -> WidgetLink {
    let storage = RecordStorage(base);
    let head = storage.word(owner, offset);
    if head == 0 {
        storage.store(owner, offset, tail);
        return WidgetLink {
            last: 0,
            visited: false,
        };
    }

    let mut last = head;
    let mut next = storage.word(last, 0);
    while next != 0 {
        last = next;
        next = storage.word(last, 0);
    }
    storage.store(last, 0, tail);
    WidgetLink {
        last,
        visited: true,
    }
}

#[repr(C)]
pub struct WidgetLink {
    last: u32,
    visited: bool,
}

#[repr(C)]
pub struct WidgetRemap {
    node: u32,
    inspected: u32,
    expected: u32,
    address: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_remap_widget_nodes(
    base: *mut u8,
    source: u32,
    destination: u32,
    length: u32,
) -> WidgetRemap {
    let storage = RecordStorage(base);
    let mut result = WidgetRemap {
        node: 0,
        inspected: 0,
        expected: 0,
        address: 0,
    };
    for outer in 0..length {
        result.node = storage.word(storage.word(destination, 32), outer * 4);
        for inner in 0..length {
            result.expected = storage.word(storage.word(source, 32), inner * 4);
            result.address = result.expected;
            for link in [12, 20, 16] {
                result.inspected = storage.word(result.node, link);
                if result.inspected == result.expected {
                    result.address = storage.word(destination, 32);
                    result.inspected = storage.word(result.address, inner * 4);
                    storage.store(result.node, link, result.inspected);
                    break;
                }
            }
        }
    }
    result
}

#[repr(C)]
pub struct WidgetRoot {
    node: u32,
    last: u32,
    parent: u32,
    had_children: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_attach_widget_clone_root(
    base: *mut u8,
    source: u32,
    destination: u32,
    parent: u32,
    rename: u32,
) -> WidgetRoot {
    let storage = RecordStorage(base);
    let to = storage.word(destination, 32);
    let node = storage.word(to, 0);
    let mut last = to;
    let mut parent = parent;
    if parent == 0 {
        last = storage.word(source, 32);
        parent = storage.word(storage.word(last, 0), 12);
    }
    let mut had_children = false;
    if parent != 0 {
        storage.store(node, 12, parent);
        let first = storage.word(parent, 20);
        last = 0;
        if first == 0 {
            storage.store(parent, 20, node);
        } else {
            had_children = true;
            parent = first;
            let mut next = storage.word(parent, 16);
            while next != 0 {
                parent = next;
                next = storage.word(parent, 16);
            }
            storage.store(parent, 16, node);
        }
    }
    storage.store(node, 16, 0);
    if rename != 0 {
        storage.store(node, 0, rename);
    }
    WidgetRoot {
        node,
        last,
        parent,
        had_children,
    }
}

#[repr(C)]
pub struct WidgetBlockCopy {
    cursor: u64,
    reads: u64,
    count: u32,
    first: u32,
    second: u32,
    third: u32,
    fourth: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clone_widget_bindings(
    base: *mut u8,
    block: u32,
    bytes: u32,
    stack: u32,
    replacement: u32,
) -> WidgetBlockCopy {
    let storage = RecordStorage(base);
    storage.store(block, 4, bytes);
    storage.store(block, 0, 0);
    let count = storage.word(stack, 136);
    storage.store(block, 8, count);
    let mut state = WidgetBlockCopy {
        cursor: u64::from(block) + 12,
        reads: 0,
        count: 0,
        first: 0,
        second: 0,
        third: 0,
        fourth: 0,
    };
    while (state.count as i32) < storage.word(block, 8) as i32 {
        let item = storage.word(storage.word(stack, 128), state.reads as u32);
        state.reads += 4;
        state.count += 1;
        state.first = storage.word(item, 0);
        storage.store(state.cursor as u32, 0, state.first);
        state.second = storage.word(item, 4);
        storage.store(state.cursor as u32, 4, state.second);
        state.third = storage.word(item, 8);
        storage.store(state.cursor as u32, 8, state.third);
        state.fourth = storage.word(item, 12);
        storage.store(state.cursor as u32, 12, state.fourth);
        storage.store(state.cursor as u32, 0, replacement);
        state.cursor += 16;
    }
    state
}

#[repr(C)]
pub struct WidgetRecordRange {
    start: i64,
    end: i64,
    length: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_record_range(
    base: *mut u8,
    descriptor: u32,
) -> WidgetRecordRange {
    let storage = RecordStorage(base);
    let start = i64::from(storage.half(descriptor, 4) as i16);
    let length = i64::from(storage.half(descriptor, 6) as i16);
    WidgetRecordRange {
        start,
        end: start + length,
        length: length as u64,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_scratch(
    base: *mut u8,
    descriptor: u32,
    item: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let count = storage.word(descriptor, 40);
    storage.store(storage.word(descriptor, 32), count.wrapping_mul(4), item);
    let new_count = count.wrapping_add(1);
    storage.store(descriptor, 40, new_count);
    new_count
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_widget_record_group(
    base: *mut u8,
    block: u32,
    size: u32,
    start: u32,
    descriptor: u32,
    length: u32,
) {
    let storage = RecordStorage(base);
    storage.store_half(block, 16, length as u16);
    storage.store_half(block, 18, storage.half(descriptor, 4));
    storage.store(block, 12, storage.word(descriptor, 0));
    storage.store(block, 8, start);
    storage.store(block, 0, 0);
    storage.store(block, 4, size);
}

#[repr(C)]
pub struct WidgetRecordGroupRemap {
    source_bytes: u64,
    record_base: u64,
    key: u32,
    count: u32,
    visited: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reconnect_widget_record_groups(
    base: *mut u8,
    mut block: u32,
    original_nodes: u32,
    cloned_nodes: u32,
    length: i32,
) -> WidgetRecordGroupRemap {
    let storage = RecordStorage(base);
    let mut result = WidgetRecordGroupRemap {
        source_bytes: 0,
        record_base: 0,
        key: 0,
        count: 0,
        visited: false,
    };
    while block != 0 {
        let count = storage.half(block, 16);
        for index in 0..length {
            let offset = (index as u32).wrapping_mul(4);
            let key = storage.word(storage.word(original_nodes, 32), offset);
            let replace = |address, field| {
                if storage.word(address, field) == key {
                    let value = storage.word(storage.word(cloned_nodes, 32), offset);
                    storage.store(address, field, value);
                }
            };
            replace(block, 8);
            for record in 0..i32::from(count as i16) {
                let item = block.wrapping_add(20 + (record as u32) * 24);
                replace(item, 0);
                replace(item, 20);
            }
            result.key = key;
        }
        if length > 0 {
            result.visited = true;
            result.count = u32::from(count);
            result.record_base = u64::from(block) + 20;
        }
        block = storage.word(block, 0);
    }
    if result.visited {
        result.source_bytes = (length as u64) * 4;
    }
    result
}

#[repr(C)]
pub struct WidgetBlobRemap {
    items: u32,
    key: u32,
    value: u32,
    visited: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reconnect_widget_blob_groups(
    base: *mut u8,
    mut block: u32,
    original_nodes: u32,
    cloned_nodes: u32,
    length: i32,
) -> WidgetBlobRemap {
    let storage = RecordStorage(base);
    let mut result = WidgetBlobRemap {
        items: 0,
        key: 0,
        value: 0,
        visited: false,
    };
    while block != 0 {
        let mut blob = storage.word(block, 20);
        while blob != 0 {
            for index in 0..length {
                let offset = (index as u32).wrapping_mul(4);
                result.items = storage.word(original_nodes, 32);
                result.value = storage.word(blob, 8);
                result.key = storage.word(result.items, offset);
                if result.value == result.key {
                    result.items = storage.word(cloned_nodes, 32);
                    result.value = storage.word(result.items, offset);
                    storage.store(blob, 8, result.value);
                }
                result.visited = true;
            }
            blob = storage.word(blob, 0);
        }
        block = storage.word(block, 0);
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_widget_words(
    base: *mut u8,
    source: u32,
    target: u32,
    word_count: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let mut value = 0;
    for offset in (0..word_count).map(|index| 4 * index) {
        value = storage.word(source, offset);
        storage.store(target, offset, value);
    }
    value
}

#[repr(C)]
pub struct WidgetBlobStep {
    first: u32,
    second: u32,
    first_length: u32,
    second_length: u32,
    bytes: u32,
    total: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_blob_step(
    base: *mut u8,
    blob: u32,
    row: u32,
) -> WidgetBlobStep {
    let storage = RecordStorage(base);
    let first = u32::from(storage.half(blob, 4));
    let second = u32::from(storage.half(blob, 6));
    let first_length = (first / 2 + 1) * 4;
    let second_length = second / 2;
    let tail = (second_length + 1) & !1;
    WidgetBlobStep {
        first,
        second,
        first_length,
        second_length,
        bytes: 2 * (first_length + tail),
        total: storage.word(row, 16),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_widget_blob_group(
    base: *mut u8,
    block: u32,
    row: u32,
    index: u32,
    selection: u32,
    full: bool,
) {
    let storage = RecordStorage(base);
    let row_data = if full { block.wrapping_add(24) } else { row };
    storage.store(block, 16, row_data);
    storage.store(block, 12, selection);
    storage.store(block, 4, if full { 56 } else { 24 });
    storage.store(block, 8, index);
    storage.store(block, 0, 0);
    if full {
        fable2_ui_copy_widget_words(base, row, row_data, 8);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_owner_label_row(base: *mut u8, owner: u32, index: u32) -> u32 {
    let storage = RecordStorage(base);
    storage.word(owner, 8).wrapping_add(index.wrapping_mul(32))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_owner_label_range(
    base: *mut u8,
    block: u32,
    first: i32,
    count: u32,
) -> bool {
    let storage = RecordStorage(base);
    if storage.word(block, 12) == 0 {
        return false;
    }
    let row = storage.word(block, 8) as i32;
    first <= row && row < first.wrapping_add(count as i32)
}

#[repr(C)]
pub struct WidgetScriptReset {
    stack: u32,
    frame: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_owner_script(
    base: *mut u8,
    script: u32,
) -> WidgetScriptReset {
    let storage = RecordStorage(base);
    let frame = storage.word(script, 40);
    storage.store(script, 20, frame);
    let stack = storage.word(frame, 0);
    storage.store_half(script, 52, 0);
    storage.store(script, 8, stack);
    storage.store(script, 12, stack);
    WidgetScriptReset { stack, frame }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_widget_owner_name(base: *mut u8, owner: u32, offset: u32) {
    let storage = RecordStorage(base);
    storage.store_half(owner, offset + 6, 0);
    storage.store_half(owner, offset + 4, 0);
    storage.store(owner, offset, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_script_owner(base: *mut u8, owner: u32, vtable: u32) {
    let storage = RecordStorage(base);
    storage.store(owner, 4, 0);
    storage.store(owner, 0, vtable);
    fable2_ui_clear_widget_owner_name(base, owner, 8);
    fable2_ui_clear_widget_owner_name(base, owner, 16);
}
