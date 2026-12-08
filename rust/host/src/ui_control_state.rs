//! Numeric selection and packed flags for Gameface controls.

use crate::ui_records::RecordStorage;

use std::ffi::c_void;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_record_lookup_key(base: *mut u8, key: u32) -> u32 {
    RecordStorage(base).word(key, 0)
}

#[repr(C)]
pub struct RecordLookupResult {
    key: u32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_record_lookup(
    base: *mut u8,
    result: u32,
    key: u32,
    value: u32,
    update_key: bool,
) -> RecordLookupResult {
    let storage = RecordStorage(base);
    let found_value = storage.word(result, 4);
    storage.store(value, 0, found_value);
    let mut found_key = 0;
    if update_key {
        found_key = storage.word(result, 0);
        storage.store(key, 0, found_key);
    }
    RecordLookupResult {
        key: found_key,
        value: found_value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_record_search_root(base: *mut u8, root: u32) -> u32 {
    RecordStorage(base).word(root, 8)
}

#[repr(u32)]
#[derive(Clone, Copy)]
pub enum RecordSearchAction {
    EnterRoot,
    EnterChild,
    Visit,
    Match,
    BeginChildren,
    CheckResult,
    Advance,
    Leave,
}

type ReportSearch = unsafe extern "C" fn(*mut c_void, RecordSearchAction, u64);

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_record_tree(
    base: *mut u8,
    call: *mut c_void,
    node: u64,
    key: u32,
    report: ReportSearch,
) {
    let storage = RecordStorage(base);
    locate_record(
        storage,
        call,
        node,
        key,
        report,
        RecordSearchAction::EnterRoot,
    );
}

unsafe fn locate_record(
    storage: RecordStorage,
    call: *mut c_void,
    node: u64,
    key: u32,
    report: ReportSearch,
    entry: RecordSearchAction,
) -> u64 {
    report(call, entry, node);
    let node_key = storage.word(node as u32, 4);
    report(call, RecordSearchAction::Visit, u64::from(node_key));
    let result = if node_key == key {
        report(call, RecordSearchAction::Match, node);
        node
    } else {
        let mut child = storage.word(node as u32, 20);
        report(call, RecordSearchAction::BeginChildren, u64::from(child));
        let mut found = 0;
        while child != 0 {
            report(call, RecordSearchAction::CheckResult, found);
            if found as u32 != 0 {
                break;
            }
            found = locate_record(
                storage,
                call,
                u64::from(child),
                key,
                report,
                RecordSearchAction::EnterChild,
            );
            child = storage.word(child, 16);
            report(call, RecordSearchAction::Advance, u64::from(child));
        }
        found
    };
    report(call, RecordSearchAction::Leave, result);
    result
}

#[repr(C)]
pub struct RecordIndexRebuild {
    cursor: u32,
    last: u64,
    next: u32,
    table: u32,
    displaced: u32,
    offset: u32,
    compared: u32,
    ran: bool,
    indexed: bool,
    unsigned_comparison: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rebuild_record_index(
    base: *mut u8,
    tree: u32,
    index: u32,
) -> RecordIndexRebuild {
    let storage = RecordStorage(base);
    let seed = storage.word(tree, 16);
    let count = u64::from(seed) + u64::from(storage.word(tree, 12));
    let mut state = RecordIndexRebuild {
        cursor: storage.word(tree, 8),
        last: count,
        next: seed,
        table: 0,
        displaced: 0,
        offset: 0,
        compared: 0,
        ran: (count as i32) > 0,
        indexed: false,
        unsigned_comparison: false,
    };
    if !state.ran {
        return state;
    }
    for _ in 0..count as u32 {
        let node = state.cursor;
        let key = storage.word(node, 4);
        if key != 0 {
            state.indexed = true;
            state.offset = key.wrapping_mul(4);
            state.displaced = storage.word(storage.word(index, 32), state.offset);
            storage.store(node, 4, state.displaced);
            state.table = storage.word(index, 32);
            storage.store(state.table, state.offset, node);
        }
        let (next, last, compared, unsigned) = next_record_node(storage, node);
        state.next = next;
        state.cursor = next;
        state.last = u64::from(last);
        state.compared = compared;
        state.unsigned_comparison = unsigned;
    }
    state
}

unsafe fn next_record_node(storage: RecordStorage, node: u32) -> (u32, u32, u32, bool) {
    let mut next = storage.word(node, 20);
    if next != 0 {
        return (next, next, next, false);
    }
    next = storage.word(node, 16);
    if next != 0 {
        return (next, next, next, false);
    }
    let mut parent = storage.word(node, 12);
    while parent != 0 {
        next = storage.word(parent, 16);
        if next != 0 {
            return (next, next, next, false);
        }
        parent = storage.word(parent, 12);
    }
    (0, 0, 0, true)
}

#[repr(C)]
pub struct RecordFilter {
    key: u32,
    vtable: u32,
    method: u32,
    call: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_filter_control_record(
    base: *mut u8,
    control: u32,
    expected: u32,
    record: u32,
) -> RecordFilter {
    let storage = RecordStorage(base);
    let key = if record != 0 {
        storage.word(record, 12)
    } else {
        0
    };
    let call = record != 0 && key != expected;
    let vtable = if call { storage.word(control, 0) } else { 0 };
    let method = if call { storage.word(vtable, 96) } else { 0 };
    RecordFilter {
        key,
        vtable,
        method,
        call,
    }
}

const CODE: u32 = 40;
const LENGTH: u32 = 42;
const CURRENT: u32 = 43;
const STATE_FLAGS: u32 = 64;

#[repr(C)]
pub struct ControlStep {
    selection: u64,
    maximum: u64,
    current: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_step_control(
    base: *mut u8,
    state: u32,
    increment: u64,
) -> ControlStep {
    let storage = RecordStorage(base);
    let current = storage.byte(state, CURRENT);
    let maximum = u64::from(storage.byte(state, LENGTH)).wrapping_sub(1);
    let requested = u64::from(current).wrapping_add(increment);
    let selection = if (requested as i32) <= 1 {
        1
    } else if (requested as i32) < maximum as i32 {
        requested
    } else {
        maximum
    };
    ControlStep {
        selection,
        maximum,
        current,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_control_byte(base: *mut u8, state: u32, field: u32) -> u8 {
    RecordStorage(base).byte(state, field)
}

#[repr(C)]
pub struct ControlCode {
    code: u16,
    selection: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_control_code(
    base: *mut u8,
    state: u32,
    value: u32,
) -> ControlCode {
    let storage = RecordStorage(base);
    let selection = storage.byte(state, value);
    let code = storage.field(state, CODE).cast::<[u8; 2]>().read_volatile();
    ControlCode {
        selection,
        code: u16::from_be_bytes(code),
    }
}

#[repr(C)]
pub struct ControlFlags {
    previous: u8,
    updated: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_control_flag(
    base: *mut u8,
    state: u32,
    index: u32,
) -> ControlFlags {
    let previous = RecordStorage(base).byte(state, STATE_FLAGS);
    ControlFlags {
        previous,
        updated: (previous >> index) & 1,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_control_value(
    base: *mut u8,
    block: u32,
    value: u32,
) -> ControlFlags {
    let storage = RecordStorage(base);
    let previous = storage.byte(block, 16);
    storage.store(block, 8, value);
    let updated = previous | 0x10;
    storage.store(block, 0, value);
    storage.field(block, 16).write_volatile(updated);
    ControlFlags { previous, updated }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_control_flag(base: *mut u8, block: u32, enabled: u8) -> u8 {
    let storage = RecordStorage(base);
    let previous = storage.byte(block, 16);
    let updated = (previous & !0x04) | ((enabled & 1) << 2);
    storage.field(block, 16).write_volatile(updated);
    updated
}

#[repr(C)]
pub struct ControlAction {
    combined: u64,
    packed: u8,
    flags: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_control_action(
    base: *mut u8,
    block: u32,
    value: u32,
    actions: u32,
    options: u64,
) -> ControlAction {
    let storage = RecordStorage(base);
    let combined = (options & 0xffff_ffff_0000_0001) | u64::from(actions.wrapping_shl(1));
    let previous = storage.byte(block, 16);
    storage.store(block, 0, 0);
    storage.store(block, 8, 0);
    storage.store(block, 4, value);
    let packed = ((combined as u8) << 5) | (previous & 1);
    storage.store(block, 12, u32::MAX);
    let flags = packed | 0x0a;
    storage.field(block, 16).write_volatile(flags);
    ControlAction {
        combined,
        packed,
        flags,
    }
}

#[repr(C)]
pub struct ControlChoice {
    limit: u8,
    valid: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_validate_control_choice(
    base: *mut u8,
    state: u32,
    choice: u8,
) -> ControlChoice {
    if choice == 0 {
        return ControlChoice {
            limit: 0,
            valid: false,
        };
    }
    let limit = RecordStorage(base).byte(state, LENGTH);
    ControlChoice {
        limit,
        valid: choice < limit,
    }
}

const BINDING_STRIDE: u32 = 24;
const BINDING_FLAGS: u32 = 18;
const BINDING_ID: u32 = 20;

fn binding_offset(index: u64) -> u32 {
    (index as u32).wrapping_mul(BINDING_STRIDE)
}

#[repr(C)]
pub struct BindingPosition {
    table: u32,
    tripled: u64,
    address: u64,
}

unsafe fn binding_position(memory: RecordStorage, owner: u32, index: u64) -> BindingPosition {
    let table = memory.word(owner, 24);
    let tripled = index.wrapping_add(u64::from((index as u32).wrapping_mul(2)));
    BindingPosition {
        table,
        tripled,
        address: u64::from(table) + u64::from(binding_offset(index)),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_position(
    base: *mut u8,
    owner: u32,
    index: u64,
) -> BindingPosition {
    binding_position(RecordStorage(base), owner, index)
}

#[repr(C)]
pub struct BindingFlag {
    tripled: u64,
    address: u64,
    previous: u8,
    updated: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_binding_flag(
    base: *mut u8,
    owner: u32,
    index: u64,
    enabled: u8,
) -> BindingFlag {
    let memory = RecordStorage(base);
    let position = binding_position(memory, owner, index);
    let previous = memory.byte(position.address as u32, BINDING_FLAGS);
    let updated = (previous & 0x7f) | (u8::from(enabled != 0) << 7);
    memory
        .field(position.address as u32, BINDING_FLAGS)
        .write_volatile(updated);
    BindingFlag {
        tripled: position.tripled,
        address: position.address,
        previous,
        updated,
    }
}

#[repr(C)]
pub struct LinkedBindingFlag {
    endpoint: u64,
    node_data: u64,
    span_or_flags: u64,
    target_or_address: u64,
}

unsafe fn read_binding_bound(memory: RecordStorage, node: u32, offset: u32) -> i64 {
    let bytes = memory.field(node, offset).cast::<[u8; 2]>().read_volatile();
    i64::from(i16::from_be_bytes(bytes))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_linked_binding_flag(
    base: *mut u8,
    first: u32,
    target: u32,
    index: u64,
    enabled: u32,
    endpoint: u64,
    span_or_flags: u64,
) -> LinkedBindingFlag {
    let memory = RecordStorage(base);
    let mut changed = LinkedBindingFlag {
        endpoint,
        node_data: 0,
        span_or_flags,
        target_or_address: 0,
    };
    let mut node = first;
    while node != 0 {
        let node_target = memory.word(node, 40);
        changed.node_data = u64::from(node) + 20;
        changed.target_or_address = u64::from(node_target);
        if target == node_target {
            let start = read_binding_bound(memory, node, 18);
            changed.target_or_address = start as u64;
            if index as i32 >= start as i32 {
                let span = read_binding_bound(memory, node, 16);
                let end = start + span;
                changed.span_or_flags = span as u64;
                changed.endpoint = end as u64;
                if (index as i32) < end as i32 {
                    let offset = binding_offset(index.wrapping_sub(start as u64));
                    let address = changed.node_data + u64::from(offset);
                    let previous = memory.byte(address as u32, BINDING_FLAGS);
                    let flags = u64::from((enabled << 7) & 0x7f80) | u64::from(previous & 0x7f);
                    memory
                        .field(address as u32, BINDING_FLAGS)
                        .write_volatile(flags as u8);
                    changed.span_or_flags = flags;
                    changed.target_or_address = address;
                }
            }
        }
        node = memory.word(node, 0);
    }
    changed
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_flags(base: *mut u8, binding: u32) -> u8 {
    RecordStorage(base).byte(binding, BINDING_FLAGS)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_id(base: *mut u8, binding: u32) -> u32 {
    RecordStorage(base).word(binding, BINDING_ID)
}

#[repr(C)]
pub struct BindingValues {
    first: u32,
    second: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_values(base: *mut u8, binding: u32) -> BindingValues {
    let memory = RecordStorage(base);
    let second = memory.word(binding, 0);
    let first = memory.word(binding, 4);
    BindingValues { first, second }
}

#[repr(C)]
pub struct BindingGroup {
    start: u64,
    label: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_binding_group(
    base: *mut u8,
    first: u32,
    target: u32,
) -> BindingGroup {
    let memory = RecordStorage(base);
    let mut node = first;
    let mut group = BindingGroup {
        start: 0,
        label: 0,
        found: false,
    };
    while node != 0 {
        group.label = memory.word(node, 12);
        group.start = u64::from(node) + 12;
        if group.label == target {
            group.found = true;
            break;
        }
        node = memory.word(node, 0);
    }
    group
}

#[repr(C)]
pub struct BindingWord {
    address: u64,
    previous: u32,
    updated: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_binding_word(
    base: *mut u8,
    group: u64,
    index: u32,
    active: u8,
) -> BindingWord {
    let memory = RecordStorage(base);
    let address = group.wrapping_add(u64::from(index.wrapping_mul(16)));
    let previous = memory.word(address as u32, 12);
    let updated = (previous & 0x7fff_ffff) | (u32::from(active != 0) << 31);
    memory.store(address as u32, 12, updated);
    BindingWord {
        address,
        previous,
        updated,
    }
}

#[repr(C)]
pub struct BindingLookup {
    cursor: u64,
    inspected: u32,
    key: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_binding_record(
    base: *mut u8,
    cursor: u64,
    count: u32,
    target: u32,
) -> BindingLookup {
    let memory = RecordStorage(base);
    let mut entry = BindingLookup {
        cursor,
        inspected: 0,
        key: 0,
        found: false,
    };
    while entry.inspected < count {
        entry.key = memory.word(entry.cursor as u32, 0);
        if entry.key == target {
            entry.found = true;
            break;
        }
        entry.inspected += 1;
        entry.cursor = entry.cursor.wrapping_add(8);
    }
    entry
}

#[repr(C)]
pub struct BindingRange {
    start: u16,
    count: u16,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_range(base: *mut u8, record: u32) -> BindingRange {
    let memory = RecordStorage(base);
    BindingRange {
        start: read_binding_bound(memory, record, 4) as u16,
        count: read_binding_bound(memory, record, 6) as u16,
    }
}

#[repr(C)]
pub struct LinkedBindingDispatch {
    last_field: u32,
    count: u16,
    matches: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_linked_binding_dispatch(
    base: *mut u8,
    node: u32,
    qualifier: u32,
    target: u32,
) -> LinkedBindingDispatch {
    let memory = RecordStorage(base);
    if qualifier != 0 {
        let key = memory.word(node, 8);
        if key != qualifier {
            return LinkedBindingDispatch {
                last_field: key,
                count: 0,
                matches: false,
            };
        }
    }
    let key = memory.word(node, 12);
    LinkedBindingDispatch {
        last_field: key,
        count: if key == target {
            read_binding_bound(memory, node, 16) as u16
        } else {
            0
        },
        matches: key == target,
    }
}

#[repr(C)]
pub struct BindingKeyframe {
    address: u64,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_keyframe(
    base: *mut u8,
    owner: u32,
    index: u32,
) -> BindingKeyframe {
    let memory = RecordStorage(base);
    let address = u64::from(memory.word(owner, 8)) + u64::from(index.wrapping_mul(16));
    BindingKeyframe {
        address,
        flags: memory.word(address as u32, 12),
    }
}

#[repr(C)]
pub struct BindingKeyframeValues {
    first: u32,
    second: u32,
    offset: u64,
    address: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_keyframe_pair(
    base: *mut u8,
    owner: u32,
    keyframe: u32,
) -> BindingKeyframeValues {
    let memory = RecordStorage(base);
    let index = memory.word(keyframe, 8);
    let offset = u64::from(binding_offset(u64::from(index)));
    BindingKeyframeValues {
        first: memory.word(keyframe, 0),
        second: memory.word(keyframe, 4),
        offset,
        address: offset + u64::from(memory.word(owner, 16)),
    }
}

#[repr(C)]
pub struct BindingInterpolation {
    span: f64,
    zero: f64,
    start_weight: f64,
    end_weight: f64,
    scale: f64,
    result_start: f64,
    result_end: f64,
    end: f64,
    written_span: f64,
    span_difference: f64,
}

unsafe fn binding_float(memory: RecordStorage, row: u32, offset: u32) -> f64 {
    f64::from(f32::from_bits(memory.word(row, offset)))
}

fn round_binding_float(value: f64) -> f64 {
    f64::from(value as f32)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_apply_binding_interpolation(
    base: *mut u8,
    address: u32,
    selected: f64,
) -> BindingInterpolation {
    let memory = RecordStorage(base);
    let zero = binding_float(memory, 0x8209_94b4, 0);
    let scale = binding_float(memory, 0x8209_94b4, 9708);
    let start = binding_float(memory, address, 4);
    let end = binding_float(memory, address, 28);
    let span = round_binding_float(round_binding_float(end - start) * scale);
    let (start_weight, end_weight) = if span == zero {
        (zero, zero)
    } else {
        (
            round_binding_float(
                round_binding_float(binding_float(memory, address, 12) - start) / span,
            ),
            round_binding_float(
                round_binding_float(end - binding_float(memory, address, 20)) / span,
            ),
        )
    };
    let span_difference = round_binding_float(end - selected);
    let written_span = round_binding_float(span_difference * scale);
    let result_start = round_binding_float(written_span.mul_add(start_weight, selected));
    memory.store(address, 12, (result_start as f32).to_bits());
    let result_end = round_binding_float(-written_span.mul_add(end_weight, -end));
    memory.store(address, 20, (result_end as f32).to_bits());
    BindingInterpolation {
        span,
        zero,
        start_weight,
        end_weight,
        scale,
        result_start,
        result_end,
        end,
        written_span,
        span_difference,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_binding_sample(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> f64 {
    let memory = RecordStorage(base);
    let sample = binding_float(memory, source, 0);
    memory.store(destination, 4, (sample as f32).to_bits());
    sample
}

#[repr(C)]
pub struct BindingBlock {
    descriptor: u64,
    flags: u32,
    first: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_block(
    base: *mut u8,
    owner: u32,
    offset: u32,
) -> BindingBlock {
    let memory = RecordStorage(base);
    let descriptor = u64::from(memory.word(owner, 8)) + u64::from(offset);
    BindingBlock {
        descriptor,
        flags: memory.word(descriptor as u32, 16),
        first: memory.word(descriptor as u32, 28),
    }
}

#[repr(C)]
pub struct BindingBlockPart {
    payload: u64,
    entry_header: u32,
    raw_count: u16,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_block_part(
    base: *mut u8,
    current: u64,
) -> BindingBlockPart {
    let memory = RecordStorage(base);
    let header = (read_binding_bound(memory, current as u32, 4) as u16 >> 1) as u32 + 1;
    let raw_count = read_binding_bound(memory, current as u32, 6) as u16;
    let payload = current.wrapping_add(u64::from(header * 8));
    BindingBlockPart {
        payload,
        entry_header: header,
        raw_count,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_part_count(base: *mut u8, current: u32) -> u16 {
    read_binding_bound(RecordStorage(base), current, 6) as u16
}

#[repr(C)]
pub struct BindingPartEntry {
    raw: u16,
    flag_bits: u16,
    handle: u16,
    use_handle: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_part_entry(
    base: *mut u8,
    payload: u32,
    index: u32,
) -> BindingPartEntry {
    let raw = read_binding_bound(RecordStorage(base), payload, index.wrapping_mul(2)) as u16;
    let flag_bits = if raw & 0x4000 != 0 { raw & 0x8000 } else { 0 };
    BindingPartEntry {
        raw,
        flag_bits,
        handle: raw & 0x3fff,
        use_handle: flag_bits != 0,
    }
}

#[repr(C)]
pub struct BindingPacketItem {
    flags: u32,
    value: u32,
    subcommand: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_packet_item(
    base: *mut u8,
    address: u32,
) -> BindingPacketItem {
    let memory = RecordStorage(base);
    let flags = memory.word(address, 0);
    BindingPacketItem {
        flags,
        value: memory.word(address, 4),
        subcommand: flags >> 5,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_packet_halfword(
    base: *mut u8,
    address: u32,
    offset: u32,
) -> u16 {
    read_binding_bound(RecordStorage(base), address, offset) as u16
}

#[repr(C)]
pub struct BindingPacketAtom {
    raw: u16,
    handle: u16,
    parameter: u8,
    alternate: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_packet_atom(
    base: *mut u8,
    payload: u32,
    offset: u32,
) -> BindingPacketAtom {
    let raw = read_binding_bound(RecordStorage(base), payload, offset) as u16;
    BindingPacketAtom {
        raw,
        handle: raw & 0x3fff,
        parameter: (raw >> 15) as u8,
        alternate: raw & 0x4000 != 0,
    }
}

#[repr(C)]
pub struct BindingConfiguration {
    span: u64,
    first: u32,
    last: u32,
    raw_flags: u32,
    first_packet: u32,
    mode: u8,
    limited: bool,
    forward: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_configuration(
    base: *mut u8,
    descriptor: u32,
) -> BindingConfiguration {
    let memory = RecordStorage(base);
    let raw_flags = memory.word(descriptor, 16);
    let first = memory.word(descriptor, 20);
    let last = memory.word(descriptor, 24);
    BindingConfiguration {
        span: u64::from(last).wrapping_sub(u64::from(first)),
        first,
        last,
        raw_flags,
        first_packet: memory.word(descriptor, 28),
        mode: (raw_flags >> 30) as u8,
        limited: raw_flags & (1 << 28) != 0,
        forward: raw_flags & (1 << 27) != 0,
    }
}

#[repr(C)]
pub struct BindingPreset {
    last_field: u32,
    descriptor: u32,
    compatible: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_binding_preset(
    base: *mut u8,
    node: u32,
    index: u32,
    target: u32,
    selected: bool,
) -> BindingPreset {
    let memory = RecordStorage(base);
    if !selected {
        let key = memory.word(node, 8);
        if key != index {
            return BindingPreset {
                last_field: key,
                descriptor: 0,
                compatible: false,
            };
        }
        let key = memory.word(node, 12);
        return BindingPreset {
            last_field: key,
            descriptor: 0,
            compatible: key == 0,
        };
    }
    let target_key = memory.word(node, 12);
    if target != target_key {
        return BindingPreset {
            descriptor: 0,
            last_field: target_key,
            compatible: false,
        };
    }
    let key = memory.word(node, 8);
    BindingPreset {
        last_field: key,
        descriptor: if index == key {
            memory.word(node, 16)
        } else {
            0
        },
        compatible: index == key,
    }
}
