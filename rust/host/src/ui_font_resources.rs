//! Ownership and lifetime of font and text widget resources.

use crate::ui_records::RecordStorage;

const DESCRIPTOR_BASE: i64 = -2113863680;
const FONT_RECORD: i64 = DESCRIPTOR_BASE - 23900;
const FONT_WRAPPER: i64 = DESCRIPTOR_BASE - 23680;
const FONT_BINDING: i64 = DESCRIPTOR_BASE - 13592;
const BINDING_METHODS: i64 = -2101346304 + 176;
const RELEASED_INTERFACE: i64 = DESCRIPTOR_BASE - 23676;

#[repr(C)]
pub struct VirtualCall {
    object: u32,
    table: u32,
    method: u32,
}

unsafe fn virtual_call(memory: RecordStorage, object: u32, slot: u32) -> VirtualCall {
    let mut call = VirtualCall {
        object,
        table: 0,
        method: 0,
    };
    if object != 0 {
        call.table = memory.word(object, 0);
        call.method = memory.word(call.table, slot);
    }
    call
}

#[repr(C)]
pub struct ResourceOwner {
    handle: u32,
    owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_unlink(
    base: *mut u8,
    command: u32,
    backlink: u32,
) -> ResourceOwner {
    let memory = RecordStorage(base);
    let handle = memory.word(command, 4);
    let owner = memory.word(handle, 0);
    if owner != 0 {
        memory.store(owner, backlink, 0);
    }
    ResourceOwner { handle, owner }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_clear_handle(base: *mut u8, handle: u32) {
    let memory = RecordStorage(base);
    memory.store(handle, 4, 0);
    memory.store(handle, 0, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_list_head(base: *mut u8, owner: u32) -> u32 {
    RecordStorage(base).word(owner, 28)
}

#[repr(C)]
pub struct Notification {
    call: VirtualCall,
    mode: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_list_notification(
    base: *mut u8,
    node: u32,
) -> Notification {
    let memory = RecordStorage(base);
    let mode = u32::from(memory.byte(node, 68));
    Notification {
        call: virtual_call(memory, node, if mode != 0 { 32 } else { 28 }),
        mode,
    }
}

#[repr(C)]
pub struct ListContinuation {
    next: u32,
    observed_owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_list_next(
    base: *mut u8,
    node: u32,
    head: u32,
) -> ListContinuation {
    let memory = RecordStorage(base);
    let mut result = ListContinuation {
        next: 0,
        observed_owner: memory.word(node, 92),
    };
    // A notification may remove either node or move it to a different list.
    if result.observed_owner == head {
        let next = memory.word(node, 84);
        if next != 0 {
            result.observed_owner = memory.word(next, 92);
            if result.observed_owner == head {
                result.next = next;
            }
        }
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_set_string_descriptor(base: *mut u8, record: u32) -> i64 {
    RecordStorage(base).store(record, 0, FONT_RECORD as u32);
    FONT_RECORD
}

#[repr(C)]
pub struct FontString {
    pool: i64,
    address: i64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_font_select_string(flag: u8) -> FontString {
    if flag != 0 {
        FontString {
            pool: -2113142784,
            address: -2113142784 + 26176,
        }
    } else {
        FontString {
            pool: -2113273856,
            address: -2113273856 + 29968,
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_clear_options(base: *mut u8, record: u32) {
    let memory = RecordStorage(base);
    for offset in (12..=32).step_by(4) {
        memory.store(record, offset, 0);
    }
}

#[repr(C)]
pub struct Allocation {
    size: u32,
    slot: u32,
    descriptor: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_begin_allocation(
    base: *mut u8,
    record: u32,
    kind: u8,
) -> Allocation {
    let memory = RecordStorage(base);
    match kind {
        0 => {
            memory.store(record, 4, 0);
            memory.store(record, 0, FONT_WRAPPER as u32);
            Allocation {
                size: 168,
                slot: 4,
                descriptor: FONT_WRAPPER,
            }
        }
        1 => {
            memory.store(record, 0, 0);
            Allocation {
                size: 48,
                slot: 0,
                descriptor: 0,
            }
        }
        _ => {
            memory.store(record, 4, 0);
            memory.store(record, 0, FONT_BINDING as u32);
            memory.store(record, 8, 0);
            memory.store(record, 12, 0);
            Allocation {
                size: 800,
                slot: 12,
                descriptor: FONT_BINDING,
            }
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_set_child(
    base: *mut u8,
    record: u32,
    slot: u32,
    child: u32,
) {
    RecordStorage(base).store(record, slot, child);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_bind_child(base: *mut u8, record: u32, child: u32) -> i64 {
    let memory = RecordStorage(base);
    memory.store(record, 12, child);
    memory.store(record, 4, record);
    memory.store(record, 8, BINDING_METHODS as u32);
    BINDING_METHODS
}

#[repr(C)]
pub struct MemberDrop {
    descriptor: i64,
    member: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_begin_drop(
    base: *mut u8,
    record: u32,
    kind: u8,
) -> MemberDrop {
    let memory = RecordStorage(base);
    if kind == 0 {
        let member = memory.word(record, 4);
        memory.store(record, 0, FONT_WRAPPER as u32);
        return MemberDrop {
            descriptor: FONT_WRAPPER,
            member,
        };
    }
    let descriptor = match kind {
        1 => -2113929216 + 7744,
        2 => DESCRIPTOR_BASE - 23596,
        _ => DESCRIPTOR_BASE - 23572,
    };
    memory.store(record, 0, descriptor as u32);
    MemberDrop {
        descriptor,
        member: memory.word(record, 16),
    }
}

#[repr(C)]
pub struct ReleasedType {
    interface: i64,
    descriptor: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_end_drop(
    base: *mut u8,
    record: u32,
    kind: u8,
) -> ReleasedType {
    let descriptor = match kind {
        1 => DESCRIPTOR_BASE - 23624,
        2 => DESCRIPTOR_BASE - 14068,
        _ => DESCRIPTOR_BASE - 21116,
    };
    let memory = RecordStorage(base);
    memory.store(record, 4, RELEASED_INTERFACE as u32);
    memory.store(record, 0, descriptor as u32);
    if kind != 1 {
        memory.store(record, 16, 0);
    }
    ReleasedType {
        interface: RELEASED_INTERFACE,
        descriptor,
    }
}

#[repr(C)]
pub struct RefDrop {
    count: i64,
    call: VirtualCall,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_release_reference(
    base: *mut u8,
    reference: u32,
    slot: u32,
) -> RefDrop {
    let memory = RecordStorage(base);
    let count = i64::from(memory.word(reference, 8)) - 1;
    memory.store(reference, 8, count as u32);
    let object = if count == 0 {
        memory.word(reference, 4)
    } else {
        0
    };
    RefDrop {
        count,
        call: virtual_call(memory, object, slot),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_interface_call(
    base: *mut u8,
    object: u32,
    slot: u32,
) -> VirtualCall {
    virtual_call(RecordStorage(base), object, slot)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_store_interface(
    base: *mut u8,
    record: u32,
    object: u32,
    interface: u32,
) {
    let memory = RecordStorage(base);
    memory.store(record, 4, interface);
    memory.store(record, 0, object);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_initialize_interface(base: *mut u8, record: u32) {
    let memory = RecordStorage(base);
    memory.store(record, 0, 0);
    memory.store(record, 4, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_member_call(base: *mut u8, record: u32) -> VirtualCall {
    let memory = RecordStorage(base);
    virtual_call(memory, memory.word(record, 4), 4)
}
