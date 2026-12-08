//! Gameface size classes, free lists, and the external allocation table.

use crate::ui_records::RecordStorage;
use std::ffi::c_void;

const CLASS_COUNT: u32 = 12;
const CLASS_STRIDE: u32 = 120;
const CLASS_OFFSET: u32 = 32;
const SIZE_STATS_OFFSET: u32 = 3136;
const EXTERNAL_COUNT: u32 = 10244;
const EXTERNAL_CAPACITY: u32 = 10240;
const EXTERNAL_STRIDE: u32 = 20;

const POOL_REGISTRY_LAST_SLOT: u32 = 20;
const POOL_ACCOUNTED_BYTES: u32 = 28_560;
const POOL_STATS_BYTES: u32 = 8_192;

#[repr(C)]
pub struct PoolRegistrySlot {
    offset: u32,
    previous: u32,
    stopped_at_limit: bool,
}

unsafe fn pool_registry_slot(
    storage: RecordStorage,
    registry: u32,
    target: u32,
) -> PoolRegistrySlot {
    let mut offset = 0;
    let mut previous = storage.word(registry, offset);
    while previous != target && offset < POOL_REGISTRY_LAST_SLOT {
        offset += 4;
        previous = storage.word(registry, offset);
    }
    PoolRegistrySlot {
        offset,
        previous,
        stopped_at_limit: previous != target,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_pool(
    base: *mut u8,
    registry: u32,
    pool: u32,
) -> PoolRegistrySlot {
    let storage = RecordStorage(base);
    let slot = pool_registry_slot(storage, registry, 0);
    if !slot.stopped_at_limit {
        storage.store(registry, slot.offset, pool);
    }
    slot
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_unregister_pool(
    base: *mut u8,
    registry: u32,
    pool: u32,
) -> PoolRegistrySlot {
    let storage = RecordStorage(base);
    let slot = pool_registry_slot(storage, registry, pool);
    if !slot.stopped_at_limit {
        storage.store(registry, slot.offset, 0);
    }
    slot
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_pool_class(base: *mut u8, record: u32, buffer_last: bool) {
    let storage = RecordStorage(base);
    let offsets = if buffer_last {
        [4, 8, 16, 20, 0, 12]
    } else {
        [0, 4, 8, 12, 16, 20]
    };
    for offset in offsets {
        storage.store(record, offset, 0);
    }
}

#[repr(C)]
pub struct RetiringPoolClass {
    bytes: u64,
    width: u32,
    count: u32,
    buffer: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_retiring_pool_class(
    base: *mut u8,
    record: u32,
) -> RetiringPoolClass {
    let storage = RecordStorage(base);
    let count = storage.word(record, 4);
    let width = storage.word(record, 0);
    let buffer = storage.word(record, 12);
    RetiringPoolClass {
        bytes: (i64::from(width as i32) * i64::from(count as i32)) as u64,
        width,
        count,
        buffer,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_account_pool_storage(
    base: *mut u8,
    callbacks: u32,
    delta: i32,
) -> u64 {
    let storage = RecordStorage(base);
    let original = storage.word(callbacks, POOL_ACCOUNTED_BYTES);
    let updated = u64::from(original).wrapping_add_signed(i64::from(delta));
    storage.store(callbacks, POOL_ACCOUNTED_BYTES, updated as u32);
    updated
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_pool_accounting(base: *mut u8, pool: u32) {
    let storage = RecordStorage(base);
    for record in (SIZE_STATS_OFFSET..SIZE_STATS_OFFSET + POOL_STATS_BYTES).step_by(16) {
        for offset in [0, 4, 8, 12] {
            storage.store(pool, record + offset, 0);
        }
    }
}

#[repr(C)]
pub struct PoolCallbacks {
    allocate: u64,
    warning: u64,
    release: u64,
    installed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_install_pool_callbacks(
    base: *mut u8,
    callbacks: u32,
) -> PoolCallbacks {
    let storage = RecordStorage(base);
    let current = storage.word(callbacks, 28_548);
    if current != 0 {
        return PoolCallbacks {
            allocate: u64::from(current),
            warning: 0,
            release: 0,
            installed: false,
        };
    }
    let allocate = (-2_100_690_944_i64 + 15_464) as u64;
    let warning = (-2_100_625_408_i64 - 31_376) as u64;
    let release = (-2_100_690_944_i64 + 24_000) as u64;
    storage.store(callbacks, 28_548, allocate as u32);
    storage.store(callbacks, 28_552, warning as u32);
    storage.store(callbacks, 28_556, release as u32);
    PoolCallbacks {
        allocate,
        warning,
        release,
        installed: true,
    }
}

#[repr(C, packed)]
struct Halfword(u16);

fn size_record(size: i32) -> u32 {
    (size.min(511) as u32)
        .wrapping_mul(16)
        .wrapping_add(SIZE_STATS_OFFSET)
}

#[repr(C)]
pub struct AllocationTotals {
    allocated: u64,
    previous_peak: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_count_allocation(
    base: *mut u8,
    pool: u32,
    size: i32,
) -> AllocationTotals {
    let storage = RecordStorage(base);
    let record = pool.wrapping_add(size_record(size));
    let allocated = u64::from(storage.word(record, 0)) + 1;
    let live = storage.word(record, 12).wrapping_add(1);
    let previous_peak = storage.word(record, 8);
    let peak = (previous_peak as i32).max(live as i32) as u32;
    storage.store(record, 0, allocated as u32);
    storage.store(record, 12, live);
    storage.store(record, 8, peak);
    AllocationTotals {
        allocated,
        previous_peak,
    }
}

#[repr(C)]
pub struct ReleaseTotals {
    released: u64,
    live_after: u64,
    live_before: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_count_release(
    base: *mut u8,
    pool: u32,
    size: i32,
) -> ReleaseTotals {
    let storage = RecordStorage(base);
    let record = pool.wrapping_add(size_record(size));
    let live_before = storage.word(record, 12);
    let released = u64::from(storage.word(record, 4)) + 1;
    let live_after = u64::from(live_before).wrapping_sub(1);
    storage.store(record, 4, released as u32);
    storage.store(record, 12, live_after as u32);
    ReleaseTotals {
        released,
        live_after,
        live_before,
    }
}

#[repr(C)]
pub struct SizeClass {
    record: u64,
    index: u32,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_class_for_size(
    base: *mut u8,
    pool: u64,
    size: i32,
) -> SizeClass {
    let storage = RecordStorage(base);
    let mut record = pool.wrapping_add(u64::from(CLASS_OFFSET));
    let mut limit = 0;
    for index in 0..CLASS_COUNT {
        limit = storage.word(record as u32, 0);
        if size <= limit as i32 {
            return SizeClass {
                record,
                index,
                limit,
            };
        }
        record = record.wrapping_add(u64::from(CLASS_STRIDE));
    }
    SizeClass {
        record,
        index: CLASS_COUNT,
        limit,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_class_for_address(
    base: *mut u8,
    pool: u32,
    address: u32,
) -> u32 {
    let storage = RecordStorage(base);
    for index in 0..CLASS_COUNT {
        let record = pool.wrapping_add(CLASS_OFFSET + index * CLASS_STRIDE);
        let end = storage.word(record, 8);
        if address < end && address >= storage.word(record, 12) {
            return index;
        }
    }
    CLASS_COUNT
}

#[repr(C)]
pub struct AllocatedSlot {
    next: u64,
    address: u32,
    stride: u32,
    comparison_left: u32,
    comparison_right: u32,
    consumed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_take_pool_slot(base: *mut u8, record: u32) -> AllocatedSlot {
    let storage = RecordStorage(base);
    let free = storage.word(record, 20);
    if free != 0 {
        let next = storage.word(free, 0);
        let stride = storage.word(record, 0);
        storage.store(record, 20, next);
        return AllocatedSlot {
            next: u64::from(next),
            address: free,
            stride,
            comparison_left: free,
            comparison_right: 0,
            consumed: true,
        };
    }

    let end = storage.word(record, 8);
    let cursor = storage.word(record, 16);
    if cursor >= end {
        return AllocatedSlot {
            next: u64::from(end),
            address: 0,
            stride: 0,
            comparison_left: cursor,
            comparison_right: end,
            consumed: false,
        };
    }

    let stride = storage.word(record, 0);
    let next = u64::from(cursor) + u64::from(stride);
    storage.store(record, 16, next as u32);
    AllocatedSlot {
        next,
        address: cursor,
        stride,
        comparison_left: cursor,
        comparison_right: end,
        consumed: true,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_return_pool_slot(
    base: *mut u8,
    record: u32,
    address: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let head = storage.word(record, 20);
    storage.store(address, 0, head);
    storage.store(record, 20, address);
    head
}

#[repr(C)]
pub struct ExternalAllocation {
    slot: u64,
    count: u32,
    index: u32,
    inspected: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_external_allocation(
    base: *mut u8,
    table: u64,
    address: u32,
) -> ExternalAllocation {
    let storage = RecordStorage(base);
    let count = storage.word(table as u32, EXTERNAL_COUNT);
    let mut slot = table;
    let mut inspected = 0;
    let mut index = 0;
    while (index as i32) < count as i32 {
        inspected = storage.word(slot as u32, 0);
        if inspected == address {
            return ExternalAllocation {
                slot,
                count,
                index,
                inspected,
                found: true,
            };
        }
        index += 1;
        slot = slot.wrapping_add(u64::from(EXTERNAL_STRIDE));
    }
    ExternalAllocation {
        slot,
        count,
        index,
        inspected,
        found: false,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_remove_external_allocation(base: *mut u8, table: u32) -> u64 {
    let storage = RecordStorage(base);
    let count = u64::from(storage.word(table, EXTERNAL_COUNT)).wrapping_sub(1);
    storage.store(table, EXTERNAL_COUNT, count as u32);
    count
}

#[repr(C)]
pub struct ExternalAppend {
    count: u64,
    previous_count: u32,
    capacity: u32,
    last_word: u32,
    appended: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_external_allocation(
    base: *mut u8,
    table: u32,
    record: u32,
) -> ExternalAppend {
    let storage = RecordStorage(base);
    let count = storage.word(table, EXTERNAL_COUNT);
    let capacity = storage.word(table, EXTERNAL_CAPACITY);
    if count == capacity {
        return ExternalAppend {
            count: u64::from(count),
            previous_count: count,
            capacity,
            last_word: 0,
            appended: false,
        };
    }

    let slot = table.wrapping_add(count.wrapping_mul(EXTERNAL_STRIDE));
    let mut last_word = 0;
    for field in (0..EXTERNAL_STRIDE).step_by(4) {
        last_word = storage.word(record, field);
        storage.store(slot, field, last_word);
    }
    let current = u64::from(storage.word(table, EXTERNAL_COUNT)) + 1;
    storage.store(table, EXTERNAL_COUNT, current as u32);
    ExternalAppend {
        count: current,
        previous_count: count,
        capacity,
        last_word,
        appended: true,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_init_flag(base: *mut u8, address: u32) -> u32 {
    let storage = RecordStorage(base);
    let state = storage.word(address, 0);
    if state & 1 == 0 {
        storage.store(address, 0, state | 1);
    }
    state
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_pool_string(base: *mut u8, string: u32) {
    let storage = RecordStorage(base);
    storage
        .field(string, 6)
        .cast::<Halfword>()
        .write_volatile(Halfword(0));
    storage
        .field(string, 4)
        .cast::<Halfword>()
        .write_volatile(Halfword(0));
    storage.store(string, 0, 0);
}

#[repr(C)]
pub struct StringCapacity {
    available: u16,
    needs_growth: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_string_capacity(
    base: *mut u8,
    string: u32,
    length: i32,
) -> StringCapacity {
    let storage = RecordStorage(base);
    let available = u16::from_be(
        storage
            .field(string, 6)
            .cast::<Halfword>()
            .read_volatile()
            .0,
    );
    StringCapacity {
        available,
        needs_growth: i32::from(available) < length,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_measure_pool_string(base: *mut u8, source: u32) -> u32 {
    let storage = RecordStorage(base);
    let mut length = 0u32;
    while storage.byte(source, length) != 0 {
        length = length.wrapping_add(1);
    }
    length
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_pool_string_length(base: *mut u8, string: u32, length: u16) {
    RecordStorage(base)
        .field(string, 4)
        .cast::<Halfword>()
        .write_volatile(Halfword(length.to_be()));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_pool_string_buffer(
    base: *mut u8,
    string: u32,
    buffer: u32,
    length: u16,
) {
    let storage = RecordStorage(base);
    storage.store(string, 0, buffer);
    storage
        .field(string, 6)
        .cast::<Halfword>()
        .write_volatile(Halfword(length.to_be()));
    fable2_ui_set_pool_string_length(base, string, length);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_terminate_pool_string(
    base: *mut u8,
    string: u32,
    length: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let buffer = storage.word(string, 0);
    terminate_pool_buffer(storage, buffer, length);
    buffer
}

#[no_mangle]
pub extern "C" fn fable2_ui_child_pool_string(owner: u64) -> u64 {
    owner.wrapping_add(12)
}

#[repr(C)]
pub struct PoolStringSeparator {
    index: i32,
    address: u32,
    last: u8,
    scanned: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_last_separator(
    base: *mut u8,
    string: u32,
) -> PoolStringSeparator {
    let storage = RecordStorage(base);
    let length = fable2_ui_pool_string_length(base, string);
    let mut result = PoolStringSeparator {
        index: -1,
        address: 0,
        last: 0,
        scanned: length != 0,
    };
    if !result.scanned {
        return result;
    }
    result.address = storage.word(string, 0);
    (result.index, result.last) = scan_pool_string(storage, result.address, length, b'.');
    result
}

pub(crate) unsafe fn scan_pool_string(
    storage: RecordStorage,
    address: u32,
    length: u16,
    separator: u8,
) -> (i32, u8) {
    let mut last = 0;
    for index in (0..length).rev() {
        last = storage.byte(address, u32::from(index));
        if last == separator {
            return (i32::from(index), last);
        }
    }
    (-1, last)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_string_release_size(base: *mut u8, string: u32) -> u64 {
    let storage = RecordStorage(base);
    u64::from(storage.word(string, 4) as u16) + 1
}

#[repr(C)]
pub struct PoolStringRemoval {
    prefix: u64,
    new_length: u64,
    buffer: u64,
    original_length: u16,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_remove_prefix(
    base: *mut u8,
    string: u32,
    prefix: u64,
    requested: u64,
) -> PoolStringRemoval {
    let storage = RecordStorage(base);
    let original_length = pool_string_length(storage, string);
    let prefix = if prefix as i32 > i32::from(original_length) {
        u64::from(original_length)
    } else {
        prefix
    };
    let new_length = if requested as i32 == -1 {
        u64::from(original_length).wrapping_sub(prefix)
    } else {
        requested
    };
    fable2_ui_set_pool_string_length(base, string, new_length as u16);
    PoolStringRemoval {
        prefix,
        new_length,
        buffer: u64::from(storage.word(string, 0)),
        original_length,
    }
}

#[repr(C)]
pub struct PoolLowerResult {
    index: u32,
    length: u16,
    buffer: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_lower_pool_string(
    base: *mut u8,
    string: u32,
    call: *mut c_void,
    lower: unsafe extern "C" fn(*mut c_void, u32, u32, u16, u8, *mut u8) -> bool,
) -> PoolLowerResult {
    let storage = RecordStorage(base);
    let mut result = PoolLowerResult {
        index: 0,
        length: pool_string_length(storage, string),
        buffer: 0,
    };
    while result.index < u32::from(result.length) {
        let buffer = storage.word(string, 0);
        let byte = storage.byte(buffer, result.index);
        let mut lowered = 0;
        if !lower(
            call,
            result.index,
            buffer,
            result.length,
            byte,
            &mut lowered,
        ) {
            break;
        }
        result.buffer = storage.word(string, 0);
        storage
            .field(result.buffer, result.index)
            .write_volatile(lowered);
        result.index += 1;
        result.length = pool_string_length(storage, string);
    }
    result
}

#[repr(C)]
pub struct PoolStringAppend {
    required: u64,
    length: u16,
    capacity: u16,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_pool_append(
    base: *mut u8,
    string: u32,
    extra: u64,
) -> PoolStringAppend {
    let storage = RecordStorage(base);
    let length = pool_string_length(storage, string);
    let capacity = read_pool_string_halfword(storage, string, 6);
    PoolStringAppend {
        required: u64::from(length).wrapping_add(extra),
        length,
        capacity,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_pool_append_buffer(
    base: *mut u8,
    string: u32,
    buffer: u32,
    length: u16,
    capacity: u16,
) {
    let storage = RecordStorage(base);
    fable2_ui_set_pool_string_length(base, string, length);
    storage.store(string, 0, buffer);
    storage
        .field(string, 6)
        .cast::<Halfword>()
        .write_volatile(Halfword(capacity.to_be()));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_pool_append(
    base: *mut u8,
    string: u32,
    length: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let buffer = storage.word(string, 0);
    fable2_ui_set_pool_string_length(base, string, length as u16);
    terminate_pool_buffer(storage, buffer, length);
    buffer
}

unsafe fn terminate_pool_buffer(storage: RecordStorage, buffer: u32, length: u32) {
    storage.field(buffer, length).write_volatile(0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_terminate_pool_buffer(base: *mut u8, buffer: u32, length: u32) {
    terminate_pool_buffer(RecordStorage(base), buffer, length);
}

unsafe fn read_pool_string_halfword(storage: RecordStorage, address: u32, field: u32) -> u16 {
    u16::from_be(
        storage
            .field(address, field)
            .cast::<Halfword>()
            .read_volatile()
            .0,
    )
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_string_length(base: *mut u8, string: u32) -> u16 {
    pool_string_length(RecordStorage(base), string)
}

unsafe fn pool_string_length(storage: RecordStorage, string: u32) -> u16 {
    read_pool_string_halfword(storage, string, 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_pool_string_source(
    base: *mut u8,
    destination: u32,
    source: u32,
    empty: u64,
) -> PoolStringData {
    fable2_ui_init_pool_string(base, destination, false);
    let storage = RecordStorage(base);
    let length = pool_string_length(storage, source);
    let buffer = if length == 0 {
        0
    } else {
        storage.word(source, 0)
    };
    pool_string_data(buffer, length, empty)
}

#[no_mangle]
pub extern "C" fn fable2_ui_pool_copy_size(old_size: u64, new_size: u64) -> u64 {
    if (old_size as i32) < (new_size as i32) {
        old_size
    } else {
        new_size
    }
}

#[repr(C)]
pub struct BufferGrowth {
    old_capacity: u32,
    bytes: u32,
    needs_growth: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_buffer_growth(
    base: *mut u8,
    object: u32,
    count: i32,
    stride: u32,
) -> BufferGrowth {
    let storage = RecordStorage(base);
    let old_capacity = storage.word(object, 36);
    BufferGrowth {
        old_capacity,
        bytes: (count as u32).wrapping_mul(stride),
        needs_growth: count > old_capacity as i32,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_named_buffer_release(
    base: *mut u8,
    owner: u32,
) -> BufferRegion {
    let storage = RecordStorage(base);
    storage.store(owner, 0, 0x8210_0000 - 13172);
    let count = storage.word(owner, 12);
    BufferRegion {
        address: storage.word(owner, 4),
        count,
        bytes: count.wrapping_mul(8),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_widget_vtable(base: *mut u8, owner: u32, vtable: u32) {
    RecordStorage(base).store(owner, 0, vtable);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_released_pool_buffer(base: *mut u8, owner: u32) {
    let storage = RecordStorage(base);
    storage.store(owner, 36, 0);
    storage.store(owner, 32, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_pool_widget_base(base: *mut u8, owner: u64) -> u64 {
    let branch = if owner as u32 == 0 {
        0
    } else {
        owner.wrapping_add(76)
    };
    RecordStorage(base).store(branch as u32, 0, 0x8210_0000 - 10616);
    branch
}

#[repr(C)]
pub struct PoolWidgetStorage {
    buffer: u32,
    count: u32,
    prefix: u32,
    scaled_prefix: u64,
    groups: u64,
    group_bytes: u64,
    total: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_widget_storage(
    base: *mut u8,
    owner: u32,
) -> PoolWidgetStorage {
    let storage = RecordStorage(base);
    storage.store(owner, 0, 0x8200_0000 + 26080);
    storage.store(owner, 76, 0x8200_0000 + 12488);
    let prefix = storage.word(owner, 88).wrapping_mul(4);
    let count = storage.word(owner, 92);
    let buffer = storage.word(owner, 8);
    let groups = u64::from(prefix) + u64::from(storage.word(owner, 96));
    let scaled_prefix = u64::from((groups as u32).wrapping_mul(8));
    let group_bytes = u64::from(count) * 68;
    PoolWidgetStorage {
        buffer,
        count,
        prefix,
        scaled_prefix,
        groups,
        group_bytes,
        total: scaled_prefix + group_bytes,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_widget_release_links(
    base: *mut u8,
    owner: u32,
    call: *mut c_void,
    release: unsafe extern "C" fn(*mut c_void, u32, u32, u32) -> bool,
    advance: unsafe extern "C" fn(*mut c_void, u32),
) {
    let storage = RecordStorage(base);
    let mut block = storage.word(owner, 72);
    while block != 0 {
        let next = storage.word(block, 0);
        let bytes = storage.word(block, 4);
        if !release(call, block, next, bytes) {
            break;
        }
        storage.store(owner, 72, next);
        advance(call, next);
        if next == 0 {
            break;
        }
        block = storage.word(owner, 72);
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_pool_widget_from_member(member: u64) -> u64 {
    member.wrapping_sub(76)
}

#[repr(C)]
pub struct PoolResizeDiagnostic {
    name: u64,
    description: u64,
    line: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_pool_resize_diagnostic() -> PoolResizeDiagnostic {
    PoolResizeDiagnostic {
        name: (-2_112_946_176_i64 - 6812) as u64,
        description: (-2_112_880_640_i64 - 10856) as u64,
        line: 848,
    }
}

#[repr(C)]
pub struct BufferRegion {
    address: u32,
    count: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_buffer_region(
    base: *mut u8,
    object: u32,
    count_offset: u32,
    stride: u32,
) -> BufferRegion {
    let storage = RecordStorage(base);
    let count = storage.word(object, count_offset);
    let address = storage.word(object, 32);
    BufferRegion {
        address,
        count,
        bytes: count.wrapping_mul(stride),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_pool_buffer(
    base: *mut u8,
    object: u32,
    buffer: u32,
    capacity: u32,
) {
    let storage = RecordStorage(base);
    storage.store(object, 32, buffer);
    storage.store(object, 36, capacity);
}

#[repr(C)]
pub struct PoolStringData {
    source: u64,
    length: u16,
    empty_source: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_string_data(
    base: *mut u8,
    string: u32,
    empty: u64,
) -> PoolStringData {
    let storage = RecordStorage(base);
    let buffer = storage.word(string, 0);
    pool_string_data(buffer, pool_string_length(storage, string), empty)
}

fn pool_string_data(buffer: u32, length: u16, empty: u64) -> PoolStringData {
    PoolStringData {
        source: if buffer == 0 {
            empty
        } else {
            u64::from(buffer)
        },
        length,
        empty_source: buffer == 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_pool_string(
    base: *mut u8,
    string: u32,
    capacity_first: bool,
) {
    let storage = RecordStorage(base);
    storage.store(string, 0, 0);
    let offsets = if capacity_first { [6, 4] } else { [4, 6] };
    for offset in offsets {
        storage
            .field(string, offset)
            .cast::<Halfword>()
            .write_volatile(Halfword(0));
    }
}

#[repr(C)]
pub struct PoolAllocation {
    address: u64,
    bytes: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pool_array_header(
    base: *mut u8,
    element: u64,
) -> PoolAllocation {
    let storage = RecordStorage(base);
    let address = element.wrapping_sub(16);
    PoolAllocation {
        address,
        bytes: u64::from(storage.word(address as u32, 4)),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_ui_buffer(base: *mut u8, owner: u32) {
    let storage = RecordStorage(base);
    for offset in [40, 44, 48] {
        storage.store(owner, offset, 0);
    }
    storage.field(owner, 52).write_volatile(0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_ui_buffer_release(
    base: *mut u8,
    buffer: u32,
    stride: u32,
    clear_length: bool,
) -> BufferRegion {
    let storage = RecordStorage(base);
    if clear_length {
        storage.store(buffer, 8, 0);
    }
    let count = storage.word(buffer, 4);
    let address = storage.word(buffer, 0);
    BufferRegion {
        address,
        count,
        bytes: count.wrapping_mul(stride),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_ui_buffer_release(base: *mut u8, buffer: u32) {
    let storage = RecordStorage(base);
    storage.store(buffer, 4, 0);
    storage.store(buffer, 0, 0);
}

#[repr(C)]
pub struct WidgetTableRange {
    address: u32,
    count: u32,
    doubled: u32,
    bytes: u32,
    end: u64,
}

fn widget_table_range(address: u32, count: u32, records_per_item: u32) -> WidgetTableRange {
    let bytes = count.wrapping_mul(records_per_item).wrapping_mul(4);
    WidgetTableRange {
        address,
        count,
        doubled: count.wrapping_mul(2),
        bytes,
        end: u64::from(address) + u64::from(bytes),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_range(
    base: *mut u8,
    owner: u32,
) -> WidgetTableRange {
    let storage = RecordStorage(base);
    widget_table_range(storage.word(owner, 36), storage.word(owner, 44), 1)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_widget_table_release(
    base: *mut u8,
    owner: u32,
    release_vtable: u32,
) -> WidgetTableRange {
    let storage = RecordStorage(base);
    let address = storage.word(owner, 36);
    storage.store(owner, 0, release_vtable);
    widget_table_range(address, storage.word(owner, 44), 1)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_columns(
    base: *mut u8,
    table: u32,
) -> WidgetTableRange {
    let storage = RecordStorage(base);
    let count = storage.word(table, 56);
    widget_table_range(storage.word(table, 48), count, 3)
}

#[repr(C)]
pub struct WidgetTableCell {
    stride: u32,
    records: u32,
    scaled_row: i64,
    index: u64,
    offset: u32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_table_cell(
    base: *mut u8,
    table: u32,
    row: i32,
    column: u64,
) -> WidgetTableCell {
    let storage = RecordStorage(base);
    let stride = storage.word(table, 56);
    let records = storage.word(table, 96);
    let scaled_row = i64::from(stride as i32) * i64::from(row);
    let index = (scaled_row as u64).wrapping_add(column);
    let offset = (index as u32).wrapping_mul(4);
    let value = storage.word(records, offset);
    WidgetTableCell {
        stride,
        records,
        scaled_row,
        index,
        offset,
        value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_widget_table_owner_release(
    base: *mut u8,
    owner: u32,
    release_vtable: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let child = storage.word(owner, 584);
    storage.store(owner, 0, release_vtable);
    child
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_widget_table_owner_release(
    base: *mut u8,
    owner: u32,
    child_vtable: u32,
    owner_vtable: u32,
) {
    let storage = RecordStorage(base);
    storage.store(owner, 8, child_vtable);
    storage.store(owner, 0, owner_vtable);
}

#[repr(C)]
#[expect(
    dead_code,
    reason = "The guest adapters supply the layout discriminants"
)]
pub enum CompositeLayout {
    FourByteRecords,
    QuadAndTriangleRecords,
    IndexedRecords,
    LargeAndSmallRecords,
}

#[repr(C)]
pub struct CompositeAllocation {
    bytes: u64,
    address: u32,
    first: u32,
    second: u32,
    third: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_composite_allocation(
    base: *mut u8,
    object: u32,
    layout: CompositeLayout,
) -> CompositeAllocation {
    let storage = RecordStorage(base);
    let word = |offset| storage.word(object, offset);
    let (address, first, second, third, bytes) = match layout {
        CompositeLayout::FourByteRecords => {
            let first = word(16);
            let second = word(20);
            let bytes = first.wrapping_mul(2).wrapping_add(second).wrapping_mul(4);
            (word(4), first, second, 0, u64::from(bytes))
        }
        CompositeLayout::QuadAndTriangleRecords => {
            let first = word(32);
            let second = word(28);
            let bytes = u64::from(first.wrapping_mul(24)) + u64::from(second.wrapping_mul(16));
            (word(8), first, second, 0, bytes)
        }
        CompositeLayout::IndexedRecords => {
            let first = word(44);
            let second = word(40);
            let third = word(36);
            let bytes = first
                .wrapping_mul(3)
                .wrapping_add(second)
                .wrapping_add(third)
                .wrapping_mul(8);
            (word(8), first, second, third, u64::from(bytes))
        }
        CompositeLayout::LargeAndSmallRecords => {
            let first = word(4);
            let second = word(12);
            let bytes = u64::from(first.wrapping_mul(12)) + u64::from(second.wrapping_mul(256));
            (word(20), first, second, 0, bytes)
        }
    };
    CompositeAllocation {
        bytes,
        address,
        first,
        second,
        third,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_pool_chain(
    base: *mut u8,
    head: u32,
    context: *mut std::ffi::c_void,
    release: unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32, u32) -> bool,
) {
    let storage = RecordStorage(base);
    let mut node = storage.word(head, 0);
    while node != 0 {
        let next = storage.word(node, 0);
        let bytes = storage.word(node, 4);
        if !release(context, node, next, bytes) {
            return;
        }
        storage.store(head, 0, next);
        node = next;
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_pool_bank(
    base: *mut u8,
    owner: u32,
    context: *mut std::ffi::c_void,
    release: unsafe extern "C" fn(*mut std::ffi::c_void, u32, BufferRegion) -> bool,
) {
    for group in (0..8u32).rev() {
        let first = owner.wrapping_add(group * 204 + 188);
        for member in 0..4u32 {
            let buffer = first.wrapping_sub(48 * member);
            let region = fable2_ui_begin_ui_buffer_release(base, buffer, 4, true);
            if !release(context, member, region) {
                return;
            }
            fable2_ui_finish_ui_buffer_release(base, buffer);
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_pool_buffer_length(base: *mut u8, object: u32, length: u32) {
    RecordStorage(base).store(object, 40, length);
}
