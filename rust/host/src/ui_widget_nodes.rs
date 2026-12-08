//! Construction, bindings, and selection for UI widget nodes.

use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct WidgetNode {
    address: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_create_widget_node(
    base: *mut u8,
    owner: u32,
    parent: u32,
    name: u32,
    value: u32,
    kind: u8,
    expanded: bool,
) -> WidgetNode {
    let storage = RecordStorage(base);
    let address = storage.word(owner, 84);
    let next = u64::from(address) + if expanded { 68 } else { 32 };
    storage.store(owner, 84, next as u32);
    for offset in [8, 12, 16, 20, 24] {
        storage.store(address, offset, 0);
    }
    storage.store_half(address, 28, 0);
    storage.field(address, 31).write_volatile(0);
    if expanded {
        storage.store(address, 32, 0);
        storage.store(address, 36, 0);
        storage.field(address, 42).write_volatile(0);
        storage.store_half(address, 40, 0);
        for offset in 43..48 {
            storage.field(address, offset).write_volatile(0);
        }
    }
    storage.store(address, 0, name);
    storage.store(address, 4, value);
    storage
        .field(address, 30)
        .write_volatile(if expanded { 7 } else { kind });
    if parent != 0 {
        storage.store(address, 12, parent);
        let mut previous = parent;
        let mut offset = 20;
        let mut next = storage.word(previous, offset);
        while next != 0 {
            previous = next;
            offset = 16;
            next = storage.word(previous, offset);
        }
        storage.store(previous, offset, address);
    }
    WidgetNode { address, next }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_previous_node(
    base: *mut u8,
    owner: u32,
    node: u32,
    payload: u32,
    expanded: bool,
) -> u32 {
    let storage = RecordStorage(base);
    if expanded {
        storage.store(node, 36, payload);
    }
    storage.word(owner, 80)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_publish_widget_node(
    base: *mut u8,
    owner: u32,
    node: u32,
    expanded: bool,
) -> u64 {
    let storage = RecordStorage(base);
    let count = if expanded { 16 } else { 12 };
    let next = u64::from(storage.word(owner, count)) + 1;
    storage.store(owner, 80, node);
    storage.store(owner, count, next as u32);
    next
}

#[repr(C)]
pub struct NodeBinding {
    cursor: u64,
    word: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_node_binding(
    base: *mut u8,
    node: u32,
    cursor: u64,
) -> NodeBinding {
    let storage = RecordStorage(base);
    let flags = storage.half(node, 28);
    let cursor = if flags & 1 != 0 {
        cursor.wrapping_add(36)
    } else {
        cursor
    };
    let word = storage.word(cursor as u32, 0);
    NodeBinding {
        cursor,
        word,
        kind: word & 0x1c,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_node_binding(base: *mut u8, node: u32) -> u16 {
    let storage = RecordStorage(base);
    let saved = storage.half(node, 28);
    storage.store_half(node, 28, saved & !0x40);
    saved
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_restore_node_binding(base: *mut u8, node: u32, saved: u16) {
    RecordStorage(base).store_half(node, 28, saved);
}

#[repr(C)]
pub struct WidgetRow {
    address: u64,
    count: u64,
    offset: u32,
    buffer: u32,
    context: u64,
    compared: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reserve_widget_row(
    base: *mut u8,
    owner: u32,
    group: u32,
) -> WidgetRow {
    let storage = RecordStorage(base);
    let group_count = storage.byte(group, 42);
    if group_count == 0 {
        storage.store_half(group, 40, storage.word(owner, 12) as u16);
    }
    storage
        .field(group, 42)
        .write_volatile(group_count.wrapping_add(1));
    let context = storage.word(owner, 36);
    let buffer = storage.word(owner, 8);
    let previous = storage.word(owner, 12);
    let offset = previous.wrapping_mul(32);
    let count = u64::from(previous) + 1;
    storage.store(owner, 12, count as u32);
    let mut state = u64::from(context);
    let mut compared = context;
    if context != 0 {
        compared = u32::from(storage.half(context, 6) & 2);
        state = u64::from(compared);
        if state != 0 {
            let count = storage.word(owner, 60).wrapping_sub(1);
            state = u64::from(storage.word(owner, 40)) + 2;
            storage.store(owner, 60, count);
            storage.store(owner, 40, state as u32);
        }
    }
    storage.store(owner, 36, 0);
    WidgetRow {
        address: u64::from(buffer) + u64::from(offset),
        count,
        offset,
        buffer,
        context: state,
        compared,
    }
}

#[repr(C)]
pub struct WidgetRowState {
    scratch: [u64; 8],
    tag: u32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_widget_row(
    base: *mut u8,
    owner: u32,
    row: u32,
    mode: u32,
    first: u32,
    second: u32,
) -> WidgetRowState {
    let storage = RecordStorage(base);
    storage.store(row, 20, first);
    storage.store(row, 24, second);
    let bit_a = u64::from(mode & 4 != 0);
    let bit_b = u64::from(mode & 8 != 0);
    let bit_c = u64::from(mode & 16 != 0);
    let mask = u64::from((mode << 1) & 0x1fe) | bit_a;
    let top = ((mask as u32) << 29) | (storage.word(row, 16) & 0x1fff_ffff);
    storage.store(row, 16, top);
    let middle = (top & !0x1000_0000) | ((bit_b as u32) << 28);
    storage.store(row, 16, middle);
    let lower = (middle & !0x0800_0000) | ((bit_c as u32) << 27);
    let packed = lower & 0xf800_0000;
    storage.store(row, 16, packed);
    let tag = storage.word(owner, 40);
    storage.store(row, 28, tag);
    WidgetRowState {
        scratch: [
            u64::from(packed),
            u64::from(lower),
            u64::from(middle),
            u64::from(top),
            bit_c,
            0u64.wrapping_sub(bit_c),
            0u64.wrapping_sub(u64::from(mode & 16)),
            mask,
        ],
        tag,
        carry: bit_c == 0,
    }
}

#[repr(C)]
pub struct BlobSize {
    flags: u32,
    units: u32,
    tail: u32,
    header: u32,
    combined: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_blob_size(base: *mut u8, source: u32) -> BlobSize {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.half(source, 6));
    let units = u32::from(storage.half(source, 4) >> 1) + 1;
    let tail = flags >> 1;
    let header = units * 4;
    let combined = header + tail;
    BlobSize {
        flags,
        units,
        tail,
        header,
        combined,
        bytes: combined * 2,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_blob_header(base: *mut u8, block: u32, bytes: u32) {
    let storage = RecordStorage(base);
    storage.store(block, 4, bytes);
    storage.store(block, 0, 0);
}

#[repr(C)]
pub struct BlobRewrite {
    cursor: u64,
    offset: u64,
    last: u64,
    iterations: u32,
    count: u32,
    flags: u32,
    original_flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rebase_widget_blob(
    base: *mut u8,
    payload: u64,
    difference: u64,
) -> BlobRewrite {
    let storage = RecordStorage(base);
    let item = u32::from(storage.half(payload as u32, 4));
    let flags = u32::from(storage.half(payload as u32, 6));
    let count = flags >> 1;
    let mut state = BlobRewrite {
        cursor: payload.wrapping_add(u64::from((item >> 1) + 1) * 8),
        offset: 0,
        last: u64::from(item),
        iterations: 0,
        count,
        flags,
        original_flags: flags,
    };
    while state.iterations < state.count {
        let value = u64::from(storage.half(state.cursor as u32, 0));
        if value & 0x4000 != 0 {
            let delta = value.wrapping_sub(difference);
            state.last = (delta & !0xc000) | (value & 0xc000);
            storage.store_half(state.cursor as u32, 0, state.last as u16);
        }
        state.flags = u32::from(storage.half(payload as u32, 6));
        state.count = state.flags >> 1;
        state.cursor = state.cursor.wrapping_add(2);
        state.iterations += 1;
    }
    state.offset = u64::from((item >> 1) + 1);
    state
}

#[repr(C)]
pub struct SelectionUpdate {
    previous: u8,
    flags: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_assign_widget_selection(
    base: *mut u8,
    node: u32,
    index: u8,
) -> SelectionUpdate {
    let storage = RecordStorage(base);
    let previous = storage.byte(node, 43);
    storage.field(node, 43).write_volatile(index);
    storage.field(node, 44).write_volatile(previous);
    let flags = storage.byte(node, 64) | 16;
    storage.store(node, 56, 0);
    storage.field(node, 64).write_volatile(flags);
    storage.store(node, 48, 0);
    SelectionUpdate { previous, flags }
}
