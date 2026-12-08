//! Ownership, resource searches, and distance tests for text render objects.

use crate::ui_records::RecordStorage;
use crate::ui_text_resources::{
    fable2_ui_text_resources_read_vector, fable2_ui_text_resources_write_vector,
};

const TEXT_TABLES: i64 = -2_113_863_680;
const EVENT_TABLE: i64 = TEXT_TABLES - 21_344;
const CHILD_MESSAGE: i64 = TEXT_TABLES - 21_792;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_install_table(
    base: *mut u8,
    object: u32,
    field: u32,
    delta: i32,
) -> i64 {
    let address = TEXT_TABLES + i64::from(delta);
    RecordStorage(base).store(object, field, address as u32);
    address
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_open_renderer(base: *mut u8, object: u32) {
    let memory = RecordStorage(base);
    memory.store(object, 4, 0);
    memory.store(object, 0, (TEXT_TABLES - 21_400) as u32);
    for offset in (8..=40).step_by(4) {
        memory.store(object, offset, 0);
    }
    memory.store(object, 44, (TEXT_TABLES - 21_464) as u32);
    for offset in (48..=64).step_by(4) {
        memory.store(object, offset, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_finish_renderer(base: *mut u8, object: u32) {
    let memory = RecordStorage(base);
    memory.store(object, 72, 0);
    memory.store(object, 76, 0);
    memory.store(object, 48, object);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_decrement(
    base: *mut u8,
    owner: u32,
    field: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let remaining = u64::from(memory.word(owner, field)).wrapping_sub(1);
    memory.store(owner, field, remaining as u32);
    remaining
}

#[repr(C)]
pub struct EventOwner {
    table: i64,
    reference: u64,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_open_event(
    base: *mut u8,
    event: u32,
    owner: u64,
    start: u32,
    end: u32,
) -> EventOwner {
    let memory = RecordStorage(base);
    memory.store(event, 4, start);
    memory.store(event, 8, end);
    memory.store(event, 0, EVENT_TABLE as u32);
    memory.store(event, 12, 0);
    memory.store(event, 16, 0);
    EventOwner {
        table: EVENT_TABLE,
        reference: owner.wrapping_add(108),
        carry: (owner as u32).overflowing_add(108).1,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_attach_event(
    base: *mut u8,
    pair: u32,
    owner: u32,
    reference: u32,
) {
    let memory = RecordStorage(base);
    memory.store(pair, 4, reference);
    memory.store(pair, 0, owner);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_notification(
    base: *mut u8,
    storage: u32,
    owner: u32,
    argument: u32,
    source: u32,
    update: bool,
) -> i64 {
    let memory = RecordStorage(base);
    memory.store(storage, 12, source);
    memory.store(storage, 8, argument);
    if update {
        memory.store(storage, 0, CHILD_MESSAGE as u32);
        memory.store(storage, 4, owner);
    } else {
        memory.store(storage, 4, owner);
        memory.store(storage, 0, CHILD_MESSAGE as u32);
    }
    CHILD_MESSAGE
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_begin_query(
    base: *mut u8,
    key_slot: u32,
    key: u32,
    first: u32,
    second: u32,
    read_values: bool,
) {
    let memory = RecordStorage(base);
    memory.store(key_slot, 0, key);
    if read_values {
        memory.store(first, 0, 0);
        memory.store(second, 0, 0);
    }
}

#[repr(C)]
pub struct QueryResult {
    record: u32,
    index_offset: u32,
    status: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_query_result(
    base: *mut u8,
    table: u32,
    status_address: u32,
    index: u32,
) -> QueryResult {
    let memory = RecordStorage(base);
    let status = memory.byte(status_address, 0);
    let index_offset = index.wrapping_mul(4);
    let record = if status != 0 {
        memory.word(memory.word(table, 0), index_offset)
    } else {
        0
    };
    QueryResult {
        record,
        index_offset,
        status,
    }
}

#[repr(C)]
pub struct Pair {
    first: u32,
    second: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_query_values(
    base: *mut u8,
    record: u32,
    first: u32,
    second: u32,
) -> Pair {
    let memory = RecordStorage(base);
    let first_value = memory.word(record, 4);
    memory.store(first, 0, first_value);
    let second_value = memory.word(record, 8);
    memory.store(second, 0, second_value);
    Pair {
        first: first_value,
        second: second_value,
    }
}

#[repr(C)]
pub struct Tally {
    previous: u32,
    updated: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_query_tally(
    base: *mut u8,
    record: u32,
    retain: bool,
) -> Tally {
    let memory = RecordStorage(base);
    let previous = u32::from(memory.byte(record, 11));
    let updated = if retain { previous + 1 } else { previous + 255 };
    if retain || previous != 0 {
        memory.field(record, 11).write_volatile(updated as u8);
    }
    Tally { previous, updated }
}

#[repr(C)]
pub struct CopiedResource {
    inner: u32,
    data: u32,
    reference: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_copy_inner(
    base: *mut u8,
    out: u32,
    owner: u32,
) -> CopiedResource {
    let memory = RecordStorage(base);
    let inner = memory.word(owner, 12);
    let data = if inner == 0 {
        0
    } else {
        memory.word(inner, 120)
    };
    memory.store(out, 0, data);
    let reference = if inner == 0 {
        0
    } else {
        memory.word(inner, 124)
    };
    memory.store(out, 4, reference);
    CopiedResource {
        inner,
        data,
        reference,
    }
}

#[cfg(target_arch = "x86_64")]
#[target_feature(enable = "sse4.1")]
unsafe fn squared_distance(left: *const u8, right: *const u8, delta: *mut u8, dot: *mut u8) {
    use core::arch::x86_64::{_mm_dp_ps, _mm_loadu_ps, _mm_storeu_ps, _mm_sub_ps};
    let left = _mm_loadu_ps(left.cast());
    let right = _mm_loadu_ps(right.cast());
    let difference = _mm_sub_ps(left, right);
    let squared = _mm_dp_ps::<0xef>(difference, difference);
    _mm_storeu_ps(delta.cast(), difference);
    _mm_storeu_ps(dot.cast(), squared);
}

#[cfg(not(target_arch = "x86_64"))]
unsafe fn squared_distance(left: *const u8, right: *const u8, delta: *mut u8, dot: *mut u8) {
    let left = left.cast::<[f32; 4]>().read_unaligned();
    let right = right.cast::<[f32; 4]>().read_unaligned();
    let difference: [f32; 4] = core::array::from_fn(|index| left[index] - right[index]);
    let [_, y, z, w] = difference;
    let squared = y * y + (z * z + w * w);
    delta.cast::<[f32; 4]>().write_unaligned(difference);
    dot.cast::<[f32; 4]>().write_unaligned([squared; 4]);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_lifetime_distance(
    base: *mut u8,
    origin: u32,
    scratch: u32,
    position: *const u8,
    reference: *mut u8,
    delta: *mut u8,
    dot: *mut u8,
) -> u32 {
    fable2_ui_text_resources_read_vector(base, origin, reference);
    squared_distance(position, reference, delta, dot);
    fable2_ui_text_resources_write_vector(base, scratch, dot);
    RecordStorage(base).word(scratch, 0)
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_lifetime_distance_root(squared: f64) -> f64 {
    f64::from(squared.sqrt() as f32)
}
