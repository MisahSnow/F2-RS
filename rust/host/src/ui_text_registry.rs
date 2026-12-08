//! Lifetime and lookup for the text renderer's resource registries.

use crate::ui_flow::fable2_ui_reset_tree;
use crate::ui_records::{
    fable2_ui_expand_float, fable2_ui_float_bits, fable2_ui_tree_bound, RecordStorage,
};

const STATE: i64 = -2093809664;
const TYPES: i64 = -2113863680;

#[repr(C)]
pub struct EmptyList {
    first_anchor: u32,
    first: u32,
    last_anchor: u32,
    end_anchor: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_clear_list(base: *mut u8, list: u32) -> EmptyList {
    let memory = RecordStorage(base);
    let first_anchor = memory.word(list, 4);
    let first = memory.word(first_anchor, 0);
    memory.store(first_anchor, 0, first_anchor);
    let last_anchor = memory.word(list, 4);
    memory.store(last_anchor, 4, last_anchor);
    let end_anchor = memory.word(list, 4);
    memory.store(list, 8, 0);
    EmptyList {
        first_anchor,
        first,
        last_anchor,
        end_anchor,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_prepare_request(
    base: *mut u8,
    stack: u32,
    identifier: u32,
    output: u32,
) {
    let memory = RecordStorage(base);
    memory.store(stack, 124, identifier);
    memory.store(stack, 116, 0);
    memory.store(stack, 120, 7);
    memory.field(stack, 100).write_volatile(0);
    memory.field(stack, 101).write_volatile(0);
    memory.store(stack, 128, 0);
    memory.store(output, 0, 0);
}

#[repr(C)]
pub struct RequestStorage {
    capacity: u32,
    allocation: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_request_storage(
    base: *mut u8,
    stack: u32,
) -> RequestStorage {
    let memory = RecordStorage(base);
    let capacity = memory.word(stack, 120);
    let allocation = if capacity >= 8 {
        memory.word(stack, 100)
    } else {
        0
    };
    RequestStorage {
        capacity,
        allocation,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_finish_request(base: *mut u8, stack: u32) -> u32 {
    let memory = RecordStorage(base);
    let handle = memory.word(stack, 88);
    memory.store(stack, 120, 7);
    memory.store(stack, 116, 0);
    memory.field(stack, 100).write_volatile(0);
    memory.field(stack, 101).write_volatile(0);
    handle
}

#[repr(C)]
pub struct RequestResult {
    value: u32,
    status: u32,
    release: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_request_result(
    base: *mut u8,
    output: u32,
    stack: u32,
) -> RequestResult {
    let memory = RecordStorage(base);
    let value = memory.word(output, 0);
    RequestResult {
        value,
        status: if value != 0 { 3 } else { 0 },
        release: memory.word(stack, 84),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_result_pointer(
    base: *mut u8,
    output: u32,
    status: u32,
) -> u32 {
    if status == 0 {
        0
    } else {
        RecordStorage(base).word(output, 0)
    }
}

#[repr(C)]
pub struct InitialIterator {
    head: u32,
    node: u32,
    cursor: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_begin(
    base: *mut u8,
    tree: u32,
    cursor: u32,
    normalize: bool,
) -> InitialIterator {
    let memory = RecordStorage(base);
    memory.store(cursor, 0, tree);
    let head = memory.word(tree, 4);
    let node = memory.word(head, 0);
    memory.store(cursor, 4, node);
    let full = if normalize {
        let full = memory.wide(cursor, 0);
        memory.store_wide(cursor, 0, full);
        full
    } else {
        (u64::from(tree) << 32) | u64::from(node)
    };
    InitialIterator {
        head,
        node,
        cursor: full,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_cursor(base: *mut u8, cursor: u32) -> u64 {
    RecordStorage(base).wide(cursor, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_copy_cursor(
    base: *mut u8,
    cursor: u32,
    result: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let value = memory.wide(result, 0);
    memory.store_wide(cursor, 0, value);
    value
}

#[repr(C)]
pub struct RegistryHead {
    parent: u32,
    first: u32,
    last: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_initialize_tree(
    base: *mut u8,
    tree: u32,
    node: u32,
) -> RegistryHead {
    let memory = RecordStorage(base);
    for offset in [0, 4, 8] {
        let field = node.wrapping_add(offset);
        if field != 0 {
            memory.store(field, 0, 0);
        }
    }
    memory.field(node, 57).write_volatile(0);
    memory.field(node, 56).write_volatile(1);
    memory.store(tree, 4, node);
    memory.field(node, 57).write_volatile(1);
    let parent = memory.word(tree, 4);
    memory.store(parent, 4, parent);
    let first = memory.word(tree, 4);
    memory.store(first, 0, first);
    let last = memory.word(tree, 4);
    memory.store(last, 8, last);
    memory.store(tree, 8, 0);
    RegistryHead {
        parent,
        first,
        last,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_reset_tree(base: *mut u8, tree: u32) -> u32 {
    fable2_ui_reset_tree(base, tree).root
}

#[repr(C)]
pub struct CacheLookup {
    head: u32,
    candidate: u32,
    key: u32,
    candidate_key: u32,
    insert: bool,
    tested_key: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_lookup(
    base: *mut u8,
    tree: u32,
    token: u32,
    cursor: u32,
    flag: u32,
) -> CacheLookup {
    let memory = RecordStorage(base);
    let head = memory.word(tree, 4);
    let bound = fable2_ui_tree_bound(base, head, token, flag, false);
    let head = memory.word(tree, 4);
    memory.store(cursor, 4, bound.candidate);
    memory.store(cursor, 0, tree);
    let tested_key = bound.candidate != head;
    let candidate_key = if tested_key {
        memory.word(bound.candidate, 12)
    } else {
        0
    };
    let key = if tested_key { memory.word(token, 0) } else { 0 };
    CacheLookup {
        head,
        candidate: bound.candidate,
        key,
        candidate_key,
        insert: !tested_key || key < candidate_key,
        tested_key,
    }
}

#[repr(C)]
pub struct RichPayload {
    last_kind: u32,
    byte: u32,
    extra: u32,
    payload: u32,
    first: f64,
    second: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_rich_payload(
    base: *mut u8,
    token: u32,
    source: u32,
    target: u32,
) -> RichPayload {
    let memory = RecordStorage(base);
    let tag = TYPES - 22244;
    memory.store(target, 0, memory.word(token, 0));
    memory.store(target, 4, tag as u32);
    let first = fable2_ui_expand_float(memory.word(source, 4));
    memory.store(target, 8, fable2_ui_float_bits(first));
    let second = fable2_ui_expand_float(memory.word(source, 8));
    memory.store(target, 12, fable2_ui_float_bits(second));
    memory.store(target, 16, memory.word(source, 12));
    let value = memory.wide(source, 16);
    memory.store_wide(target, 20, value);
    let payload = memory.word(source, 24);
    memory.store(target, 28, payload);
    let extra = memory.word(source, 28);
    memory.store(target, 32, extra);
    let last_kind = memory.word(source, 32);
    memory.store(target, 36, last_kind);
    let byte = u32::from(memory.byte(source, 36));
    memory.field(target, 40).write_volatile(byte as u8);
    RichPayload {
        last_kind,
        byte,
        extra,
        payload,
        first,
        second,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_registry_state(kind: u32) -> i64 {
    STATE
        + match kind {
            0 => 19196,
            1 => 19208,
            2 => 19220,
            _ => 19232,
        }
}

#[repr(C)]
pub struct RegistryProbe {
    owner: u32,
    node: u32,
    sentinel: u32,
    missing: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_probe(
    base: *mut u8,
    tree: u32,
    cursor: u32,
) -> RegistryProbe {
    let storage = RecordStorage(base);
    let owner = storage.word(cursor, 0);
    let node = storage.word(cursor, 4);
    let sentinel = storage.word(tree, 4);
    RegistryProbe {
        owner,
        node,
        sentinel,
        missing: node == sentinel,
    }
}

#[repr(C)]
pub struct DrawAssetPolicy {
    handle: u32,
    name: i64,
    flags_clz: u32,
    use_default_flags: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_draw_asset(
    base: *mut u8,
    record: u32,
    flags: u32,
) -> DrawAssetPolicy {
    let storage = RecordStorage(base);
    let handle = storage.word(record, 0);
    let name = if handle == 0 {
        -2113339392 + 63
    } else {
        i64::from(storage.word(handle, 0))
    };
    DrawAssetPolicy {
        handle,
        name,
        flags_clz: flags.leading_zeros(),
        use_default_flags: flags == 0,
    }
}

#[repr(C)]
pub struct ProviderRegistration {
    status_clz: u32,
    nested_clz: u32,
    failed: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_registry_provider_status(result: u32) -> ProviderRegistration {
    let status_clz = result.leading_zeros();
    ProviderRegistration {
        status_clz,
        nested_clz: status_clz.leading_zeros(),
        failed: (result as i32) < 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_add_footprint(base: *mut u8, amount: u64) -> u64 {
    let storage = RecordStorage(base);
    let state = STATE as u32;
    let next = amount.wrapping_add(u64::from(storage.word(state, 19188)));
    storage.store(state, 19188, next as u32);
    next
}

#[repr(u8)]
pub enum RegistrationStep {
    Probe,
    Load,
    Construct,
    Validate,
    Commit,
    DropRejected,
    CheckTracking,
    Track,
    Release,
}

#[repr(u8)]
#[allow(dead_code)]
pub enum RegistrationResult {
    No,
    Yes,
    Interrupted,
}

type RegistrationCallback =
    unsafe extern "C" fn(*mut std::ffi::c_void, RegistrationStep) -> RegistrationResult;

fn register_resource(
    mut step: impl FnMut(RegistrationStep) -> Result<bool, ()>,
    transform: bool,
) -> Result<bool, ()> {
    use RegistrationStep::*;
    if !step(Probe)? || !step(Load)? {
        return Ok(false);
    }
    if transform && !step(Construct)? {
        step(DropRejected)?;
        return Ok(false);
    }
    if step(Validate)? {
        step(Commit)?;
    } else {
        step(DropRejected)?;
        // Transform validation removes the provisional cache entry. Replay
        // tracking and cleanup still belong to the successfully loaded source.
        if !transform {
            return Ok(false);
        }
    }
    if step(CheckTracking)? {
        step(Track)?;
    }
    step(Release)?;
    Ok(true)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_register(
    registration: *mut std::ffi::c_void,
    transform: bool,
    dispatch: RegistrationCallback,
) -> bool {
    register_resource(
        |stage| match dispatch(registration, stage) {
            RegistrationResult::No => Ok(false),
            RegistrationResult::Yes => Ok(true),
            RegistrationResult::Interrupted => Err(()),
        },
        transform,
    )
    .unwrap_or(false)
}

type ReplayCallback = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32, u32) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_registry_replay(
    base: *mut u8,
    tree: u32,
    cursor: u32,
    mut head: u32,
    registration: *mut std::ffi::c_void,
    replay: ReplayCallback,
) {
    let storage = RecordStorage(base);
    loop {
        let owner = storage.word(cursor, 0);
        let node = storage.word(cursor, 4);
        if !replay(registration, owner, node, head) || node == head {
            return;
        }
        head = storage.word(tree, 4);
    }
}
