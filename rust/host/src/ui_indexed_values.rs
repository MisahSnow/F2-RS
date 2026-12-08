//! Indexed Gameface UI records and the typed values stored in their rows.

use crate::ui_pool::fable2_ui_init_pool_string;
use crate::ui_records::RecordStorage;
use crate::ui_vectors::{load, single};

const POINTERS: u32 = 36;
const OUTER_COUNT: u32 = 44;
const CELL_BASE: u32 = 48;
const INNER_COUNT: u32 = 56;
const VALUE_BASE: u32 = 96;
const ROW_COUNT: u32 = 12;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_widget_table(base: *mut u8, table: u32) -> f64 {
    let memory = RecordStorage(base);
    fable2_ui_init_pool_string(base, table, false);
    for offset in [48, 52, 56] {
        memory.store(table, offset, 0);
    }
    let scale = load(memory, 0x8209_bf2c, 0);
    memory.store(table, 60, (scale as f32).to_bits());
    scale
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_widget_table_values(
    base: *mut u8,
    table: u32,
    scale: f64,
) {
    let memory = RecordStorage(base);
    memory.store(table, 108, (scale as f32).to_bits());
    for offset in [96, 100, 104] {
        memory.store(table, offset, 0);
    }
}

#[repr(C)]
pub struct WidgetTableAppend {
    storage: u32,
    offset: u32,
    inserted_count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_widget_table(
    base: *mut u8,
    list: u32,
    table: u32,
) -> WidgetTableAppend {
    let memory = RecordStorage(base);
    let count = memory.word(list, 40);
    let storage = memory.word(list, 32);
    let offset = count.wrapping_mul(4);
    memory.store(storage, offset, table);
    let inserted_count = memory.word(list, 40);
    memory.store(list, 40, inserted_count.wrapping_add(1));
    WidgetTableAppend {
        storage,
        offset,
        inserted_count,
    }
}

#[repr(C)]
pub struct WidgetTableDimensions {
    entries: i64,
    rows: u32,
    columns: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_dimensions(
    base: *mut u8,
    table: u32,
    stack: u32,
) -> WidgetTableDimensions {
    let memory = RecordStorage(base);
    let rows = memory.word(table, ROW_COUNT);
    let columns = memory.word(stack, 80);
    WidgetTableDimensions {
        entries: i64::from(rows as i32) * i64::from(columns as i32),
        rows,
        columns,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_widget_table_reader(
    base: *mut u8,
    reader: u32,
    vtable: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let initialize = memory.word(vtable, 16);
    memory.store(reader, 4, 0);
    memory.store(reader, 0, vtable);
    memory.field(reader, 8).write_volatile(1);
    memory.field(reader, 9).write_volatile(1);
    initialize
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_reader_mode(base: *mut u8, reader: u32) -> u8 {
    let memory = RecordStorage(base);
    let mode = memory.byte(reader.wrapping_sub(4), 0);
    memory.field(reader, 9).write_volatile(u8::from(mode != 0));
    mode
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_widget_table_hash(base: *mut u8, table: u32, hash: u32) {
    RecordStorage(base).store(table, 8, hash);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_column_field(
    base: *mut u8,
    table: u32,
    offset: u64,
    field: u32,
    value: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let descriptor = memory.word(table, CELL_BASE);
    memory.store(descriptor, (offset as u32).wrapping_add(field), value);
    descriptor
}

#[repr(C)]
pub struct WidgetColumnTypes {
    offset: u64,
    iterator: u64,
    last_descriptor: u64,
    count: i32,
    last_byte: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_apply_widget_column_types(
    base: *mut u8,
    table: u32,
    stack: u32,
) -> WidgetColumnTypes {
    let memory = RecordStorage(base);
    let mut state = WidgetColumnTypes {
        offset: 0,
        iterator: 0,
        last_descriptor: 0,
        count: memory.word(stack, 80) as i32,
        last_byte: 0,
    };
    while (state.iterator as i32) < state.count {
        let descriptor = memory.word(table, CELL_BASE);
        state.last_descriptor = u64::from(descriptor).wrapping_add(state.offset);
        state.last_byte = memory.byte(stack, (state.iterator as u32).wrapping_add(128));
        memory.store(
            state.last_descriptor as u32,
            8,
            u32::from(state.last_byte != 0),
        );
        state.offset = state.offset.wrapping_add(12);
        state.iterator = state.iterator.wrapping_add(1);
        state.count = memory.word(stack, 80) as i32;
    }
    state
}

#[repr(C)]
pub struct WidgetTableCellRead {
    descriptor: u64,
    value: u64,
    row_offset: i64,
    columns: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_cell_read(
    base: *mut u8,
    table: u32,
    row: i32,
    column: u64,
    offset: u64,
) -> WidgetTableCellRead {
    let memory = RecordStorage(base);
    let descriptors = memory.word(table, CELL_BASE);
    let columns = memory.word(table, INNER_COUNT);
    let descriptor = u64::from(descriptors).wrapping_add(offset);
    let row_offset = i64::from(row) * i64::from(columns as i32);
    WidgetTableCellRead {
        descriptor,
        value: (row_offset as u64).wrapping_add(column),
        row_offset,
        columns,
        kind: memory.word(descriptor as u32, 8),
    }
}

#[repr(C)]
pub struct WidgetTableSlot {
    values: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_slot(
    base: *mut u8,
    table: u32,
    entry: u32,
) -> WidgetTableSlot {
    WidgetTableSlot {
        values: RecordStorage(base).word(table, VALUE_BASE),
        offset: entry.wrapping_mul(4),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_table_label(
    base: *mut u8,
    table: u32,
    entry: u32,
    label: u32,
) -> WidgetTableSlot {
    let slot = fable2_ui_widget_table_slot(base, table, entry);
    RecordStorage(base).store(slot.values, slot.offset, label);
    slot
}

#[repr(u8)]
enum IndexedRecordStage {
    Negative,
    OutOfRange,
    Slot,
}

#[repr(C)]
pub struct IndexedRecord {
    row: u32,
    pointers: u32,
    offset_or_count: u32,
    stage: IndexedRecordStage,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_record(
    base: *mut u8,
    object: u32,
    index: i32,
) -> IndexedRecord {
    let memory = RecordStorage(base);
    let mut record = IndexedRecord {
        row: 0,
        pointers: 0,
        offset_or_count: 0,
        stage: IndexedRecordStage::Negative,
    };
    if index < 0 {
        return record;
    }
    let count = memory.word(object, OUTER_COUNT);
    record.offset_or_count = count;
    record.stage = IndexedRecordStage::OutOfRange;
    if index >= count as i32 {
        return record;
    }
    let offset = (index as u32).wrapping_mul(4);
    record.pointers = memory.word(object, POINTERS);
    record.offset_or_count = offset;
    record.row = memory.word(record.pointers, offset);
    record.stage = IndexedRecordStage::Slot;
    record
}

#[repr(C)]
pub struct IndexedCell {
    index3: u64,
    record_offset: u32,
    record: u32,
    offset: u32,
    cells: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_cell(
    base: *mut u8,
    object: u32,
    index: u32,
    cell: u64,
) -> IndexedCell {
    let memory = RecordStorage(base);
    let pointers = memory.word(object, POINTERS);
    let record_offset = index.wrapping_mul(4);
    let doubled = u64::from((cell as u32).wrapping_mul(2));
    let index3 = cell.wrapping_add(doubled);
    let offset = (index3 as u32).wrapping_mul(4);
    let record = memory.word(pointers, record_offset);
    IndexedCell {
        index3,
        record_offset,
        record,
        offset,
        cells: memory.word(record, CELL_BASE),
    }
}

#[repr(u8)]
enum SearchRoute {
    MissingTable,
    MissingCell,
    WrongType,
    Ready,
}

#[repr(C)]
pub struct SearchColumn {
    cursor: u64,
    table: u32,
    table_offset: u32,
    cell_type: u32,
    rows: i32,
    stride: u32,
    route: SearchRoute,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_search_column(
    base: *mut u8,
    owner: u32,
    index: u32,
    column: u32,
    cell: u32,
    expected_type: u32,
) -> SearchColumn {
    let memory = RecordStorage(base);
    let table_offset = index.wrapping_mul(4);
    let table = memory.word(memory.word(owner, POINTERS), table_offset);
    let mut search = SearchColumn {
        cursor: 0,
        table,
        table_offset,
        cell_type: 0,
        rows: 0,
        stride: 0,
        route: SearchRoute::MissingTable,
    };
    if table == 0 {
        return search;
    }
    search.route = SearchRoute::MissingCell;
    if cell == 0 {
        return search;
    }
    search.cell_type = memory.word(cell, 8);
    search.route = SearchRoute::WrongType;
    if search.cell_type != expected_type {
        return search;
    }
    search.route = SearchRoute::Ready;
    search.rows = memory.word(table, ROW_COUNT) as i32;
    if search.rows > 0 {
        search.stride = memory.word(table, INNER_COUNT).wrapping_mul(4);
        search.cursor =
            u64::from(memory.word(table, VALUE_BASE)) + u64::from(column.wrapping_mul(4));
    }
    search
}

#[repr(C)]
pub struct NumericSearch {
    cursor: u64,
    zero: f64,
    value: f64,
    difference: f64,
    negated_difference: f64,
    selector: f64,
    distance: f64,
    row: i32,
    flags: u32,
    negative_offset: u32,
    unordered_offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_indexed_number(
    base: *mut u8,
    column: &SearchColumn,
    target: f64,
    tolerance: f64,
    flags: u32,
    zero_address: u32,
    selector_address: u32,
) -> NumericSearch {
    use std::cmp::Ordering;

    let memory = RecordStorage(base);
    let mut search = NumericSearch {
        cursor: column.cursor,
        zero: load(memory, zero_address, 0),
        value: 0.0,
        difference: 0.0,
        negated_difference: 0.0,
        selector: 0.0,
        distance: 0.0,
        row: -1,
        flags,
        negative_offset: 0,
        unordered_offset: 0,
    };
    for row in 0..column.rows {
        search.value = load(memory, search.cursor as u32, 0);
        search.difference = single(search.value - target);
        let comparison = search.difference.partial_cmp(&search.zero);
        let field = match comparison {
            Some(Ordering::Less) => 0x80,
            Some(Ordering::Greater) => 0x40,
            Some(Ordering::Equal) => 0x20,
            None => 0x10,
        };
        search.flags = (flags & !0xf0) | field;
        search.negative_offset = u32::from(comparison == Some(Ordering::Less)) * 4;
        search.unordered_offset = u32::from(comparison.is_none()) * 4;
        let offset = search.negative_offset | search.unordered_offset;
        search.selector = load(memory, selector_address, offset);
        search.negated_difference = -search.difference;
        search.distance = if search.selector >= 0.0 {
            search.difference
        } else {
            search.negated_difference
        };
        if search.distance < tolerance {
            search.row = row;
            break;
        }
        search.cursor = search.cursor.wrapping_add(u64::from(column.stride));
    }
    search
}

#[repr(C)]
pub struct LabelSearch {
    cursor: u64,
    query: u64,
    candidate: u64,
    difference: i64,
    row: i32,
    last_byte: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_indexed_label(
    base: *mut u8,
    column: &SearchColumn,
    query: u64,
    empty: u64,
) -> LabelSearch {
    let memory = RecordStorage(base);
    let mut search = LabelSearch {
        cursor: column.cursor,
        query,
        candidate: 0,
        difference: 0,
        row: -1,
        last_byte: 0,
    };
    for row in 0..column.rows {
        let holder = memory.word(search.cursor as u32, 0);
        let bytes = memory.word(holder, 0);
        search.candidate = if bytes == 0 { empty } else { u64::from(bytes) };
        search.query = query;
        loop {
            let input = memory.byte(search.query as u32, 0);
            search.last_byte = memory.byte(search.candidate as u32, 0);
            search.difference = i64::from(input) - i64::from(search.last_byte);
            if input == 0 {
                break;
            }
            search.query = search.query.wrapping_add(1);
            search.candidate = search.candidate.wrapping_add(1);
            if search.difference != 0 {
                break;
            }
        }
        if search.difference == 0 {
            search.row = row;
            break;
        }
        search.cursor = search.cursor.wrapping_add(u64::from(column.stride));
    }
    search
}

#[repr(u8)]
enum IndexedValueKind {
    NegativeRow,
    RowOutOfRange,
    TypeMismatch,
    Found,
}

#[repr(C)]
pub struct IndexedValue {
    column_index: u64,
    offset: u32,
    base_or_type: u32,
    record: u32,
    count: u32,
    kind: IndexedValueKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_value(
    base: *mut u8,
    object: u32,
    index: u32,
    cell: u32,
    column: u64,
    row: i32,
    required_type: i32,
) -> IndexedValue {
    let memory = RecordStorage(base);
    let mut value = IndexedValue {
        column_index: 0,
        offset: 0,
        base_or_type: 0,
        record: 0,
        count: 0,
        kind: IndexedValueKind::NegativeRow,
    };
    if row < 0 {
        return value;
    }
    let offset = index.wrapping_mul(4);
    let pointers = memory.word(object, POINTERS);
    let record = memory.word(pointers, offset);
    value.offset = offset;
    value.record = record;
    value.base_or_type = pointers;
    value.count = memory.word(record, ROW_COUNT);
    value.kind = IndexedValueKind::RowOutOfRange;
    if row >= value.count as i32 {
        return value;
    }
    let cell_type = memory.word(cell, 8);
    value.base_or_type = cell_type;
    value.kind = IndexedValueKind::TypeMismatch;
    if cell_type as i32 != required_type {
        return value;
    }

    let pointers = memory.word(object, POINTERS);
    let record = memory.word(pointers, offset);
    let count = memory.word(record, INNER_COUNT);
    let row_offset = (i64::from(count as i32) * i64::from(row)) as u64;
    let column_index = row_offset.wrapping_add(column);
    IndexedValue {
        column_index,
        offset: (column_index as u32).wrapping_mul(4),
        base_or_type: memory.word(record, VALUE_BASE),
        record,
        count,
        kind: IndexedValueKind::Found,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_word(base: *mut u8, object: u32, offset: u32) -> u32 {
    RecordStorage(base).word(object, offset)
}

#[repr(C)]
pub struct IndexedLabel {
    holder: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_label(base: *mut u8, object: u32) -> IndexedLabel {
    let holder = fable2_ui_indexed_word(base, object, 0);
    IndexedLabel {
        holder,
        bytes: if holder == 0 {
            0
        } else {
            fable2_ui_indexed_word(base, holder, 0)
        },
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_scalar(base: *mut u8, address: u32) -> f64 {
    f32::from_bits(RecordStorage(base).word(address, 0)) as f64
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_indexed_scalar(base: *mut u8, address: u32, value: f64) {
    RecordStorage(base).store(address, 0, (value as f32).to_bits());
}

#[no_mangle]
pub extern "C" fn fable2_ui_indexed_diagnostic_template(value_type: i32) -> u64 {
    if value_type == 1 {
        (-2_112_880_640_i64 - 7_288) as u64
    } else {
        (-2_112_946_176_i64 - 13_604) as u64
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_indexed_header(
    base: *mut u8,
    block: u64,
    storage_bytes: u32,
    size_first: bool,
) -> u64 {
    const MAGIC: u32 = 0x1337_f1d0;
    let memory = RecordStorage(base);
    if size_first {
        memory.store(block as u32, 4, storage_bytes);
        memory.store(block as u32, 0, MAGIC);
    } else {
        memory.store(block as u32, 0, MAGIC);
        memory.store(block as u32, 4, storage_bytes);
    }
    block.wrapping_add(16)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_indexed_table(base: *mut u8, table: u32) -> f64 {
    const VTABLE: u32 = 0x8200_2544;
    let memory = RecordStorage(base);
    memory.store(table, 0, VTABLE);
    memory.store(table, 36, 0);
    let zoom = default_indexed_scale(memory);
    memory.store(table, 40, 0);
    memory.store(table, 48, (zoom as f32).to_bits());
    memory.store(table, 44, 0);
    zoom
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_indexed_table_owner(base: *mut u8, table: u32, owner: u32) {
    RecordStorage(base).store(table, 52, owner);
}

unsafe fn default_indexed_scale(memory: RecordStorage) -> f64 {
    f32::from_bits(memory.word(0x8209_bf2c, 0)) as f64
}

unsafe fn init_indexed_collection(memory: RecordStorage, object: u32, scale: f64) {
    memory.store(object, 44, (scale as f32).to_bits());
    for field in [32, 36, 40] {
        memory.store(object, field, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_collection(base: *mut u8, object: u32) -> f64 {
    let memory = RecordStorage(base);
    let scale = default_indexed_scale(memory);
    init_indexed_collection(memory, object, scale);
    scale
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_indexed_collections(
    base: *mut u8,
    object: u32,
    first: u32,
    second: u32,
) -> f64 {
    let memory = RecordStorage(base);
    memory.store(object, 0, first);
    memory.store(object, 4, second);
    let scale = default_indexed_scale(memory);
    init_indexed_collection(memory, object.wrapping_add(8), scale);
    scale
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_indexed_collection(
    base: *mut u8,
    address: u32,
    scale: f64,
) {
    init_indexed_collection(RecordStorage(base), address, scale);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_indexed_collection_owner(
    base: *mut u8,
    owner: u32,
    vtable: u32,
) {
    let storage = RecordStorage(base);
    storage.store(owner, 0, vtable);
    storage.store(owner, 4, 0);
    storage.store(owner, 8, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_collection_owner_header(
    base: *mut u8,
    owner: u32,
    source: u32,
) {
    let storage = RecordStorage(base);
    for field in [12, 16, 24, 28, 32] {
        storage.store(owner, field, 0);
    }
    storage.store(owner, 20, source);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_owner_buffer(base: *mut u8, owner: u32) {
    let storage = RecordStorage(base);
    for field in (356..=372).step_by(4) {
        storage.store(owner, field, 0);
    }
    storage.field(owner, 376).write_volatile(0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_owner_primary_section(
    base: *mut u8,
    owner: u32,
    allocation: u32,
) -> f64 {
    let storage = RecordStorage(base);
    storage.store(owner, 356, allocation);
    storage.store(owner, 360, 512);
    let scale = default_indexed_scale(storage);
    init_indexed_collection(storage, owner.wrapping_add(380), scale);
    scale
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_owner_member(
    base: *mut u8,
    owner: u32,
    scale: f64,
) {
    let storage = RecordStorage(base);
    for field in [476, 500, 504, 508, 512] {
        storage.store(owner, field, 0);
    }
    storage.store(owner, 492, 0x820f_cdd0);
    storage.store(owner, 496, owner);
    init_indexed_collection(storage, owner.wrapping_add(516), scale);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_indexed_owner_members(
    base: *mut u8,
    owner: u32,
    scale: f64,
) {
    let storage = RecordStorage(base);
    for (first, last) in [
        (572, 588),
        (596, 616),
        (628, 648),
        (656, 680),
        (692, 728),
        (740, 764),
        (772, 780),
    ] {
        for field in (first..=last).step_by(4) {
            storage.store(owner, field, 0);
        }
    }
    for (field, value) in [
        (492, 0x8200_65e0),
        (564, 0),
        (568, 0x8200_30c8),
        (592, 0x820f_cfc8),
        (620, 0x820f_d068),
        (624, owner),
        (652, owner.wrapping_add(492)),
        (684, 0x820f_d0f8),
        (688, owner),
        (732, 0x8200_1910),
        (736, owner),
        (768, 0x820f_cbec),
    ] {
        storage.store(owner, field, value);
    }
    init_indexed_collection(storage, owner.wrapping_add(784), scale);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_indexed_collection_owner(
    base: *mut u8,
    owner: u32,
) -> u32 {
    let storage = RecordStorage(base);
    for field in [480, 484, 836, 840, 844, 848, 852, 856, 860] {
        storage.store(owner, field, 0);
    }
    storage.store(owner, 488, 3);
    storage.store(owner, 832, 0x820f_cc8c);
    storage.store(owner, 864, u32::MAX);
    let flags = (storage.byte(owner, 868) & 1) | 106;
    storage.field(owner, 868).write_volatile(flags);
    storage.field(owner, 872).write_volatile(0);
    storage.field(owner, 873).write_volatile(0);
    u32::from(flags)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_invalidate_indexed_selection(base: *mut u8, owner: u32) {
    RecordStorage(base).store(owner, 152, u32::MAX);
}

#[repr(C)]
pub struct IndexedChild {
    last: u64,
    storage: u32,
    offset: u32,
    child: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pop_indexed_child(
    base: *mut u8,
    collection: u32,
) -> IndexedChild {
    let memory = RecordStorage(base);
    let last = u64::from(memory.word(collection, 40)).wrapping_sub(1);
    let storage = memory.word(collection, 32);
    let offset = (last as u32).wrapping_mul(4);
    memory.store(collection, 40, last as u32);
    IndexedChild {
        last,
        storage,
        offset,
        child: memory.word(storage, offset),
    }
}

#[repr(C)]
pub struct IndexedChildSlot {
    storage: u32,
    child: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_indexed_child(
    base: *mut u8,
    object: u32,
    field: u32,
    offset: u32,
) -> IndexedChildSlot {
    let memory = RecordStorage(base);
    let storage = memory.word(object, field);
    IndexedChildSlot {
        storage,
        child: memory.word(storage, offset),
    }
}

#[repr(C)]
pub struct IndexedCollectionBacking {
    storage: u32,
    capacity: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_indexed_collection_release(
    base: *mut u8,
    collection: u32,
) -> IndexedCollectionBacking {
    let memory = RecordStorage(base);
    memory.store(collection, 40, 0);
    let capacity = memory.word(collection, 36);
    let storage = memory.word(collection, 32);
    IndexedCollectionBacking { storage, capacity }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_indexed_collection_release(
    base: *mut u8,
    collection: u32,
) {
    let memory = RecordStorage(base);
    memory.store(collection, 36, 0);
    memory.store(collection, 32, 0);
}

#[repr(C)]
pub struct IndexedRecordWalk {
    record: u64,
    remaining: u64,
    stride: u64,
    moved: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_walk_indexed_records(
    base: *mut u8,
    root: u32,
    index: u64,
) -> IndexedRecordWalk {
    let storage = RecordStorage(base);
    let mut record = u64::from(storage.word(root, 4));
    let mut remaining = index;
    let mut stride = 0;
    let moved = remaining as i32 > 0;
    while (remaining as i32) > 0 {
        let entries = storage.word(record as u32, 4);
        stride = u64::from(entries.wrapping_add(2).wrapping_mul(4));
        record = record.wrapping_add(stride);
        remaining = remaining.wrapping_sub(1);
    }
    IndexedRecordWalk {
        record,
        remaining,
        stride,
        moved,
    }
}

#[repr(C)]
pub struct IndexedBufferState {
    storage: u32,
    capacity: u32,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_buffer_state(
    base: *mut u8,
    collection: u32,
) -> IndexedBufferState {
    let memory = RecordStorage(base);
    IndexedBufferState {
        storage: memory.word(collection, 32),
        capacity: memory.word(collection, 36),
        count: memory.word(collection, 40),
    }
}

#[repr(C)]
pub struct IndexedHashSearch {
    cursor: u64,
    count: u32,
    index: u32,
    element: u32,
    hash: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_indexed_hash(
    base: *mut u8,
    collection: u32,
    target: u32,
    pointed_records: bool,
) -> IndexedHashSearch {
    let storage = RecordStorage(base);
    let count = storage.word(collection, if pointed_records { 44 } else { 56 });
    let mut result = IndexedHashSearch {
        cursor: 0,
        count,
        index: 0,
        element: 0,
        hash: 0,
        found: false,
    };
    if count as i32 <= 0 {
        return result;
    }
    let stride = if pointed_records { 4 } else { 12 };
    result.cursor = if pointed_records {
        u64::from(storage.word(collection, 36))
    } else {
        u64::from(storage.word(collection, 48)) + 4
    };
    while result.index < count {
        result.element = storage.word(result.cursor as u32, 0);
        result.hash = if pointed_records {
            storage.word(result.element, 8)
        } else {
            result.element
        };
        if result.hash == target {
            result.found = true;
            break;
        }
        result.index += 1;
        result.cursor += stride;
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_named_index(
    base: *mut u8,
    owner: u32,
    stack: u32,
    hash: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.store(stack, 80, hash);
    storage.word(owner, 584)
}

#[repr(C)]
pub struct IndexedGrowth {
    scale: f64,
    capacity_float: f64,
    scaled_capacity: f64,
    reservation: u64,
    truncated_capacity: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_growth(
    base: *mut u8,
    collection: u32,
    capacity: i32,
) -> IndexedGrowth {
    let scale = f64::from(f32::from_bits(RecordStorage(base).word(collection, 44)));
    let capacity_float = f64::from(capacity as f32);
    let scaled_capacity = f64::from((scale * capacity_float) as f32);
    let truncated_capacity = if scaled_capacity.is_nan() {
        0x8000_0000
    } else if scaled_capacity >= f64::from(i32::MAX) {
        i64::from(i32::MAX)
    } else {
        i64::from(crate::ui_script_values::truncate_i32(scaled_capacity))
    };
    IndexedGrowth {
        scale,
        capacity_float,
        scaled_capacity,
        reservation: u64::from(truncated_capacity as u32) + 1,
        truncated_capacity,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_indexed_backing(
    base: *mut u8,
    collection: u32,
    buffer: u32,
    capacity: u32,
) {
    let memory = RecordStorage(base);
    memory.store(collection, 32, buffer);
    memory.store(collection, 36, capacity);
}

#[repr(C)]
pub struct IndexedBufferAppend {
    address: u64,
    count: u32,
    storage: u32,
    offset: u32,
    previous_offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_value(
    base: *mut u8,
    collection: u32,
    value: u32,
) -> IndexedBufferAppend {
    let memory = RecordStorage(base);
    let previous_count = memory.word(collection, 40);
    let payload = memory.word(value, 0);
    let previous_storage = memory.word(collection, 32);
    let previous_offset = previous_count.wrapping_mul(4);
    memory.store(previous_storage, previous_offset, payload);
    let storage = memory.word(collection, 32);
    let count = memory.word(collection, 40);
    let offset = count.wrapping_mul(4);
    memory.store(collection, 40, count.wrapping_add(1));
    IndexedBufferAppend {
        address: u64::from(storage) + u64::from(offset),
        count,
        storage,
        offset,
        previous_offset,
    }
}

#[repr(C)]
pub struct IndexedWidgetRowRelease {
    extended_entries: u64,
    capacity: u32,
    storage: u32,
    capacity_bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_indexed_widget_row_release(
    base: *mut u8,
    widget: u32,
) -> IndexedWidgetRowRelease {
    let memory = RecordStorage(base);
    memory.store(widget, 84, 0);
    let capacity = memory.word(widget, 80);
    let storage = memory.word(widget, 76);
    let capacity_bytes = capacity << 3;
    IndexedWidgetRowRelease {
        extended_entries: u64::from(capacity) + u64::from(capacity_bytes),
        capacity,
        storage,
        capacity_bytes,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_indexed_widget_row_release(base: *mut u8, widget: u32) {
    let memory = RecordStorage(base);
    memory.store(widget, 80, 0);
    memory.store(widget, 76, 0);
}

#[repr(C)]
pub struct IndexedWidgetRemovalRange {
    remaining: u64,
    start: u64,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_widget_removal_range(
    base: *mut u8,
    collection: u32,
    index: u64,
    offset: u64,
) -> IndexedWidgetRemovalRange {
    let memory = RecordStorage(base);
    let remaining = u64::from(memory.word(collection, 40)).wrapping_sub(index);
    let start = u64::from(memory.word(collection, 32)).wrapping_add(offset);
    let bytes = (remaining.wrapping_sub(1) as u32) << 2;
    IndexedWidgetRemovalRange {
        remaining,
        start,
        bytes,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_decrement_indexed_widget_references(
    base: *mut u8,
    collection: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(collection, 40)).wrapping_sub(1);
    memory.store(collection, 40, count as u32);
    count
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_indexed_widget_view(
    base: *mut u8,
    view: u32,
    widget: u32,
    owner: u32,
) -> f64 {
    let memory = RecordStorage(base);
    memory.store(view, 8, owner);
    memory.store(view, 4, widget);
    memory.store(view, 12, 0);
    memory.store(view, 0, 0x8200_3e58);
    let growth_bits = memory.word(0x8209_bf2c, 0);
    memory.store(view, 16, 0x820f_eb30);
    for offset in (20..=40).step_by(4) {
        memory.store(view, offset, 0);
    }
    memory.store(view, 88, growth_bits);
    for offset in [76, 80, 84] {
        memory.store(view, offset, 0);
    }
    f64::from(f32::from_bits(growth_bits))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_indexed_widget_matrix(
    base: *mut u8,
    matrix: u32,
) -> f64 {
    let memory = RecordStorage(base);
    let bits = memory.word(0x8209_94c0, 0);
    memory.store(matrix, 64, bits);
    memory.store_half(matrix, 68, 0);
    f64::from(f32::from_bits(bits))
}

#[repr(C)]
pub struct IndexedWidgetGroupLabels {
    labels: [i64; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_indexed_widget_group_labels(
    base: *mut u8,
    table: u32,
) -> IndexedWidgetGroupLabels {
    const STRINGS: i64 = -2112880640;
    RecordStorage(base).store(table, 1632, 0);
    IndexedWidgetGroupLabels {
        labels: [
            STRINGS - 5308,
            STRINGS - 5288,
            STRINGS - 5268,
            STRINGS - 5244,
        ],
    }
}

#[repr(C)]
pub struct IndexedWidgetReferenceSpan {
    end: u64,
    storage: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_widget_reference_span(
    base: *mut u8,
    collection: u32,
) -> IndexedWidgetReferenceSpan {
    let memory = RecordStorage(base);
    let bytes = memory.word(collection, 40) << 2;
    let storage = memory.word(collection, 32);
    IndexedWidgetReferenceSpan {
        end: u64::from(storage) + u64::from(bytes),
        storage,
        bytes,
    }
}

#[repr(C)]
pub struct IndexedWidgetNameAppend {
    record: u64,
    next: u64,
    count: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_widget_name(
    base: *mut u8,
    names: u32,
    end_of_name: u32,
) -> IndexedWidgetNameAppend {
    let memory = RecordStorage(base);
    memory.field(end_of_name, 0).write_volatile(0);
    let storage = memory.word(names, 12);
    let count = memory.word(names, 8);
    let offset = count << 3;
    let record = u64::from(offset) + u64::from(storage);
    crate::ui_pool::fable2_ui_init_pool_string(base, record as u32, true);
    let next = u64::from(memory.word(names, 8)) + 1;
    memory.store(names, 8, next as u32);
    IndexedWidgetNameAppend {
        record,
        next,
        count,
        offset,
    }
}

#[repr(C)]
pub struct IndexedWidgetNameComparison {
    cursor: u64,
    difference: u64,
    right: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compare_indexed_widget_name(
    base: *mut u8,
    left: u32,
    mut right: u64,
) -> IndexedWidgetNameComparison {
    let memory = RecordStorage(base);
    let mut left = left;
    loop {
        let a = memory.byte(left, 0);
        let b = memory.byte(right as u32, 0);
        let difference = u64::from(a).wrapping_sub(u64::from(b));
        if a > 0 {
            left = left.wrapping_add(1);
            right = right.wrapping_add(1);
        }
        if a == 0 || difference != 0 {
            return IndexedWidgetNameComparison {
                cursor: right,
                difference,
                right: b,
            };
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_widget_record_kind(base: *mut u8, record: u32) -> u8 {
    RecordStorage(base).byte(record, 9)
}

#[repr(C)]
pub struct IndexedWidgetCloneRequest {
    payload: u64,
    initial_bytes: u32,
    source_base: u32,
    sizes: u32,
    bytes: u32,
    source: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_indexed_widget_clone(
    base: *mut u8,
    record: u64,
    source: u32,
    offset: u32,
    frame: u32,
) -> IndexedWidgetCloneRequest {
    let memory = RecordStorage(base);
    let sizes = memory.word(frame, 48);
    let payload = record + 8;
    memory.store(frame, 0, payload as u32);
    let initial_bytes = memory.word(sizes, offset);
    memory.store(record as u32, 4, initial_bytes.wrapping_add(8));
    let source_base = memory.word(source, 32);
    let sizes = memory.word(frame, 48);
    let bytes = memory.word(sizes, offset);
    let source = memory.word(source_base, offset);
    IndexedWidgetCloneRequest {
        payload,
        initial_bytes,
        source_base,
        sizes,
        bytes,
        source,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_track_indexed_widget_clones(
    base: *mut u8,
    owner: u32,
    first: u32,
    last: u32,
) {
    let memory = RecordStorage(base);
    memory.store(last, 0, 0);
    let mut block = memory.word(owner, 24);
    if block == 0 {
        memory.store(owner, 24, first);
    } else {
        while block != 0 {
            block = memory.word(block, 0);
        }
    }
}

#[repr(C)]
pub struct IndexedWidgetCloneLink {
    base: u32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_relink_indexed_widget_clone(
    base: *mut u8,
    child: u32,
    originals: u32,
    copies: u32,
    offset: u32,
) -> IndexedWidgetCloneLink {
    let memory = RecordStorage(base);
    let source = memory.word(originals, 32);
    let original = memory.word(source, offset);
    if original == 0 {
        return IndexedWidgetCloneLink {
            base: source,
            value: 0,
        };
    }
    let kind = memory.byte(original, 9);
    if kind == 0 {
        return IndexedWidgetCloneLink {
            base: original,
            value: 0,
        };
    }
    let mut value = 0;
    for field in [212, 220, 216] {
        value = memory.word(child, field);
        if value == original {
            let destination = memory.word(copies, 32);
            let cloned = memory.word(destination, offset);
            memory.store(child, field, cloned);
            return IndexedWidgetCloneLink {
                base: destination,
                value: cloned,
            };
        }
    }
    IndexedWidgetCloneLink {
        base: original,
        value,
    }
}

#[repr(C)]
pub struct IndexedWidgetCloneParent {
    child: u32,
    compared: u32,
    sibling: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_insert_indexed_widget_clone(
    base: *mut u8,
    source: u32,
    copies: u32,
    parent: u32,
) -> IndexedWidgetCloneParent {
    let memory = RecordStorage(base);
    let child = memory.word(memory.word(copies, 32), 0);
    let parent = if parent == 0 {
        memory.word(memory.word(memory.word(source, 32), 0), 212)
    } else {
        parent
    };
    memory.store(child, 212, parent);
    let mut sibling = memory.word(parent, 220);
    let compared = if sibling == 0 {
        memory.store(parent, 220, child);
        parent
    } else {
        loop {
            let next = memory.word(sibling, 216);
            if next == 0 {
                break;
            }
            sibling = next;
        }
        memory.store(sibling, 216, child);
        0
    };
    memory.store(child, 216, 0);
    IndexedWidgetCloneParent {
        child,
        compared,
        sibling,
    }
}

#[repr(C)]
pub struct IndexedWidgetRecordIndex {
    index: u32,
    storage: u32,
    offset: u32,
    kind: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_index_widget_record(
    base: *mut u8,
    record: u32,
    table_storage: u32,
) -> IndexedWidgetRecordIndex {
    let memory = RecordStorage(base);
    let index = memory.word(record, 0);
    let storage = memory.word(table_storage, 0);
    let offset = index << 2;
    memory.store(storage, offset, record);
    let kind = memory.byte(record, 9);
    IndexedWidgetRecordIndex {
        index,
        storage,
        offset,
        kind,
    }
}

#[repr(C)]
pub struct IndexedWidgetRecordMapping {
    storage: u32,
    offset: u32,
    value: u32,
}

unsafe fn map_indexed_widget_record(
    memory: RecordStorage,
    record: u32,
    table_storage: u32,
    index: u32,
    field: u32,
) -> IndexedWidgetRecordMapping {
    let storage = memory.word(table_storage, 0);
    let offset = index << 2;
    let value = memory.word(storage, offset);
    memory.store(record, field, value);
    IndexedWidgetRecordMapping {
        storage,
        offset,
        value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_bind_indexed_widget_record(
    base: *mut u8,
    record: u32,
    table: u32,
    index: u32,
) -> IndexedWidgetRecordMapping {
    map_indexed_widget_record(RecordStorage(base), record, table, index, 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_remap_indexed_widget_record(
    base: *mut u8,
    record: u32,
    table: u32,
    index: u32,
) -> IndexedWidgetRecordMapping {
    map_indexed_widget_record(RecordStorage(base), record, table, index, 0)
}

#[repr(C)]
pub struct IndexedWidgetFragment {
    next: u64,
    flags: u16,
    active: u16,
    counted: u8,
    zero_flag: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_widget_fragment(
    base: *mut u8,
    output: u32,
    input: u32,
    frame: u32,
) -> IndexedWidgetFragment {
    let memory = RecordStorage(base);
    let position = memory.word(output, 12) << 5;
    let names = memory.word(input, 124);
    let index = memory.word(frame, 116);
    let header = memory
        .word(output, 8)
        .wrapping_add(position)
        .wrapping_sub(16);
    let count = memory.word(output, 16).wrapping_add(1);
    let flag = memory.byte(frame, 81);
    let name = memory.word(names, index << 2);
    memory.store(output, 16, count);
    let header_word = memory.word(header, 0);
    memory.store(
        header,
        0,
        (header_word & 0xf800_0000) | (header_word.wrapping_add(1) & 0x07ff_ffff),
    );

    let previous = memory.word(output, 36);
    let counted = if previous != 0 {
        (memory.half(previous, 6) & 2) as u8
    } else {
        0
    };
    if counted != 0 {
        let previous_count = memory.word(output, 60);
        let previous_end = memory.word(output, 40);
        memory.store(output, 60, previous_count.wrapping_sub(1));
        memory.store(output, 40, previous_end.wrapping_add(2));
    }
    let record = memory.word(output, 40);
    memory.store(output, 36, record);
    memory.store(record, 0, name);
    let stored = memory.word(output, 36);
    let enabled = (memory.half(stored, 6) & !1) | u16::from(flag != 0);
    memory.store_half(stored, 6, enabled);
    let stored = memory.word(output, 36);
    let flags = memory.half(stored, 4);
    memory.store_half(stored, 4, flags & 1);
    let stored = memory.word(output, 36);
    let active = memory.half(stored, 6);
    memory.store_half(stored, 6, active & 1);
    let next = u64::from(memory.word(output, 40)) + 8;
    memory.store(output, 40, next as u32);
    IndexedWidgetFragment {
        next,
        flags,
        active,
        counted,
        zero_flag: flag == 0,
    }
}

#[repr(C)]
pub struct IndexedWidgetPackedAttribute {
    packed: u32,
    field: u32,
    shifted: u32,
    kind: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_decode_indexed_widget_attribute(
    raw: u32,
) -> IndexedWidgetPackedAttribute {
    let fields = (raw.rotate_right(2) & 0x3fff_ffff) | (raw & 0xc000_0000);
    let field = (fields.rotate_right(4) & 0x07ff_ffff) | (raw & 0xf800_0000);
    let kind = field.rotate_left(7) & 31;
    let shifted = raw << 5;
    IndexedWidgetPackedAttribute {
        packed: shifted | kind,
        field,
        shifted,
        kind,
    }
}

#[repr(C)]
pub struct IndexedWidgetAttributeAppend {
    next: u64,
    previous: u32,
    slot: u32,
    flags: u16,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_widget_attribute(
    base: *mut u8,
    output: u32,
    key: u32,
    value: u32,
) -> IndexedWidgetAttributeAppend {
    let memory = RecordStorage(base);
    let count = memory.word(output, 20);
    let record = memory.word(output, 36);
    memory.store(output, 20, count.wrapping_add(1));
    let flags = memory.half(record, 4);
    memory.store_half(record, 4, flags.wrapping_add(2));
    let slot = memory.word(output, 40);
    memory.store(slot, 4, value);
    memory.store(slot, 0, key);
    let previous = memory.word(output, 40);
    let next = u64::from(previous) + 8;
    memory.store(output, 40, next as u32);
    IndexedWidgetAttributeAppend {
        next,
        previous,
        slot,
        flags,
    }
}

#[repr(C)]
pub struct IndexedWidgetFlagAppend {
    next: u64,
    previous: u32,
    packed: u16,
    first: u8,
    second: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_indexed_widget_flag(
    base: *mut u8,
    output: u32,
    frame: u32,
) -> IndexedWidgetFlagAppend {
    let memory = RecordStorage(base);
    let count = memory.word(output, 24);
    let second = memory.byte(frame, 82);
    let first = memory.byte(frame, 83);
    let bits = memory.half(frame, 84);
    memory.store(output, 24, count.wrapping_add(1));
    let record = memory.word(output, 36);
    let flags = memory.half(record, 6);
    memory.store_half(record, 6, flags.wrapping_add(2));
    let slot = memory.word(output, 40);
    let packed = (bits & 0x3fff) | (u16::from(first == 0) << 14) | (u16::from(second != 0) << 15);
    memory.store_half(slot, 0, packed);
    let previous = memory.word(output, 40);
    let next = u64::from(previous) + 2;
    memory.store(output, 40, next as u32);
    IndexedWidgetFlagAppend {
        next,
        previous,
        packed,
        first,
        second,
    }
}
