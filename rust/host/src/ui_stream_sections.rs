//! Records populated by the Gameface UI stream readers.

use crate::ui_records::RecordStorage;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_stream_byte_order(base: *mut u8, reader: u32, marker: u32) {
    RecordStorage(base)
        .field(reader, 9)
        .write_volatile(u8::from(marker != 0));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_stream_dimensions(
    base: *mut u8,
    destination: u32,
    width: u16,
    height: u16,
    layout: u8,
) {
    let storage = RecordStorage(base);
    storage.store(destination, 480, u32::from(width));
    storage.store(destination, 484, u32::from(height));
    storage.store(destination, 488, u32::from(layout));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_stream_revision(
    base: *mut u8,
    destination: u32,
    revision: u32,
) {
    RecordStorage(base).store(destination, 476, revision);
}

#[repr(C)]
pub struct IndexedStreamRecord {
    count: u32,
    at: u32,
    name: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_index_group(
    base: *mut u8,
    destination: u32,
    names: u32,
    index: u32,
    elements: u32,
) -> IndexedStreamRecord {
    let storage = RecordStorage(base);
    let count = storage.word(destination, 8);
    let at = storage.word(destination, 24);
    let name = storage.word(names, index.wrapping_mul(4));
    storage.store(destination, 8, count.wrapping_add(1));
    storage.store(at, 0, name);
    storage.store(storage.word(destination, 24), 4, elements);
    let next = u64::from(storage.word(destination, 24)) + 8;
    storage.store(destination, 24, next as u32);
    IndexedStreamRecord {
        count,
        at,
        name,
        next,
    }
}

#[repr(C)]
pub struct StreamReference {
    count: u32,
    at: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_reference(
    base: *mut u8,
    destination: u32,
    value: u32,
) -> StreamReference {
    let storage = RecordStorage(base);
    let count = storage.word(destination, 12);
    let at = storage.word(destination, 24);
    storage.store(destination, 12, count.wrapping_add(1));
    storage.store(at, 0, value);
    let next = u64::from(storage.word(destination, 24)) + 4;
    storage.store(destination, 24, next as u32);
    StreamReference { count, at, next }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_binding(
    base: *mut u8,
    destination: u32,
    name: u32,
    value: u32,
) -> StreamReference {
    let storage = RecordStorage(base);
    let count = storage.word(destination, 8);
    let at = storage.word(destination, 16);
    storage.store(destination, 8, count.wrapping_add(1));
    storage.store(at, 0, name);
    storage.store(storage.word(destination, 16), 4, value);
    let next = u64::from(storage.word(destination, 16)) + 8;
    storage.store(destination, 16, next as u32);
    StreamReference { count, at, next }
}

#[repr(C)]
pub struct StreamStorageSize {
    packed: u64,
    extra: u64,
    total: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_stream_symbol_storage(
    narrow: u32,
    extended: u32,
    reference: u32,
) -> StreamStorageSize {
    let packed = u64::from(narrow.wrapping_mul(4)) + u64::from(reference);
    let extra = u64::from(extended).wrapping_mul(68);
    let total = u64::from((packed as u32).wrapping_mul(8)) + extra;
    StreamStorageSize {
        packed,
        extra,
        total,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_stream_table_field(
    base: *mut u8,
    table: u32,
    offset: u32,
    value: u32,
) {
    RecordStorage(base).store(table, offset, value);
}

#[repr(C)]
pub struct StreamBindingTag {
    kind_bits: u32,
    index_bits: u32,
    extended_bits: u32,
    encoded: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_decode_stream_binding_tag(tag: u32) -> StreamBindingTag {
    let shifted = (tag.rotate_left(30) & 0x3fff_ffff) | (tag & 0xc000_0000);
    let kind_bits = (shifted.rotate_left(28) & 0x07ff_ffff) | (tag & 0xf800_0000);
    let index_bits = kind_bits.rotate_left(7) & 0x1f;
    let extended_bits = tag.rotate_left(5) & 0xffff_ffe0;
    StreamBindingTag {
        kind_bits,
        index_bits,
        extended_bits,
        encoded: index_bits | extended_bits,
    }
}

#[repr(C)]
pub struct StreamNodeBinding {
    flags: u32,
    slot: u32,
    step: u32,
    old_count: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_attach_stream_node_binding(
    base: *mut u8,
    owner: u32,
    node: u32,
    tag: u32,
    value: u32,
) -> StreamNodeBinding {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.half(node, 28));
    let slot = u32::from(storage.byte(node, 31));
    let step = if flags & 1 != 0 {
        slot * 8
    } else {
        (slot + 4) * 8
    };
    let address = node.wrapping_add(step + if flags & 1 != 0 { 68 } else { 0 });
    storage.store(address, 0, tag);
    storage.store(address, 4, value);
    let current = u32::from(storage.byte(node, 31));
    storage
        .field(node, 31)
        .write_volatile((current as u8).wrapping_add(1));
    let old_count = storage.word(owner, 20);
    let next = u64::from(storage.word(owner, 84)) + 8;
    storage.store(owner, 84, next as u32);
    storage.store(owner, 20, old_count.wrapping_add(1));
    StreamNodeBinding {
        flags,
        slot,
        step,
        old_count,
        next,
    }
}

#[repr(C)]
pub struct StreamEventRow {
    address: u64,
    count: u32,
    name: u32,
    start: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_event(
    base: *mut u8,
    table: u32,
    symbols: u32,
    index: u32,
    name: u32,
    flags: u32,
) -> StreamEventRow {
    let storage = RecordStorage(base);
    let count = storage.word(table, 12);
    let rows = storage.word(table, 8);
    let address = u64::from(rows) + u64::from(count.wrapping_mul(16));
    let symbol = storage.word(symbols, index.wrapping_mul(4));
    let start = storage.word(table, 20);
    storage.store(table, 12, count.wrapping_add(1));
    storage.store(address as u32, 0, symbol);
    storage.store(address as u32, 4, name);
    storage.store(address as u32, 8, start);
    storage.store(address as u32, 12, flags);
    StreamEventRow {
        address,
        count,
        name: symbol,
        start,
    }
}

#[repr(C)]
pub struct StreamEventKey {
    address: u64,
    count: u32,
    buffer: u32,
    row: u64,
    old_flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_event_key(
    base: *mut u8,
    table: u32,
    fields: *const f64,
) -> StreamEventKey {
    let storage = RecordStorage(base);
    let fields = std::slice::from_raw_parts(fields, 6);
    let count = storage.word(table, 20);
    let buffer = storage.word(table, 16);
    let address = u64::from(buffer) + u64::from(count.wrapping_mul(24));
    storage.store(table, 20, count.wrapping_add(1));
    for (index, field) in fields.iter().enumerate() {
        let offset = (index as u32) * 4;
        storage.store(address as u32, offset, (*field as f32).to_bits());
    }
    let row =
        u64::from(storage.word(table, 8)) + u64::from(storage.word(table, 12).wrapping_mul(16));
    let last = (row as u32).wrapping_sub(4);
    let old_flags = storage.word(last, 0);
    let flags = old_flags & 0xc000_0000;
    let key_count = ((old_flags << 2) as i32) >> 2;
    let new_flags = (key_count.wrapping_add(1) as u32 & 0x3fff_ffff) | flags;
    storage.store(last, 0, new_flags);
    StreamEventKey {
        address,
        count,
        buffer,
        row,
        old_flags,
    }
}

#[repr(C)]
pub struct StreamDefinition {
    count: u32,
    buffer: u32,
    address: u64,
    next_index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_stream_definition(
    base: *mut u8,
    table: u32,
    entry: u32,
    index: u32,
) -> StreamDefinition {
    let storage = RecordStorage(base);
    let (count_offset, buffer_offset, binding_offset) = if entry == 0 {
        (12, 8, 20)
    } else {
        (20, 16, 28)
    };
    let count = storage.word(table, count_offset);
    let buffer = storage.word(table, buffer_offset);
    let address = u64::from(buffer) + u64::from(count.wrapping_mul(8));
    let next_index = storage.word(table, binding_offset);
    storage.store(table, count_offset, count.wrapping_add(1));
    storage.store(address as u32, 0, index);
    storage.store_half(address as u32, 4, next_index as u16);
    storage.store_half(address as u32, 6, 0);
    StreamDefinition {
        count,
        buffer,
        address,
        next_index,
    }
}

#[repr(C)]
pub struct StreamDefinitionCount {
    entries: u32,
    previous: u32,
    end: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_increment_stream_definition(
    base: *mut u8,
    table: u32,
    entry: u32,
) -> StreamDefinitionCount {
    let storage = RecordStorage(base);
    let (count_offset, buffer_offset) = if entry == 0 { (12, 8) } else { (20, 16) };
    let entries = storage.word(table, count_offset);
    let buffer = storage.word(table, buffer_offset);
    let end = u64::from(buffer) + u64::from(entries.wrapping_mul(8));
    let count = (end as u32).wrapping_sub(2);
    let previous = storage.half(count, 0);
    storage.store_half(count, 0, previous.wrapping_add(1));
    StreamDefinitionCount {
        entries,
        previous: u32::from(previous),
        end,
    }
}

#[repr(C)]
pub struct StreamDefinitionBinding {
    address: u64,
    count: u32,
    buffer: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_stream_definition_binding(
    base: *mut u8,
    table: u32,
    node: u32,
    type_id: u32,
    descriptor: u32,
    value: u32,
    target: u32,
) -> StreamDefinitionBinding {
    let storage = RecordStorage(base);
    let count = storage.word(table, 28);
    let buffer = storage.word(table, 24);
    let address = u64::from(buffer) + u64::from(count.wrapping_mul(24));
    let slot = address as u32;
    storage.store(table, 28, count.wrapping_add(1));
    let flags = storage.byte(slot, 18) | 128;
    storage.store(slot, 0, node);
    storage.store(slot, 4, type_id);
    storage.store(slot, 20, target);
    storage.store(slot, 8, descriptor);
    storage.store(slot, 12, value);
    storage.field(slot, 18).write_volatile(flags);
    StreamDefinitionBinding {
        address,
        count,
        buffer,
        flags: u32::from(flags),
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_stream_stage_result(previous: u8, stage: u8) -> u32 {
    u32::from(previous & stage)
}

#[repr(C)]
pub struct NestedStreamCapacity {
    node_bytes: u32,
    doubled_links: u32,
    link_units: u64,
    link_bytes: u32,
    total: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_nested_stream_capacity(
    base: *mut u8,
    destination: u32,
    nodes: u32,
    links: u32,
) -> NestedStreamCapacity {
    let storage = RecordStorage(base);
    storage.store(destination, 12, nodes);
    storage.store(destination, 4, links);
    let node_bytes = nodes.wrapping_mul(256);
    let doubled_links = links.wrapping_mul(2);
    let link_units = u64::from(links) + u64::from(doubled_links);
    let link_bytes = (link_units as u32).wrapping_mul(4);
    NestedStreamCapacity {
        node_bytes,
        doubled_links,
        link_units,
        link_bytes,
        total: u64::from(node_bytes) + u64::from(link_bytes),
    }
}

#[repr(C)]
pub struct NestedStreamNode {
    count: u64,
    buffer: u32,
    offset: u32,
    node: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reserve_nested_stream_node(
    base: *mut u8,
    destination: u32,
) -> NestedStreamNode {
    let storage = RecordStorage(base);
    let count = storage.word(destination, 16);
    let buffer = storage.word(destination, 20);
    let offset = count.wrapping_mul(256);
    let node = u64::from(buffer) + u64::from(offset);
    let count = u64::from(count) + 1;
    storage.store(destination, 16, count as u32);
    NestedStreamNode {
        count,
        buffer,
        offset,
        node,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_nested_stream_byte(
    base: *mut u8,
    destination: u32,
    field: u32,
    value: u8,
) {
    RecordStorage(base)
        .field(destination, field)
        .write_volatile(value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_nested_stream_node_flag(
    base: *mut u8,
    node: u32,
    keep: u8,
    set: u8,
) -> u8 {
    let storage = RecordStorage(base);
    let flags = (storage.byte(node, 251) & keep) | set;
    storage.field(node, 251).write_volatile(flags);
    flags
}

#[repr(C)]
pub struct NestedStreamLink {
    count: u64,
    doubled: u32,
    node_bytes: u32,
    buffer: u32,
    link_units: u64,
    offset: u64,
    link: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_nested_stream_link(
    base: *mut u8,
    destination: u32,
) -> NestedStreamLink {
    let storage = RecordStorage(base);
    let old_count = storage.word(destination, 8);
    let doubled = old_count.wrapping_mul(2);
    let node_bytes = storage.word(destination, 12).wrapping_mul(256);
    let buffer = storage.word(destination, 20);
    let count = u64::from(old_count) + 1;
    let link_units = u64::from(old_count) + u64::from(doubled);
    let offset = u64::from((link_units as u32).wrapping_mul(4)) + u64::from(node_bytes);
    let link = offset + u64::from(buffer);
    storage.store(destination, 8, count as u32);
    storage.store(link as u32, 0, 0);
    storage.store(link as u32, 4, 0);
    storage.store(link as u32, 8, 0);
    storage.field(link as u32, 9).write_volatile(0);
    NestedStreamLink {
        count,
        doubled,
        node_bytes,
        buffer,
        link_units,
        offset,
        link,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_nested_stream_node(base: *mut u8, node: u32, parent: u32) {
    let storage = RecordStorage(base);
    storage.store(node, 212, parent);
    let mut sibling = storage.word(parent, 220);
    if sibling == 0 {
        storage.store(parent, 220, node);
        return;
    }
    loop {
        let next = storage.word(sibling, 216);
        if next == 0 {
            storage.store(sibling, 216, node);
            return;
        }
        sibling = next;
    }
}
