//! Typed Gameface userdata, collector linkage, and byte-packed script colors.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::fable2_ui_script_step_top;

#[repr(C)]
pub struct ArgumentStack {
    bottom: u32,
    top: u32,
    delta: u64,
    count: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_argument_stack(
    base: *mut u8,
    state: u32,
) -> ArgumentStack {
    let memory = RecordStorage(base);
    let bottom = memory.word(state, 12);
    let top = memory.word(state, 8);
    let delta = (top as u64).wrapping_sub(bottom as u64);
    ArgumentStack {
        bottom,
        top,
        delta,
        count: (delta as i32) >> 3,
        carry: (delta as i32) < 0 && delta & 7 != 0,
    }
}

#[repr(C)]
pub struct ConstructorArgs {
    top: u32,
    bottom: u32,
    first_type: i64,
    expects_copy: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_constructor_args(
    base: *mut u8,
    state: u32,
    missing: u32,
) -> ConstructorArgs {
    let stack = fable2_ui_script_argument_stack(base, state);
    let inspected_type = stack.bottom < stack.top && stack.bottom != missing;
    let first_type = if inspected_type {
        RecordStorage(base).word(stack.bottom, 4) as i64
    } else {
        -1
    };
    ConstructorArgs {
        top: stack.top,
        bottom: stack.bottom,
        first_type,
        expects_copy: first_type == 5,
    }
}

#[repr(C)]
pub struct UserdataType {
    name: i64,
    argument_error: i64,
    byte_count: u32,
    initialize_word: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_userdata_type(kind: u8) -> UserdataType {
    const NAMES: i64 = -2112880640;
    let (name, argument_error, byte_count, initialize_word) = match kind {
        0 => (-9996, -10024, 12, false), // Vector
        1 => (-9716, -9780, 4, false),   // Color
        2 => (-8240, -8264, 12, false),  // Rotation
        3 => (-7976, -8004, 64, false),  // Matrix
        4 => (-4576, 0, 4, true),        // Handle with an initial null value
        _ => unreachable!(),
    };
    UserdataType {
        name: NAMES + name,
        argument_error: NAMES + argument_error,
        byte_count,
        initialize_word,
    }
}

#[repr(C)]
pub struct UserdataRequest {
    frame: u32,
    base_frame: u32,
    environment: u32,
    bytes: u64,
    too_large: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_userdata_request(
    base: *mut u8,
    state: u32,
    payload_bytes: u64,
) -> UserdataRequest {
    let memory = RecordStorage(base);
    let frame = memory.word(state, 20);
    let base_frame = memory.word(state, 40);
    let environment = if frame == base_frame {
        memory.word(state, 68)
    } else {
        let function_slot = memory.word(frame, 4);
        let closure = memory.word(function_slot, 0);
        memory.word(closure, 12)
    };
    UserdataRequest {
        frame,
        base_frame,
        environment,
        bytes: payload_bytes.wrapping_add(24),
        too_large: payload_bytes as u32 > (-27i32 as u32),
    }
}

#[repr(C)]
pub struct UserdataAllocator {
    global: u32,
    callback: u32,
    opaque: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_userdata_allocator(
    base: *mut u8,
    state: u32,
) -> UserdataAllocator {
    let memory = RecordStorage(base);
    let global = memory.word(state, 16);
    UserdataAllocator {
        global,
        callback: memory.word(global, 12),
        opaque: memory.word(global, 16),
    }
}

#[repr(C)]
pub struct UserdataCommit {
    data: u64,
    next: u64,
    first_global: u32,
    latest_global: u32,
    first_head: u32,
    latest_head: u32,
    previous_object: u32,
    slot: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_userdata_commit(
    base: *mut u8,
    state: u32,
    allocator_global: u32,
    object: u64,
    payload_bytes: u64,
    environment: u32,
) -> UserdataCommit {
    const TAG: u8 = 7;
    let memory = RecordStorage(base);
    let header = object as u32;
    let used = memory.word(allocator_global, 68);
    memory.store(
        allocator_global,
        68,
        used.wrapping_add((payload_bytes as u32).wrapping_add(24)),
    );
    let mark = memory.byte(memory.word(state, 16), 20) & 3;
    store_byte(memory, header, 5, mark);
    store_byte(memory, header, 4, TAG);
    memory.store(header, 16, payload_bytes as u32);
    memory.store(header, 8, 0);
    memory.store(header, 12, environment);
    let first_global = memory.word(state, 16);
    let first_head = memory.word(first_global, 100);
    let previous_object = memory.word(first_head, 0);
    memory.store(header, 0, previous_object);
    let latest_global = memory.word(state, 16);
    let latest_head = memory.word(latest_global, 100);
    memory.store(latest_head, 0, header);
    let slot = memory.word(state, 8);
    memory.store(slot, 0, header);
    memory.store(slot, 4, u32::from(TAG));
    let next = fable2_ui_script_step_top(base, state, 8);
    UserdataCommit {
        data: object.wrapping_add(24),
        next,
        first_global,
        latest_global,
        first_head,
        latest_head,
        previous_object,
        slot,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_userdata_initialize_word(base: *mut u8, data: u32) {
    RecordStorage(base).store(data, 0, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_userdata_accept(
    base: *mut u8,
    state: u32,
    types_match: bool,
) -> u64 {
    if types_match {
        fable2_ui_script_step_top(base, state, -16)
    } else {
        0
    }
}

#[repr(C)]
pub struct ColorChannel {
    value: u32,
    out_of_range: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_color_channel(value: i32) -> ColorChannel {
    ColorChannel {
        value: value as u8 as u32,
        out_of_range: value > 255,
    }
}

unsafe fn store_byte(memory: RecordStorage, object: u32, offset: u32, value: u8) {
    memory.field(object, offset).write_volatile(value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_color_store_channel(
    base: *mut u8,
    object: u32,
    offset: u32,
    value: u32,
) {
    store_byte(RecordStorage(base), object, offset, value as u8);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_color_copy(base: *mut u8, destination: u32, source: u32) -> u32 {
    let memory = RecordStorage(base);
    let color = memory.word(source, 0);
    memory.store(destination, 0, color);
    color
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_color_white(base: *mut u8, object: u32) {
    let memory = RecordStorage(base);
    for offset in 0..4 {
        store_byte(memory, object, offset, 255);
    }
}

#[repr(C)]
pub struct ColorComparison {
    left: u32,
    right: u32,
    equal: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_color_compare(
    base: *mut u8,
    left: u32,
    right: u32,
) -> ColorComparison {
    let memory = RecordStorage(base);
    for offset in 0..4 {
        let a = u32::from(memory.byte(left, offset));
        let b = u32::from(memory.byte(right, offset));
        if a != b || offset == 3 {
            return ColorComparison {
                left: a,
                right: b,
                equal: a == b,
            };
        }
    }
    unreachable!()
}

#[repr(C)]
pub struct ColorComponents {
    value: [u32; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_color_components(base: *mut u8, object: u32) -> ColorComponents {
    let memory = RecordStorage(base);
    ColorComponents {
        value: [0, 1, 2, 3].map(|offset| u32::from(memory.byte(object, offset))),
    }
}
