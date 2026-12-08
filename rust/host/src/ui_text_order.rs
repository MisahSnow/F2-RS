//! Text element ordering, group transitions, and glyph allocation budgets.

use crate::ui_records::RecordStorage;
use crate::ui_text_elements::{compare_elements, walk_elements};

const ELEMENT_KEY: u32 = 140;
const ELEMENT_WEIGHT: u32 = 136;
const GROUP: u32 = 152;
const RESERVED: u32 = 68;
const USED: u32 = 72;
const BEFORE_TABLE: u32 = 0x82c0_a270;
const AFTER_TABLE: u32 = 0x82c0_a2f8;

#[repr(C)]
pub struct InsertionPoint {
    parent: u32,
    leaf: u32,
    query: u32,
    key: u32,
    order: u32,
    searched: bool,
    read_order: bool,
    carry: bool,
    goes_left: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_parent(
    base: *mut u8,
    tree: u32,
    input: u32,
    scratch: u32,
) -> InsertionPoint {
    let memory = RecordStorage(base);
    let walk = walk_elements(memory, tree, input, true);
    memory.store(scratch, 0, tree);
    memory.store(scratch, 4, walk.last);
    InsertionPoint {
        parent: walk.last,
        leaf: walk.bound.leaf,
        query: walk.bound.query,
        key: walk.bound.key,
        order: walk.bound.order,
        searched: walk.bound.searched,
        read_order: walk.bound.read_order,
        carry: walk.bound.carry,
        goes_left: walk.went_left,
    }
}

#[repr(C)]
pub struct Predecessor {
    query_key: u32,
    node_key: u32,
    order: u32,
    read_order: bool,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_predecessor(
    base: *mut u8,
    node: u32,
    input: u32,
) -> Predecessor {
    let memory = RecordStorage(base);
    let query = memory.word(input, 0);
    let object = memory.word(node, 12);
    let query_key = memory.word(query, ELEMENT_KEY);
    let node_key = memory.word(object, ELEMENT_KEY);
    let relation = compare_elements(memory, object, node_key, query, query_key);
    Predecessor {
        query_key,
        node_key,
        order: relation.order,
        read_order: relation.read_order,
        carry: relation.carry,
    }
}

#[repr(C)]
pub struct Inserted {
    owner: u32,
    node: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_record_insert(
    base: *mut u8,
    output: u32,
    input: u32,
) -> Inserted {
    let memory = RecordStorage(base);
    memory.field(output, 8).write_volatile(1);
    let owner = memory.word(input, 0);
    let node = memory.word(input, 4);
    memory.store(output, 0, owner);
    memory.store(output, 4, node);
    Inserted { owner, node }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_record_existing(
    base: *mut u8,
    output: u32,
    cursor: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let cursor = memory.wide(cursor, 0);
    memory.field(output, 8).write_volatile(0);
    memory.store_wide(output, 0, cursor);
    cursor
}

#[repr(C)]
pub struct KeyRange {
    first: u64,
    last: u64,
    flag: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_key_range(
    base: *mut u8,
    stack: u32,
    tree: u32,
) -> KeyRange {
    let memory = RecordStorage(base);
    let last = memory.wide(stack, 88);
    memory.store(stack, 96, tree);
    memory.store(stack, 88, 0);
    let first = memory.wide(stack, 96);
    KeyRange {
        first,
        last,
        flag: memory.byte(stack, 80),
    }
}

#[repr(C)]
pub struct GroupSlot {
    offset: u32,
    label: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_group_slot(
    base: *mut u8,
    group: u32,
    destination: bool,
) -> GroupSlot {
    let table = if destination {
        AFTER_TABLE
    } else {
        BEFORE_TABLE
    };
    let label = RecordStorage(base).word(table, group * 4);
    let offset = [12, 0, 24, 36][group as usize];
    GroupSlot { offset, label }
}

#[repr(C)]
pub struct GroupBudget {
    previous: u32,
    weight: u32,
    current: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_change_group_budget(
    base: *mut u8,
    manager: u32,
    element: u32,
    add: bool,
) -> GroupBudget {
    let memory = RecordStorage(base);
    let previous = memory.word(manager, 56);
    let weight = memory.word(element, ELEMENT_WEIGHT);
    let current = if add {
        u64::from(previous) + u64::from(weight)
    } else {
        u64::from(previous).wrapping_sub(u64::from(weight))
    };
    memory.store(manager, 56, current as u32);
    GroupBudget {
        previous,
        weight,
        current,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_set_group(base: *mut u8, element: u32, group: u32) {
    RecordStorage(base).store(element, GROUP, group);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_init_manager(
    base: *mut u8,
    manager: u32,
    object: u32,
    first: u32,
    second: u32,
) {
    let memory = RecordStorage(base);
    for (offset, value) in [
        (60, first),
        (64, second),
        (68, first),
        (56, 0),
        (48, 0),
        (72, second),
        (76, 0),
        (80, object),
    ] {
        memory.store(manager, offset, value);
    }
}

#[repr(C)]
pub struct ManagerPool {
    width: i64,
    allocation: i64,
    sum: u64,
    first: u32,
    second: u32,
    multiplier: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_manager_pool(
    base: *mut u8,
    manager: u32,
    descriptor: u32,
) -> ManagerPool {
    let memory = RecordStorage(base);
    let multiplier = memory.word(descriptor, 12);
    let width = i64::from(memory.word(descriptor, 16) as i32) * i64::from(multiplier as i32);
    memory.store(manager, 52, width as u32);
    let second = memory.word(descriptor, 24);
    let first = memory.word(descriptor, 20);
    let sum = u64::from(first) + u64::from(second);
    let allocation = i64::from(sum as i32) * i64::from(width as i32);
    ManagerPool {
        width,
        allocation,
        sum,
        first,
        second,
        multiplier,
    }
}

#[repr(C)]
pub struct AllocationBudget {
    available: u64,
    balance: u64,
    borrow_count: u64,
    reserved: u32,
    used: u32,
    allowed: bool,
    borrow: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_take_budget(
    base: *mut u8,
    manager: u32,
    requested: u64,
) -> AllocationBudget {
    let memory = RecordStorage(base);
    let used = memory.word(manager, USED);
    let reserved = memory.word(manager, RESERVED);
    let available = u64::from(reserved) + u64::from(used);
    let allowed = (available as u32) >= requested as u32;
    let borrow = allowed && reserved < requested as u32;
    let mut balance = u64::from(reserved);
    let mut borrow_count = 0;
    if allowed {
        if borrow {
            borrow_count = requested.wrapping_sub(u64::from(reserved));
            balance = borrow_count;
            memory.store(manager, RESERVED, 0);
            if borrow_count as u32 != 0 {
                balance = u64::from(used).wrapping_sub(borrow_count);
                memory.store(manager, USED, balance as u32);
            }
        } else {
            balance = u64::from(reserved).wrapping_sub(requested);
            memory.store(manager, RESERVED, balance as u32);
        }
    }
    AllocationBudget {
        available,
        balance,
        borrow_count,
        reserved,
        used,
        allowed,
        borrow,
    }
}

#[repr(C)]
pub struct RecoveryPlan {
    head: u32,
    node: u32,
    element: u32,
    key_or_weight: u32,
    accumulated: u64,
    sentinel: bool,
    enough: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_recover(
    base: *mut u8,
    manager: u32,
    pivot: u32,
    amount: u32,
    reverse: bool,
) -> RecoveryPlan {
    let memory = RecordStorage(base);
    let head = memory.word(manager, 4);
    let node = memory.word(head, 0);
    let element = memory.word(node, 12);
    let sentinel = node == head;
    let mut key_or_weight = memory.word(element, ELEMENT_KEY);
    let mut accumulated = 0u64;
    loop {
        let eligible = if reverse {
            key_or_weight <= pivot
        } else {
            key_or_weight < pivot
        };
        if !eligible {
            break;
        }
        key_or_weight = memory.word(element, ELEMENT_WEIGHT);
        accumulated = accumulated.wrapping_add(u64::from(key_or_weight));
        if sentinel || accumulated as u32 >= amount {
            break;
        }
        key_or_weight = memory.word(element, ELEMENT_KEY);
    }
    RecoveryPlan {
        head,
        node,
        element,
        key_or_weight,
        accumulated,
        sentinel,
        enough: accumulated as u32 >= amount,
    }
}

#[repr(C)]
pub struct GroupSelection {
    group: u32,
    active: u8,
    desired: u8,
    flagged: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_order_selection(
    base: *mut u8,
    element: u32,
    desired: u8,
) -> GroupSelection {
    let memory = RecordStorage(base);
    let flagged = memory.byte(element, 156);
    let group = if flagged != 0 {
        memory.word(element, GROUP)
    } else {
        0
    };
    GroupSelection {
        group,
        active: u8::from(group == 1 || group == 3),
        desired,
        flagged,
    }
}
