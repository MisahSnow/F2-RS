//! Build the binary diagnostic snapshot of the pool and each size class.

use crate::ui_records::RecordStorage;

const MODE_TABLE: u32 = 0x834c_0000 - 7176;
const POOL_TABLE: u32 = 0x8349_0000 + 28564;
const LABELS: u32 = 0x8210_0000;

#[repr(C)]
pub struct SnapshotMode {
    rows: u32,
    column: u32,
    combined: u32,
    first_total: u32,
    second_total: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_snapshot_mode(
    base: *mut u8,
    output: u32,
    stack: u32,
    first: u8,
    second: u8,
) -> SnapshotMode {
    let storage = RecordStorage(base);
    let rows = u32::from(second != 0);
    let column = 2 + u32::from(first == 0);
    let combined = rows * 4 + column;
    storage.store(stack, 80, 0);
    storage.store(stack, 84, 0);
    let first_total = storage.word(MODE_TABLE, 32 + combined * 4);
    storage.store(output, 32, first_total);
    let second_total = storage.word(MODE_TABLE, combined * 4);
    storage.store(output, 36, second_total);
    SnapshotMode {
        rows,
        column,
        combined,
        first_total,
        second_total,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_snapshot_start_rows(
    base: *mut u8,
    output: u32,
    stack: u32,
) -> i64 {
    let storage = RecordStorage(base);
    storage.store(stack, 88, output.wrapping_add(364));
    storage.store(stack, 100, POOL_TABLE);
    storage.store(stack, 96, LABELS - 14688);
    storage.store(stack, 92, LABELS - 14696);
    i64::from(POOL_TABLE as i32)
}

#[repr(C)]
pub struct SnapshotClass {
    blocks: u32,
    available: u32,
    selected: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_snapshot_size_class(
    base: *mut u8,
    class: u32,
    counters: u32,
    availability_offset: u32,
    selection_offset: u32,
) -> SnapshotClass {
    let storage = RecordStorage(base);
    SnapshotClass {
        blocks: storage.word(class, 0),
        available: storage.word(counters, availability_offset),
        selected: storage.word(class, selection_offset),
    }
}

#[repr(C)]
pub struct ClassSnapshotInput {
    output: u32,
    row: u32,
    entry: u32,
    class: u32,
    counters: u32,
    selection_offset: u32,
    measured_offset: u32,
    available: u32,
    selected: u32,
}

#[repr(C)]
pub struct ClassSnapshotState {
    values: [u64; 9],
}

fn signed_product(left: u32, right: u32) -> u64 {
    (i64::from(left as i32) * i64::from(right as i32)) as u64
}

fn ratio(numerator: u64, denominator: u64) -> u32 {
    let numerator = numerator as i32;
    let denominator = denominator as i32;
    numerator.checked_div(denominator).unwrap_or(0) as u32
}

unsafe fn accumulate(storage: RecordStorage, address: u32, offset: u32, value: u32) -> u64 {
    let sum = u64::from(storage.word(address, offset)) + u64::from(value);
    storage.store(address, offset, sum as u32);
    sum
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_capture_size_class(
    base: *mut u8,
    input: &ClassSnapshotInput,
) -> ClassSnapshotState {
    let storage = RecordStorage(base);
    let blocks = storage.word(input.class, 0);
    let stride = storage.word(input.class, u32::MAX - 3);
    let measured = signed_product(blocks, stride);
    storage.store(input.entry, 0, measured as u32);

    let selected = storage.word(input.class, input.selection_offset);
    storage.store(input.entry, 4, selected);
    let blocks = storage.word(input.class, 0);
    storage.store(
        input.entry,
        8,
        ratio(u64::from(input.selected) * 100, u64::from(blocks)),
    );
    storage.store(input.entry, 12, 100);
    if input.selected as i32 > 0 {
        let stride = storage.word(input.class, u32::MAX - 3);
        let selected_bytes = signed_product(input.selected, stride);
        storage.store(
            input.entry,
            12,
            ratio(u64::from(input.available) * 100, selected_bytes),
        );
    }

    let counter = storage.word(input.counters, input.measured_offset);
    storage.store(input.entry, 16, counter);
    let measured = storage.word(input.entry, 0);
    let selected = storage.word(input.entry, 4);
    accumulate(storage, input.row, 32, measured);
    accumulate(storage, input.row, 40, input.selected);
    accumulate(storage, input.row, 44, input.available);
    accumulate(storage, input.row, 36, selected);
    accumulate(storage, input.row, 48, counter);

    let count_before = storage.word(input.output, 88);
    let measured_sum = accumulate(storage, input.output, 84, measured);
    let selected_sum = accumulate(storage, input.output, 92, input.selected);
    let available_sum = accumulate(storage, input.output, 96, input.available);
    let count_sum = u64::from(count_before) + u64::from(selected);
    storage.store(input.output, 88, count_sum as u32);
    let counter_sum = accumulate(storage, input.output, 100, counter);
    let blocks = storage.word(input.class, 0);
    let stride = storage.word(input.class, u32::MAX - 3);
    ClassSnapshotState {
        values: [
            u64::from(stride),
            counter_sum,
            count_sum,
            available_sum,
            selected_sum,
            measured_sum,
            u64::from(count_before),
            u64::from(blocks),
            signed_product(input.selected, stride),
        ],
    }
}

#[repr(C)]
pub struct SnapshotRowTotals {
    previous_blocks: u32,
    previous_bytes: u32,
    blocks: u64,
    bytes: u64,
    ratio: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_snapshot_row(
    base: *mut u8,
    stack: u32,
    row: u32,
    blocks: u64,
    bytes: u64,
) -> SnapshotRowTotals {
    let storage = RecordStorage(base);
    let previous_blocks = storage.word(stack, 80);
    let previous_bytes = storage.word(stack, 84);
    let blocks_total = blocks.wrapping_add(u64::from(previous_blocks));
    let bytes_total = bytes.wrapping_add(u64::from(previous_bytes));
    storage.store(row, 40, 0);
    storage.store(stack, 80, blocks_total as u32);
    storage.store(stack, 84, bytes_total as u32);
    let mut bytes_ratio = 100;
    storage.store(row, 44, bytes_ratio);
    if bytes as i32 > 0 {
        bytes_ratio = ratio(10000, bytes);
        storage.store(row, 44, bytes_ratio);
    }
    SnapshotRowTotals {
        previous_blocks,
        previous_bytes,
        blocks: blocks_total,
        bytes: bytes_total,
        ratio: bytes_ratio,
    }
}

#[repr(C)]
pub struct SnapshotTotals {
    bytes: u32,
    ratio: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_snapshot(
    base: *mut u8,
    stack: u32,
    output: u32,
) -> SnapshotTotals {
    let storage = RecordStorage(base);
    storage.store(output, 92, 0);
    let bytes = storage.word(stack, 84);
    storage.store(output, 96, 100);
    let mut percent = 100;
    if bytes as i32 > 0 {
        percent = ratio(10000, u64::from(bytes));
        storage.store(output, 96, percent);
    }
    SnapshotTotals {
        bytes,
        ratio: percent,
    }
}
