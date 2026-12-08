//! UI module registration counters, pending requests, and resource lifetimes.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;

const DESCRIPTORS: u32 = 0x832d_0000;
const PENDING_REFERENCE: u32 = 0x8333_49fc;
const PENDING_TEXT: u32 = 0x8333_4a00;
const MODULE_TYPES: i64 = -2113863680;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_module_counter(base: *mut u8, offset: u32) -> u32 {
    RecordStorage(base).word(DESCRIPTORS, offset)
}

#[repr(C)]
pub struct ModuleCounter {
    previous: u64,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_advance_module_counter(
    base: *mut u8,
    offset: u32,
) -> ModuleCounter {
    let memory = RecordStorage(base);
    let previous = u64::from(memory.word(DESCRIPTORS, offset));
    let next = previous + 1;
    memory.store(DESCRIPTORS, offset, next as u32);
    ModuleCounter { previous, next }
}

#[repr(u8)]
pub enum PendingStage {
    StoreReference,
    QueueReference,
    ReadText,
    QueueText,
    CheckRememberText,
    RememberText,
}

type PendingCallback = unsafe extern "C" fn(*mut c_void, PendingStage, u32, *mut bool) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_update_module_pending(
    text: bool,
    context: *mut c_void,
    callback: PendingCallback,
) {
    use PendingStage::*;
    let mut remember = false;
    let mut invoke = |stage, target| callback(context, stage, target, &mut remember);
    if text {
        if invoke(ReadText, PENDING_TEXT)
            && invoke(QueueText, PENDING_TEXT)
            && invoke(CheckRememberText, PENDING_TEXT)
            && remember
        {
            callback(context, RememberText, PENDING_TEXT, &mut remember);
        }
    } else if invoke(StoreReference, PENDING_REFERENCE) {
        invoke(QueueReference, PENDING_REFERENCE);
    }
}

#[repr(C)]
pub struct InitializedModuleTree {
    first: u32,
    last: u32,
    parent: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_module_tree(
    base: *mut u8,
    tree: u32,
    sentinel: u32,
) -> InitializedModuleTree {
    let memory = RecordStorage(base);
    for offset in [0, 4, 8] {
        if sentinel.wrapping_add(offset) != 0 {
            memory.store(sentinel, offset, 0);
        }
    }
    memory.field(sentinel, 17).write_volatile(0);
    memory.field(sentinel, 16).write_volatile(1);
    memory.store(tree, 4, sentinel);
    memory.field(sentinel, 17).write_volatile(1);
    let last = memory.word(tree, 4);
    memory.store(last, 4, last);
    let first = memory.word(tree, 4);
    memory.store(first, 0, first);
    let parent = memory.word(tree, 4);
    memory.store(parent, 8, parent);
    memory.store(tree, 8, 0);
    InitializedModuleTree {
        first,
        last,
        parent,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_module_destruction(base: *mut u8, object: u32) -> i64 {
    let table = MODULE_TYPES - 25380;
    RecordStorage(base).store(object, 0, table as u32);
    table
}

#[repr(C)]
pub struct ModuleDestruction {
    table: i64,
    free: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_module_destruction(
    base: *mut u8,
    object: u32,
    flags: u32,
) -> ModuleDestruction {
    let table = MODULE_TYPES - 25404;
    RecordStorage(base).store(object, 0, table as u32);
    ModuleDestruction {
        table,
        free: flags & 1,
    }
}
