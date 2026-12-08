//! Option lookup records and chains of value registrations.

use crate::ui_records::RecordStorage;

const TABLES: i64 = -2113863680;
const OWNER: i64 = TABLES - 22760;
const TREE: i64 = TABLES - 21272;
const NODE: i64 = TABLES - 22864;
const LINKED_OWNER: i64 = TABLES - 22480;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_tree_set_table(
    base: *mut u8,
    record: u32,
    kind: u32,
) -> i64 {
    let (offset, table) = match kind {
        0 => (0, OWNER),
        1 => (4, TREE),
        _ => (0, NODE),
    };
    RecordStorage(base).store(record, offset, table as u32);
    table
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_tree_initialize_node(base: *mut u8, node: u32) {
    let memory = RecordStorage(base);
    memory.store(node, 0, 0);
    memory.store(node, 4, 0);
}

#[repr(C)]
pub struct NodeRegistration {
    owner_table: i64,
    tree_table: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_tree_link_owner(
    base: *mut u8,
    owner: u32,
    member: u32,
) -> NodeRegistration {
    let memory = RecordStorage(base);
    memory.store(owner, 4, TREE as u32);
    memory.store(owner, 0, LINKED_OWNER as u32);
    memory.store(owner, 16, member);
    NodeRegistration {
        owner_table: LINKED_OWNER,
        tree_table: TREE,
    }
}

#[repr(C)]
pub struct BranchEnds {
    head: u32,
    tail: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_tree_branch(base: *mut u8, branch: u32) -> BranchEnds {
    let memory = RecordStorage(base);
    BranchEnds {
        head: memory.word(branch, 0),
        tail: memory.word(branch, 4),
    }
}

#[repr(C)]
pub struct ChainCount {
    count: u64,
    link: u32,
    owner: u32,
    compared_left: u32,
    compared_right: u32,
    has_link: bool,
    has_owner: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_option_tree_count(base: *mut u8, record: u32) -> ChainCount {
    let memory = RecordStorage(base);
    let mut result = ChainCount {
        count: 0,
        link: 0,
        owner: 0,
        compared_left: record,
        compared_right: 0,
        has_link: false,
        has_owner: false,
    };
    if record == 0 {
        return result;
    }
    result.has_link = true;
    result.link = memory.word(record, 0);
    result.compared_left = result.link;
    while result.link != 0 {
        result.has_owner = true;
        result.owner = memory.word(result.link, 28);
        result.count += 1;
        result.compared_left = result.owner;
        result.compared_right = record;
        if result.owner != record {
            break;
        }
        result.link = memory.word(result.link, 20);
        result.compared_left = result.link;
        result.compared_right = 0;
        if result.link == 0 {
            break;
        }
        result.owner = memory.word(result.link, 28);
        if result.owner != record {
            result.compared_left = result.owner;
            result.compared_right = record;
            break;
        }
    }
    result
}
