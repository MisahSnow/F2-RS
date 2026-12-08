//! UI cursor ranges, record buffers, and their initialization.

use crate::ui_properties::fable2_ui_write_property;
use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct RingRecord {
    address: u64,
    cursor: u64,
    limit: u32,
    comparison_cursor: i32,
    read_cursor: u64,
    position_difference: u64,
    count_before: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_take_ring_record(base: *mut u8, ring: u32) -> RingRecord {
    let storage = RecordStorage(base);
    let old_index = storage.word(ring, 48);
    let records = storage.word(ring, 32);
    let next = old_index.wrapping_add(1);
    storage.store(ring, 48, next);
    let limit = storage.word(ring, 36);
    if next as i32 >= limit as i32 {
        storage.store(ring, 48, 0);
    }
    let cursor = u64::from(storage.word(ring, 48));
    let read_cursor = u64::from(storage.word(ring, 44));
    let count_before = u64::from(storage.word(ring, 40));
    let position_difference = read_cursor.wrapping_sub(cursor);
    storage.store(ring, 40, (count_before + 1) as u32);
    fable2_ui_write_property(
        storage.field(ring, 52),
        u32::from(position_difference == 0),
        true,
    );
    RingRecord {
        address: u64::from(records) + u64::from(old_index.wrapping_mul(20)),
        cursor,
        limit,
        comparison_cursor: next as i32,
        read_cursor,
        position_difference,
        count_before,
    }
}

#[repr(C)]
pub struct RingRecordScratch {
    word: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_ring_record(
    base: *mut u8,
    frame: u32,
    value: u32,
    index: u32,
    first: u32,
    second: u32,
    kind: u8,
    state: u8,
    locked: bool,
) -> RingRecordScratch {
    let storage = RecordStorage(base);
    storage.store(frame, 80, value);
    storage.store(frame, 84, index);
    storage.store_wide(frame, 88, 0);
    storage.store(frame, 96, 0);
    storage.field(frame, 96).write_volatile(kind);
    storage.field(frame, 97).write_volatile(state);
    let raw_flags = storage.byte(frame, 98);
    let flags = raw_flags | 192;
    if locked {
        storage.field(frame, 98).write_volatile(flags);
    }
    let mut word = if locked { u32::from(raw_flags) } else { 0 };
    if first != 0 {
        word = storage.word(first, 0);
        storage.store(frame, 88, word);
    }
    if second != 0 {
        word = storage.word(second, 0);
        storage.store(frame, 92, word);
    }
    RingRecordScratch {
        word,
        flags: u32::from(flags),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_ring_record(
    base: *mut u8,
    destination: u32,
    frame: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let mut value = 0;
    for offset in (0..20).step_by(4) {
        value = storage.word(frame, 80 + offset);
        storage.store(destination, offset, value);
    }
    value
}

#[repr(C)]
pub struct RangeAdvance {
    start: u64,
    prior_limit: u64,
    end: u64,
    limit: u64,
}

unsafe fn advance_range(storage: RecordStorage, range: u32, step: u64) -> RangeAdvance {
    let start = u64::from(storage.word(range, 0)).wrapping_add(step);
    let end = u64::from(storage.word(range, 12)).wrapping_add(step);
    let prior_limit = u64::from(storage.word(range, 8));
    storage.store(range, 0, start as u32);
    storage.store(range, 12, end as u32);
    let limit = if prior_limit as i32 > end as i32 {
        prior_limit
    } else {
        end
    };
    storage.store(range, 8, limit as u32);
    RangeAdvance {
        start,
        prior_limit,
        end,
        limit,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_advance_ranges(
    base: *mut u8,
    ranges: u32,
    span: u64,
) -> RangeAdvance {
    let storage = RecordStorage(base);
    advance_range(storage, ranges, 1);
    advance_range(storage, ranges.wrapping_add(32), span);
    advance_range(storage, ranges.wrapping_add(16), 1);
    advance_range(storage, ranges.wrapping_add(48), span)
}

#[repr(C)]
pub struct RangeConsume {
    first_small: u64,
    remaining_small: u64,
    remaining_large: u64,
    final_remaining_before: u64,
    final_start_before: u64,
    final_start: u64,
    final_remaining: u64,
}

unsafe fn consume_range(
    storage: RecordStorage,
    range: u32,
    step: u64,
    start_first: bool,
) -> (u64, u64, u64, u64) {
    let remaining = u64::from(storage.word(range, 12));
    let start = u64::from(storage.word(range, 4));
    let first = start.wrapping_add(step);
    let last = remaining.wrapping_sub(step);
    if start_first {
        storage.store(range, 4, first as u32);
        storage.store(range, 12, last as u32);
    } else {
        storage.store(range, 12, last as u32);
        storage.store(range, 4, first as u32);
    }
    (first, last, start, remaining)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_consume_ranges(
    base: *mut u8,
    ranges: u32,
    span: u64,
) -> RangeConsume {
    let storage = RecordStorage(base);
    consume_range(storage, ranges, 1, false);
    let (_, remaining_large, _, _) = consume_range(storage, ranges.wrapping_add(32), span, false);
    let (first_small, remaining_small, _, _) =
        consume_range(storage, ranges.wrapping_add(16), 1, true);
    let (final_start, final_remaining, final_start_before, final_remaining_before) =
        consume_range(storage, ranges.wrapping_add(48), span, false);
    RangeConsume {
        first_small,
        remaining_small,
        remaining_large,
        final_remaining_before,
        final_start_before,
        final_start,
        final_remaining,
    }
}

#[repr(C)]
pub struct BufferResize {
    cursor: u64,
    segment_base: u64,
    initial_cursor: u64,
    target_or_step: u64,
    latest_step: u64,
    latest_target: u64,
    wrote_entries: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_resize_buffer(
    base: *mut u8,
    stream: u32,
    count: i32,
) -> BufferResize {
    let storage = RecordStorage(base);
    if count < 0 {
        let step = u64::from((count as u32).wrapping_add(1).wrapping_mul(8));
        let cursor = u64::from(storage.word(stream, 8)) + step;
        storage.store(stream, 8, cursor as u32);
        return BufferResize {
            cursor,
            segment_base: 0,
            initial_cursor: 0,
            target_or_step: step,
            latest_step: 0,
            latest_target: 0,
            wrote_entries: false,
        };
    }

    let step = u64::from((count as u32).wrapping_mul(8));
    let mut target = u64::from(storage.word(stream, 12)) + step;
    let initial_cursor = u64::from(storage.word(stream, 8));
    let mut cursor = initial_cursor;
    let mut next_step = 0;
    let mut wrote_entries = false;
    while (cursor as u32) < target as u32 {
        let write_at = storage.word(stream, 8);
        storage.store(write_at, 4, 0);
        next_step = u64::from(storage.word(stream, 8)) + 8;
        storage.store(stream, 8, next_step as u32);
        cursor = u64::from(next_step as u32);
        target = u64::from(storage.word(stream, 12)) + step;
        wrote_entries = true;
    }
    let segment_base = u64::from(storage.word(stream, 12));
    let cursor = segment_base + step;
    storage.store(stream, 8, cursor as u32);
    BufferResize {
        cursor,
        segment_base,
        initial_cursor,
        target_or_step: target,
        latest_step: next_step,
        latest_target: target,
        wrote_entries,
    }
}

#[repr(C)]
pub struct LayoutSlot {
    tested: u32,
    flags: u32,
    stage: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_layout_slot(base: *mut u8, window: u32) -> LayoutSlot {
    let storage = RecordStorage(base);
    let count = storage.word(window, 344);
    if count as i32 <= 0 {
        return LayoutSlot {
            tested: count,
            flags: 0,
            stage: 0,
        };
    }
    let token = storage.word(window, 324);
    if token != u32::MAX {
        return LayoutSlot {
            tested: token,
            flags: 0,
            stage: 1,
        };
    }
    let flags = storage.word(window, 340);
    if flags == 0 {
        return LayoutSlot {
            tested: flags,
            flags: 0,
            stage: 2,
        };
    }
    LayoutSlot {
        tested: storage.word(window, 336),
        flags,
        stage: 3,
    }
}

#[repr(C)]
pub struct CounterStatus {
    limit: u32,
    count: u32,
    owner: u32,
    compared_owner: bool,
    active: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_counter_status(base: *mut u8, object: u32) -> CounterStatus {
    let storage = RecordStorage(base);
    let limit = storage.word(object, 4);
    let count = if limit != 0 {
        storage.word(object, 8)
    } else {
        0
    };
    let compared_owner = limit != 0 && count == 0;
    let owner = if compared_owner {
        storage.word(object, 12)
    } else {
        0
    };
    CounterStatus {
        limit,
        count,
        owner,
        compared_owner,
        active: limit != 0 && count as i32 >= 0 && (!compared_owner || owner != limit),
    }
}

#[repr(C)]
pub struct MenuSlot {
    position: u32,
    cursor: u32,
    tag: u32,
    result_tag: u32,
    value: u32,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_menu_slot(
    base: *mut u8,
    stream: u32,
    found: u32,
    sentinel: u32,
) -> MenuSlot {
    let storage = RecordStorage(base);
    let position = storage.word(stream, 12);
    let cursor = storage.word(stream, 8);
    let mut result = MenuSlot {
        position,
        cursor,
        tag: 0,
        result_tag: 0,
        value: 0,
        stage: 0,
    };
    if position < cursor {
        result.stage = 1;
        if position != sentinel {
            result.stage = 2;
            result.tag = storage.word(position, 4);
            if result.tag == 8 {
                result.stage = 3;
                storage.store(found, 0, 1);
                result.result_tag = storage.word(position, 4);
                if result.result_tag == 8 {
                    result.value = storage.word(position, 0);
                }
                return result;
            }
        }
    }
    storage.store(found, 0, 0);
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_text_record(
    base: *mut u8,
    object: u32,
    descriptor: u32,
    child_descriptor: u32,
) {
    let storage = RecordStorage(base);
    storage.store(object, 0, descriptor);
    storage.store(object, 8, 0);
    storage.store(object, 4, child_descriptor);
    for offset in [12, 16, 20, 24, 28, 32, 36, 44, 48, 52, 60, 64] {
        storage.store(object, offset, 0);
    }
    #[repr(C, packed)]
    struct DoubleWord(u64);
    for offset in [96, 104] {
        storage
            .field(object, offset)
            .cast::<DoubleWord>()
            .write_volatile(DoubleWord(0));
    }
    for offset in [112, 116, 120, 124, 128, 132, 136, 144, 148, 152] {
        if offset == 144 {
            storage.store(object, 140, u32::MAX);
        }
        storage.store(object, offset, 0);
    }
    for offset in 156..160 {
        fable2_ui_write_property(
            storage.field(object, offset),
            u32::from(offset == 156),
            true,
        );
    }
    storage
        .field(object, 160)
        .cast::<DoubleWord>()
        .write_volatile(DoubleWord(0));
    storage.store(object, 168, 0);
    fable2_ui_write_property(storage.field(object, 172), 0, true);
    storage.store(object, 8, object);
    storage.store(object, 56, object);
}
