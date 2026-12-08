//! Storage operations for the indexed UI owner's nested collections.

use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct IndexedCounts {
    capacity: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_data_counts(
    base: *mut u8,
    collection: u32,
) -> IndexedCounts {
    let storage = RecordStorage(base);
    IndexedCounts {
        capacity: storage.word(collection, 36),
        length: storage.word(collection, 40),
    }
}

#[repr(C)]
pub struct IndexedPairAppend {
    initial_storage: u32,
    last_word: u32,
    initial_offset: u32,
    storage: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_pair(
    base: *mut u8,
    collection: u32,
    pair: u32,
) -> IndexedPairAppend {
    let storage = RecordStorage(base);
    let initial_offset = storage.word(collection, 40).wrapping_mul(8);
    let initial_storage = storage.word(collection, 32);
    let first_word = storage.word(pair, 0);
    storage.store(initial_storage, initial_offset, first_word);
    let last_word = storage.word(pair, 4);
    storage.store(initial_storage, initial_offset.wrapping_add(4), last_word);
    let new_storage = storage.word(collection, 32);
    let length = storage.word(collection, 40);
    storage.store(collection, 40, length.wrapping_add(1));
    IndexedPairAppend {
        initial_storage,
        last_word,
        initial_offset,
        storage: new_storage,
        length,
    }
}

#[repr(C)]
pub struct IndexedPointerAppend {
    storage: u32,
    offset: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_pointer(
    base: *mut u8,
    collection: u32,
    value: u32,
) -> IndexedPointerAppend {
    let storage = RecordStorage(base);
    let offset = storage.word(collection, 40).wrapping_mul(4);
    let buffer = storage.word(collection, 32);
    storage.store(buffer, offset, value);
    let length = storage.word(collection, 40);
    storage.store(collection, 40, length.wrapping_add(1));
    IndexedPointerAppend {
        storage: buffer,
        offset,
        length,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_indexed_data(
    base: *mut u8,
    collection: u32,
    scale: f64,
) -> f64 {
    let storage = RecordStorage(base);
    let constants: u32 = 0x820a_0000 - 16596;
    storage.store(collection, 44, (scale as f32).to_bits());
    storage.store(collection, 32, 0);
    let threshold = f64::from(f32::from_bits(
        storage.word(constants, 0u32.wrapping_sub(10860)),
    ));
    storage.store(collection, 36, 0);
    storage.store(collection, 40, 0);
    if scale < threshold {
        let default = f64::from(f32::from_bits(storage.word(constants, 0)));
        storage.store(collection, 44, (default as f32).to_bits());
        default
    } else {
        threshold
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_default_indexed_region_scale(base: *mut u8) -> f64 {
    let address = 0x820a_0000 - 27468;
    f64::from(f32::from_bits(RecordStorage(base).word(address, 0)))
}

#[repr(C)]
pub struct IndexedRegion {
    object: u64,
    label: i64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_indexed_region_initializers(
    owner: u64,
    result: &mut [IndexedRegion; 6],
) {
    let labels = [-12740, -12724, -12704, -12680, -12656, -12636];
    for (index, (entry, offset)) in result.iter_mut().zip(labels).enumerate() {
        *entry = IndexedRegion {
            object: owner.wrapping_add(index as u64 * 48),
            label: -2112880640 + offset,
        };
    }
}

#[repr(C)]
pub struct IndexedSpan {
    source: u32,
    bytes: u32,
    length: u32,
    end: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_data_span(
    base: *mut u8,
    collection: u32,
    stride: u32,
) -> IndexedSpan {
    let storage = RecordStorage(base);
    let length = storage.word(collection, 40);
    let bytes = length.wrapping_mul(stride);
    let source = storage.word(collection, 32);
    IndexedSpan {
        source,
        bytes,
        length,
        end: u64::from(source) + u64::from(bytes),
    }
}

#[repr(C)]
pub struct IndexedAllocation {
    source: u32,
    capacity: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_indexed_data(
    base: *mut u8,
    collection: u32,
    stride: u32,
    clear_first: bool,
) -> IndexedAllocation {
    let storage = RecordStorage(base);
    if clear_first {
        storage.store(collection, 40, 0);
    }
    let capacity = storage.word(collection, 36);
    let source = storage.word(collection, 32);
    if !clear_first {
        storage.store(collection, 40, 0);
    }
    IndexedAllocation {
        source,
        capacity,
        bytes: capacity.wrapping_mul(stride),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_indexed_data(base: *mut u8, collection: u32) {
    let storage = RecordStorage(base);
    storage.store(collection, 36, 0);
    storage.store(collection, 32, 0);
}

#[repr(C)]
pub struct IndexedStringSlot {
    list: u32,
    string: u64,
    data: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_string_slot(
    base: *mut u8,
    owner: u32,
    offset: u64,
    indirect: bool,
) -> IndexedStringSlot {
    let storage = RecordStorage(base);
    let list = storage.word(owner, if indirect { 48 } else { 12 });
    let string = if indirect {
        u64::from(storage.word(list, offset as u32))
    } else {
        u64::from(list).wrapping_add(offset)
    };
    let data = storage.word(string as u32, 0);
    IndexedStringSlot { list, string, data }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_indexed_string(base: *mut u8, string: u32) {
    let storage = RecordStorage(base);
    storage.store_half(string, 6, 0);
    storage.store_half(string, 4, 0);
    storage.store(string, 0, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_embedded_strings(base: *mut u8, owner: u32) -> u32 {
    let storage = RecordStorage(base);
    let length = storage.word(owner, 56);
    for offset in [4, 8, 12] {
        storage.store(owner, offset, 0);
    }
    length
}

#[repr(C)]
pub struct IndexedMatch {
    end: u64,
    cursor: u64,
    node: u32,
    candidate: u32,
    key: u32,
    inspected: bool,
    matches: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_indexed_node(
    base: *mut u8,
    collection: u32,
    pattern: u32,
) -> IndexedMatch {
    let storage = RecordStorage(base);
    let span = fable2_ui_indexed_data_span(base, collection, 4);
    let mut found = IndexedMatch {
        end: span.end,
        cursor: u64::from(span.source),
        node: 0,
        candidate: 0,
        key: 0,
        inspected: span.bytes != 0,
        matches: false,
    };
    if !found.inspected {
        return found;
    }
    found.key = storage.word(pattern, 0);
    while found.cursor as u32 != found.end as u32 {
        found.node = storage.word(found.cursor as u32, 0);
        found.candidate = storage.word(found.node, 0);
        if found.candidate == found.key {
            found.matches = true;
            break;
        }
        found.cursor = found.cursor.wrapping_add(4);
    }
    found
}

#[repr(C)]
pub struct IndexedKeyPosition {
    initial_end: u64,
    cursor: u64,
    end: u64,
    index: u64,
    bytes: u32,
    source: u32,
    node: u32,
    candidate: u32,
    matches: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_seek_indexed_key(
    base: *mut u8,
    collection: u32,
    key: u32,
) -> IndexedKeyPosition {
    let storage = RecordStorage(base);
    let mut span = fable2_ui_indexed_data_span(base, collection, 4);
    let mut cursor = u64::from(span.source);
    let initial_end = span.end;
    let mut index = 0u64;
    let mut node = 0;
    let mut candidate = 0;
    while cursor as u32 != span.end as u32 {
        node = storage.word(cursor as u32, 0);
        candidate = storage.word(node, 0);
        if candidate == key {
            break;
        }
        span = fable2_ui_indexed_data_span(base, collection, 4);
        cursor = cursor.wrapping_add(4);
        index = index.wrapping_add(1);
    }
    IndexedKeyPosition {
        initial_end,
        cursor,
        end: span.end,
        index,
        bytes: span.bytes,
        source: span.source,
        node,
        candidate,
        matches: cursor as u32 != span.end as u32,
    }
}

#[repr(C)]
pub struct IndexedPairPosition {
    cursor: u64,
    end: u64,
    index: u64,
    first_source: u32,
    first_length: u32,
    source: u32,
    last_word: u32,
    matches: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_seek_indexed_pair(
    base: *mut u8,
    collection: u32,
    first: u32,
    second: u32,
) -> IndexedPairPosition {
    let storage = RecordStorage(base);
    let mut span = fable2_ui_indexed_data_span(base, collection, 8);
    let first_source = span.source;
    let first_length = span.length;
    let mut cursor = u64::from(span.source);
    let mut index = 0u64;
    let mut last_word = 0;
    while cursor as u32 != span.end as u32 {
        last_word = storage.word(cursor as u32, 0);
        if last_word == first {
            last_word = storage.word(cursor as u32, 4);
            if last_word == second {
                break;
            }
        }
        span = fable2_ui_indexed_data_span(base, collection, 8);
        cursor = cursor.wrapping_add(8);
        index = index.wrapping_add(1);
    }
    IndexedPairPosition {
        cursor,
        end: span.end,
        index,
        first_source,
        first_length,
        source: span.source,
        last_word,
        matches: cursor as u32 != span.end as u32,
    }
}

#[repr(C)]
pub struct IndexedMove {
    target: u64,
    remaining: u64,
    offset: u32,
    buffer: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_erase_indexed_slot(
    base: *mut u8,
    collection: u32,
    index: u64,
    stride: u32,
) -> IndexedMove {
    let span = fable2_ui_indexed_data_span(base, collection, stride);
    let offset = (index as u32).wrapping_mul(stride);
    let remaining = u64::from(span.length).wrapping_sub(index).wrapping_sub(1);
    IndexedMove {
        target: u64::from(span.source) + u64::from(offset),
        remaining,
        offset,
        buffer: span.source,
        bytes: (remaining as u32).wrapping_mul(stride),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_decrement_indexed_length(
    base: *mut u8,
    collection: u32,
    flag: u32,
    set_flag: bool,
) -> u32 {
    let storage = RecordStorage(base);
    let length = storage.word(collection, 40);
    if set_flag {
        storage.field(flag, 0).write_volatile(1);
    }
    storage.store(collection, 40, length.wrapping_sub(1));
    length
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_indexed_remove_flag(base: *mut u8, flag: u32) {
    RecordStorage(base).field(flag, 0).write_volatile(0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_group_scale(base: *mut u8) -> f64 {
    let address = 0x820a_0000 - 16596;
    f64::from(f32::from_bits(RecordStorage(base).word(address, 0)))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_setup_indexed_group(base: *mut u8, node: u32, scale: f64) {
    let storage = RecordStorage(base);
    storage.store(node, 48, (scale as f32).to_bits());
    for offset in [36, 40, 44] {
        storage.store(node, offset, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_name_indexed_group(base: *mut u8, node: u32, name: u32) {
    RecordStorage(base).store(node, 0, name);
}

#[repr(C)]
pub struct IndexedGroupAppend {
    previous: IndexedPointerAppend,
    end: u64,
    current: u32,
    node: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_indexed_group(
    base: *mut u8,
    collection: u32,
    node: u32,
    top_level: bool,
) -> IndexedGroupAppend {
    let storage = RecordStorage(base);
    let length = storage.word(collection, 40);
    let buffer = storage.word(collection, 32);
    let offset = length.wrapping_mul(4);
    storage.store(buffer, offset, node);
    let early_source = if top_level {
        storage.word(collection, 32)
    } else {
        0
    };
    let length = storage.word(collection, 40);
    let next = length.wrapping_add(1);
    storage.store(collection, 40, next);
    let current = if top_level {
        early_source
    } else {
        storage.word(collection, 32)
    };
    let end = u64::from(current) + u64::from(next.wrapping_mul(4));
    IndexedGroupAppend {
        previous: IndexedPointerAppend {
            storage: buffer,
            offset,
            length,
        },
        end,
        current,
        node: storage.word(end as u32, u32::MAX - 3),
    }
}

#[repr(C)]
pub struct WidgetAllocation {
    data: u32,
    count: u32,
    tail: u32,
    extra: u32,
    grouped: u64,
    sum: u64,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_widget_allocation(
    base: *mut u8,
    owner: u32,
) -> WidgetAllocation {
    let storage = RecordStorage(base);
    let width = storage.word(owner, 44).wrapping_mul(4);
    storage.store(owner, 0, 0x8210_0000 - 12184);
    let classes = u64::from(width) + u64::from(storage.word(owner, 52));
    let count = storage.word(owner, 48);
    let tail = storage.word(owner, 60);
    let extra = storage.word(owner, 56);
    let grouped = classes + u64::from(count);
    let sum = u64::from((grouped as u32).wrapping_mul(4)) + u64::from(tail);
    let data = storage.word(owner, 8);
    WidgetAllocation {
        data,
        count,
        tail,
        extra,
        grouped,
        sum,
        bytes: (sum as u32).wrapping_add(extra).wrapping_mul(2),
    }
}

#[repr(C)]
pub struct ControlRow {
    payload: u64,
    offset: u32,
    data: u32,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_control_row(
    base: *mut u8,
    collection: u32,
    stack: u32,
) -> ControlRow {
    let storage = RecordStorage(base);
    let offset = storage.word(collection, 40).wrapping_mul(8);
    let data = storage.word(collection, 32);
    let payload = storage.wide(stack, 80);
    storage.store_wide(data, offset, payload);
    let length = storage.word(collection, 40);
    storage.store(collection, 40, length.wrapping_add(1));
    ControlRow {
        payload,
        offset,
        data,
        length,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_indexed_remove_flag(base: *mut u8, flag: u32) {
    RecordStorage(base).field(flag, 0).write_volatile(1);
}
