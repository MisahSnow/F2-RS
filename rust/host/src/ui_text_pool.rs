//! Fixed-size slots and per-key quotas for the text widget allocator.

use crate::ui_properties::fable2_ui_index_in_range;
use crate::ui_records::RecordStorage;

const SLOT_SIZE: u32 = 0;
const STORAGE_SIZE: u32 = 4;
const SLOT_COUNT: u32 = 8;
const STORAGE: u32 = 12;
const FREE_HEAD: u32 = 16;
const FREE_COUNT: u32 = 20;
const GUARD_SLOTS: u32 = 24;
const MAP_STORAGE: u32 = 25;
const EMPTY: u32 = u32::MAX;

const GLOBALS: i64 = -2093809664;
const MANAGED_POOLS: i64 = 19636;
const MANAGED_SIZE: i64 = 60;
const SLOT_POOL: u32 = 0;
const CAPACITY: u32 = 4;
const RESERVE: u32 = 8;
const AVAILABLE: u32 = 12;
const QUOTAS: u32 = 16;
const QUOTA_HEAD: u32 = 20;
const QUOTA_COUNT: u32 = 24;
const READY: u32 = 56;

fn slot_offset(width: u32, index: u32) -> i64 {
    i64::from(width as i32) * i64::from(index as i32)
}

fn divide(dividend: u32, width: u32) -> u32 {
    dividend.checked_div(width).unwrap_or(0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_initialize(
    base: *mut u8,
    pool: u32,
    bytes: u32,
    width: u32,
    map: u8,
    guard: u8,
) -> u32 {
    let memory = RecordStorage(base);
    let count = divide(bytes, width);
    memory.store(pool, SLOT_SIZE, width);
    memory.store(pool, STORAGE_SIZE, bytes);
    memory.field(pool, MAP_STORAGE).write_volatile(map);
    memory.store(pool, SLOT_COUNT, count);
    memory.store(pool, FREE_HEAD, 0);
    memory.store(pool, FREE_COUNT, count);
    memory.field(pool, GUARD_SLOTS).write_volatile(guard);
    count
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_attach(base: *mut u8, pool: u32, storage: u32) {
    RecordStorage(base).store(pool, STORAGE, storage);
}

#[repr(C)]
pub struct FreeLink {
    offset: i64,
    storage: u32,
    width: u32,
    guard: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_link_slot(
    base: *mut u8,
    pool: u32,
    index: u32,
    end: bool,
) -> FreeLink {
    let memory = RecordStorage(base);
    let width = memory.word(pool, SLOT_SIZE);
    let storage = memory.word(pool, STORAGE);
    let offset = slot_offset(width, index);
    let successor = if end { EMPTY } else { index.wrapping_add(1) };
    memory.store(storage, offset as u32, successor);
    FreeLink {
        offset,
        storage,
        width,
        guard: memory.byte(pool, GUARD_SLOTS),
    }
}

#[repr(C)]
pub struct TakeSlot {
    offset: i64,
    storage: u32,
    width: u32,
    successor: u32,
    guard: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_take_slot(
    base: *mut u8,
    pool: u32,
    current: u32,
    available: u32,
) -> TakeSlot {
    let memory = RecordStorage(base);
    let width = memory.word(pool, SLOT_SIZE);
    let storage = memory.word(pool, STORAGE);
    let offset = slot_offset(width, current);
    let guard = memory.byte(pool, GUARD_SLOTS);
    let successor = memory.word(storage, offset as u32);
    memory.store(pool, FREE_COUNT, available.wrapping_sub(1));
    memory.store(pool, FREE_HEAD, successor);
    TakeSlot {
        offset,
        storage,
        width,
        successor,
        guard,
    }
}

#[repr(C)]
pub struct ReturnedSlot {
    delta: u64,
    offset: i64,
    storage: u32,
    head: u32,
    index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_return_slot(
    base: *mut u8,
    pool: u32,
    address: u64,
) -> ReturnedSlot {
    let memory = RecordStorage(base);
    let storage = memory.word(pool, STORAGE);
    let width = memory.word(pool, SLOT_SIZE);
    let delta = address.wrapping_sub(u64::from(storage));
    let head = memory.word(pool, FREE_HEAD);
    let index = divide(delta as u32, width);
    let offset = slot_offset(width, index);
    memory.store(storage, offset as u32, head);
    ReturnedSlot {
        delta,
        offset,
        storage,
        head,
        index,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_publish_head(
    base: *mut u8,
    pool: u32,
    index: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let count = memory.word(pool, SLOT_COUNT);
    memory.store(pool, FREE_HEAD, index);
    count
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_finish_return(base: *mut u8, pool: u32) -> u64 {
    let memory = RecordStorage(base);
    let available = u64::from(memory.word(pool, FREE_COUNT)) + 1;
    memory.store(pool, FREE_COUNT, available as u32);
    available
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_guard(base: *mut u8, pool: u32) -> u8 {
    RecordStorage(base).byte(pool, GUARD_SLOTS)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_status(base: *mut u8, pool: u32, head: bool) -> u32 {
    RecordStorage(base).word(pool, if head { FREE_HEAD } else { FREE_COUNT })
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_pool_global(secondary: bool) -> i64 {
    GLOBALS + MANAGED_POOLS + if secondary { MANAGED_SIZE } else { 0 }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_ready(base: *mut u8, pool: u32) -> u8 {
    RecordStorage(base).byte(pool, READY)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_prepare_managed(
    base: *mut u8,
    pool: u32,
    width: u32,
    slots: u32,
    reserve: u32,
) -> i64 {
    let memory = RecordStorage(base);
    memory.store(pool, CAPACITY, slots);
    memory.store(pool, RESERVE, reserve);
    memory.store(pool, AVAILABLE, slots);
    slot_offset(width, slots)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_publish_managed(
    base: *mut u8,
    pool: u32,
    slots: u32,
) -> bool {
    let memory = RecordStorage(base);
    memory.store(pool, SLOT_POOL, slots);
    if slots != 0 {
        memory.field(pool, READY).write_volatile(1);
    }
    slots != 0
}

#[repr(C)]
pub struct PoolConfiguration {
    pool: i64,
    width: u32,
    capacity: u32,
    reserve: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_configuration(
    base: *mut u8,
    descriptor: u32,
    secondary: bool,
) -> PoolConfiguration {
    let memory = RecordStorage(base);
    let offset = if secondary { 4 } else { 0 };
    PoolConfiguration {
        pool: fable2_ui_text_pool_global(secondary),
        width: memory.word(descriptor, 28 + offset),
        capacity: memory.word(descriptor, 36 + offset),
        reserve: memory.word(descriptor, 44 + offset),
    }
}

#[repr(C)]
pub struct PoolMembership {
    pool: u32,
    length: u32,
    above_start: bool,
    contains: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_membership(
    base: *mut u8,
    managed: u32,
    address: u32,
) -> PoolMembership {
    let memory = RecordStorage(base);
    let pool = memory.word(managed, SLOT_POOL);
    let begin = memory.word(pool, STORAGE);
    let above_start = address >= begin;
    let length = if above_start {
        memory.word(pool, STORAGE_SIZE)
    } else {
        0
    };
    PoolMembership {
        pool,
        length,
        above_start,
        contains: fable2_ui_index_in_range(address, begin, length),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_change_available(
    base: *mut u8,
    pool: u32,
    release: bool,
) -> u64 {
    let memory = RecordStorage(base);
    let available = u64::from(memory.word(pool, AVAILABLE));
    let available = if release {
        available + 1
    } else {
        available.wrapping_sub(1)
    };
    memory.store(pool, AVAILABLE, available as u32);
    available
}

#[repr(C)]
pub struct Quota {
    remainder: u64,
    reserve: u32,
    capacity: u32,
    keys: u32,
    used: u32,
    limit: u32,
    available: u32,
    check_reserve: bool,
    allowed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_quota(base: *mut u8, pool: u32, entry: u32) -> Quota {
    let memory = RecordStorage(base);
    let reserve = memory.word(pool, RESERVE);
    let capacity = memory.word(pool, CAPACITY);
    let keys = memory.word(pool, QUOTA_COUNT);
    let remainder = u64::from(capacity).wrapping_sub(u64::from(reserve));
    let used = memory.word(entry, 0);
    let limit = divide(remainder as u32, keys);
    let below_limit = used < limit;
    let check_reserve = below_limit && used != 0;
    let available = if check_reserve {
        memory.word(pool, AVAILABLE)
    } else {
        0
    };
    Quota {
        remainder,
        reserve,
        capacity,
        keys,
        used,
        limit,
        available,
        check_reserve,
        allowed: below_limit && (!check_reserve || available > reserve),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_set_quota(
    base: *mut u8,
    entry: u32,
    previous: u32,
) -> u64 {
    let value = u64::from(previous) + 1;
    RecordStorage(base).store(entry, 0, value as u32);
    value
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_release_quota(base: *mut u8, node: u32) -> u64 {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(node, 16)).wrapping_sub(1);
    memory.store(node, 16, count as u32);
    count
}

#[repr(C)]
pub struct QuotaRange {
    first: u32,
    sentinel: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_quota_range(
    base: *mut u8,
    pool: u32,
    stack: u32,
) -> QuotaRange {
    let memory = RecordStorage(base);
    let sentinel = memory.word(pool, QUOTA_HEAD);
    let quotas = pool.wrapping_add(QUOTAS);
    memory.store(stack, 88, quotas);
    memory.store(stack, 80, quotas);
    QuotaRange {
        first: memory.word(sentinel, 0),
        sentinel,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_pool_clear_quotas(base: *mut u8, pool: u32) {
    let memory = RecordStorage(base);
    memory.store(pool, QUOTA_HEAD, 0);
    memory.store(pool, QUOTA_COUNT, 0);
}
