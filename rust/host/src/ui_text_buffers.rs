//! Text chunk ownership, cursor advancement, and buffer capacity.

use crate::ui_properties::fable2_ui_index_in_range;
use crate::ui_records::RecordStorage;
use crate::ui_text_elements::{chunk_span, ChunkSpan};

const NODE_OFFSET: u32 = 20;
const NODE_SIZE: u32 = 24;
const PENDING: u32 = 96;
const PROGRESS: u32 = 104;
const NODE_COUNT: u32 = 112;
const PAGE_CURSOR: u32 = 116;
const PAGE_USED: u32 = 120;

#[repr(C)]
pub struct EventUse {
    original_pending: u64,
    remaining_after_prefix: u64,
    remaining_after_event: u64,
    pending_after_prefix: u64,
    pending_after_event: u64,
    suffix: u32,
    signed_suffix: i32,
    remaining: u32,
    discard: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_consume_event(
    base: *mut u8,
    element: u32,
    node: u32,
    event: u32,
) -> EventUse {
    let memory = RecordStorage(base);
    let prefix = memory.word(event, 28);
    let start = memory.word(node, NODE_OFFSET);
    let remaining = memory.word(node, NODE_SIZE);
    let consumed = u64::from(start) + u64::from(prefix);
    memory.store(node, NODE_OFFSET, consumed as u32);
    let suffix = u64::from(memory.word(event, 32));
    memory.store(node, NODE_OFFSET, consumed.wrapping_add(suffix) as u32);
    let prefix = u64::from(memory.word(event, 28));
    let remaining_after_prefix = u64::from(remaining).wrapping_sub(prefix);
    memory.store(node, NODE_SIZE, remaining_after_prefix as u32);
    let suffix = memory.word(event, 32);
    let remaining_after_event = remaining_after_prefix.wrapping_sub(u64::from(suffix));
    memory.store(node, NODE_SIZE, remaining_after_event as u32);
    let original_pending = memory.wide(element, PENDING);
    let prefix = u64::from(memory.word(event, 28));
    let used = u64::from(memory.word(element, PAGE_USED)) + prefix;
    memory.store(element, PAGE_USED, used as u32);
    let pending_after_prefix = original_pending.wrapping_sub(u64::from(memory.word(event, 28)));
    memory.store_wide(element, PENDING, pending_after_prefix);
    let signed_suffix = memory.word(event, 32) as i32;
    let pending_after_event = pending_after_prefix.wrapping_sub(i64::from(signed_suffix) as u64);
    memory.store_wide(element, PENDING, pending_after_event);
    let remaining = memory.word(node, NODE_SIZE);
    let discard = if remaining == 0 {
        0
    } else {
        memory.word(event, 24)
    };
    EventUse {
        original_pending,
        remaining_after_prefix,
        remaining_after_event,
        pending_after_prefix,
        pending_after_event,
        suffix,
        signed_suffix,
        remaining,
        discard,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_drop_pending(
    base: *mut u8,
    element: u32,
    pending: u64,
    remaining: u32,
) -> u64 {
    let pending = pending.wrapping_sub(u64::from(remaining));
    RecordStorage(base).store_wide(element, PENDING, pending);
    pending
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_count(
    base: *mut u8,
    element: u32,
    append: bool,
) -> u64 {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(element, NODE_COUNT));
    let count = if append {
        count + 1
    } else {
        count.wrapping_sub(1)
    };
    memory.store(element, NODE_COUNT, count as u32);
    count
}

#[repr(C)]
pub struct Progress {
    previous: u64,
    current: u64,
    size: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_progress(base: *mut u8, element: u32) -> Progress {
    let memory = RecordStorage(base);
    let previous = memory.wide(element, PROGRESS);
    let size = memory.word(element, PAGE_USED);
    let current = previous.wrapping_add(u64::from(size));
    memory.store_wide(element, PROGRESS, current);
    Progress {
        previous,
        current,
        size,
    }
}

#[repr(C)]
pub struct PageWrap {
    advanced: u64,
    quotient: u32,
    previous: u32,
    consumed_span: i64,
    index: u64,
}

unsafe fn page_wrap(memory: RecordStorage, element: u32, stride: u32, reset: bool) -> PageWrap {
    let previous = memory.word(element, PAGE_CURSOR);
    if reset {
        memory.store(element, PAGE_USED, 0);
    }
    let advanced = u64::from(previous) + 1;
    let quotient = (advanced as u32).checked_div(stride).unwrap_or(0);
    let consumed_span = i64::from(quotient as i32) * i64::from(stride as i32);
    PageWrap {
        advanced,
        quotient,
        previous,
        consumed_span,
        index: advanced.wrapping_sub(consumed_span as u64),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_advance_page(
    base: *mut u8,
    element: u32,
    stride: u32,
) -> PageWrap {
    let memory = RecordStorage(base);
    let result = page_wrap(memory, element, stride, true);
    memory.store(element, PAGE_CURSOR, result.index as u32);
    result
}

#[repr(C)]
pub struct DiscardPlan {
    visible_span: u64,
    total: u64,
    stride: i64,
    count: u32,
    first: u32,
    end: u32,
    width: u32,
    head: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_discard_plan(
    base: *mut u8,
    element: u32,
    snapshot: u32,
    descriptor: u32,
) -> DiscardPlan {
    let memory = RecordStorage(base);
    let count = memory.word(element, 136);
    let end = memory.word(snapshot, 28);
    let first = memory.word(snapshot, 24);
    let width = memory.word(descriptor, 16);
    let visible_span = u64::from(end).wrapping_sub(u64::from(first));
    let head = memory.word(element, 32);
    let stride = i64::from(width as i32) * i64::from(count as i32);
    let total = (stride as u64).wrapping_add(visible_span);
    DiscardPlan {
        visible_span,
        total,
        stride,
        count,
        first,
        end,
        width,
        head,
    }
}

#[repr(C)]
pub struct DiscardUse {
    available: u32,
    wanted: u64,
    advanced: u64,
    used: u64,
    left: u64,
    offset: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_discard_use(
    base: *mut u8,
    node: u32,
    discarded: u64,
    limit: u32,
) -> DiscardUse {
    let memory = RecordStorage(base);
    let available = memory.word(node, NODE_SIZE);
    let wanted = u64::from(limit).wrapping_sub(discarded);
    let used = if wanted as u32 > available {
        u64::from(available)
    } else {
        wanted
    };
    let offset = u64::from(memory.word(node, NODE_OFFSET)).wrapping_add(used);
    let left = u64::from(available).wrapping_sub(used);
    let advanced = discarded.wrapping_add(used);
    memory.store(node, NODE_SIZE, left as u32);
    memory.store(node, NODE_OFFSET, offset as u32);
    DiscardUse {
        available,
        wanted,
        advanced,
        used,
        left,
        offset,
    }
}

#[repr(C)]
pub struct DiscardFinish {
    page: PageWrap,
    previous_progress: u64,
    progress: u64,
    previous_pending: u64,
    pending: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_discard_finish(
    base: *mut u8,
    element: u32,
    discarded: u32,
    stride: u32,
) -> DiscardFinish {
    let memory = RecordStorage(base);
    let page = page_wrap(memory, element, stride, false);
    let previous_progress = memory.wide(element, PROGRESS);
    let previous_pending = memory.wide(element, PENDING);
    let progress = previous_progress.wrapping_add(u64::from(discarded));
    let pending = previous_pending.wrapping_sub(u64::from(discarded));
    memory.store_wide(element, PROGRESS, progress);
    memory.store_wide(element, PENDING, pending);
    memory.store(element, PAGE_CURSOR, page.index as u32);
    DiscardFinish {
        page,
        previous_progress,
        progress,
        previous_pending,
        pending,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_initialize_node(
    base: *mut u8,
    node: u32,
    offset: u32,
    length: u32,
) {
    let memory = RecordStorage(base);
    if node != 0 {
        for field in [0, 4, 8, 12, 16] {
            memory.store(node, field, 0);
        }
    }
    memory.store(node, NODE_OFFSET, offset);
    memory.store(node, NODE_SIZE, length);
}

#[repr(C)]
pub struct PendingAppend {
    previous: u64,
    pending: u64,
    count: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_append_pending(
    base: *mut u8,
    element: u32,
    length: u32,
) -> PendingAppend {
    let memory = RecordStorage(base);
    let count = u64::from(memory.word(element, NODE_COUNT)) + 1;
    let previous = memory.wide(element, PENDING);
    let pending = previous.wrapping_add(u64::from(length));
    memory.store(element, NODE_COUNT, count as u32);
    memory.store_wide(element, PENDING, pending);
    PendingAppend {
        previous,
        pending,
        count,
    }
}

#[repr(C)]
pub struct Growth {
    room: u64,
    end: u64,
    needs_more: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_grow(
    base: *mut u8,
    buffer: u32,
    increment: u64,
) -> Growth {
    let memory = RecordStorage(base);
    let size = u64::from(memory.word(buffer, 72));
    let room = u64::from(memory.word(buffer, 64)).wrapping_sub(size);
    let needs_more = (room as u32) < increment as u32;
    let used = if needs_more { room } else { increment };
    let end = size.wrapping_add(used);
    memory.store(buffer, 72, end as u32);
    let overflow = increment.wrapping_sub(used);
    let extra = u64::from(memory.word(buffer, 68)).wrapping_add(overflow);
    memory.store(buffer, 68, extra as u32);
    Growth {
        room,
        end,
        needs_more,
    }
}

#[repr(C)]
pub struct PoolEntry {
    pool: u32,
    address: u32,
    length: u32,
    read_length: bool,
    contained: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_pool_entry(
    base: *mut u8,
    buffer: u32,
    entry: u32,
) -> PoolEntry {
    let memory = RecordStorage(base);
    let pool = memory.word(buffer, 48);
    let address = memory.word(entry, 0);
    let start = memory.word(pool, 12);
    let read_length = address >= start;
    let length = if read_length { memory.word(pool, 4) } else { 0 };
    PoolEntry {
        pool,
        address,
        length,
        read_length,
        contained: fable2_ui_index_in_range(address, start, length),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_clear_pair(base: *mut u8, pair: u32, reverse: bool) {
    let memory = RecordStorage(base);
    let offset = if reverse { 4 } else { 0 };
    memory.store(pair, offset, 0);
    memory.store(pair, 4 - offset, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_clear_array(base: *mut u8, array: u32) {
    let memory = RecordStorage(base);
    for offset in [8, 12, 4] {
        memory.store(array, offset, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_array_range(
    base: *mut u8,
    array: u32,
    capacity: bool,
) -> ChunkSpan {
    let memory = RecordStorage(base);
    let start = memory.word(array, 4);
    let end = if start != 0 || !capacity {
        memory.word(array, if capacity { 12 } else { 8 })
    } else {
        0
    };
    chunk_span(start, end)
}

#[repr(C)]
pub struct ArrayBounds {
    end: u64,
    used_end: u64,
    used_bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_install_array(
    base: *mut u8,
    array: u32,
    allocation: u64,
    capacity: u32,
    used: u32,
) -> ArrayBounds {
    let memory = RecordStorage(base);
    let capacity = capacity.wrapping_mul(4);
    let used_bytes = used.wrapping_mul(4);
    memory.store(array, 4, allocation as u32);
    let end = allocation.wrapping_add(u64::from(capacity));
    let used_end = allocation.wrapping_add(u64::from(used_bytes));
    memory.store(array, 12, end as u32);
    memory.store(array, 8, used_end as u32);
    ArrayBounds {
        end,
        used_end,
        used_bytes,
    }
}

#[repr(C)]
pub struct PruneRange {
    low: u32,
    high: u32,
    difference: u64,
    leading_zeroes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_prune_range(
    base: *mut u8,
    stack: u32,
) -> PruneRange {
    let memory = RecordStorage(base);
    let high = memory.word(stack, 124);
    let low = memory.word(stack, 120);
    let difference = u64::from(low).wrapping_sub(u64::from(high));
    PruneRange {
        low,
        high,
        difference,
        leading_zeroes: (difference as u32).leading_zeros(),
    }
}

#[repr(C)]
pub struct AssignedInterface {
    owner: u32,
    interface: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_buffer_assign_interface(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> AssignedInterface {
    let memory = RecordStorage(base);
    let interface = memory.word(source, 4);
    memory.store(destination, 4, interface);
    let owner = memory.word(source, 0);
    memory.store(destination, 0, owner);
    AssignedInterface { owner, interface }
}
