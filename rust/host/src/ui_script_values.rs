//! Tagged values and stack operations for the Gameface scripting runtime.

use crate::ui_records::RecordStorage;
use crate::ui_vectors::{load, single, store};

const TOP: u32 = 8;
const STACK_BASE: u32 = 12;
const GLOBAL_STATE: u32 = 16;
const FRAME: u32 = 20;
const STACK_LIMIT: u32 = 28;
const STACK_ALLOCATION: u32 = 32;
const FIRST_CALL_FRAME: u32 = 40;
const STACK_CAPACITY: u32 = 44;
const OPEN_UPVALUES: u32 = 84;
const CALL_FRAME_SIZE: u32 = 24;
const VALUE_SIZE: u32 = 8;
const NUMBER: u32 = 3;
const STRING: u32 = 4;
const TABLE: u32 = 5;
const NO_VALUE: u32 = (-2113339392_i64 + 1876) as u32;

#[repr(C)]
pub struct ScriptStackRelocation {
    frame_limit_register: u64,
    last_relocated_slot: u64,
    stack_base: u64,
    base_slot: i64,
    base_distance: u64,
    allocation: u64,
    base_offset: u64,
    comparison_frame: u32,
    comparison_limit: u32,
    carry: bool,
}

fn relocated_stack_slot(address: u32, old_allocation: u64, allocation: u32) -> u64 {
    let distance = address.wrapping_sub(old_allocation as u32);
    u64::from(distance & !7) + u64::from(allocation)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_relocate_script_stack(
    base: *mut u8,
    state: u32,
    old_allocation: u64,
    frame_limit_register: u64,
    last_relocated_slot: u64,
) -> ScriptStackRelocation {
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let allocation = memory.word(state, STACK_ALLOCATION);
    let mut upvalue = memory.word(state, OPEN_UPVALUES);
    memory.store(
        state,
        TOP,
        relocated_stack_slot(top, old_allocation, allocation) as u32,
    );
    let mut last_relocated_slot = last_relocated_slot;
    while upvalue != 0 {
        let saved_slot = memory.word(upvalue, 8);
        let allocation = memory.word(state, STACK_ALLOCATION);
        last_relocated_slot = relocated_stack_slot(saved_slot, old_allocation, allocation);
        memory.store(upvalue, 8, last_relocated_slot as u32);
        upvalue = memory.word(upvalue, 0);
    }
    let mut frame = u64::from(memory.word(state, FIRST_CALL_FRAME));
    let mut limit = memory.word(state, FRAME);
    let mut frame_limit_register = frame_limit_register;
    while (frame as u32) <= limit {
        let frame_address = frame as u32;
        let top = memory.word(frame_address, 8);
        let bottom = memory.word(frame_address, 0);
        let function = memory.word(frame_address, 4);
        let allocation = memory.word(state, STACK_ALLOCATION);
        memory.store(
            frame_address,
            8,
            relocated_stack_slot(top, old_allocation, allocation) as u32,
        );
        let allocation = memory.word(state, STACK_ALLOCATION);
        memory.store(
            frame_address,
            0,
            relocated_stack_slot(bottom, old_allocation, allocation) as u32,
        );
        let allocation = memory.word(state, STACK_ALLOCATION);
        last_relocated_slot = relocated_stack_slot(function, old_allocation, allocation);
        memory.store(frame_address, 4, last_relocated_slot as u32);
        frame += u64::from(CALL_FRAME_SIZE);
        limit = memory.word(state, FRAME);
        frame_limit_register = u64::from(limit);
    }
    let bottom = memory.word(state, STACK_BASE);
    let allocation = memory.word(state, STACK_ALLOCATION);
    let base_distance = u64::from(bottom).wrapping_sub(old_allocation);
    let stack_base = relocated_stack_slot(bottom, old_allocation, allocation);
    memory.store(state, STACK_BASE, stack_base as u32);
    let signed_distance = base_distance as i32;
    ScriptStackRelocation {
        frame_limit_register,
        last_relocated_slot,
        stack_base,
        base_slot: i64::from(signed_distance >> 3),
        base_distance,
        allocation: u64::from(allocation),
        base_offset: u64::from(base_distance as u32 & !7),
        comparison_frame: frame as u32,
        comparison_limit: limit,
        carry: signed_distance < 0 && signed_distance & 7 != 0,
    }
}

#[repr(C)]
pub struct ScriptStackResize {
    capacity: u64,
    capacity_with_sentinel: u64,
    new_bytes: u64,
    old_capacity: u32,
    allocation: u32,
}

const STACK_CAPACITY_LIMIT: u32 = 0x1fff_ffff;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_plan_script_stack_resize(
    base: *mut u8,
    state: u32,
    requested: u64,
) -> ScriptStackResize {
    let memory = RecordStorage(base);
    let capacity = requested.wrapping_add(6);
    let capacity_with_sentinel = capacity.wrapping_add(1);
    let allocation = memory.word(state, STACK_ALLOCATION);
    let old_capacity = if capacity_with_sentinel as u32 <= STACK_CAPACITY_LIMIT {
        memory.word(state, STACK_CAPACITY)
    } else {
        0
    };
    ScriptStackResize {
        capacity,
        capacity_with_sentinel,
        new_bytes: u64::from((capacity as u32) << 3),
        old_capacity,
        allocation,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_replace_script_stack_allocation(
    base: *mut u8,
    state: u32,
    allocation: u64,
    requested: u32,
    capacity: u32,
) -> u64 {
    let memory = RecordStorage(base);
    memory.store(state, STACK_ALLOCATION, allocation as u32);
    memory.store(state, STACK_CAPACITY, capacity);
    let limit = allocation.wrapping_add(u64::from(requested << 3));
    memory.store(state, STACK_LIMIT, limit as u32);
    limit
}

#[repr(C)]
pub struct ScriptValue {
    pub(crate) payload: u32,
    pub(crate) kind: u32,
}

#[repr(u8)]
#[derive(Clone, Copy)]
pub enum BridgeValueKind {
    Nil,
    Integer,
    Number,
    Boolean,
    String,
    Handle,
    Unsupported,
    Missing,
}

#[no_mangle]
pub extern "C" fn fable2_ui_host_value_kind(kind: u8) -> BridgeValueKind {
    match kind {
        0 => BridgeValueKind::Nil,
        1 | 2 => BridgeValueKind::Integer,
        3 => BridgeValueKind::Number,
        4 => BridgeValueKind::Boolean,
        5 => BridgeValueKind::String,
        6 => BridgeValueKind::Handle,
        _ => BridgeValueKind::Unsupported,
    }
}

#[repr(C)]
pub struct ScriptBridgeValueKind {
    tag: u32,
    kind: BridgeValueKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_bridge_value_kind(
    base: *mut u8,
    slot: u32,
) -> ScriptBridgeValueKind {
    if slot == NO_VALUE {
        return ScriptBridgeValueKind {
            tag: 0,
            kind: BridgeValueKind::Missing,
        };
    }
    let tag = RecordStorage(base).word(slot, 4);
    let kind = match tag {
        0 => BridgeValueKind::Nil,
        1 => BridgeValueKind::Boolean,
        2 | 7 => BridgeValueKind::Handle,
        3 => BridgeValueKind::Number,
        4 => BridgeValueKind::String,
        _ => BridgeValueKind::Unsupported,
    };
    ScriptBridgeValueKind { tag, kind }
}

#[repr(C)]
pub struct HostValuePush {
    next: u64,
    number: f64,
    rounded: f64,
    slot: u32,
    input: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_host_value(
    base: *mut u8,
    state: u32,
    argument: u32,
    kind: BridgeValueKind,
) -> HostValuePush {
    let memory = RecordStorage(base);
    let slot = memory.word(state, TOP);
    let mut result = HostValuePush {
        next: 0,
        number: 0.0,
        rounded: 0.0,
        slot,
        input: 0,
        tag: 0,
    };
    match kind {
        BridgeValueKind::Nil => memory.store(slot, 4, 0),
        BridgeValueKind::Integer => {
            result.input = memory.word(argument, 0);
            result.number = f64::from(result.input as i32);
            result.rounded = single(result.number);
            result.tag = NUMBER;
            store(memory, slot, 0, result.rounded);
            memory.store(slot, 4, result.tag);
        }
        BridgeValueKind::Number => {
            result.number = load(memory, argument, 0);
            result.tag = NUMBER;
            store(memory, slot, 0, result.number);
            memory.store(slot, 4, result.tag);
        }
        BridgeValueKind::Boolean => {
            result.input = memory.word(argument, 0);
            result.tag = 1;
            memory.store(slot, 4, result.tag);
            memory.store(slot, 0, u32::from(result.input != 0));
        }
        BridgeValueKind::Handle => {
            result.input = memory.word(argument, 0);
            result.tag = 2;
            memory.store(slot, 4, result.tag);
            memory.store(slot, 0, result.input);
        }
        _ => return result,
    }
    result.next = fable2_ui_script_step_top(base, state, VALUE_SIZE as i32);
    result
}

#[repr(C)]
pub struct ScriptPoolString {
    bytes: u64,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_host_pool_string(
    base: *mut u8,
    argument: u32,
) -> ScriptPoolString {
    const EMPTY: u64 = (-2_113_929_216_i64 + 3224) as u64;
    let memory = RecordStorage(base);
    let allocation = memory.word(argument, 0);
    let bytes = memory.word(allocation, 0);
    let bytes = if bytes == 0 { EMPTY } else { u64::from(bytes) };
    let length = crate::ui_pool::fable2_ui_measure_pool_string(base, bytes as u32);
    ScriptPoolString { bytes, length }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_string_payload(base: *mut u8, slot: u32) -> u32 {
    RecordStorage(base).word(slot, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_export_script_value(base: *mut u8, output: u32, value: u32) {
    RecordStorage(base).store(output, 0, value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_export_script_boolean(
    base: *mut u8,
    output: u32,
    value: u32,
) -> u32 {
    let value = u32::from(value != 0);
    fable2_ui_export_script_value(base, output, value);
    value
}

pub(crate) unsafe fn copy_value(
    storage: RecordStorage,
    destination: u32,
    source: u32,
) -> ScriptValue {
    let payload = storage.word(source, 0);
    storage.store(destination, 0, payload);
    let kind = storage.word(source, 4);
    storage.store(destination, 4, kind);
    ScriptValue { payload, kind }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_script_value(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> ScriptValue {
    copy_value(RecordStorage(base), destination, source)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_script_value(
    base: *mut u8,
    destination: u32,
    payload: u32,
    kind: u32,
) {
    let storage = RecordStorage(base);
    storage.store(destination, 0, payload);
    storage.store(destination, 4, kind);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_value_tag(base: *mut u8, value: u32) -> u32 {
    RecordStorage(base).word(value, 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_hash_target(
    base: *mut u8,
    state: u32,
    restore_frame: bool,
) -> u32 {
    let storage = RecordStorage(base);
    if restore_frame {
        let frame = storage.word(state, 20);
        let top = storage.word(frame, 0);
        storage.store(state, TOP, top);
        top
    } else {
        storage.word(state, TOP)
    }
}

#[repr(C)]
pub struct ScriptHashMargin {
    limit: u32,
    top: u32,
    bytes: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_script_hash(
    base: *mut u8,
    state: u32,
    destination: u32,
    hash: u32,
) -> ScriptHashMargin {
    let storage = RecordStorage(base);
    fable2_ui_write_script_value(base, destination, hash, 4);
    let limit = storage.word(state, STACK_LIMIT);
    let top = storage.word(state, TOP);
    ScriptHashMargin {
        limit,
        top,
        bytes: u64::from(limit).wrapping_sub(u64::from(top)),
    }
}

#[repr(C)]
pub struct ScriptHashGrowth {
    capacity: u32,
    request: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_hash_growth(
    base: *mut u8,
    state: u32,
) -> ScriptHashGrowth {
    let capacity = RecordStorage(base).word(state, STACK_CAPACITY);
    let request = if capacity as i32 >= 1 {
        u64::from(capacity.wrapping_mul(2))
    } else {
        u64::from(capacity) + 1
    };
    ScriptHashGrowth { capacity, request }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_script_hash_slot(base: *mut u8, slot: u32) -> u32 {
    let storage = RecordStorage(base);
    let tag = storage.word(slot, 4);
    if tag == 0 {
        storage.store(slot, 0, 1);
        storage.store(slot, 4, 1);
    }
    tag
}

#[repr(C)]
pub struct ScriptNamedTable {
    position: u64,
    tag: u32,
    exists: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_provision_script_table(
    base: *mut u8,
    state: u32,
    sentinel: u32,
) -> ScriptNamedTable {
    let storage = RecordStorage(base);
    let position = u64::from(storage.word(state, TOP)).wrapping_sub(8);
    let exists = position as u32 == sentinel;
    let tag = if exists {
        0
    } else {
        storage.word(position as u32, 4)
    };
    if !exists && tag == 0 {
        storage.store(state, TOP, position as u32);
    }
    ScriptNamedTable {
        position,
        tag,
        exists,
    }
}

#[repr(C)]
pub struct ScriptDuplicate {
    payload: u32,
    tag: u32,
    top: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_duplicate_script_table(
    base: *mut u8,
    state: u32,
) -> ScriptDuplicate {
    let storage = RecordStorage(base);
    let slot = storage.word(state, TOP);
    let payload = storage.word(slot, 0_u32.wrapping_sub(8));
    storage.store(slot, 0, payload);
    let tag = storage.word(slot, 0_u32.wrapping_sub(4));
    storage.store(slot, 4, tag);
    let top = fable2_ui_script_step_top(base, state, VALUE_SIZE as i32);
    ScriptDuplicate { payload, tag, top }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_nil_tag(base: *mut u8, state: u32) -> u64 {
    let storage = RecordStorage(base);
    storage.store(storage.word(state, TOP), 4, 0);
    fable2_ui_script_step_top(base, state, VALUE_SIZE as i32)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_step_top(base: *mut u8, state: u32, bytes: i32) -> u64 {
    let storage = RecordStorage(base);
    let top = u64::from(storage.word(state, TOP)).wrapping_add(bytes as u64);
    storage.store(state, TOP, top as u32);
    top
}

#[repr(C)]
pub struct ScriptLookupCheckpoint {
    difference: u64,
    top: u32,
    base: u32,
    depth: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lookup_checkpoint(
    base: *mut u8,
    state: u32,
) -> ScriptLookupCheckpoint {
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let base = memory.word(state, STACK_BASE);
    let difference = u64::from(top).wrapping_sub(u64::from(base));
    let low = difference as i32;
    ScriptLookupCheckpoint {
        difference,
        top,
        base,
        depth: low >> 3,
        carry: low < 0 && low & 7 != 0,
    }
}

#[repr(C)]
pub struct WidgetParentCheck {
    last_parent: u64,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_parent_check(
    base: *mut u8,
    candidate: u64,
    widget: u32,
) -> WidgetParentCheck {
    let memory = RecordStorage(base);
    let mut current = candidate;
    loop {
        if current as u32 == widget {
            return WidgetParentCheck {
                last_parent: current,
                found: true,
            };
        }
        current = u64::from(memory.word(current as u32, 12));
        if current == 0 {
            return WidgetParentCheck {
                last_parent: 0,
                found: false,
            };
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_parent_kind(base: *mut u8, widget: u32) -> u8 {
    RecordStorage(base).byte(widget, 30)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_assignment_depth(base: *mut u8, increment: bool) -> u64 {
    const DEPTH: u32 = 0x83496fa8;
    let memory = RecordStorage(base);
    let depth = u64::from(memory.word(DEPTH, 0));
    let next = if increment {
        depth + 1
    } else {
        depth.wrapping_sub(1)
    };
    memory.store(DEPTH, 0, next as u32);
    next
}

#[repr(C)]
pub struct WidgetCallbackProbe {
    matched_or_last: u32,
    reserved: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_callback_probe(
    base: *mut u8,
    key: u32,
) -> WidgetCallbackProbe {
    const RESERVED_KEYS: [u32; 4] = [0x834be47c, 0x834be474, 0x834be478, 0x834be480];
    let memory = RecordStorage(base);
    let mut last = 0;
    for address in RESERVED_KEYS {
        last = memory.word(address, 0);
        if key == last {
            break;
        }
    }
    WidgetCallbackProbe {
        matched_or_last: last,
        reserved: last == key,
    }
}

#[repr(C)]
pub struct WidgetCallbackRecord {
    state: u32,
    widget: u32,
    hash: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_write_callback_record(
    base: *mut u8,
    record: u32,
    input: WidgetCallbackRecord,
) {
    let memory = RecordStorage(base);
    memory.store(record, 12, input.hash);
    memory.store(record, 4, input.widget);
    memory.store(record, 16, input.state);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_write_callback_options(
    base: *mut u8,
    record: u32,
    index: u16,
    inherited: bool,
) {
    let memory = RecordStorage(base);
    memory.store_half(record, 22, index);
    memory.store_half(record, 20, u16::from(!inherited));
}

#[repr(C)]
pub struct WidgetCallbackShift {
    count: u32,
    table: u32,
    destination: u64,
    source: u64,
    remaining: u64,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_callback_shift(
    base: *mut u8,
    group: u32,
    slot: u64,
    offset: u32,
) -> WidgetCallbackShift {
    let memory = RecordStorage(base);
    let count = memory.word(group, 40);
    let table = memory.word(group, 32);
    let remaining = u64::from(count).wrapping_sub(slot);
    let destination = u64::from(offset) + u64::from(table);
    WidgetCallbackShift {
        count,
        table,
        destination,
        source: destination + 4,
        remaining,
        bytes: (remaining as u32).wrapping_sub(1).wrapping_mul(4),
    }
}

#[repr(C)]
pub struct WidgetCallbackStatus {
    top: u32,
    leading_zeros: u32,
    accepted: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_push_callback_status(
    base: *mut u8,
    state: u32,
    status: u32,
    tag: u32,
) -> WidgetCallbackStatus {
    let memory = RecordStorage(base);
    let accepted = status == 0;
    let top = memory.word(state, TOP);
    memory.store(top, 0, u32::from(accepted));
    memory.store(top, 4, tag);
    WidgetCallbackStatus {
        top: memory.word(state, TOP),
        leading_zeros: status.leading_zeros(),
        accepted,
    }
}

#[repr(C)]
pub struct WidgetRawFilter {
    expected: u32,
    packed_value: u32,
    actual: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_raw_filter(
    base: *mut u8,
    widget: u32,
    input: u32,
) -> WidgetRawFilter {
    let memory = RecordStorage(base);
    let expected = memory.word(widget, 12);
    let packed_value = if expected != 0 {
        memory.word(input, 0)
    } else {
        0
    };
    WidgetRawFilter {
        expected,
        packed_value,
        actual: packed_value >> 5,
    }
}

#[repr(C)]
pub struct WidgetRawInteger {
    /// The guest keeps both the exact integer conversion and its rounded single precision value.
    number: f64,
    rounded: f64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_raw_integer(integer: i64) -> WidgetRawInteger {
    let number = integer as f64;
    WidgetRawInteger {
        number,
        rounded: f64::from(number as f32),
    }
}

#[repr(C)]
pub struct WidgetRawBooleans {
    left_leading_zeros: u32,
    right_leading_zeros: u32,
    left_value: u32,
    right_value: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_raw_booleans(left: u32, right: u32) -> WidgetRawBooleans {
    WidgetRawBooleans {
        left_leading_zeros: left.leading_zeros(),
        right_leading_zeros: right.leading_zeros(),
        left_value: u32::from(left != 0),
        right_value: u32::from(right != 0),
    }
}

#[repr(C)]
pub struct WidgetEventFlags {
    descriptor: u32,
    flags: u16,
    family: u8,
    active: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_event_flags(
    base: *mut u8,
    widget: u32,
) -> WidgetEventFlags {
    let memory = RecordStorage(base);
    let descriptor = memory.word(widget, 8);
    let flags = memory.half(descriptor, 28);
    let family = (flags >> 12) as u8;
    WidgetEventFlags {
        descriptor,
        flags,
        family,
        active: family & 1 != 0,
    }
}

#[repr(C)]
pub struct WidgetEventValue {
    top: u32,
    value: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_widget_event_value(
    base: *mut u8,
    state: u32,
    arguments: u32,
) -> WidgetEventValue {
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let value = memory.word(arguments, 0);
    memory.store(top, 4, 2);
    memory.store(top, 0, value);
    let current = memory.word(state, TOP);
    let next = u64::from(current) + u64::from(VALUE_SIZE);
    memory.store(state, TOP, next as u32);
    WidgetEventValue {
        top: current,
        value,
        next,
    }
}

#[repr(C)]
pub struct WidgetEventCall {
    first: u64,
    anchor_offset: u64,
    top: u32,
    anchor: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_event_call(
    base: *mut u8,
    state: u32,
    count: u64,
    frame_slot: u32,
) -> WidgetEventCall {
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let anchor = memory.word(state, 32);
    let count_bytes = u64::from((count as u32).wrapping_add(1).wrapping_mul(VALUE_SIZE));
    let first = u64::from(top).wrapping_sub(count_bytes);
    memory.store(frame_slot, 4, 0);
    memory.store(frame_slot, 0, first as u32);
    WidgetEventCall {
        first,
        anchor_offset: first.wrapping_sub(u64::from(anchor)),
        top,
        anchor,
    }
}

#[repr(C)]
pub struct WidgetRegistration {
    callback_page: i64,
    finish_page: i64,
    scope_name: i32,
    methods: i32,
    finish_scope: i32,
    finish_class: i32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_registration(entry: u32) -> WidgetRegistration {
    match entry {
        0x82bb_46a8 => WidgetRegistration {
            callback_page: -2101673984,
            finish_page: -2112880640,
            scope_name: -9996,
            methods: -9968,
            finish_scope: -9984,
            finish_class: -10004,
        },
        0x82bb_5c90 => WidgetRegistration {
            callback_page: -2101673984,
            finish_page: -2112880640,
            scope_name: -9716,
            methods: -9688,
            finish_scope: -9704,
            finish_class: -9724,
        },
        _ => WidgetRegistration {
            callback_page: -2101608448,
            finish_page: -2113011712,
            scope_name: -8240,
            methods: -8208,
            finish_scope: -8224,
            finish_class: -3232,
        },
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub struct WidgetFieldRegistration {
    name_page: i64,
    name_offset: i32,
    value_offset: i32,
    index: u32,
}

const WIDGET_REGISTRATION_FIELDS: [WidgetFieldRegistration; 7] = [
    WidgetFieldRegistration {
        name_page: -2113142784,
        name_offset: -9496,
        value_offset: -22984,
        index: 7,
    },
    WidgetFieldRegistration {
        name_page: -2112946176,
        name_offset: 12548,
        value_offset: -22360,
        index: 10,
    },
    WidgetFieldRegistration {
        name_page: -2113929216,
        name_offset: 4196,
        value_offset: -20328,
        index: 10,
    },
    WidgetFieldRegistration {
        name_page: -2113142784,
        name_offset: 26372,
        value_offset: -21408,
        index: 5,
    },
    WidgetFieldRegistration {
        name_page: -2113142784,
        name_offset: 26380,
        value_offset: -21104,
        index: 5,
    },
    WidgetFieldRegistration {
        name_page: -2113142784,
        name_offset: 26388,
        value_offset: -20808,
        index: 5,
    },
    WidgetFieldRegistration {
        name_page: -2113142784,
        name_offset: 12888,
        value_offset: -20656,
        index: 4,
    },
];

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_field_registration(
    entry: u32,
    index: u32,
    output: *mut WidgetFieldRegistration,
) -> bool {
    let index = index as usize;
    let (name, value) = match entry {
        0x82bb_46a8 => (
            index,
            [19208, 19832, 23392, 20784, 21088, 21384, 21536].get(index),
        ),
        0x82bb_5c90 => (
            if index == 3 { 6 } else { index },
            [24528, 25312, 26472, 26280].get(index),
        ),
        _ => (index, None),
    };
    let Some(mut field) = WIDGET_REGISTRATION_FIELDS.get(name).copied() else {
        return false;
    };
    if let Some(&offset) = value {
        field.value_offset = offset;
    } else if entry != 0x82bb_a1d8 {
        return false;
    }
    output.write(field);
    true
}

#[repr(C)]
pub struct WidgetMethodRegistration {
    name: u32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_method_registration(
    base: *mut u8,
    method: u32,
) -> WidgetMethodRegistration {
    let memory = RecordStorage(base);
    let name = memory.word(method, 0);
    WidgetMethodRegistration {
        name,
        value: if name != 0 { memory.word(method, 4) } else { 0 },
    }
}

#[repr(C)]
pub struct WidgetFieldPair {
    first: u64,
    last: u64,
    top: u32,
    base: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_field_pair(base: *mut u8, state: u32) -> WidgetFieldPair {
    let memory = RecordStorage(base);
    let frame = memory.word(state, STACK_BASE);
    let top = memory.word(state, TOP);
    WidgetFieldPair {
        first: u64::from(top).wrapping_sub(16),
        last: u64::from(top).wrapping_sub(8),
        top,
        base: frame,
    }
}

#[repr(C)]
pub struct WidgetArgumentName {
    characters: u64,
    object: u32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_argument_name(
    base: *mut u8,
    slot: u32,
) -> WidgetArgumentName {
    let object = RecordStorage(base).word(slot, 0);
    let characters = u64::from(object) + 16;
    WidgetArgumentName {
        characters,
        object,
        carry: characters > u64::from(u32::MAX),
    }
}

#[repr(C)]
pub struct WidgetArgumentSlot {
    position: u64,
    top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_argument_slot(
    base: *mut u8,
    state: u32,
    index: u32,
) -> WidgetArgumentSlot {
    let memory = RecordStorage(base);
    let first = memory.word(state, STACK_BASE);
    WidgetArgumentSlot {
        position: u64::from(first) + u64::from(index) * u64::from(VALUE_SIZE),
        top: memory.word(state, TOP),
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_optional_arguments(depth: i32) -> u8 {
    match depth {
        3 => 1,
        4 => 2,
        _ => 0,
    }
}

#[repr(C)]
pub struct WidgetDescriptorMatch {
    candidate: u32,
    input_field: u32,
    candidate_field: u32,
    value_index: u32,
    matches: bool,
    input_is_first_word: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_match_widget_descriptor(
    base: *mut u8,
    group: u32,
    descriptor: u32,
    offset: u32,
) -> WidgetDescriptorMatch {
    const DESCRIPTORS: u32 = 32;
    let memory = RecordStorage(base);
    let table = memory.word(group, DESCRIPTORS);
    let candidate = memory.word(table, offset);
    let mut fields = (0, 0);
    let mut matches = true;
    for field in [4, 12] {
        fields = (
            memory.word(descriptor, field),
            memory.word(candidate, field),
        );
        if fields.0 != fields.1 {
            matches = false;
            break;
        }
    }
    let input_is_first_word = !matches;
    if matches {
        for field in [22, 20] {
            fields = (
                u32::from(memory.half(descriptor, field)),
                u32::from(memory.half(candidate, field)),
            );
            if fields.0 != fields.1 {
                matches = false;
                break;
            }
        }
    }
    WidgetDescriptorMatch {
        candidate,
        input_field: fields.0,
        candidate_field: fields.1,
        value_index: if matches {
            memory.word(candidate, 0)
        } else {
            0
        },
        matches,
        input_is_first_word,
    }
}

#[repr(C)]
pub struct ScriptLookupArgument {
    slot: u64,
    top: u32,
    table: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lookup_argument(
    base: *mut u8,
    state: u32,
    use_environment: bool,
) -> ScriptLookupArgument {
    const ENVIRONMENT: u32 = 68;
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let table = if use_environment {
        memory.word(state, ENVIRONMENT)
    } else {
        memory.word(top.wrapping_sub(2 * VALUE_SIZE), 0)
    };
    ScriptLookupArgument {
        slot: u64::from(top).wrapping_sub(u64::from(VALUE_SIZE)),
        top,
        table,
    }
}

#[repr(C)]
pub struct ScriptLookupValue {
    next_top: u64,
    top: u32,
    nil_slot: u32,
    value: ScriptValue,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lookup_store_value(
    base: *mut u8,
    state: u32,
    value: u32,
    begin_search: bool,
) -> ScriptLookupValue {
    let memory = RecordStorage(base);
    let top = memory.word(state, TOP);
    let value = copy_value(memory, top.wrapping_sub(VALUE_SIZE), value);
    let mut nil_slot = 0;
    let mut next_top = u64::from(top);
    if begin_search {
        nil_slot = memory.word(state, TOP);
        memory.store(nil_slot, 4, 0);
        next_top = fable2_ui_script_step_top(base, state, VALUE_SIZE as i32);
    }
    ScriptLookupValue {
        next_top,
        top,
        nil_slot,
        value,
    }
}

#[repr(u8)]
enum ScriptLookupAction {
    Exhausted,
    Compare,
    Retry,
    Found,
}

#[repr(C)]
pub struct ScriptLookupStep {
    top: u64,
    action: ScriptLookupAction,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lookup_step(
    base: *mut u8,
    state: u32,
    result: i32,
    comparing: bool,
) -> ScriptLookupStep {
    let action = match (comparing, result != 0) {
        (false, false) => ScriptLookupAction::Exhausted,
        (false, true) => ScriptLookupAction::Compare,
        (true, false) => ScriptLookupAction::Retry,
        (true, true) => ScriptLookupAction::Found,
    };
    let top = match action {
        ScriptLookupAction::Exhausted | ScriptLookupAction::Retry => {
            fable2_ui_script_step_top(base, state, -(VALUE_SIZE as i32))
        }
        ScriptLookupAction::Compare => fable2_ui_script_step_top(base, state, VALUE_SIZE as i32),
        ScriptLookupAction::Found => 0,
    };
    ScriptLookupStep { top, action }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_table(
    base: *mut u8,
    state: u32,
    destination: u32,
    table: u32,
) -> u64 {
    fable2_ui_write_script_value(base, destination, table, TABLE);
    fable2_ui_script_step_top(base, state, VALUE_SIZE as i32)
}

#[repr(C)]
pub struct ScriptStackShift {
    position: u64,
    payload: u32,
    tag: u32,
    compare_left: u32,
    compare_right: u32,
    scratch: u32,
    moved: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_remove_slot(
    base: *mut u8,
    state: u32,
    slot: u64,
) -> ScriptStackShift {
    let storage = RecordStorage(base);
    let top = storage.word(state, TOP);
    let mut position = slot.wrapping_add(u64::from(VALUE_SIZE));
    let mut bound = top;
    let mut last = ScriptValue {
        payload: top,
        kind: 0,
    };
    let moved = (position as u32) < bound;
    while (position as u32) < bound {
        last = copy_value(
            storage,
            (position as u32).wrapping_sub(VALUE_SIZE),
            position as u32,
        );
        position = position.wrapping_add(u64::from(VALUE_SIZE));
        bound = storage.word(state, TOP);
    }
    ScriptStackShift {
        position: fable2_ui_script_step_top(base, state, -(VALUE_SIZE as i32)),
        payload: last.payload,
        tag: last.kind,
        compare_left: position as u32,
        compare_right: bound,
        scratch: bound,
        moved,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_insert_slot(
    base: *mut u8,
    state: u32,
    slot: u64,
) -> ScriptStackShift {
    let storage = RecordStorage(base);
    let mut position = storage.word(state, TOP);
    let moved = position > slot as u32;
    let mut scratch = 0;
    while position > slot as u32 {
        let source = position.wrapping_sub(VALUE_SIZE);
        scratch = copy_value(storage, position, source).kind;
        position = source;
    }
    let top = storage.word(state, TOP);
    let last = copy_value(storage, slot as u32, top);
    ScriptStackShift {
        position: u64::from(top),
        payload: last.payload,
        tag: last.kind,
        compare_left: position,
        compare_right: slot as u32,
        scratch,
        moved,
    }
}

#[repr(C)]
pub struct ScriptStackReservation {
    used_bytes: u64,
    free_bytes: u64,
    requested_slots: u64,
    requested_bytes: u32,
    top: u32,
    limit: u32,
    depth_with_request: i32,
    capacity: u32,
    carry: bool,
    allowed: bool,
    grow: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_reserve_slots(
    base: *mut u8,
    state: u32,
    requested: u64,
) -> ScriptStackReservation {
    let storage = RecordStorage(base);
    let top = storage.word(state, TOP);
    let used_bytes = u64::from(top).wrapping_sub(u64::from(storage.word(state, STACK_BASE)));
    let depth = i64::from((used_bytes as i32) >> 3);
    let depth_with_request = (depth as u64).wrapping_add(requested) as i32;
    let mut result = ScriptStackReservation {
        used_bytes,
        free_bytes: 0,
        requested_slots: 0,
        requested_bytes: 0,
        top,
        limit: 0,
        depth_with_request,
        capacity: 0,
        carry: (used_bytes as i32) < 0 && used_bytes & 7 != 0,
        allowed: depth_with_request <= 2048,
        grow: false,
    };
    if result.allowed {
        result.limit = storage.word(state, STACK_LIMIT);
        result.free_bytes = u64::from(result.limit).wrapping_sub(u64::from(top));
        result.requested_bytes = (requested as u32).wrapping_mul(VALUE_SIZE);
        result.grow = result.free_bytes as i32 <= result.requested_bytes as i32;
        if result.grow {
            result.capacity = storage.word(state, STACK_CAPACITY);
            result.requested_slots = if requested as i32 > result.capacity as i32 {
                u64::from(result.capacity).wrapping_add(requested)
            } else {
                u64::from(result.capacity.wrapping_mul(2))
            };
        }
    }
    result
}

#[repr(C)]
pub struct ScriptFrameLimit {
    previous: u32,
    frame: u32,
    required: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_update_frame_limit(
    base: *mut u8,
    state: u32,
    bytes: u32,
) -> ScriptFrameLimit {
    let storage = RecordStorage(base);
    let frame = storage.word(state, FRAME);
    let required = u64::from(storage.word(state, TOP)) + u64::from(bytes);
    let previous = storage.word(frame, 8);
    if previous < required as u32 {
        storage.store(frame, 8, required as u32);
    }
    ScriptFrameLimit {
        previous,
        frame,
        required,
    }
}

#[repr(C)]
pub struct ScriptPredicate {
    tested: u32,
    compare_to: u32,
    tag_read: bool,
    result: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_has_number_or_string(
    base: *mut u8,
    value: u32,
) -> ScriptPredicate {
    if value == NO_VALUE {
        return ScriptPredicate {
            tested: value,
            compare_to: NO_VALUE,
            tag_read: false,
            result: false,
        };
    }
    let tag = fable2_ui_script_value_tag(base, value);
    ScriptPredicate {
        tested: tag,
        compare_to: if tag == STRING { STRING } else { NUMBER },
        tag_read: true,
        result: tag == NUMBER || tag == STRING,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_truthiness(base: *mut u8, value: u32) -> ScriptPredicate {
    let storage = RecordStorage(base);
    let tag = storage.word(value, 4);
    match tag {
        0 => ScriptPredicate {
            tested: 0,
            compare_to: 0,
            tag_read: true,
            result: false,
        },
        1 => {
            let payload = storage.word(value, 0);
            ScriptPredicate {
                tested: payload,
                compare_to: 0,
                tag_read: false,
                result: payload != 0,
            }
        }
        _ => ScriptPredicate {
            tested: tag,
            compare_to: 1,
            tag_read: true,
            result: true,
        },
    }
}

#[repr(C)]
pub struct ScriptEquivalence {
    left_number: f64,
    right_number: f64,
    left: u32,
    right: u32,
    jump_entry: u32,
    tag: u32,
    kind: u8,
    equal: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_value_equivalence(
    base: *mut u8,
    left: u32,
    right: u32,
    jump_table: u32,
) -> ScriptEquivalence {
    let storage = RecordStorage(base);
    let left_tag = storage.word(left, 4);
    let right_tag = storage.word(right, 4);
    let mut value = ScriptEquivalence {
        left_number: 0.0,
        right_number: 0.0,
        left: left_tag,
        right: right_tag,
        jump_entry: 0,
        tag: left_tag,
        kind: 0,
        equal: false,
    };
    if left_tag != right_tag {
        return value;
    }
    if left_tag <= NUMBER {
        value.jump_entry = storage.word(jump_table, left_tag * 4);
    }
    match left_tag {
        0 => {
            value.kind = 1;
            value.equal = true;
        }
        NUMBER => {
            value.kind = 2;
            value.left_number = f64::from(f32::from_bits(storage.word(left, 0)));
            value.right_number = f64::from(f32::from_bits(storage.word(right, 0)));
            value.equal = value.left_number == value.right_number;
        }
        _ => {
            value.kind = if left_tag <= NUMBER { 3 } else { 4 };
            value.left = storage.word(left, 0);
            value.right = storage.word(right, 0);
            value.equal = value.left == value.right;
        }
    }
    value
}

#[repr(C)]
pub struct ScriptInteger {
    pub(crate) number: f64,
    pub(crate) integer: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_integer(base: *mut u8, value: u32) -> ScriptInteger {
    let payload = RecordStorage(base).word(value, 0);
    let number = f64::from(f32::from_bits(payload));
    ScriptInteger {
        number,
        integer: script_integer(number),
    }
}

fn script_integer(number: f64) -> i64 {
    if number.is_nan() {
        0x8000_0000
    } else if number >= f64::from(i32::MAX) {
        i64::from(i32::MAX)
    } else {
        i64::from(truncate_i32(number))
    }
}

// Constructed by the guest frame adapter.
#[allow(dead_code)]
#[repr(u8)]
pub enum WidgetActionKey {
    Scaled,
    Default,
    Text,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_action_key(base: *mut u8, key: WidgetActionKey) -> u32 {
    let address = match key {
        WidgetActionKey::Scaled => 0x834b_e4b8,
        WidgetActionKey::Default => 0x834b_e4c0,
        WidgetActionKey::Text => 0x834b_e4c4,
    };
    RecordStorage(base).word(address, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_action_scaled_value(
    base: *mut u8,
    input: f64,
) -> ScriptInteger {
    let number = single(input * load(RecordStorage(base), 0x8209_baac, 0));
    ScriptInteger {
        number,
        integer: script_integer(number),
    }
}

#[cfg(target_arch = "x86_64")]
pub(super) fn truncate_i32(number: f64) -> i32 {
    use std::arch::x86_64::{_mm_cvttsd_si32, _mm_set_sd};
    unsafe { _mm_cvttsd_si32(_mm_set_sd(number)) }
}

#[cfg(not(target_arch = "x86_64"))]
pub(super) fn truncate_i32(number: f64) -> i32 {
    number as i32
}

#[repr(C)]
pub struct ScriptMetatable {
    next: u64,
    tag: u32,
    table: u32,
    global_state: u32,
    global_offset: u32,
    destination: u32,
    reads_object: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_metatable(
    base: *mut u8,
    state: u32,
    value: u32,
) -> ScriptMetatable {
    let storage = RecordStorage(base);
    let tag = storage.word(value, 4);
    let reads_object = tag == TABLE || tag == 7;
    let mut result = ScriptMetatable {
        next: 0,
        tag,
        table: 0,
        global_state: 0,
        global_offset: 0,
        destination: 0,
        reads_object,
    };
    result.table = if reads_object {
        storage.word(storage.word(value, 0), 8)
    } else {
        result.global_state = storage.word(state, GLOBAL_STATE);
        result.global_offset = tag.wrapping_add(31).wrapping_mul(4);
        storage.word(result.global_state, result.global_offset)
    };
    if result.table != 0 {
        result.destination = storage.word(state, TOP);
        result.next = fable2_ui_script_push_table(base, state, result.destination, result.table);
    }
    result
}

#[repr(C)]
pub struct ScriptEnvironment {
    next: u64,
    object: u32,
    output: u32,
    payload: u32,
    tag: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_environment(
    base: *mut u8,
    state: u32,
    value: u32,
) -> ScriptEnvironment {
    let storage = RecordStorage(base);
    let kind = storage.word(value, 4);
    let mut result = ScriptEnvironment {
        next: 0,
        object: 0,
        output: 0,
        payload: 0,
        tag: 0,
        kind,
    };
    match kind {
        6 | 7 => {
            result.object = storage.word(value, 0);
            result.output = storage.word(state, TOP);
            result.payload = storage.word(result.object, 12);
            result.tag = TABLE;
            fable2_ui_write_script_value(base, result.output, result.payload, result.tag);
        }
        8 => {
            result.object = storage.word(value, 0);
            result.output = storage.word(state, TOP);
            let copied = copy_value(storage, result.output, result.object.wrapping_add(68));
            result.payload = copied.payload;
            result.tag = copied.kind;
        }
        _ => {
            result.output = storage.word(state, TOP);
            storage.store(result.output, 4, 0);
        }
    }
    result.next = fable2_ui_script_step_top(base, state, VALUE_SIZE as i32);
    result
}

#[repr(C)]
pub struct ScriptCollector {
    global_state: u32,
    current: u32,
    threshold: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_collector(base: *mut u8, state: u32) -> ScriptCollector {
    let storage = RecordStorage(base);
    let global_state = storage.word(state, GLOBAL_STATE);
    ScriptCollector {
        global_state,
        current: storage.word(global_state, 68),
        threshold: storage.word(global_state, 64),
    }
}

#[repr(C)]
pub struct ScriptWriteBarrier {
    source: u32,
    source_mark: u32,
    target: u32,
    target_mark: u32,
    global_state: u32,
    previous: u32,
    recolor: u32,
    cleared_mark: u32,
    collector_phase: u32,
    tag: u32,
    stage: u8,
}

pub(crate) enum ScriptOwner {
    Value(u32),
    Object(u32),
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_assignment_barrier(
    base: *mut u8,
    state: u32,
    source: u32,
    target: u32,
    upvalue: bool,
) -> ScriptWriteBarrier {
    let storage = RecordStorage(base);
    let tag = storage.word(source, 4);
    let referent = if (tag as i32) >= STRING as i32 {
        Some(storage.word(source, 0))
    } else {
        None
    };
    object_barrier(
        storage,
        state,
        referent,
        ScriptOwner::Value(target),
        upvalue,
        tag,
    )
}

pub(crate) unsafe fn object_barrier(
    storage: RecordStorage,
    state: u32,
    referent: Option<u32>,
    target: ScriptOwner,
    upvalue: bool,
    tag: u32,
) -> ScriptWriteBarrier {
    let mut result = ScriptWriteBarrier {
        source: 0,
        source_mark: 0,
        target: 0,
        target_mark: 0,
        global_state: 0,
        previous: 0,
        recolor: 0,
        cleared_mark: 0,
        collector_phase: 0,
        tag,
        stage: 0,
    };
    let Some(referent) = referent else {
        return result;
    };
    result.source = referent;
    result.source_mark = u32::from(storage.byte(result.source, 5));
    result.stage = 1;
    if result.source_mark & 3 == 0 {
        return result;
    }
    result.target = match target {
        ScriptOwner::Value(value) => storage.word(value, 0),
        ScriptOwner::Object(object) => object,
    };
    result.target_mark = u32::from(storage.byte(result.target, 5));
    result.stage = 2;
    if result.target_mark & 4 == 0 {
        return result;
    }
    result.global_state = storage.word(state, GLOBAL_STATE);
    if upvalue {
        result.collector_phase = u32::from(storage.byte(result.global_state, 21));
        result.stage = 3;
        if result.collector_phase != 1 {
            let white = u32::from(storage.byte(result.global_state, 20));
            result.previous = u32::from(storage.byte(result.target, 5));
            result.recolor = (result.previous & 0xf8) | (white & 7);
            result.cleared_mark = result.recolor & !4;
            storage
                .field(result.target, 5)
                .write_volatile(result.cleared_mark as u8);
        }
    } else {
        result.stage = 4;
        result.cleared_mark = result.target_mark & !4;
        storage
            .field(result.target, 5)
            .write_volatile(result.cleared_mark as u8);
        result.previous = storage.word(result.global_state, 40);
        storage.store(result.target, 24, result.previous);
        storage.store(result.global_state, 40, result.target);
    }
    result
}
#[repr(C)]
#[derive(Clone, Copy)]
pub struct WidgetScriptProperty {
    callback_offset: i32,
    name_offset: i32,
}

const WIDGET_SCRIPT_PROPERTIES: [WidgetScriptProperty; 6] = [
    WidgetScriptProperty {
        callback_offset: -2008,
        name_offset: -6612,
    },
    WidgetScriptProperty {
        callback_offset: -1496,
        name_offset: -6600,
    },
    WidgetScriptProperty {
        callback_offset: -600,
        name_offset: -6588,
    },
    WidgetScriptProperty {
        callback_offset: 528,
        name_offset: -6580,
    },
    WidgetScriptProperty {
        callback_offset: 1480,
        name_offset: -6568,
    },
    WidgetScriptProperty {
        callback_offset: 2656,
        name_offset: -6556,
    },
];

#[no_mangle]
pub extern "C" fn fable2_ui_widget_script_property(index: u32) -> WidgetScriptProperty {
    WIDGET_SCRIPT_PROPERTIES[index as usize]
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_typed_script_value(
    base: *mut u8,
    script: u32,
    value: u32,
) -> ScriptValue {
    let storage = RecordStorage(base);
    let top = storage.word(script, TOP);
    let copied = copy_value(storage, top, value);
    storage.store(
        script,
        TOP,
        storage.word(script, TOP).wrapping_add(VALUE_SIZE),
    );
    copied
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_widget_number(
    base: *mut u8,
    script: u32,
    number: f64,
) {
    let storage = RecordStorage(base);
    let top = storage.word(script, TOP);
    storage.store(top, 4, NUMBER);
    storage.store(top, 0, (number as f32).to_bits());
    storage.store(
        script,
        TOP,
        storage.word(script, TOP).wrapping_add(VALUE_SIZE),
    );
}

#[repr(C)]
pub struct ScriptWidgetSize {
    unadjusted: f64,
    first: f64,
    second: f64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_widget_size(
    first_limit: i32,
    second_limit: i32,
    first: i32,
    second: i32,
) -> ScriptWidgetSize {
    let ratio = f64::from(first as f32) / f64::from(second as f32);
    let ratio = f64::from(ratio as f32);
    let width = (f64::from(second_limit as f32) * ratio) as f32;
    let adjusted = width > first_limit as f32;
    let (first, second) = if adjusted {
        (
            first_limit as f32,
            (f64::from(first_limit as f32) / ratio) as f32,
        )
    } else {
        (width, second_limit as f32)
    };
    ScriptWidgetSize {
        unadjusted: f64::from(width),
        first: f64::from(first),
        second: f64::from(second),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_widget_nil(base: *mut u8, script: u32) {
    let storage = RecordStorage(base);
    let top = storage.word(script, TOP);
    storage.store(top, 4, 0);
    storage.store(
        script,
        TOP,
        storage.word(script, TOP).wrapping_add(VALUE_SIZE),
    );
}

#[repr(C)]
pub struct WidgetArgumentCall {
    table: u32,
    method: u32,
    label: i64,
    publication_flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_argument_call(
    base: *mut u8,
    object: u32,
    publish: bool,
) -> WidgetArgumentCall {
    let storage = RecordStorage(base);
    let table = storage.word(object, 0);
    let slot = if publish { 80 } else { 40 };
    WidgetArgumentCall {
        table,
        method: storage.word(table, slot),
        label: -2112880640 - 11588,
        publication_flags: if publish { 32 } else { 0 },
    }
}

#[repr(C)]
pub struct ScriptMessageValue {
    top: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_message_value(
    base: *mut u8,
    state: u32,
) -> ScriptMessageValue {
    let storage = RecordStorage(base);
    let top = storage.word(state, TOP);
    ScriptMessageValue {
        top,
        tag: storage.word(top.wrapping_sub(VALUE_SIZE), 4),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_message_payload(base: *mut u8, slot: u32) -> u32 {
    RecordStorage(base).word(slot, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pop_script_message(base: *mut u8, state: u32) -> u32 {
    let storage = RecordStorage(base);
    let top = storage.word(state, TOP);
    storage.store(state, TOP, top.wrapping_sub(VALUE_SIZE));
    top
}

#[repr(C)]
pub struct ScriptReset {
    top: u32,
    bottom: u32,
    next: u64,
    cleared: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_script_to_frame(
    base: *mut u8,
    script: u32,
) -> ScriptReset {
    let storage = RecordStorage(base);
    let mut top = storage.word(script, TOP);
    let bottom = storage.word(script, STACK_BASE);
    let mut next = u64::from(top);
    let mut cleared = false;
    while top < bottom {
        storage.store(top, 4, 0);
        top = storage.word(script, TOP);
        next = u64::from(top) + u64::from(VALUE_SIZE);
        storage.store(script, TOP, next as u32);
        top = next as u32;
        cleared = true;
    }
    storage.store(script, TOP, bottom);
    ScriptReset {
        top,
        bottom,
        next,
        cleared,
    }
}
#[repr(C)]
pub struct WidgetScriptRegistration {
    bytecode: u32,
    name: u32,
}

const WIDGET_SCRIPT_REGISTRATIONS: [(u32, u32); 28] = [
    (0x82bb68d8, 0x820fd3e4),
    (0x82bb6bc0, 0x820fd3f0),
    (0x82bb6ca0, 0x820fd400),
    (0x82bb7100, 0x820fd410),
    (0x82bb7590, 0x820fd420),
    (0x82bb7700, 0x820fd430),
    (0x82bb7890, 0x820fd43c),
    (0x82bb79b8, 0x820fd44c),
    (0x82bb7b68, 0x820fd454),
    (0x82bb7fb8, 0x820fd46c),
    (0x82bb80f0, 0x820fd488),
    (0x82bb8790, 0x820fd490),
    (0x82bb89b0, 0x820fd49c),
    (0x82bb89d8, 0x820fd4b0),
    (0x82bb8a00, 0x820fd4c4),
    (0x82bb8a28, 0x820fd4d8),
    (0x82bb2e98, 0x820fd4ec),
    (0x82bb2ef0, 0x820fd4f4),
    (0x82bb2f48, 0x820fd4fc),
    (0x82bb2fa0, 0x820fd508),
    (0x82bb2fd0, 0x820fd514),
    (0x82bb3028, 0x820fd524),
    (0x82bb3080, 0x820fd538),
    (0x82bb1ed0, 0x820fd548),
    (0x82bb2160, 0x820fd550),
    (0x8219f2a8, 0x820fd560),
    (0x82bb2440, 0x820fd570),
    (0x82bb2a70, 0x820fd584),
];

#[no_mangle]
pub extern "C" fn fable2_ui_widget_script_registration(index: usize) -> WidgetScriptRegistration {
    let (bytecode, name) = WIDGET_SCRIPT_REGISTRATIONS
        .get(index)
        .copied()
        .unwrap_or((0, 0));
    WidgetScriptRegistration { bytecode, name }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_widget_pointer(
    base: *mut u8,
    script: u32,
    pointer: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let top = storage.word(script, TOP);
    storage.store(top, 0, pointer);
    storage.store(top, 4, 2);
    fable2_ui_script_step_top(base, script, VALUE_SIZE as i32)
}

#[repr(C)]
pub struct ScriptTiming {
    product: u64,
    ratio: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_timer_ratio(ticks: u64, denominator: i64) -> ScriptTiming {
    let product = ticks.wrapping_mul(1_000_000);
    let ratio = (product as i64).checked_div(denominator).unwrap_or(0) as u64;
    ScriptTiming { product, ratio }
}

#[repr(C)]
pub struct ScriptWidgetStackReset {
    top: u64,
    base: u32,
    compared_top: u32,
    compared_base: u32,
    grew: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_widget_load_stack(
    base: *mut u8,
    state: u32,
) -> ScriptWidgetStackReset {
    let memory = RecordStorage(base);
    let mut stack_base = memory.word(state, STACK_BASE);
    let mut top = u64::from(memory.word(state, TOP));
    let grew = (top as u32) < stack_base;
    while (top as u32) < stack_base {
        top = fable2_ui_push_nil_tag(base, state);
        stack_base = memory.word(state, STACK_BASE);
    }
    let final_base = memory.word(state, STACK_BASE);
    memory.store(state, TOP, final_base);
    ScriptWidgetStackReset {
        top,
        base: final_base,
        compared_top: top as u32,
        compared_base: stack_base,
        grew,
    }
}

#[repr(C)]
pub struct WidgetArgumentKind {
    expected: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_argument_kind(
    base: *mut u8,
    tag: u32,
) -> WidgetArgumentKind {
    let storage = RecordStorage(base);
    let mut expected = 0;
    for kind in 0..6 {
        expected = storage.word(0x834b_e48c, kind * 4);
        if tag == expected {
            return WidgetArgumentKind { expected, kind };
        }
    }
    WidgetArgumentKind { expected, kind: 6 }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_widget_boolean(
    base: *mut u8,
    script: u32,
    value: u32,
) {
    let storage = RecordStorage(base);
    let top = storage.word(script, TOP);
    storage.store(top, 0, value);
    storage.store(top, 4, 1);
    fable2_ui_script_step_top(base, script, VALUE_SIZE as i32);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_component(
    base: *mut u8,
    output: u32,
    offset: u32,
    number: f64,
) {
    RecordStorage(base).store(output, offset, (number as f32).to_bits());
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_color_integer(number: f64) -> i64 {
    if number.is_nan() || number == 9_223_372_036_854_775_808.0 {
        i64::MIN
    } else {
        number as i64
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_measure_dispatch_text(base: *mut u8, text: u32) -> u64 {
    let storage = RecordStorage(base);
    let mut length = 0u64;
    while storage.byte(text, length as u32) != 0 {
        length += 1;
    }
    length
}

#[repr(C)]
pub struct WidgetClassName {
    name: u32,
    offset: u32,
    kind: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_class_name(
    base: *mut u8,
    widget: u32,
) -> WidgetClassName {
    let memory = RecordStorage(base);
    let kind = memory.byte(widget, 30);
    let offset = u32::from(kind) * 4;
    let name = memory.word(0x8331_49a8, offset);
    WidgetClassName { name, offset, kind }
}

#[repr(C)]
pub struct WidgetStatusNumber {
    scale: f64,
    exact: f64,
    rounded: f64,
    scaled: f64,
    value: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_widget_status_number(
    base: *mut u8,
    widget: u32,
    slot: u32,
    scratch: u32,
    member: bool,
) -> WidgetStatusNumber {
    let memory = RecordStorage(base);
    let value = memory.word(widget, if member { 48 } else { 24 }) as i32;
    memory.store(slot, 4, NUMBER);
    memory.store_wide(scratch, 0, i64::from(value) as u64);
    let exact = f64::from(value);
    let scale = load(memory, 0x8209_952c, 0);
    let rounded = single(exact);
    let scaled = single(rounded * scale);
    memory.store(slot, 0, (scaled as f32).to_bits());
    WidgetStatusNumber {
        scale,
        exact,
        rounded,
        scaled,
        value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_name_hash(
    base: *mut u8,
    destination: u32,
    hash: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let key = (memory.word(destination, 0) & 31) | (hash << 5);
    memory.store(destination, 0, key);
    key
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_widget_path_tail(
    base: *mut u8,
    destination: u32,
    source: u64,
) -> u64 {
    let memory = RecordStorage(base);
    let mut copied = 0u64;
    loop {
        let byte = memory.byte(source as u32, copied as u32);
        memory
            .field(destination, copied as u32)
            .write_volatile(byte);
        copied += 1;
        if byte == 0 {
            return source.wrapping_add(copied);
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_path_lookup_key(base: *mut u8, alternate: bool) -> u32 {
    RecordStorage(base).word(0x834b_e520, if alternate { 4 } else { 0 })
}

#[repr(C)]
pub struct WidgetMatrixScale {
    input: [f64; 5],
    output: [f64; 5],
    scale: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scale_widget_matrix(
    base: *mut u8,
    matrix: u32,
) -> WidgetMatrixScale {
    let scale = load(RecordStorage(base), 0x8209_de04, 0);
    fable2_ui_scale_widget_matrix_by(base, matrix, scale)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scale_widget_matrix_by(
    base: *mut u8,
    matrix: u32,
    scale: f64,
) -> WidgetMatrixScale {
    let memory = RecordStorage(base);
    let fields = [8, 24, 32, 36, 56];
    let input = fields.map(|offset| load(memory, matrix, offset));
    let output = input.map(|value| single(value * scale));
    for (offset, result) in fields.into_iter().zip(output) {
        store(memory, matrix, offset, result);
    }
    WidgetMatrixScale {
        input,
        output,
        scale,
    }
}

#[repr(C)]
pub struct WidgetSearchArgument {
    value: u64,
    bottom: u32,
    top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_search_argument(
    base: *mut u8,
    state: u32,
    offset: u32,
) -> WidgetSearchArgument {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, STACK_BASE);
    WidgetSearchArgument {
        value: u64::from(bottom) + u64::from(offset),
        bottom,
        top: storage.word(state, TOP),
    }
}

#[repr(C)]
pub struct WidgetSearchString {
    raw: u32,
    data: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_search_string(
    base: *mut u8,
    value: u32,
) -> WidgetSearchString {
    let raw = RecordStorage(base).word(value, 0);
    WidgetSearchString {
        raw,
        data: u64::from(raw) + 16,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_member_flag_key(base: *mut u8, second: bool) -> u32 {
    RecordStorage(base).word(0x834b_e528, if second { 0 } else { 4 })
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_member_type(base: *mut u8, key: u32) -> i64 {
    let packed = RecordStorage(base).word(key, 0);
    i64::from((packed >> 2) & 7) - 1
}

#[repr(C)]
pub struct WidgetChildBounds {
    entry: u32,
    bounds: u32,
    visible: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_child_bounds(
    base: *mut u8,
    array_entry: u32,
) -> WidgetChildBounds {
    let memory = RecordStorage(base);
    let entry = memory.word(array_entry, 0);
    let bounds = memory.word(entry, 4);
    let visible = if bounds == 0 {
        0
    } else {
        memory.byte(bounds, 9)
    };
    WidgetChildBounds {
        entry,
        bounds,
        visible,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_seed_widget_child_bounds(
    base: *mut u8,
    bounds: u32,
    minimum: f64,
    maximum: f64,
) {
    let memory = RecordStorage(base);
    for point in [bounds, bounds.wrapping_add(32)] {
        for axis in 0..3 {
            let offset = 4 * axis;
            store(memory, point, offset, minimum);
            store(memory, point, offset + 12, maximum);
        }
    }
}

#[repr(C)]
pub struct ScriptEnvironmentWrite {
    frame: u32,
    closure_slot: u32,
    closure: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_script_environment(
    base: *mut u8,
    state: u32,
    value: u32,
) -> ScriptEnvironmentWrite {
    let storage = RecordStorage(base);
    let frame = storage.word(state, FRAME);
    let closure_slot = storage.word(frame, 4);
    let closure = storage.word(closure_slot, 0);
    storage.store(closure, 12, value);
    ScriptEnvironmentWrite {
        frame,
        closure_slot,
        closure,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_recolor_script_environment(
    base: *mut u8,
    object: u32,
    mark: u8,
    white: u8,
) -> u8 {
    let result = (mark & 0xf8 | (white & 7)) & !4;
    RecordStorage(base).field(object, 5).write_volatile(result);
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_protected_script_call(
    base: *mut u8,
    stack: u32,
    state: u32,
    function: u32,
    user: u32,
    data: u32,
) {
    let storage = RecordStorage(base);
    storage.store(stack, 96, data);
    storage.store(stack, 120, function);
    storage.store(stack, 124, user);
    storage.store(stack, 128, state);
    storage.store(stack, 112, 0);
    storage.store(stack, 116, 0);
    storage.store(stack, 80, stack.wrapping_add(112));
    storage.store(stack, 84, 0);
    storage.store(stack, 92, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_protected_script_call(
    base: *mut u8,
    global: u32,
    displaced: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let before = storage.word(global, 68);
    storage.store(global, 68, before.wrapping_sub(displaced));
    before
}

#[repr(C)]
pub struct ScriptCollectorOption {
    previous: u32,
    threshold: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_update_script_collector_option(
    base: *mut u8,
    global: u32,
    option: u32,
    value: u32,
) -> ScriptCollectorOption {
    let storage = RecordStorage(base);
    let mut result = ScriptCollectorOption {
        previous: 0,
        threshold: 0,
    };
    match option {
        0 => storage.store(global, 64, u32::MAX - 2),
        1 => {
            result.previous = storage.word(global, 68);
            storage.store(global, 64, result.previous);
        }
        3 => result.previous = storage.word(global, 68) >> 10,
        4 => result.previous = storage.word(global, 68) & 0x3ff,
        5 => {
            result.previous = storage.word(global, 68);
            result.threshold = result.previous.saturating_sub(value.wrapping_mul(1024));
            storage.store(global, 64, result.threshold);
        }
        6 | 7 => {
            let offset = if option == 6 { 80 } else { 84 };
            result.previous = storage.word(global, offset);
            storage.store(global, offset, value);
        }
        _ => {}
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_script_collector(base: *mut u8, global: u32) -> u64 {
    let storage = RecordStorage(base);
    storage.store(global, 24, 0);
    let list = u64::from(global) + 28;
    storage.store(global, 32, list as u32);
    for offset in [36, 40, 44] {
        storage.store(global, offset, 0);
    }
    storage.field(global, 21).write_volatile(2);
    list
}

#[repr(C)]
pub struct ScriptErrorName {
    left: u64,
    right: u64,
    expected_byte: u32,
    difference: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compare_script_error_name(
    base: *mut u8,
    mut left: u64,
    mut right: u64,
) -> ScriptErrorName {
    let storage = RecordStorage(base);
    loop {
        let actual = storage.byte(left as u32, 0);
        let expected = storage.byte(right as u32, 0);
        let difference = i64::from(actual) - i64::from(expected);
        if actual != 0 {
            left = left.wrapping_add(1);
            right = right.wrapping_add(1);
        }
        if actual == 0 || difference != 0 {
            return ScriptErrorName {
                left,
                right,
                expected_byte: u32::from(expected),
                difference,
            };
        }
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_error_frame_distance(frame: u32, first_frame: u32) -> u32 {
    (frame.wrapping_sub(first_frame) as i32 / 24) as u32
}

#[repr(C)]
pub struct ScriptDebugLocation {
    source: u64,
    line: u32,
    has_line: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_location(
    base: *mut u8,
    frame: u64,
) -> ScriptDebugLocation {
    let line = RecordStorage(base).word(frame as u32, 20);
    ScriptDebugLocation {
        source: frame.wrapping_add(36),
        line,
        has_line: line as i32 > 0,
    }
}

#[repr(C)]
pub struct CallbackReferenceNumber {
    exact: f64,
    rounded: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_callback_reference(
    base: *mut u8,
    slot: u32,
    reference: i32,
) -> CallbackReferenceNumber {
    let exact = f64::from(reference);
    let number = reference as f32;
    fable2_ui_write_script_value(base, slot, number.to_bits(), NUMBER);
    CallbackReferenceNumber {
        exact,
        rounded: f64::from(number),
    }
}

#[repr(C)]
pub struct ScriptStackAllocation {
    bytes: u32,
    limit: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_install_script_frames(
    base: *mut u8,
    thread: u32,
    globals: u32,
    frames: u64,
) -> ScriptStackAllocation {
    let memory = RecordStorage(base);
    let bytes = memory.word(globals, 68);
    let limit = frames.wrapping_add(168);
    memory.store(globals, 68, bytes.wrapping_add(192));
    memory.store(thread, 40, frames as u32);
    memory.store(thread, FRAME, frames as u32);
    memory.store(thread, 48, 8);
    memory.store(thread, 36, limit as u32);
    ScriptStackAllocation { bytes, limit }
}

#[repr(C)]
pub struct ScriptStackInitialization {
    bytes: u32,
    limit: u64,
    first: u64,
    end: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_install_script_stack(
    base: *mut u8,
    thread: u32,
    globals: u32,
    stack: u64,
) -> ScriptStackInitialization {
    let memory = RecordStorage(base);
    let bytes = memory.word(globals, 68);
    let limit = stack.wrapping_add(312);
    memory.store(globals, 68, bytes.wrapping_add(360));
    memory.store(thread, TOP, stack as u32);
    let frame = memory.word(thread, FRAME);
    memory.store(thread, 32, stack as u32);
    memory.store(thread, STACK_CAPACITY, 45);
    memory.store(thread, STACK_LIMIT, limit as u32);
    memory.store(frame, 4, stack as u32);
    memory.store(stack as u32, 4, 0);
    let first = u64::from(stack as u32).wrapping_add(8);
    memory.store(thread, TOP, first as u32);
    memory.store(frame, 0, first as u32);
    memory.store(thread, STACK_BASE, first as u32);
    let end = u64::from(first as u32).wrapping_add(160);
    memory.store(frame, 8, end as u32);
    ScriptStackInitialization {
        bytes,
        limit,
        first: u64::from(first as u32),
        end,
    }
}

#[repr(C)]
pub struct ScriptCoroutineLink {
    previous: u32,
    mark: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_script_coroutine(
    base: *mut u8,
    parent: u32,
    globals: u32,
    thread: u32,
) -> ScriptCoroutineLink {
    let memory = RecordStorage(base);
    let bytes = memory.word(globals, 68);
    memory.store(globals, 68, bytes.wrapping_add(100));
    let state = memory.word(parent, GLOBAL_STATE);
    let previous = memory.word(state, 28);
    memory.store(thread, 0, previous);
    let mark = memory.byte(state, 20);
    memory.store(state, 28, thread);
    memory.field(thread, 5).write_volatile(mark & 3);
    memory.field(thread, 4).write_volatile(8);
    memory.store(thread, GLOBAL_STATE, memory.word(parent, GLOBAL_STATE));
    for field in [32, 44, 92, 64] {
        memory.store(thread, field, 0);
    }
    memory.field(thread, 54).write_volatile(0);
    memory.store(thread, 56, 0);
    memory.field(thread, 55).write_volatile(1);
    for field in [60, 84, 48] {
        memory.store(thread, field, 0);
    }
    memory.store_half(thread, 52, 0);
    memory.field(thread, 6).write_volatile(0);
    for field in [FRAME, 40, 24, 96, 72] {
        memory.store(thread, field, 0);
    }
    ScriptCoroutineLink { previous, mark }
}

#[repr(C)]
pub struct ScriptCoroutineInheritance {
    environment: u32,
    environment_tag: u32,
    hook_mask: u8,
    hook_delay: u32,
    hook: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_inherit_script_coroutine(
    base: *mut u8,
    parent: u32,
    thread: u32,
) -> ScriptCoroutineInheritance {
    let memory = RecordStorage(base);
    let environment = memory.word(parent, 68);
    memory.store(thread, 68, environment);
    let environment_tag = memory.word(parent, 72);
    memory.store(thread, 72, environment_tag);
    let hook_mask = memory.byte(parent, 54);
    memory.field(thread, 54).write_volatile(hook_mask);
    let hook_delay = memory.word(parent, 56);
    memory.store(thread, 56, hook_delay);
    let hook = memory.word(parent, 64);
    memory.store(thread, 64, hook);
    memory.store(thread, 60, hook_delay);
    ScriptCoroutineInheritance {
        environment,
        environment_tag,
        hook_mask,
        hook_delay,
        hook,
    }
}

#[repr(C)]
pub struct ScriptBufferRelease {
    address: u32,
    count: u32,
    units: u64,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_buffer_release(
    base: *mut u8,
    thread: u32,
    call_frames: bool,
) -> ScriptBufferRelease {
    let memory = RecordStorage(base);
    let (address_field, count_field) = if call_frames { (40, 48) } else { (32, 44) };
    let count = memory.word(thread, count_field);
    let address = memory.word(thread, address_field);
    let units = if call_frames {
        u64::from(count) + u64::from(count << 1)
    } else {
        u64::from(count)
    };
    ScriptBufferRelease {
        address,
        count,
        units,
        bytes: (units as u32) << 3,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_script_teardown(base: *mut u8, thread: u32) -> u32 {
    let memory = RecordStorage(base);
    let globals = memory.word(thread, GLOBAL_STATE);
    memory.field(globals, 20).write_volatile(67);
    globals
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_subtract_script_allocation(
    base: *mut u8,
    globals: u32,
    bytes: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let total = memory.word(globals, 68);
    memory.store(globals, 68, total.wrapping_sub(bytes));
    total
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_script_buffer(base: *mut u8, globals: u32, value: u32) {
    let memory = RecordStorage(base);
    memory.store(globals, 52, value);
    memory.store(globals, 60, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_init_name(
    base: *mut u8,
    thread: u32,
    name: u32,
    field: u32,
    reserved_index: u8,
) -> u8 {
    let memory = RecordStorage(base);
    if field != 0 {
        let globals = memory.word(thread, GLOBAL_STATE);
        memory.store(globals, field, name);
    }
    let mark = memory.byte(name, 5);
    if reserved_index != 0 {
        memory.field(name, 6).write_volatile(reserved_index);
    }
    memory.field(name, 5).write_volatile(mark | 32);
    mark
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_script_initial_limit(base: *mut u8, globals: u32) -> u32 {
    let memory = RecordStorage(base);
    let bytes = memory.word(globals, 68);
    memory.store(globals, 64, bytes << 2);
    bytes
}

#[repr(C)]
pub struct ParsedScriptNumber {
    rounded: f64,
    stored_bits: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_round_parsed_script_number(value: f64) -> ParsedScriptNumber {
    let rounded = f64::from(value as f32);
    ParsedScriptNumber {
        rounded,
        stored_bits: (rounded as f32).to_bits(),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_number_suffix_class(
    base: *mut u8,
    table: u32,
    byte: u8,
) -> u32 {
    u32::from(RecordStorage(base).half(table, u32::from(byte) * 2))
}
