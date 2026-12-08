//! Per-element text state, layout ranges, and renderer callback data.

use crate::ui_properties::{fable2_ui_change_counter, FieldChange};
use crate::ui_records::{fable2_ui_expand_float, RecordStorage};

const DRAW_THRESHOLD: u32 = 0x8209_90b4;

#[repr(C)]
pub struct ChunkSpan {
    start: u32,
    end: u32,
    difference: u64,
    chunks: i32,
    carry: bool,
}

pub(crate) fn chunk_span(start: u32, end: u32) -> ChunkSpan {
    let difference = u64::from(end).wrapping_sub(u64::from(start));
    let delta = difference as i32;
    ChunkSpan {
        start,
        end,
        difference,
        chunks: delta >> 2,
        carry: delta < 0 && delta & 3 != 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_chunks(base: *mut u8, element: u32) -> ChunkSpan {
    let memory = RecordStorage(base);
    let start = memory.word(element, 44);
    chunk_span(
        start,
        if start != 0 {
            memory.word(element, 48)
        } else {
            0
        },
    )
}

#[repr(C)]
pub struct SpanSize {
    bytes: i64,
    stride: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_span_size(
    base: *mut u8,
    descriptor: u32,
    count: i32,
) -> SpanSize {
    let stride = RecordStorage(base).word(descriptor, 16);
    SpanSize {
        bytes: i64::from(stride as i32) * i64::from(count),
        stride,
    }
}

#[repr(C)]
pub struct StateCheck {
    observed: u64,
    expected: u64,
    pending: u64,
    flag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_check_state(
    base: *mut u8,
    element: u32,
    snapshot: u32,
) -> StateCheck {
    let memory = RecordStorage(base);
    let flag = u32::from(memory.byte(element, 157));
    let pending = if flag != 0 {
        memory.wide(element, 96)
    } else {
        0
    };
    let compare = flag != 0 && pending == 0;
    let expected = if compare {
        memory.wide(element, 104) >> 1
    } else {
        0
    };
    let observed = if compare { memory.wide(snapshot, 0) } else { 0 };
    StateCheck {
        observed,
        expected,
        pending,
        flag,
    }
}

#[repr(C)]
pub struct LayoutSpan {
    width: u64,
    total: u64,
    low: u32,
    high: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_layout_span(
    base: *mut u8,
    snapshot: u32,
    bytes: u64,
) -> LayoutSpan {
    let memory = RecordStorage(base);
    let high = memory.word(snapshot, 28);
    let low = memory.word(snapshot, 24);
    let width = u64::from(high).wrapping_sub(u64::from(low));
    LayoutSpan {
        width,
        total: width.wrapping_add(bytes),
        low,
        high,
    }
}

#[repr(C)]
pub struct PageOffset {
    chunks: ChunkSpan,
    bytes_before_page: i64,
    relative: u64,
    stride: u32,
    page: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_page(
    base: *mut u8,
    element: u32,
    descriptor: u32,
) -> PageOffset {
    let memory = RecordStorage(base);
    let offset = memory.word(element, 116);
    let stride = memory.word(descriptor, 16);
    let chunks = fable2_ui_text_element_chunks(base, element);
    let page = offset.checked_div(stride).unwrap_or(0);
    let bytes_before_page = i64::from(page as i32) * i64::from(stride as i32);
    let relative = u64::from(offset).wrapping_sub(bytes_before_page as u64);
    PageOffset {
        chunks,
        bytes_before_page,
        relative,
        stride,
        page,
    }
}

#[repr(C)]
pub struct DrawRegion {
    address: u64,
    length: u64,
    requested: u64,
    row_offset: i64,
    byte_index: u32,
    begin: u32,
    end: u32,
    page_base: u32,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_region(
    base: *mut u8,
    element: u32,
    layout: u32,
    table: u32,
    page: u32,
    relative: u32,
) -> DrawRegion {
    let memory = RecordStorage(base);
    let byte_index = page.wrapping_mul(4);
    let end = memory.word(element, 124);
    let begin = memory.word(element, 120);
    let limit = memory.word(layout, 24);
    let row_offset = i64::from(end as i32) * i64::from(relative as i32);
    let page_base = memory.word(table, byte_index);
    let requested = u64::from(end).wrapping_sub(u64::from(begin));
    let length = if requested as u32 > limit {
        u64::from(limit)
    } else {
        requested
    };
    let address = u64::from(page_base).wrapping_add(row_offset as u64);
    DrawRegion {
        address,
        length,
        requested,
        row_offset,
        byte_index,
        begin,
        end,
        page_base,
        limit,
    }
}

#[repr(C)]
pub struct DrawRecord {
    layout_offset: u32,
    start: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_write_region(
    base: *mut u8,
    element: u32,
    layout: u32,
    address: u32,
    length: u32,
) -> DrawRecord {
    let memory = RecordStorage(base);
    let layout_offset = memory.word(layout, 20);
    let start = memory.word(element, 120);
    memory.store(element, 72, address);
    memory.store(element, 80, length);
    memory.store(element, 68, layout_offset);
    memory.store(element, 76, start);
    DrawRecord {
        layout_offset,
        start,
    }
}

#[repr(C)]
pub struct DrawTimer {
    value: f64,
    threshold: f64,
    elapsed: u32,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_draw_timer(
    base: *mut u8,
    element: u32,
    sample: u32,
    step: u32,
) -> DrawTimer {
    let memory = RecordStorage(base);
    let value = fable2_ui_expand_float(memory.word(sample, 0));
    let threshold = fable2_ui_expand_float(memory.word(DRAW_THRESHOLD, 0));
    let (active, inactive, limit) = if value < threshold {
        (144, 148, 3000)
    } else {
        (148, 144, 100)
    };
    let elapsed = memory.word(element, active).wrapping_add(step);
    memory.store(element, active, elapsed);
    if elapsed > limit {
        memory.store(element, active, limit + 1);
    }
    memory.store(element, inactive, 0);
    DrawTimer {
        value,
        threshold,
        elapsed,
        limit,
    }
}

#[repr(C)]
pub struct Snapshot {
    pending: u64,
    progress: u64,
    items: u32,
    flag: u32,
    interface: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_snapshot(
    base: *mut u8,
    element: u32,
    output: u32,
) -> Snapshot {
    let memory = RecordStorage(base);
    let items = memory.word(element, 112);
    memory.store(output, 0, items);
    let flag = memory.byte(element, 157);
    memory.field(output, 4).write_volatile(flag);
    let pending = memory.wide(element, 96);
    memory.store_wide(output, 8, pending);
    let progress = memory.wide(element, 104);
    memory.store_wide(output, 16, progress);
    let interface = memory.word(element, 16);
    Snapshot {
        pending,
        progress,
        items,
        flag: u32::from(flag),
        interface,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_finish_snapshot(
    base: *mut u8,
    output: u32,
    source: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let position = memory.wide(source, 0);
    memory.store_wide(output, 24, position);
    position
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_release(base: *mut u8, object: u32) -> FieldChange {
    let memory = RecordStorage(base);
    fable2_ui_change_counter(memory.field(object, 8), -1)
}

#[repr(C)]
pub struct ElementBound {
    candidate: u32,
    pub(crate) leaf: u32,
    pub(crate) query: u32,
    pub(crate) key: u32,
    pub(crate) order: u32,
    sentinel: u8,
    pub(crate) searched: bool,
    pub(crate) read_order: bool,
    pub(crate) carry: bool,
}

pub(crate) struct ElementWalk {
    pub(crate) bound: ElementBound,
    pub(crate) last: u32,
    pub(crate) went_left: bool,
}

#[repr(C)]
pub struct ElementComparison {
    pub(crate) order: u32,
    pub(crate) read_order: bool,
    pub(crate) carry: bool,
}

pub(crate) unsafe fn compare_elements(
    memory: RecordStorage,
    lhs: u32,
    lhs_key: u32,
    rhs: u32,
    rhs_key: u32,
) -> ElementComparison {
    let read_order = lhs_key != rhs_key;
    let order = if read_order { memory.word(lhs, 152) } else { 0 };
    let carry = match order {
        2 => lhs_key >= rhs_key,
        1 => rhs_key >= lhs_key,
        _ => lhs >= rhs,
    };
    ElementComparison {
        order,
        read_order,
        carry,
    }
}

pub(crate) unsafe fn walk_elements(
    memory: RecordStorage,
    tree: u32,
    input: u32,
    upper: bool,
) -> ElementWalk {
    let mut candidate = memory.word(tree, 4);
    let mut last = candidate;
    let mut node = memory.word(candidate, 4);
    let mut sentinel = memory.byte(node, 17);
    let searched = sentinel == 0;
    let mut went_left = true;
    let mut result = ElementBound {
        candidate,
        leaf: node,
        query: 0,
        key: 0,
        order: 0,
        sentinel,
        searched,
        read_order: false,
        carry: false,
    };
    if searched {
        let query = memory.word(input, 0);
        let key = memory.word(query, 140);
        while sentinel == 0 {
            last = node;
            let value = memory.word(node, 12);
            let node_key = memory.word(value, 140);
            let comparison = if upper {
                compare_elements(memory, query, key, value, node_key)
            } else {
                compare_elements(memory, value, node_key, query, key)
            };
            if comparison.read_order {
                result.order = comparison.order;
                result.read_order = true;
            }
            result.carry = comparison.carry;
            went_left = result.carry != upper;
            if went_left {
                candidate = node;
            }
            node = memory.word(node, if went_left { 0 } else { 8 });
            sentinel = memory.byte(node, 17);
        }
        result.candidate = candidate;
        result.leaf = node;
        result.query = query;
        result.key = key;
        result.sentinel = sentinel;
    }
    ElementWalk {
        bound: result,
        last,
        went_left,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_bound(
    base: *mut u8,
    tree: u32,
    input: u32,
    upper: bool,
) -> ElementBound {
    walk_elements(RecordStorage(base), tree, input, upper).bound
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_element_draw_argument(status: u8, requested: u64) -> u64 {
    if status == 0 {
        requested
    } else {
        0
    }
}

#[repr(C)]
pub struct DrawBudget {
    end: u64,
    remaining: u64,
    limit: u32,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_budget(base: *mut u8, element: u32) -> DrawBudget {
    let memory = RecordStorage(base);
    let count = memory.word(element, 72);
    let start = memory.word(element, 56);
    let limit = memory.word(element, 64);
    let end = u64::from(start) + u64::from(count);
    DrawBudget {
        end,
        remaining: u64::from(limit).wrapping_sub(end),
        limit,
        count,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_element_finish_region(
    base: *mut u8,
    element: u32,
    result: u8,
) {
    RecordStorage(base)
        .field(element, 158)
        .write_volatile(result);
}
