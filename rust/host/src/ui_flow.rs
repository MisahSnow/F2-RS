//! Widget lifetime transitions and text rendering records.
//!
//! Imports run through adapters so that the guest allocator and runtime
//! services retain ownership of objects until their callers migrate.

use crate::ui_records::RecordStorage;
use std::ffi::c_void;

#[repr(C)]
pub struct ReleaseRequest {
    object: u64,
    mode: u32,
    completed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_destroy_widget(
    opaque: *mut c_void,
    cleanup: unsafe extern "C" fn(*mut c_void) -> ReleaseRequest,
    finish: unsafe extern "C" fn(*mut c_void, u64, bool),
) {
    let request = cleanup(opaque);
    if request.completed {
        finish(opaque, request.object, request.mode & 1 != 0);
    }
}

#[repr(C)]
pub struct ScriptResult {
    value: f64,
    initial_cursor: u32,
    cursor: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_word(
    base: *mut u8,
    stream: u32,
    word: u32,
) -> ScriptResult {
    append_result(RecordStorage(base), stream, word, 2, 0.0, false)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_float(
    base: *mut u8,
    stream: u32,
    value: f64,
) -> ScriptResult {
    let word = value as f32;
    append_result(
        RecordStorage(base),
        stream,
        word.to_bits(),
        3,
        f64::from(word),
        false,
    )
}

// Keep the absolute result at double precision for the guest FPR.
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_absolute(
    base: *mut u8,
    stream: u32,
    value: f64,
) -> ScriptResult {
    let absolute = f64::from_bits(value.to_bits() & !(1 << 63));
    let mut result = fable2_ui_append_script_float(base, stream, absolute);
    result.value = absolute;
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_square_root(
    base: *mut u8,
    stream: u32,
    value: f64,
) -> ScriptResult {
    fable2_ui_append_script_float(base, stream, value.sqrt())
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_scaled(
    base: *mut u8,
    stream: u32,
    value: f64,
    coefficient: u32,
) -> ScriptResult {
    let scale = f32::from_bits(RecordStorage(base).word(coefficient, 0));
    fable2_ui_append_script_float(base, stream, value * f64::from(scale))
}

#[repr(C)]
pub struct ScriptPair {
    first: f64,
    second: f64,
    exponent: i64,
    cursor: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_fraction(
    base: *mut u8,
    stream: u32,
    integral: f64,
    fraction: f64,
) -> ScriptPair {
    let storage = RecordStorage(base);
    let integral = integral as f32;
    let fraction = fraction as f32;
    let cursor = storage.word(stream, 8);
    storage.store(cursor, 4, 3);
    storage.store(cursor, 0, integral.to_bits());
    let next = storage.word(stream, 8).wrapping_add(8);
    storage.store(stream, 8, next);
    let second = append_result(
        storage,
        stream,
        fraction.to_bits(),
        3,
        f64::from(fraction),
        false,
    );
    ScriptPair {
        first: f64::from(integral),
        second: second.value,
        exponent: 0,
        cursor: second.cursor,
        advanced: second.advanced,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_mantissa(
    base: *mut u8,
    stream: u32,
    frame: u32,
    mantissa: f64,
) -> ScriptPair {
    let storage = RecordStorage(base);
    let first = mantissa as f32;
    let cursor = storage.word(stream, 8);
    storage.store(cursor, 0, first.to_bits());
    storage.store(cursor, 4, 3);
    let next = storage.word(stream, 8).wrapping_add(8);
    let exponent = i64::from(storage.word(frame, 80) as i32);
    storage.store_wide(frame, 88, exponent as u64);
    storage.store(stream, 8, next);
    let second = fable2_ui_append_script_float(base, stream, exponent as f64);
    ScriptPair {
        first: f64::from(first),
        second: second.value,
        exponent,
        cursor: second.cursor,
        advanced: second.advanced,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_bound(
    call: *mut c_void,
    count: i32,
    initial: f64,
    maximum: bool,
    read: unsafe extern "C" fn(*mut c_void, i32, f64, *mut f64) -> bool,
) -> f64 {
    use core::cmp::Ordering;

    let preferred = if maximum {
        Ordering::Greater
    } else {
        Ordering::Less
    };
    let mut bound = initial;
    for index in 2..=count {
        let mut value = 0.0;
        if !read(call, index, bound, &mut value) {
            break;
        }
        if value.partial_cmp(&bound) == Some(preferred) {
            bound = value;
        }
    }
    bound
}

#[repr(C)]
pub struct ScriptRandomSample {
    cursor: u32,
    arguments: u32,
    stack_delta: u64,
    quotient: u64,
    quotient_bits: u64,
    modulus: u64,
    residue: u64,
    integral: i64,
    scale: f64,
    rounded: f64,
    random: f64,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_random_sample(
    base: *mut u8,
    stream: u32,
    stack: u32,
    value: u64,
) -> ScriptRandomSample {
    let storage = RecordStorage(base);
    let cursor = storage.word(stream, 8);
    let stack_delta = u64::from(cursor).wrapping_sub(u64::from(storage.word(stream, 12)));
    let argument_bytes = stack_delta as i32;
    let scale = f64::from(f32::from_bits(storage.word(0x8200_0000, 3092)));
    // Reproduce the signed reciprocal calculation used by the original CRT wrapper.
    let input = value as i32;
    let high = (i64::from(input) * -2_147_418_109) >> 32;
    let divided = input.wrapping_add(high as i32) >> 14;
    let quotient = i64::from(divided + ((divided as u32 >> 31) as i32)) as u64;
    let quotient_bits = u64::from((quotient as u32) << 15);
    let modulus = quotient_bits.wrapping_sub(quotient);
    let residue = value.wrapping_sub(modulus);
    let integral = i64::from(residue as i32);
    storage.store_wide(stack, 96, integral as u64);
    let rounded = f64::from(integral as f32);
    ScriptRandomSample {
        cursor,
        arguments: (argument_bytes >> 3) as u32,
        stack_delta,
        quotient,
        quotient_bits,
        modulus,
        residue,
        integral,
        scale,
        rounded,
        random: f64::from((rounded * scale) as f32),
        carry: argument_bytes < 0 && argument_bytes & 7 != 0,
    }
}

#[repr(C)]
pub struct ScriptRandomRange {
    span: u64,
    integral: i64,
    expanded: f64,
    rounded: f64,
    scaled: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scale_script_random(
    base: *mut u8,
    stack: u32,
    low: u64,
    high: u64,
    interval: bool,
    random: f64,
) -> ScriptRandomRange {
    let span = if interval {
        high.wrapping_sub(low).wrapping_add(1)
    } else {
        low
    };
    let integral = i64::from(span as i32);
    RecordStorage(base).store_wide(stack, 96, integral as u64);
    let expanded = integral as f64;
    let rounded = f64::from(expanded as f32);
    ScriptRandomRange {
        span,
        integral,
        expanded,
        rounded,
        scaled: f64::from((rounded * random) as f32),
    }
}

#[repr(C)]
pub struct ScriptRandomResult {
    wide: f64,
    script: ScriptResult,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_random(
    base: *mut u8,
    stream: u32,
    value: f64,
    offset: f64,
) -> ScriptRandomResult {
    let wide = value + offset;
    let word = wide as f32;
    ScriptRandomResult {
        wide,
        script: append_result(
            RecordStorage(base),
            stream,
            word.to_bits(),
            3,
            f64::from(word),
            true,
        ),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_seed_script_random(
    call: *mut c_void,
    read: unsafe extern "C" fn(*mut c_void, *mut u64) -> bool,
    seed: unsafe extern "C" fn(*mut c_void, u64),
) {
    let mut value = 0;
    if read(call, &mut value) {
        seed(call, value);
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub enum MathLibraryStep {
    Open,
    Pi,
    Huge,
    Resolve,
    Alias,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_script_math(
    call: *mut c_void,
    apply: unsafe extern "C" fn(*mut c_void, MathLibraryStep, i64) -> bool,
) {
    const NAMES: i64 = -2_112_946_176;
    for (step, name) in [
        (MathLibraryStep::Open, NAMES + 10316),
        (MathLibraryStep::Pi, NAMES + 10324),
        (MathLibraryStep::Huge, NAMES + 10328),
        (MathLibraryStep::Resolve, NAMES + 10188),
        (
            MathLibraryStep::Alias,
            0xFFFF_FFFF_8210_0000_u64 as i64 - 4704,
        ),
    ] {
        if !apply(call, step, name) {
            break;
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_math_constant(
    base: *mut u8,
    stream: u32,
    step: MathLibraryStep,
) -> ScriptResult {
    let storage = RecordStorage(base);
    let value = if matches!(step, MathLibraryStep::Huge) {
        f64::from_bits(storage.wide(0x8201_0000, 4048))
    } else {
        f64::from(f32::from_bits(storage.word(0x8209_90a0, 0)))
    };
    fable2_ui_append_script_float(base, stream, value)
}

#[repr(C)]
pub struct ScriptClock {
    scale: f64,
    ticks: f64,
    rounded: f64,
    result: ScriptResult,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_clock(
    base: *mut u8,
    stream: u32,
    frame: u32,
    clock: i32,
) -> ScriptClock {
    let storage = RecordStorage(base);
    let cursor = storage.word(stream, 8);
    storage.store_wide(frame, 80, i64::from(clock) as u64);
    let ticks = f64::from(clock);
    let rounded = f64::from(clock as f32);
    let scale = f64::from(f32::from_bits(
        storage.word(0x820a_0000, 0_u32.wrapping_sub(27348)),
    ));
    let time = (rounded * scale) as f32;
    storage.store(cursor, 4, 3);
    storage.store(cursor, 0, time.to_bits());
    let final_cursor = storage.word(stream, 8);
    let advanced = u64::from(final_cursor) + 8;
    storage.store(stream, 8, advanced as u32);
    ScriptClock {
        scale,
        ticks,
        rounded,
        result: ScriptResult {
            value: f64::from(time),
            initial_cursor: cursor,
            cursor: final_cursor,
            advanced,
        },
    }
}

unsafe fn append_result(
    storage: RecordStorage,
    stream: u32,
    word: u32,
    tag: u32,
    value: f64,
    tag_first: bool,
) -> ScriptResult {
    let initial_cursor = storage.word(stream, 8);
    if tag_first {
        storage.store(initial_cursor, 4, tag);
        storage.store(initial_cursor, 0, word);
    } else {
        storage.store(initial_cursor, 0, word);
        storage.store(initial_cursor, 4, tag);
    }
    let cursor = storage.word(stream, 8);
    let advanced = u64::from(cursor) + 8;
    storage.store(stream, 8, advanced as u32);
    ScriptResult {
        value,
        initial_cursor,
        cursor,
        advanced,
    }
}

const HANDLE_VTABLE: u32 = 0x820f_e1dc;
const EMPTY_HANDLE_VTABLE: u32 = 0x820f_e1d0;
const OWNED_HANDLE_VTABLE: u32 = 0x820f_e9fc;
const HANDLE_CALLBACKS: u32 = 0x8331_0000;
const STORED_HANDLE: u32 = 4;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_handle(base: *mut u8, owner: u32) -> u32 {
    let storage = RecordStorage(base);
    storage.store(owner, STORED_HANDLE, 0);
    storage.store(owner, 0, HANDLE_VTABLE);
    HANDLE_VTABLE
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_virtual(base: *mut u8, vtable: u32) -> u32 {
    RecordStorage(base).word(vtable, 16)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_store(base: *mut u8, owner: u32, handle: u32) {
    RecordStorage(base).store(owner, STORED_HANDLE, handle);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_callback(base: *mut u8, index: u32) -> u32 {
    RecordStorage(base).word(HANDLE_CALLBACKS, 19048 + index * 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_read(base: *mut u8, owner: u32, delete: bool) -> u32 {
    let storage = RecordStorage(base);
    let handle = storage.word(owner, STORED_HANDLE);
    if delete {
        storage.store(owner, 0, HANDLE_VTABLE);
    }
    handle
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_destroy_handle(base: *mut u8, owner: u32) -> u32 {
    RecordStorage(base).store(owner, 0, EMPTY_HANDLE_VTABLE);
    EMPTY_HANDLE_VTABLE
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_owned_handle(base: *mut u8, owner: u32) -> u32 {
    let storage = RecordStorage(base);
    storage.field(owner, 8).write_volatile(1);
    storage.store(owner, 0, OWNED_HANDLE_VTABLE);
    storage.field(owner, 9).write_volatile(1);
    OWNED_HANDLE_VTABLE
}

#[repr(C)]
pub struct HandleBatch {
    first: u8,
    second: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_batch(base: *mut u8, owner: u32) -> HandleBatch {
    let storage = RecordStorage(base);
    let second = storage.byte(owner, 9);
    let first = storage.byte(owner, 8);
    HandleBatch { first, second }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_sum_widget_callbacks(
    call: *mut c_void,
    mut index: u64,
    invoke: unsafe extern "C" fn(*mut c_void, u64, u64, *mut u64) -> bool,
) -> u64 {
    let mut sum = 0_u64;
    while index as i32 >= 0 {
        let mut value = 0;
        if !invoke(call, index, sum, &mut value) {
            break;
        }
        sum = sum.wrapping_add(value);
        index = index.wrapping_sub(1);
    }
    sum
}

#[repr(C)]
pub struct WidgetChildSpan {
    begin: u32,
    count: u32,
    bytes: u32,
    end: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_child_span(base: *mut u8, list: u32) -> WidgetChildSpan {
    let storage = RecordStorage(base);
    let count = storage.word(list, 40);
    let begin = storage.word(list, 32);
    let bytes = count.wrapping_mul(4);
    WidgetChildSpan {
        begin,
        count,
        bytes,
        end: u64::from(begin) + u64::from(bytes),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_dispatch_widget_children(
    base: *mut u8,
    list: u32,
    mut cursor: u64,
    mut end: u32,
    call: *mut c_void,
    invoke: unsafe extern "C" fn(*mut c_void, WidgetCallback) -> bool,
    advance: unsafe extern "C" fn(*mut c_void, u64, WidgetChildSpan),
) {
    while cursor as u32 != end {
        let child = fable2_ui_widget_callback(base, cursor as u32, 0, false, 32);
        if !invoke(call, child) {
            break;
        }
        let span = fable2_ui_widget_child_span(base, list);
        cursor = cursor.wrapping_add(4);
        end = span.end as u32;
        advance(call, cursor, span);
    }
}

#[repr(C)]
pub struct WidgetTransform {
    flags: u8,
    axes: u8,
    mode: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_transform(base: *mut u8, child: u32) -> WidgetTransform {
    let storage = RecordStorage(base);
    let flags = storage.byte(child, 251);
    let (axes, mode) = if flags & 0x20 != 0 {
        (storage.byte(child, 248), storage.byte(child, 249))
    } else {
        (0, 0)
    };
    WidgetTransform { flags, axes, mode }
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_control_storage(owner: u64) -> u64 {
    owner.wrapping_add(24)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_control_modified(base: *mut u8, frame: u32) -> u8 {
    RecordStorage(base).byte(frame, 80)
}

#[repr(u32)]
#[derive(Clone, Copy)]
pub enum ControlChildAction {
    Position,
    CheckRecursiveFlags,
    Propagate,
    Test,
    Apply,
}

#[repr(C)]
pub struct ControlVisit {
    completed: bool,
    accepted: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_visit_control_children(
    base: *mut u8,
    parent: u32,
    frame: u32,
    recursive: bool,
    force: bool,
    call: *mut c_void,
    invoke: unsafe extern "C" fn(*mut c_void, ControlChildAction, u32) -> ControlVisit,
) {
    let storage = RecordStorage(base);
    let mut child = storage.word(parent, 20);
    loop {
        if !recursive {
            storage.store(frame, 80, child);
        }
        invoke(call, ControlChildAction::Position, child);
        if child == 0 {
            break;
        }
        if recursive {
            let flags = u16::from_be_bytes([storage.byte(child, 28), storage.byte(child, 29)]);
            invoke(
                call,
                ControlChildAction::CheckRecursiveFlags,
                u32::from(flags),
            );
            if flags & 0x1000 != 0 && !invoke(call, ControlChildAction::Propagate, child).completed
            {
                break;
            }
        } else {
            let check = invoke(call, ControlChildAction::Test, child);
            if !check.completed {
                break;
            }
            if (force || check.accepted)
                && !invoke(call, ControlChildAction::Apply, child).completed
            {
                break;
            }
        }
        child = storage.word(child, 16);
    }
}

#[repr(C)]
pub struct ScriptRegistration {
    functions: u64,
    name: u64,
    results: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_registration(
    page: i64,
    name: i32,
    functions: u32,
    extended: bool,
) -> ScriptRegistration {
    ScriptRegistration {
        functions: (-2_113_339_392_i64 + i64::from(functions)) as u64,
        name: page.wrapping_add(i64::from(name)) as u64,
        results: if extended { 2 } else { 1 },
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub enum ScriptServiceOperation {
    StoreCurrentEnvironment,
    RegisterLibrary,
    InternName,
    StoreField,
    PushClosure,
    CreateTable,
    AttachMetatable,
}

#[repr(C)]
pub struct ScriptServiceCommand {
    name: i64,
    page: i64,
    argument: i32,
    operation: ScriptServiceOperation,
}

impl ScriptServiceCommand {
    const fn new(operation: ScriptServiceOperation, page: i64, offset: i64, argument: i32) -> Self {
        Self {
            name: page + offset,
            page,
            argument,
            operation,
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_script_service(
    context: *mut c_void,
    invoke: unsafe extern "C" fn(*mut c_void, u32, *const ScriptServiceCommand) -> bool,
) {
    use ScriptServiceOperation::*;
    const GLOBAL_NAMES: i64 = -2_113_142_784;
    const FIELD_NAMES: i64 = -2_112_946_176;
    const FUNCTION_TABLE: i64 = -2_113_339_392;
    const CLOSURES: i64 = -2_101_542_912;
    const GLOBALS_SLOT: i32 = -10_002;
    const TABLE_SLOT: i32 = -2;
    const COMMANDS: [ScriptServiceCommand; 16] = [
        ScriptServiceCommand::new(StoreCurrentEnvironment, GLOBAL_NAMES, -28_000, GLOBALS_SLOT),
        ScriptServiceCommand::new(RegisterLibrary, FUNCTION_TABLE, 880, 0),
        ScriptServiceCommand::new(InternName, FIELD_NAMES, 9_160, 7),
        ScriptServiceCommand::new(StoreField, FIELD_NAMES, 9_168, GLOBALS_SLOT),
        ScriptServiceCommand::new(PushClosure, CLOSURES, 24_824, 0),
        ScriptServiceCommand::new(PushClosure, CLOSURES, 25_072, 1),
        ScriptServiceCommand::new(StoreField, FIELD_NAMES, 9_180, TABLE_SLOT),
        ScriptServiceCommand::new(PushClosure, CLOSURES, 24_328, 0),
        ScriptServiceCommand::new(PushClosure, CLOSURES, 24_576, 1),
        ScriptServiceCommand::new(StoreField, FIELD_NAMES, 9_188, TABLE_SLOT),
        ScriptServiceCommand::new(CreateTable, 0, 0, 1),
        ScriptServiceCommand::new(AttachMetatable, 0, 0, TABLE_SLOT),
        ScriptServiceCommand::new(InternName, FIELD_NAMES, 9_196, 2),
        ScriptServiceCommand::new(StoreField, FIELD_NAMES, 9_200, TABLE_SLOT),
        ScriptServiceCommand::new(PushClosure, CLOSURES, 28_848, 1),
        ScriptServiceCommand::new(StoreField, FIELD_NAMES, 9_208, GLOBALS_SLOT),
    ];
    for (index, command) in COMMANDS.iter().enumerate() {
        if !invoke(context, index as u32, command) {
            break;
        }
    }
}

#[repr(C)]
pub struct ScriptServicePair {
    destination: u32,
    payload: u32,
    tag: u32,
    cursor: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_service_pair(
    base: *mut u8,
    state: u32,
    duplicate: bool,
) -> ScriptServicePair {
    let storage = RecordStorage(base);
    let destination = storage.word(state, 8);
    let source = if duplicate {
        destination.wrapping_sub(8)
    } else {
        state.wrapping_add(68)
    };
    let payload = storage.word(source, 0);
    storage.store(destination, 0, payload);
    let tag = storage.word(source, 4);
    storage.store(destination, 4, tag);
    let cursor = storage.word(state, 8);
    let advanced = u64::from(cursor) + 8;
    storage.store(state, 8, advanced as u32);
    ScriptServicePair {
        destination,
        payload,
        tag,
        cursor,
        advanced,
    }
}

#[repr(C)]
pub enum ScriptCoroutineRejection {
    Accepted,
    Missing,
    Sentinel,
    WrongType,
    NativeFunction,
}

#[repr(C)]
pub struct ScriptCoroutineArgument {
    advanced: u64,
    bottom: u32,
    tag: u32,
    native_flag: u32,
    rejection: ScriptCoroutineRejection,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_script_coroutine(
    base: *mut u8,
    state: u32,
    thread: u32,
    sentinel: u32,
) -> ScriptCoroutineArgument {
    use ScriptCoroutineRejection::*;
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    storage.store(top, 0, thread);
    storage.store(top, 4, 8);
    let bottom = storage.word(state, 12);
    let advanced = u64::from(storage.word(state, 8)) + 8;
    storage.store(state, 8, advanced as u32);
    let mut result = ScriptCoroutineArgument {
        advanced,
        bottom,
        tag: 8,
        native_flag: 0,
        rejection: Missing,
    };
    if bottom >= advanced as u32 {
        return result;
    }
    if bottom == sentinel {
        result.rejection = Sentinel;
        return result;
    }
    result.tag = storage.word(bottom, 4);
    if result.tag != 6 {
        result.rejection = WrongType;
        return result;
    }
    if storage.word(bottom, 4) == 6 {
        let closure = storage.word(bottom, 0);
        result.native_flag = u32::from(storage.byte(closure, 6));
    }
    result.rejection = if result.native_flag == 0 {
        Accepted
    } else {
        NativeFunction
    };
    result
}

#[repr(C)]
pub struct ScriptCoroutineTransfer {
    advanced: u64,
    source_or_destination: u64,
    payload_or_destination_top: u64,
    tag_or_payload: u32,
    transferred_tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_script_coroutine(
    base: *mut u8,
    state: u32,
    thread: u32,
    sentinel: u64,
) -> ScriptCoroutineTransfer {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let source = if bottom < top {
        u64::from(bottom)
    } else {
        sentinel
    };
    let payload = storage.word(source as u32, 0);
    storage.store(top, 0, payload);
    let tag = storage.word(source as u32, 4);
    storage.store(top, 4, tag);
    let advanced = u64::from(storage.word(state, 8)) + 8;
    storage.store(state, 8, advanced as u32);
    if thread == state {
        return ScriptCoroutineTransfer {
            advanced,
            source_or_destination: source,
            payload_or_destination_top: u64::from(payload),
            tag_or_payload: tag,
            transferred_tag: 0,
        };
    }
    let source = advanced.wrapping_sub(8) as u32;
    storage.store(state, 8, source);
    let destination = storage.word(thread, 8);
    let destination_top = u64::from(destination) + 8;
    storage.store(thread, 8, destination_top as u32);
    let payload = storage.word(source, 0);
    storage.store(destination, 0, payload);
    let tag = storage.word(source, 4);
    storage.store(destination, 4, tag);
    ScriptCoroutineTransfer {
        advanced,
        source_or_destination: u64::from(destination),
        payload_or_destination_top: destination_top,
        tag_or_payload: payload,
        transferred_tag: tag,
    }
}

#[repr(C)]
pub struct ScriptCoroutineWrapper {
    page: i64,
    function: i64,
    upvalues: u32,
    results: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_coroutine_wrapper() -> ScriptCoroutineWrapper {
    const CLOSURES: i64 = -2_101_542_912;
    ScriptCoroutineWrapper {
        page: CLOSURES,
        function: CLOSURES + 29_848,
        upvalues: 1,
        results: 1,
    }
}

fn script_stack_slots(difference: u64) -> (i32, bool) {
    let signed = difference as i32;
    (signed >> 3, signed < 0 && difference & 7 != 0)
}

#[repr(C)]
#[derive(Default)]
pub struct ScriptCoroutineSlots {
    difference: u64,
    top: u32,
    bottom: u32,
    slots: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_slots(
    base: *mut u8,
    state: u32,
) -> ScriptCoroutineSlots {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let bottom = storage.word(state, 12);
    let difference = u64::from(top).wrapping_sub(u64::from(bottom));
    let (slots, carry) = script_stack_slots(difference);
    ScriptCoroutineSlots {
        difference,
        top,
        bottom,
        slots,
        carry,
    }
}

#[repr(C)]
pub struct ScriptResumeRange {
    difference: u64,
    bottom: u32,
    top: u32,
    depth: u32,
    slots: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_resume_range(
    base: *mut u8,
    state: u32,
) -> ScriptResumeRange {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let depth = u32::from(u16::from_be_bytes([
        storage.byte(state, 52),
        storage.byte(state, 53),
    ]));
    let difference = u64::from(top).wrapping_sub(u64::from(bottom));
    let (slots, carry) = script_stack_slots(difference);
    ScriptResumeRange {
        difference,
        bottom,
        top,
        depth,
        slots,
        carry,
    }
}

#[repr(C)]
pub struct ScriptResumeStack {
    bottom: u64,
    bytes: u32,
    top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rebase_script_resume(
    base: *mut u8,
    state: u32,
    slots: i32,
) -> ScriptResumeStack {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let bytes = (slots as u32).wrapping_mul(8);
    let bottom = u64::from(top).wrapping_sub(u64::from(bytes));
    storage.field(state, 6).write_volatile(1);
    storage.store(state, 12, bottom as u32);
    ScriptResumeStack { bottom, bytes, top }
}

#[repr(C)]
pub struct ScriptCoroutineResumeArguments {
    difference: u64,
    thread: u32,
    tag: u32,
    top: u32,
    bottom: u32,
    slots: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_resume_arguments(
    base: *mut u8,
    state: u32,
    sentinel: u32,
) -> ScriptCoroutineResumeArguments {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 20);
    let function = storage.word(frame, 4);
    let closure = storage.word(function, 0);
    let wrapped = if storage.byte(closure, 7) == 0 {
        sentinel
    } else {
        closure.wrapping_add(20)
    };
    let tag = storage.word(wrapped, 4);
    let thread = if tag == 8 {
        storage.word(wrapped, 0)
    } else {
        0
    };
    let range = fable2_ui_script_coroutine_slots(base, state);
    ScriptCoroutineResumeArguments {
        difference: range.difference,
        thread,
        tag,
        top: range.top,
        bottom: range.bottom,
        slots: range.slots,
        carry: range.carry,
    }
}

#[repr(C)]
#[derive(Clone, Copy)]
pub enum ScriptCoroutineResumeStep {
    ResumeThread,
    CheckErrorText,
    PushErrorContext,
    InsertErrorContext,
    JoinErrorText,
    RaiseError,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_resume(
    context: *mut c_void,
    invoke: unsafe extern "C" fn(*mut c_void, ScriptCoroutineResumeStep, *mut i32) -> bool,
) {
    use ScriptCoroutineResumeStep::*;
    let mut result = 0;
    if !invoke(context, ResumeThread, &mut result) || result >= 0 {
        return;
    }
    if !invoke(context, CheckErrorText, &mut result) {
        return;
    }
    if result != 0 {
        for step in [PushErrorContext, InsertErrorContext, JoinErrorText] {
            if !invoke(context, step, &mut result) {
                return;
            }
        }
    }
    invoke(context, RaiseError, &mut result);
}

#[repr(C)]
pub struct ScriptCoroutineStatusInput {
    source: u64,
    tag: u32,
    thread: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_status_input(
    base: *mut u8,
    state: u32,
    sentinel: u64,
) -> ScriptCoroutineStatusInput {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let source = if bottom < top {
        u64::from(bottom)
    } else {
        sentinel
    };
    let tag = storage.word(source as u32, 4);
    let thread = if tag == 8 {
        storage.word(source as u32, 0)
    } else {
        0
    };
    ScriptCoroutineStatusInput {
        source,
        tag,
        thread,
    }
}

#[repr(C)]
pub enum ScriptCoroutineStatusProbe {
    Current,
    Lifecycle,
    ActiveFrame,
    Stack,
}

#[repr(C)]
pub struct ScriptCoroutineStatus {
    page: i64,
    text: i64,
    length: u32,
    probe: ScriptCoroutineStatusProbe,
    left: u32,
    right: u32,
    difference: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_status(
    base: *mut u8,
    state: u32,
    thread: u32,
) -> ScriptCoroutineStatus {
    use ScriptCoroutineStatusProbe::*;
    const FIXED_TEXT: i64 = -2_113_929_216;
    const STATUS_TEXT: i64 = -2_112_946_176;
    let storage = RecordStorage(base);
    let (page, offset, length, probe, left, right, difference) = if state == thread {
        (STATUS_TEXT, 8244, 7, Current, state, thread, 0)
    } else {
        let status = u32::from(storage.byte(thread, 6));
        if status != 0 {
            if status == 1 {
                (FIXED_TEXT, 4364, 9, Lifecycle, status, 1, 0)
            } else {
                (FIXED_TEXT, 3836, 4, Lifecycle, status, 1, 0)
            }
        } else {
            let frame = storage.word(thread, 20);
            let base_frame = storage.word(thread, 40);
            if frame > base_frame {
                (STATUS_TEXT, 8236, 6, ActiveFrame, frame, base_frame, 0)
            } else {
                let top = storage.word(thread, 8);
                let bottom = storage.word(thread, 12);
                let delta = u64::from(top).wrapping_sub(u64::from(bottom));
                if delta as u32 & !7 == 0 {
                    (FIXED_TEXT, 3836, 4, Stack, top, bottom, delta)
                } else {
                    (FIXED_TEXT, 4364, 9, Stack, top, bottom, delta)
                }
            }
        }
    };
    ScriptCoroutineStatus {
        page,
        text: page + offset,
        length,
        probe,
        left,
        right,
        difference,
    }
}

#[repr(C)]
pub struct ScriptCoroutineEligibility {
    difference: u64,
    status: u32,
    top: u32,
    bottom: u32,
    bytes: u32,
    eligible: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_eligibility(
    base: *mut u8,
    thread: u32,
) -> ScriptCoroutineEligibility {
    let storage = RecordStorage(base);
    let status = u32::from(storage.byte(thread, 6));
    if status != 0 {
        return ScriptCoroutineEligibility {
            difference: 0,
            status,
            top: 0,
            bottom: 0,
            bytes: 0,
            eligible: true,
        };
    }
    let range = fable2_ui_script_coroutine_slots(base, thread);
    let bytes = range.difference as u32 & !7;
    ScriptCoroutineEligibility {
        difference: range.difference,
        status,
        top: range.top,
        bottom: range.bottom,
        bytes,
        eligible: bytes != 0,
    }
}

#[repr(C)]
#[derive(Default)]
pub struct ScriptCoroutineFailure {
    source: u64,
    destination_top: u64,
    destination: u32,
    payload: u32,
    tag: u32,
    transferred: bool,
}

unsafe fn transfer_script_resume_failure(
    base: *mut u8,
    thread: u32,
    owner: u32,
) -> ScriptCoroutineFailure {
    let storage = RecordStorage(base);
    if thread == owner {
        return ScriptCoroutineFailure::default();
    }
    let source = u64::from(storage.word(thread, 8)).wrapping_sub(8);
    storage.store(thread, 8, source as u32);
    let destination = storage.word(owner, 8);
    let destination_top = u64::from(destination) + 8;
    storage.store(owner, 8, destination_top as u32);
    let payload = storage.word(source as u32, 0);
    storage.store(destination, 0, payload);
    let tag = storage.word(source as u32, 4);
    storage.store(destination, 4, tag);
    ScriptCoroutineFailure {
        source,
        destination_top,
        destination,
        payload,
        tag,
        transferred: true,
    }
}

#[repr(C)]
pub struct ScriptCoroutineDispatchOutcome {
    range: ScriptCoroutineSlots,
    failure: ScriptCoroutineFailure,
    succeeded: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_dispatch_outcome(
    base: *mut u8,
    thread: u32,
    owner: u32,
    status: i32,
) -> ScriptCoroutineDispatchOutcome {
    if matches!(status, 0 | 1) {
        let range = fable2_ui_script_coroutine_slots(base, thread);
        return ScriptCoroutineDispatchOutcome {
            range,
            failure: ScriptCoroutineFailure::default(),
            succeeded: true,
        };
    }
    ScriptCoroutineDispatchOutcome {
        range: ScriptCoroutineSlots::default(),
        failure: transfer_script_resume_failure(base, thread, owner),
        succeeded: false,
    }
}

#[repr(C)]
pub struct ScriptCoroutineResultFlag {
    advanced: u64,
    insertion_slot: u64,
    results: u64,
    destination: u32,
    cursor: u32,
    succeeded: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_coroutine_result_flag(
    base: *mut u8,
    state: u32,
    results: u64,
) -> ScriptCoroutineResultFlag {
    let succeeded = results as i32 >= 0;
    let result = append_result(
        RecordStorage(base),
        state,
        u32::from(succeeded),
        1,
        0.0,
        false,
    );
    ScriptCoroutineResultFlag {
        advanced: result.advanced,
        insertion_slot: if succeeded {
            u64::MAX - results
        } else {
            (-2_i64) as u64
        },
        results: if succeeded {
            results.wrapping_add(1)
        } else {
            2
        },
        destination: result.initial_cursor,
        cursor: result.cursor,
        succeeded,
    }
}

#[repr(C)]
pub struct ScriptProxyStack {
    top: u64,
    advance: u64,
    bound: u64,
    compared_top: u32,
    initial_top: u32,
    filled: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_proxy_stack(
    base: *mut u8,
    state: u32,
) -> ScriptProxyStack {
    let storage = RecordStorage(base);
    let bound = u64::from(storage.word(state, 12)) + 8;
    let initial_top = storage.word(state, 8);
    let mut result = ScriptProxyStack {
        top: 0,
        advance: bound,
        bound,
        compared_top: initial_top,
        initial_top,
        filled: false,
    };
    while result.compared_top < result.bound as u32 {
        let top = storage.word(state, 8);
        storage.store(top, 4, 0);
        result.advance = u64::from(storage.word(state, 8)) + 8;
        storage.store(state, 8, result.advance as u32);
        result.compared_top = result.advance as u32;
        result.bound = u64::from(storage.word(state, 12)) + 8;
        result.filled = true;
    }
    result.top = u64::from(storage.word(state, 12)) + 8;
    storage.store(state, 8, result.top as u32);
    result
}

#[repr(C)]
pub enum ScriptProxyMode {
    Bare,
    NewMetatable,
    ExistingMetatable,
}

#[repr(C)]
pub struct ScriptProxyModeChoice {
    slot_or_boolean: u64,
    top: u32,
    tag: u32,
    argument_or_tag: u32,
    compare_left: u32,
    compare_right: u32,
    signed: bool,
    mode: ScriptProxyMode,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_proxy_mode(
    base: *mut u8,
    state: u32,
    sentinel: u64,
) -> ScriptProxyModeChoice {
    use ScriptProxyMode::*;
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let bottom = storage.word(state, 12);
    let in_range = bottom < top;
    let source = if in_range {
        u64::from(bottom)
    } else {
        sentinel
    };
    let tag = storage.word(source as u32, 4);
    let mut choice = ScriptProxyModeChoice {
        slot_or_boolean: source,
        top,
        tag,
        argument_or_tag: bottom,
        compare_left: tag,
        compare_right: 0,
        signed: true,
        mode: Bare,
    };
    if tag == 0 {
        return choice;
    }
    if tag == 1 {
        let payload = storage.word(source as u32, 0);
        choice.slot_or_boolean = u64::from(payload);
        if payload == 0 {
            choice.compare_left = payload;
            return choice;
        }
    }
    choice.mode = ExistingMetatable;
    if !in_range {
        choice.compare_left = bottom;
        choice.compare_right = top;
        choice.signed = false;
    } else if bottom == sentinel as u32 {
        choice.compare_left = bottom;
        choice.compare_right = sentinel as u32;
        choice.signed = false;
    } else {
        let actual_tag = storage.word(bottom, 4);
        choice.argument_or_tag = actual_tag;
        choice.compare_left = actual_tag;
        choice.compare_right = 1;
        if actual_tag == 1 {
            choice.mode = NewMetatable;
        }
    }
    choice
}

#[repr(C)]
pub struct ScriptProxyRegistration {
    advanced: u64,
    cursor: u32,
    payload: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_proxy_registration(
    base: *mut u8,
    state: u32,
) -> ScriptProxyRegistration {
    let table = fable2_ui_push_script_service_pair(base, state, true);
    let registration = append_result(RecordStorage(base), state, 1, 1, 0.0, false);
    ScriptProxyRegistration {
        advanced: registration.advanced,
        cursor: registration.cursor,
        payload: table.payload,
        tag: table.tag,
    }
}

#[repr(C)]
pub struct ScriptExitArgument {
    start: u32,
    end: u32,
    tag: u32,
    inspect: bool,
    sentinel: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_exit_argument(
    base: *mut u8,
    state: u32,
    empty: u32,
) -> ScriptExitArgument {
    let storage = RecordStorage(base);
    let start = storage.word(state, 12);
    let end = storage.word(state, 8);
    let inspect = start < end;
    let sentinel = start == empty;
    let tag = if inspect && !sentinel {
        storage.word(start, 4)
    } else {
        0
    };
    ScriptExitArgument {
        start,
        end,
        tag,
        inspect,
        sentinel,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_service_name(offset: u32) -> u64 {
    (-2_112_946_176_i64 + i64::from(offset)) as u64
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_script_service(base: *mut u8, object: u32) {
    RecordStorage(base).store(object, 0, 0);
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_handle_type(offset: i32) -> u64 {
    (-2_112_880_640_i64 + i64::from(offset)) as u64
}

#[repr(C)]
pub struct ScriptHandle {
    value: u32,
    missing: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_script_handle(base: *mut u8, slot: u32) -> ScriptHandle {
    let value = RecordStorage(base).word(slot, 0);
    ScriptHandle {
        value,
        missing: value == 0,
    }
}

#[repr(C)]
pub struct ScriptHandleDescription {
    name: u64,
    length: u32,
    handle: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_handle_description(
    base: *mut u8,
    slot: u32,
) -> ScriptHandleDescription {
    let handle = fable2_ui_read_script_handle(base, slot);
    let (offset, length) = if handle.missing {
        (-4568, 11)
    } else {
        (-4556, 4)
    };
    ScriptHandleDescription {
        name: fable2_ui_script_handle_type(offset),
        length,
        handle: handle.value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_close_script_handle(
    base: *mut u8,
    slot: u32,
    result: u32,
) -> u32 {
    RecordStorage(base).store(slot, 0, 0);
    result.leading_zeros()
}

#[repr(C)]
pub struct ScriptHandleCallback {
    top: u32,
    tag: u32,
    value: u32,
    enabled: u32,
    callback: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_handle_callback(
    base: *mut u8,
    state: u32,
) -> ScriptHandleCallback {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let value_slot = top.wrapping_sub(8);
    let tag = storage.word(value_slot, 4);
    let mut call = ScriptHandleCallback {
        top,
        tag,
        value: 0,
        enabled: 0,
        callback: 0,
    };
    if tag == 6 {
        call.value = storage.word(value_slot, 0);
        call.enabled = u32::from(storage.byte(call.value, 6));
        if call.enabled != 0 {
            call.callback = storage.word(call.value, 16);
        }
    }
    call
}

#[repr(C)]
pub struct ScriptHandleInput {
    argument: ScriptExitArgument,
    use_default: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_handle_input(
    base: *mut u8,
    state: u32,
    empty: u32,
) -> ScriptHandleInput {
    let argument = fable2_ui_script_exit_argument(base, state, empty);
    let use_default = !argument.inspect || argument.sentinel || argument.tag == u32::MAX;
    ScriptHandleInput {
        argument,
        use_default,
    }
}

#[repr(C)]
pub struct ScriptHandleSlot {
    address: u64,
    matched: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_handle_slot(
    handle: u32,
    global_base: u64,
    offset: u32,
) -> ScriptHandleSlot {
    let address = global_base.wrapping_add(u64::from(offset));
    ScriptHandleSlot {
        address,
        matched: handle == address as u32,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_service_result(
    base: *mut u8,
    state: u32,
    success: bool,
) -> ScriptResult {
    let storage = RecordStorage(base);
    if success {
        return append_result(storage, state, 1, 1, 0.0, false);
    }
    let initial_cursor = storage.word(state, 8);
    storage.store(initial_cursor, 4, 0);
    let cursor = storage.word(state, 8);
    let advanced = u64::from(cursor) + 8;
    storage.store(state, 8, advanced as u32);
    ScriptResult {
        value: 0.0,
        initial_cursor,
        cursor,
        advanced,
    }
}

#[repr(C)]
pub struct ServiceErrorSlot {
    top: u32,
    slot: u64,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_service_error_slot(
    base: *mut u8,
    state: u32,
) -> ServiceErrorSlot {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let slot = u64::from(top).wrapping_sub(8);
    let tag = storage.word(slot as u32, 4);
    ServiceErrorSlot { top, slot, tag }
}

#[repr(C)]
pub struct ServiceErrorCollection {
    global: u32,
    bytes: u32,
    limit: u32,
    should_collect: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_service_error_collection(
    base: *mut u8,
    state: u32,
) -> ServiceErrorCollection {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    let bytes = storage.word(global, 68);
    let limit = storage.word(global, 64);
    ServiceErrorCollection {
        global,
        bytes,
        limit,
        should_collect: bytes >= limit,
    }
}

#[repr(C)]
pub struct ScriptHandleIteration {
    bottom: u32,
    top: u32,
    payload: u32,
    cursor: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_handle_iteration(
    base: *mut u8,
    state: u32,
    nil: u32,
) -> ScriptHandleIteration {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let source = if bottom < top { bottom } else { nil };
    let payload = storage.word(source, 0);
    storage.store(top, 0, payload);
    storage.store(top, 4, storage.word(source, 4));
    let cursor = storage.word(state, 8).wrapping_add(8);
    storage.store(state, 8, cursor);
    let empty = append_result(storage, state, 0, 1, 0.0, false);
    ScriptHandleIteration {
        bottom,
        top,
        payload,
        cursor: empty.cursor,
        advanced: empty.advanced,
    }
}

#[repr(C)]
pub struct HandleScopeArgument {
    argument: ScriptExitArgument,
    present: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_scope_argument(
    base: *mut u8,
    state: u32,
    nil: u32,
) -> HandleScopeArgument {
    let argument = fable2_ui_script_exit_argument(base, state, nil);
    let present = argument.inspect && !argument.sentinel && argument.tag as i32 > 0;
    HandleScopeArgument { argument, present }
}

#[repr(C)]
pub struct ScriptFileArgument {
    slot: u64,
    top: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_argument(
    base: *mut u8,
    state: u32,
    nil: u64,
) -> ScriptFileArgument {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let slot = if bottom < top { u64::from(bottom) } else { nil };
    ScriptFileArgument {
        slot,
        top,
        tag: storage.word(slot as u32, 4),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_script_handle(base: *mut u8, object: u32, handle: u32) {
    RecordStorage(base).store(object, 0, handle);
}

#[repr(C)]
pub struct HandleScopeAddress {
    bottom: u32,
    top: u32,
    payload: u32,
    address: u64,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_scope_address(
    base: *mut u8,
    state: u32,
    nil: u32,
) -> HandleScopeAddress {
    let storage = RecordStorage(base);
    let bottom = storage.word(state, 12);
    let top = storage.word(state, 8);
    let selected = if bottom < top { bottom } else { nil };
    let payload = storage.word(selected, 0);
    let address = u64::from(payload) + 16;
    HandleScopeAddress {
        bottom,
        top,
        payload,
        address,
        carry: address > u32::MAX.into(),
    }
}

#[repr(C)]
pub struct HandleScopeValue {
    destination: u32,
    payload: u32,
    tag: u32,
    cursor: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_scope_push(
    base: *mut u8,
    state: u32,
    source: u32,
) -> HandleScopeValue {
    let storage = RecordStorage(base);
    let destination = storage.word(state, 8);
    push_handle_scope_value(storage, state, source, destination)
}

unsafe fn push_handle_scope_value(
    storage: RecordStorage,
    state: u32,
    source: u32,
    destination: u32,
) -> HandleScopeValue {
    let payload = storage.word(source, 0);
    storage.store(destination, 0, payload);
    let tag = storage.word(source, 4);
    storage.store(destination, 4, tag);
    let cursor = storage.word(state, 8);
    let advanced = u64::from(cursor) + 8;
    storage.store(state, 8, advanced as u32);
    HandleScopeValue {
        destination,
        payload,
        tag,
        cursor,
        advanced,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_script_stack_value(
    base: *mut u8,
    state: u32,
    bytes_back: u32,
) -> HandleScopeValue {
    let storage = RecordStorage(base);
    let destination = storage.word(state, 8);
    push_handle_scope_value(
        storage,
        state,
        destination.wrapping_sub(bytes_back),
        destination,
    )
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_script_package_loaders(
    base: *mut u8,
    list: u64,
    opaque: *mut c_void,
    register: unsafe extern "C" fn(*mut c_void, u64, u32) -> bool,
) {
    let storage = RecordStorage(base);
    let mut index = 1u64;
    loop {
        let function = storage.word(list as u32, ((index - 1) as u32).wrapping_mul(4));
        if function == 0 || !register(opaque, index, function) {
            return;
        }
        index += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_script_file_functions(
    base: *mut u8,
    mut entry: u64,
    opaque: *mut c_void,
    register: unsafe extern "C" fn(*mut c_void, u64, u32, u32) -> bool,
) -> u64 {
    let storage = RecordStorage(base);
    loop {
        let name = storage.word(entry as u32, 0);
        if name == 0 || !register(opaque, entry, name, storage.word(entry as u32, 4)) {
            return entry;
        }
        entry = entry.wrapping_add(8);
    }
}

#[repr(C)]
pub struct HandleScopeEnvironment {
    reference: u32,
    holder: u32,
    table: u32,
    entries: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_handle_scope_environment(
    base: *mut u8,
    state: u32,
) -> HandleScopeEnvironment {
    let storage = RecordStorage(base);
    let reference = storage.word(state, 20);
    let holder = storage.word(reference, 4);
    let table = storage.word(holder, 0);
    let entries = storage.word(table, 12);
    storage.store(state, 80, 5);
    storage.store(state, 76, entries);
    HandleScopeEnvironment {
        reference,
        holder,
        table,
        entries,
    }
}

#[repr(C)]
pub struct ScriptFileIteratorClose {
    source: u64,
    advanced: u64,
    cursor: u32,
    payload: u32,
    tag: u32,
    upvalues: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_file_iterator_close(
    base: *mut u8,
    state: u32,
) -> ScriptFileIteratorClose {
    const NIL: u64 = (-2_113_339_392_i64 + 1876) as u64;
    let storage = RecordStorage(base);
    while storage.word(state, 8) < storage.word(state, 12) {
        storage.store(storage.word(state, 8), 4, 0);
        let next = storage.word(state, 8).wrapping_add(8);
        storage.store(state, 8, next);
    }
    let bottom = storage.word(state, 12);
    let frame = storage.word(state, 20);
    storage.store(state, 8, bottom);
    let function = storage.word(frame, 4);
    let closure = storage.word(function, 0);
    let upvalues = u32::from(storage.byte(closure, 7));
    let source = if upvalues == 0 {
        NIL
    } else {
        u64::from(closure) + 20
    };
    let payload = storage.word(source as u32, 0);
    storage.store(bottom, 0, payload);
    let tag = storage.word(source as u32, 4);
    storage.store(bottom, 4, tag);
    let cursor = storage.word(state, 8);
    let advanced = u64::from(cursor) + 8;
    storage.store(state, 8, advanced as u32);
    ScriptFileIteratorClose {
        source,
        advanced,
        cursor,
        payload,
        tag,
        upvalues,
    }
}

#[repr(u32)]
pub enum ScriptFileReadFormat {
    All,
    Line,
    Number,
    Invalid,
}

#[repr(C)]
pub struct ScriptFileFormat {
    format: ScriptFileReadFormat,
    byte: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_read_format(
    base: *mut u8,
    format: u32,
) -> ScriptFileFormat {
    let byte = RecordStorage(base).byte(format, 1) as i8;
    let format = match byte {
        97 => ScriptFileReadFormat::All,
        108 => ScriptFileReadFormat::Line,
        110 => ScriptFileReadFormat::Number,
        _ => ScriptFileReadFormat::Invalid,
    };
    ScriptFileFormat {
        format,
        byte: i32::from(byte),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_format_prefix(base: *mut u8, format: u32) -> u32 {
    u32::from(RecordStorage(base).byte(format, 0))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_file_read_missing(base: *mut u8, state: u32) -> u64 {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8).wrapping_sub(8);
    storage.store(state, 8, slot);
    storage.store(slot, 4, 0);
    let end = u64::from(storage.word(state, 8)) + 8;
    storage.store(state, 8, end as u32);
    end
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_file_status_bits(code: u32) -> u32 {
    code.leading_zeros()
}

#[repr(C)]
pub struct ScriptFileLine {
    length: u32,
    final_byte: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_line(base: *mut u8, start: u32) -> ScriptFileLine {
    let storage = RecordStorage(base);
    let mut length = 0u32;
    let mut final_byte = 0;
    loop {
        let byte = storage.byte(start, length);
        if byte == 0 {
            return ScriptFileLine { length, final_byte };
        }
        final_byte = byte;
        length = length.wrapping_add(1);
    }
}

#[repr(C)]
pub struct ScriptFileChunk {
    end: u64,
    remaining: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_chunk(
    base: *mut u8,
    buffer: u32,
    remaining: u64,
    received: u64,
) -> ScriptFileChunk {
    let storage = RecordStorage(base);
    let end = u64::from(storage.word(buffer, 0)).wrapping_add(received);
    storage.store(buffer, 0, end as u32);
    ScriptFileChunk {
        end,
        remaining: remaining.wrapping_sub(received),
    }
}

#[repr(C)]
pub struct ScriptTableSortActions {
    prepare: unsafe extern "C" fn(*mut c_void, u64, u64) -> bool,
    scan: unsafe extern "C" fn(*mut c_void, u64, bool) -> i32,
    exchange: unsafe extern "C" fn(*mut c_void, u64, u64, bool) -> bool,
    recurse: unsafe extern "C" fn(*mut c_void, u64, u64, u64, bool) -> bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_sort_script_table(
    opaque: *mut c_void,
    actions: &ScriptTableSortActions,
    mut first: u64,
    mut last: u64,
) {
    while (first as i32) < (last as i32) {
        if !(actions.prepare)(opaque, first, last) {
            return;
        }
        let mut left = first;
        let mut right = last.wrapping_sub(1);
        loop {
            for (position, forward) in [(&mut left, true), (&mut right, false)] {
                let step = if forward { 1 } else { -1 };
                loop {
                    *position = position.wrapping_add_signed(step);
                    match (actions.scan)(opaque, *position, forward) {
                        0 => break,
                        1 => {}
                        _ => return,
                    }
                }
            }
            let crossed = (right as i32) < (left as i32);
            if !(actions.exchange)(opaque, left, right, crossed) {
                return;
            }
            if crossed {
                break;
            }
        }
        let shorter_left = (left.wrapping_sub(first) as i32) < (last.wrapping_sub(left) as i32);
        if !(actions.recurse)(opaque, first, last, left, shorter_left) {
            return;
        }
        if shorter_left {
            first = left.wrapping_add(1);
        } else {
            last = left.wrapping_sub(1);
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_normalize_script_sort_stack(base: *mut u8, state: u32) -> u32 {
    let storage = RecordStorage(base);
    let initial_top = storage.word(state, 8);
    let end = storage.word(state, 12).wrapping_add(16);
    let mut top = initial_top;
    while top < end {
        storage.store(top, 4, 0);
        top = top.wrapping_add(8);
        storage.store(state, 8, top);
    }
    storage.store(state, 8, end);
    top
}

// A visitor returns 0 at exhaustion, 1 to continue, or 2 with a Lua result.
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_visit_script_table(
    opaque: *mut c_void,
    mut index: i32,
    last: i32,
    indexed: bool,
    visit: unsafe extern "C" fn(*mut c_void, i32) -> u32,
) -> bool {
    while !indexed || index <= last {
        match visit(opaque, index) {
            1 => {}
            status => return status == 2,
        }
        if indexed {
            if index == last {
                break;
            }
            index += 1;
        }
    }
    false
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_shift_script_table_entries(
    opaque: *mut c_void,
    mut target: u64,
    boundary: i32,
    backwards: bool,
    shift: unsafe extern "C" fn(*mut c_void, u64, u64) -> bool,
) {
    let increment = if backwards { -1 } else { 1 };
    while if backwards {
        (target as i32) > boundary
    } else {
        (target as i32) < boundary
    } {
        let source = target.wrapping_add_signed(increment);
        if !shift(opaque, target, source) {
            return;
        }
        target = source;
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_script_package_stack_tag(
    base: *mut u8,
    state: u32,
    tag: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    storage.store(top, 4, tag);
    top
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_package_guard_value(
    base: *mut u8,
    slot: u32,
    tag: u32,
) -> u64 {
    let storage = RecordStorage(base);
    match tag {
        2 => u64::from(storage.word(slot, 0)),
        7 => u64::from(storage.word(slot, 0)) + 24,
        _ => 0,
    }
}

#[repr(C)]
pub struct ScriptPackagePathEntry {
    path: u64,
    first_byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_package_path_entry(
    base: *mut u8,
    mut path: u64,
) -> ScriptPackagePathEntry {
    let storage = RecordStorage(base);
    loop {
        let first_byte = storage.byte(path as u32, 0);
        if first_byte != b';' {
            return ScriptPackagePathEntry {
                path,
                first_byte: u32::from(first_byte),
            };
        }
        path = path.wrapping_add(1);
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_module_symbol_start(name: u64, mark: u64) -> u64 {
    if mark as u32 == 0 {
        name
    } else {
        mark.wrapping_add(1)
    }
}

#[repr(C)]
pub struct ScriptLibraryLookup {
    field: u64,
    top: u32,
    global: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_library_lookup(
    base: *mut u8,
    state: u32,
) -> ScriptLibraryLookup {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let global = storage.word(state, 16);
    ScriptLibraryLookup {
        field: u64::from(top).wrapping_sub(8),
        top,
        global,
    }
}

#[repr(C)]
pub struct ScriptDateName {
    table: u64,
    key: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_date_name(field: u32) -> ScriptDateName {
    const NAMES: [(i64, i64); 9] = [
        (-2_112_880_640, -4136),
        (-2_112_946_176, 10152),
        (-2_112_880_640, -4132),
        (-2_112_880_640, -4124),
        (-2_112_880_640, -4120),
        (-2_112_880_640, -4112),
        (-2_112_880_640, -4104),
        (-2_112_880_640, -4096),
        (-2_112_880_640, -4088),
    ];
    let (table, offset) = NAMES[field as usize];
    ScriptDateName {
        table: table as u64,
        key: (table + offset) as u64,
    }
}

#[repr(C)]
pub struct ScriptDateField {
    raw: u32,
    value: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_date_field(
    base: *mut u8,
    calendar: u32,
    field: u32,
) -> ScriptDateField {
    const BIASES: [u64; 8] = [0, 0, 0, 0, 1, 1900, 1, 1];
    let raw = RecordStorage(base).word(calendar, field * 4);
    ScriptDateField {
        raw,
        value: u64::from(raw) + BIASES[field as usize],
    }
}

#[repr(C)]
pub struct ScriptDateText {
    format: u64,
    literal: u64,
    difference: u64,
    last_literal: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compare_script_date_text(
    base: *mut u8,
    mut format: u64,
    mut literal: u64,
) -> ScriptDateText {
    let memory = RecordStorage(base);
    loop {
        let actual = memory.byte(format as u32, 0);
        let expected = memory.byte(literal as u32, 0);
        let difference = u64::from(actual).wrapping_sub(u64::from(expected));
        if actual != 0 {
            format = format.wrapping_add(1);
            literal = literal.wrapping_add(1);
        }
        if actual == 0 || difference != 0 {
            return ScriptDateText {
                format,
                literal,
                difference,
                last_literal: u32::from(expected),
            };
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_append_script_date_dst(
    base: *mut u8,
    state: u32,
    enabled: bool,
) -> ScriptResult {
    append_result(RecordStorage(base), state, u32::from(enabled), 1, 0.0, true)
}

#[repr(C)]
pub struct ScriptFirstArgumentStack {
    bottom: u32,
    before: u32,
    next: u64,
    last_filled: u32,
    filled: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_normalize_script_first_argument(
    base: *mut u8,
    state: u32,
) -> ScriptFirstArgumentStack {
    let storage = RecordStorage(base);
    let before = storage.word(state, 8);
    let mut bottom = storage.word(state, 12);
    let mut next = u64::from(bottom) + 8;
    let mut last_filled = before;
    let mut filled = false;
    while last_filled < next as u32 {
        let top = storage.word(state, 8);
        storage.store(top, 4, 0);
        last_filled = storage.word(state, 8).wrapping_add(8);
        storage.store(state, 8, last_filled);
        bottom = storage.word(state, 12);
        next = u64::from(bottom) + 8;
        filled = true;
    }
    storage.store(state, 8, next as u32);
    ScriptFirstArgumentStack {
        bottom,
        before,
        next,
        last_filled,
        filled,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_time_integer(value: f64) -> i64 {
    const LIMIT: f64 = 9_223_372_036_854_775_808.0;
    if value.is_nan() {
        return i64::MIN;
    }
    if value > LIMIT {
        return i64::MAX;
    }
    truncate_script_time(value)
}

#[cfg(target_arch = "x86_64")]
fn truncate_script_time(value: f64) -> i64 {
    use std::arch::x86_64::{_mm_cvttsd_si64, _mm_set_sd};
    unsafe { _mm_cvttsd_si64(_mm_set_sd(value)) }
}

#[cfg(not(target_arch = "x86_64"))]
fn truncate_script_time(value: f64) -> i64 {
    if value >= 9_223_372_036_854_775_808.0 {
        i64::MIN
    } else {
        value as i64
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_number(base: *mut u8, slot: u32) -> f64 {
    f64::from(f32::from_bits(RecordStorage(base).word(slot, 0)))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_script_file(
    opaque: *mut c_void,
    mut remaining: i64,
    mut index: u64,
    write: unsafe extern "C" fn(*mut c_void, i64, u64, *mut bool) -> bool,
) -> bool {
    let mut success = true;
    while remaining as i32 != 0 {
        remaining = remaining.wrapping_sub(1);
        if !write(opaque, remaining, index, &mut success) {
            break;
        }
        index = index.wrapping_add(1);
    }
    success
}

#[repr(C)]
pub struct ScriptFileSlot {
    address: u64,
    top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_slot(
    base: *mut u8,
    state: u32,
    index: u32,
) -> ScriptFileSlot {
    let storage = RecordStorage(base);
    ScriptFileSlot {
        address: u64::from(storage.word(state, 12)) + u64::from(index) * 8,
        top: storage.word(state, 8),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_tag(base: *mut u8, slot: u32) -> u32 {
    RecordStorage(base).word(slot, 4)
}

#[repr(C)]
pub struct ScriptFileOption {
    offset: u32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_file_option(
    base: *mut u8,
    table: u32,
    index: u32,
) -> ScriptFileOption {
    let offset = index.wrapping_mul(4);
    ScriptFileOption {
        offset,
        value: RecordStorage(base).word(table, offset),
    }
}

#[repr(C)]
pub struct DefaultScriptFileName {
    table: u64,
    entry: u64,
    offset: u32,
    name: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_default_script_file_name(
    base: *mut u8,
    index: u32,
) -> DefaultScriptFileName {
    const TABLE: u64 = (-2_113_339_392_i64 + 560) as u64;
    let offset = index.wrapping_mul(4);
    let entry = TABLE.wrapping_add(u64::from(offset));
    DefaultScriptFileName {
        table: TABLE,
        entry,
        offset,
        name: RecordStorage(base).word(TABLE as u32, offset.wrapping_sub(4)),
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_handle_scope_name(scope: u32) -> u64 {
    (-2_113_273_856_i64 + 11_912 + i64::from(scope) * 20) as u64
}

#[repr(C)]
pub struct ScriptFinalizers {
    global: u32,
    pending: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_pending_finalizers(
    base: *mut u8,
    state: u32,
) -> ScriptFinalizers {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    ScriptFinalizers {
        global,
        pending: storage.word(global, 48),
    }
}

#[repr(C)]
pub struct ScriptNodeStep {
    next: u32,
    total: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_step(
    base: *mut u8,
    state: u32,
    total: u64,
    result: u64,
) -> ScriptNodeStep {
    ScriptNodeStep {
        next: RecordStorage(base).word(state, 36),
        total: total.wrapping_add(result),
    }
}

#[repr(C)]
pub struct ScriptCacheDispatch {
    cached: u32,
    argument: u32,
    target: u32,
    extra: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_cache_dispatch(
    base: *mut u8,
    record: u32,
) -> ScriptCacheDispatch {
    let storage = RecordStorage(base);
    let cached = storage.word(record, 16);
    if cached != 0 {
        return ScriptCacheDispatch {
            cached,
            argument: 0,
            target: 0,
            extra: 0,
        };
    }
    let extra = storage.word(record, 8);
    let argument = storage.word(record, 0);
    let target = storage.word(record, 4);
    ScriptCacheDispatch {
        cached,
        argument,
        target,
        extra,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_dispatch(base: *mut u8, record: u32, result: u32) {
    RecordStorage(base).store(record, 16, result);
}

#[repr(C)]
pub struct ScriptIndexedResult {
    owner_or_index: u32,
    descriptors: u32,
    table: u32,
    result: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_index_result(
    base: *mut u8,
    descriptor: u32,
    index: u32,
) -> ScriptIndexedResult {
    let storage = RecordStorage(base);
    let wrapper = storage.word(descriptor, 4);
    let owner = storage.word(wrapper, 0);
    let descriptors = storage.word(owner, 16);
    let table = storage.word(descriptors, 20);
    if table == 0 {
        return ScriptIndexedResult {
            owner_or_index: owner,
            descriptors,
            table,
            result: 0,
        };
    }
    let offset = index.wrapping_mul(4);
    ScriptIndexedResult {
        owner_or_index: offset,
        descriptors,
        table,
        result: storage.word(table, offset),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_varargs_cursor(base: *mut u8, stack: u32) -> u32 {
    let storage = RecordStorage(base);
    storage.store(stack, 80, stack.wrapping_add(128));
    storage.word(stack, 80)
}

#[repr(C)]
pub struct ScriptFinalizerRemoval {
    global: u32,
    node: u32,
    list: u32,
    previous: u32,
    owner: u32,
    payload: u32,
    flags: u32,
    colors: u32,
    marked: u32,
    payload_flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_unlink_script_finalizer(
    base: *mut u8,
    state: u32,
) -> ScriptFinalizerRemoval {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    let head = storage.word(global, 48);
    let node = storage.word(head, 0);
    if head == node {
        storage.store(global, 48, 0);
    } else {
        storage.store(head, 0, storage.word(node, 0));
    }
    let list = storage.word(global, 100);
    let previous = storage.word(list, 0);
    storage.store(node, 0, previous);
    let owner = storage.word(global, 100);
    storage.store(owner, 0, node);
    let payload = storage.word(node, 8);
    let flags = u32::from(storage.byte(node, 5));
    let colors = (flags & 0xf8) | u32::from(storage.byte(global, 20)) & 7;
    let marked = colors & !4;
    storage.field(node, 5).write_volatile(marked as u8);
    let payload_flags = if payload == 0 {
        0
    } else {
        u32::from(storage.byte(payload, 6))
    };
    ScriptFinalizerRemoval {
        global,
        node,
        list,
        previous,
        owner,
        payload,
        flags,
        colors,
        marked,
        payload_flags,
    }
}

#[repr(C)]
pub struct ScriptFinalizerMethod {
    global: u32,
    method: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finalizer_method(
    base: *mut u8,
    state: u32,
) -> ScriptFinalizerMethod {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    ScriptFinalizerMethod {
        global,
        method: storage.word(global, 168),
    }
}

#[repr(C)]
pub struct ScriptFinalizerCall {
    saved_threshold: u32,
    saved_hook: u32,
    allocated: u32,
    temporary_threshold: u32,
    payload: u32,
    slot: u32,
    advanced: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_finalizer(
    base: *mut u8,
    state: u32,
    global: u32,
    node: u32,
    handler: u32,
) -> ScriptFinalizerCall {
    let storage = RecordStorage(base);
    let saved_threshold = storage.word(global, 64);
    let saved_hook = u32::from(storage.byte(state, 55));
    storage.field(state, 55).write_volatile(0);
    let allocated = storage.word(global, 68);
    let temporary_threshold = allocated.wrapping_mul(2);
    storage.store(global, 64, temporary_threshold);
    let payload = storage.word(handler, 0);
    let slot = storage.word(state, 8);
    storage.store(slot, 0, payload);
    storage.store(slot, 4, storage.word(handler, 4));
    let top = storage.word(state, 8);
    storage.store(top, 8, node);
    storage.store(top, 12, 7);
    let advanced = u64::from(storage.word(state, 8)) + 16;
    storage.store(state, 8, advanced as u32);
    ScriptFinalizerCall {
        saved_threshold,
        saved_hook,
        allocated,
        temporary_threshold,
        payload,
        slot,
        advanced,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_restore_script_finalizer(
    base: *mut u8,
    state: u32,
    global: u32,
    threshold: u32,
    hook: u8,
) {
    let storage = RecordStorage(base);
    storage.field(state, 55).write_volatile(hook);
    storage.store(global, 64, threshold);
}

#[repr(C)]
pub struct ScriptThresholdArguments {
    first: u32,
    second: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_threshold_arguments(
    base: *mut u8,
    record: u32,
) -> ScriptThresholdArguments {
    let storage = RecordStorage(base);
    let second = storage.word(record, 4);
    let first = storage.word(record, 0);
    ScriptThresholdArguments { first, second }
}

#[repr(C)]
pub struct ScriptModuleValue {
    state: u32,
    destination: u32,
    cursor: u32,
    advanced: u64,
    environment: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_assign_script_module(
    base: *mut u8,
    object: u32,
    value: u32,
) -> ScriptModuleValue {
    let storage = RecordStorage(base);
    let state = storage.word(object, 4);
    let result = append_result(storage, state, value, 2, 0.0, false);
    ScriptModuleValue {
        state,
        destination: result.initial_cursor,
        cursor: result.cursor,
        advanced: result.advanced,
        environment: storage.word(object, 4),
    }
}

#[repr(C)]
pub struct ScriptNodeDispatch {
    node: u32,
    flags: u32,
    marked: u32,
    target: u32,
    index: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_script_node_dispatch(
    base: *mut u8,
    state: u32,
    jump_table: u32,
) -> ScriptNodeDispatch {
    let storage = RecordStorage(base);
    let node = storage.word(state, 36);
    let flags = u32::from(storage.byte(node, 5));
    let index = (i64::from(storage.byte(node, 4)) - 5) as u64;
    let marked = flags | 4;
    storage.field(node, 5).write_volatile(marked as u8);
    let target = if index < 5 {
        storage.word(jump_table, index as u32 * 4)
    } else {
        0
    };
    ScriptNodeDispatch {
        node,
        flags,
        marked,
        target,
        index,
    }
}

#[repr(C)]
pub struct ScriptNodeLink {
    next: u32,
    previous: u32,
    flags: u32,
    cleared: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_link_script_node(
    base: *mut u8,
    state: u32,
    node: u32,
    kind: u32,
) -> ScriptNodeLink {
    let storage = RecordStorage(base);
    let offset = match kind {
        0 => 24,
        1 => 8,
        3 => 88,
        _ => 68,
    };
    let next = storage.word(node, offset);
    if kind == 3 {
        let previous = storage.word(state, 40);
        storage.store(state, 36, next);
        storage.store(node, 88, previous);
        storage.store(state, 40, node);
        let flags = u32::from(storage.byte(node, 5));
        let cleared = (u64::from(flags) << 32) | u64::from(flags & !4);
        storage.field(node, 5).write_volatile(cleared as u8);
        return ScriptNodeLink {
            next,
            previous,
            flags,
            cleared,
        };
    }
    storage.store(state, 36, next);
    ScriptNodeLink {
        next,
        previous: 0,
        flags: 0,
        cleared: 0,
    }
}

#[repr(C)]
pub struct ScriptNodeTableSize {
    allocated: u64,
    multiplied: u64,
    offset: u64,
    groups: u64,
    bytes: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_table_size(
    base: *mut u8,
    node: u32,
    clear_mark: bool,
) -> ScriptNodeTableSize {
    let storage = RecordStorage(base);
    if clear_mark {
        let flags = storage.byte(node, 5);
        storage.field(node, 5).write_volatile(flags & !4);
    }
    let shift = storage.byte(node, 7);
    let allocated = u64::from(if shift & 32 != 0 {
        0
    } else {
        1u32 << (shift & 31)
    });
    let multiplied = u64::from((allocated as u32) << 2);
    let groups = allocated + multiplied;
    let offset = u64::from(storage.word(node, 28)) + 4;
    let bytes = u64::from((offset as u32) << 3);
    ScriptNodeTableSize {
        allocated: u64::from((groups as u32) << 2),
        multiplied,
        offset,
        groups,
        bytes,
    }
}

#[repr(C)]
pub struct ScriptNodeClosureSize {
    expanded: u64,
    variable: u32,
    size: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_closure_size(
    base: *mut u8,
    node: u32,
) -> ScriptNodeClosureSize {
    let storage = RecordStorage(base);
    let variable = u32::from(storage.byte(node, 6));
    let slots = u64::from(storage.byte(node, 7));
    let (expanded, size) = if variable == 0 {
        (slots + 5, (slots + 5) * 4)
    } else {
        (slots * 8, slots * 8 + 20)
    };
    ScriptNodeClosureSize {
        expanded,
        variable,
        size,
    }
}

#[repr(C)]
pub struct ScriptNodeThreadSize {
    slots: u32,
    extra: u32,
    combined: u64,
    bytes: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_thread_size(
    base: *mut u8,
    node: u32,
) -> ScriptNodeThreadSize {
    let storage = RecordStorage(base);
    let slots = storage.word(node, 48);
    let extra = storage.word(node, 44);
    let combined = u64::from(slots) + u64::from(slots << 1) + u64::from(extra);
    let bytes = u64::from((combined as u32) << 3);
    ScriptNodeThreadSize {
        slots,
        extra,
        combined,
        bytes,
    }
}

#[repr(C)]
pub struct ScriptNodePrototypeSize {
    biased: u64,
    slots_twice: u32,
    entries: u32,
    values: u32,
    lines: u32,
    symbols: u32,
    total: u64,
    size: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_prototype_size(
    base: *mut u8,
    node: u32,
) -> ScriptNodePrototypeSize {
    let storage = RecordStorage(base);
    let fields = storage.word(node, 56);
    let slots_twice = storage.word(node, 40) << 1;
    let entries = storage.word(node, 52);
    let values = storage.word(node, 48);
    let lines = storage.word(node, 44);
    let symbols = storage.word(node, 36);
    let total = u64::from(fields)
        + u64::from(fields << 1)
        + u64::from(slots_twice)
        + u64::from(entries)
        + u64::from(values)
        + u64::from(lines)
        + u64::from(symbols);
    let biased = total + 19;
    ScriptNodePrototypeSize {
        biased,
        slots_twice,
        entries,
        values,
        lines,
        symbols,
        total,
        size: (biased as u32) << 2,
    }
}

#[repr(C)]
pub struct ScriptTernaryCall {
    destination_offset: u64,
    available: u64,
    top: u32,
    limit: u32,
    second: crate::ui_script_values::ScriptValue,
    third: crate::ui_script_values::ScriptValue,
    third_base: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_ternary_call(
    base: *mut u8,
    state: u32,
    destination: u64,
    first: u32,
    second: u32,
    third: u32,
) -> ScriptTernaryCall {
    use crate::ui_script_values::copy_value;
    let storage = RecordStorage(base);
    let first_base = storage.word(state, 8);
    let destination_offset = destination.wrapping_sub(u64::from(storage.word(state, 32)));
    copy_value(storage, first_base, first);
    let second_base = storage.word(state, 8);
    let second = copy_value(storage, second_base.wrapping_add(8), second);
    let payload = storage.word(third, 0);
    let third_base = storage.word(state, 8);
    storage.store(third_base, 16, payload);
    let kind = storage.word(third, 4);
    storage.store(third_base, 20, kind);
    let limit = storage.word(state, 28);
    let top = storage.word(state, 8);
    ScriptTernaryCall {
        destination_offset,
        available: u64::from(limit).wrapping_sub(u64::from(top)),
        top,
        limit,
        second,
        third: crate::ui_script_values::ScriptValue { payload, kind },
        third_base,
    }
}

#[repr(C)]
pub struct ScriptTernaryGrowth {
    capacity: u32,
    requested: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_ternary_growth(
    base: *mut u8,
    state: u32,
) -> ScriptTernaryGrowth {
    let capacity = RecordStorage(base).word(state, 44);
    let requested = if (capacity as i32) < 3 {
        u64::from(capacity) + 3
    } else {
        u64::from(capacity << 1)
    };
    ScriptTernaryGrowth {
        capacity,
        requested,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_script_ternary_arguments(base: *mut u8, state: u32) -> u64 {
    let storage = RecordStorage(base);
    let advanced = u64::from(storage.word(state, 8)) + 24;
    storage.store(state, 8, advanced as u32);
    advanced
}

#[repr(C)]
pub struct ScriptTernaryResult {
    top: u64,
    destination: u64,
    value: crate::ui_script_values::ScriptValue,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_collect_script_ternary_result(
    base: *mut u8,
    state: u32,
    destination_offset: u64,
) -> ScriptTernaryResult {
    let storage = RecordStorage(base);
    let before = storage.word(state, 8);
    let origin = storage.word(state, 32);
    let top = u64::from(before).wrapping_sub(8);
    let destination = u64::from(origin).wrapping_add(destination_offset);
    storage.store(state, 8, top as u32);
    let value = crate::ui_script_values::copy_value(storage, destination as u32, top as u32);
    ScriptTernaryResult {
        top,
        destination,
        value,
    }
}

#[repr(C)]
pub struct ScriptFileDispatch {
    argument_start: u32,
    default_stream: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_file_dispatch(default_slot: u32) -> ScriptFileDispatch {
    let default_stream = default_slot != 0;
    ScriptFileDispatch {
        argument_start: if default_stream { 1 } else { 2 },
        default_stream,
    }
}

#[repr(C)]
pub struct ScriptHookUpdate {
    flags: u32,
    previous_pc: u32,
    counter: u32,
    notify_count: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_update_script_hook_pc(
    base: *mut u8,
    state: u32,
    pc: u32,
) -> ScriptHookUpdate {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.byte(state, 54));
    let previous_pc = storage.word(state, 24);
    storage.store(state, 24, pc);
    let counter = if flags > 4 {
        storage.word(state, 60)
    } else {
        0
    };
    let notify_count = flags > 4 && counter == 0;
    let counter = if notify_count {
        let counter = storage.word(state, 56);
        storage.store(state, 60, counter);
        counter
    } else {
        counter
    };
    ScriptHookUpdate {
        flags,
        previous_pc,
        counter,
        notify_count,
    }
}

#[repr(u8)]
pub enum ScriptLineTransition {
    First,
    Backward,
    Forward,
}

#[repr(C)]
pub struct ScriptLineEvent {
    metadata: u32,
    program: u32,
    lines: u32,
    current_line: u32,
    delta: u64,
    current_index: i64,
    current_offset: u32,
    previous_index: i64,
    previous_offset: u32,
    previous_address: u64,
    previous_line: u32,
    transition: ScriptLineTransition,
    carry: bool,
    previous_carry: bool,
    notify: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_line_event(
    base: *mut u8,
    state: u32,
    pc: u64,
    previous_pc: u32,
) -> ScriptLineEvent {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 20);
    let closure = storage.word(storage.word(frame, 4), 0);
    let metadata = storage.word(closure, 16);
    let program = storage.word(metadata, 12);
    let lines = storage.word(metadata, 20);
    let delta = pc.wrapping_sub(u64::from(program));
    let relative = delta as i32;
    let current_index = i64::from(relative >> 2) - 1;
    let current_offset = (current_index as u32) << 2;
    let current_line = if lines == 0 {
        0
    } else {
        storage.word(lines, current_offset)
    };
    let transition = if current_index == 0 {
        ScriptLineTransition::First
    } else if pc as u32 <= previous_pc {
        ScriptLineTransition::Backward
    } else {
        ScriptLineTransition::Forward
    };
    let mut event = ScriptLineEvent {
        metadata,
        program,
        lines,
        current_line,
        delta,
        current_index,
        current_offset,
        previous_index: 0,
        previous_offset: 0,
        previous_address: 0,
        previous_line: 0,
        transition,
        carry: relative < 0 && relative & 3 != 0,
        previous_carry: false,
        notify: true,
    };
    if matches!(event.transition, ScriptLineTransition::Forward) {
        if lines != 0 {
            let relative = previous_pc.wrapping_sub(program) as i32;
            event.previous_index = i64::from(relative >> 2);
            event.previous_offset = (event.previous_index as u32) << 2;
            event.previous_address = u64::from(event.previous_offset) + u64::from(lines);
            event.previous_line = storage.word(event.previous_address as u32, u32::MAX - 3);
            event.previous_carry = relative < 0 && relative & 3 != 0;
        }
        event.notify = current_line != event.previous_line;
    }
    event
}

#[repr(C)]
pub struct ScriptFinalizerList {
    collector: u32,
    root: u32,
    first: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finalizer_list(
    base: *mut u8,
    state: u32,
) -> ScriptFinalizerList {
    let storage = RecordStorage(base);
    let collector = storage.word(state, 16);
    let root = storage.word(collector, 100);
    ScriptFinalizerList {
        collector,
        root,
        first: storage.word(root, 0),
    }
}

#[repr(C)]
pub struct ScriptFinalizerCandidate {
    metatable: u32,
    flags: u32,
    global: u32,
    table: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finalizer_candidate(
    base: *mut u8,
    state: u32,
    candidate: u32,
) -> ScriptFinalizerCandidate {
    let storage = RecordStorage(base);
    let metatable = storage.word(candidate, 8);
    let flags = if metatable == 0 {
        0
    } else {
        u32::from(storage.byte(metatable, 6))
    };
    let global = if metatable != 0 && flags & 4 == 0 {
        storage.word(state, 16)
    } else {
        0
    };
    let table = if metatable != 0 && flags & 4 == 0 {
        storage.word(global, 168)
    } else {
        0
    };
    ScriptFinalizerCandidate {
        metatable,
        flags,
        global,
        table,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_finalizer(
    base: *mut u8,
    object: u32,
    offset: u32,
    flag: u8,
) -> u32 {
    let storage = RecordStorage(base);
    let former = storage.byte(object, offset);
    storage.field(object, offset).write_volatile(former | flag);
    u32::from(former)
}

#[repr(C)]
pub struct ScriptFinalizerQueue {
    total: u64,
    next: u32,
    tail: u32,
    tail_after_update: u32,
    first: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_queue_script_finalizer(
    base: *mut u8,
    collector: u32,
    previous: u32,
    node: u32,
    flags: u8,
    total: u64,
) -> ScriptFinalizerQueue {
    let storage = RecordStorage(base);
    let bytes = storage.word(node, 16);
    let next = storage.word(node, 0);
    let flags = flags | 8;
    storage.field(node, 5).write_volatile(flags);
    let total = total.wrapping_add(u64::from(bytes)).wrapping_add(24);
    storage.store(previous, 0, next);
    let tail = storage.word(collector, 48);
    let (first, tail_after_update) = if tail == 0 {
        storage.store(node, 0, node);
        (0, 0)
    } else {
        let first = storage.word(tail, 0);
        storage.store(node, 0, first);
        let tail = storage.word(collector, 48);
        storage.store(tail, 0, node);
        (first, tail)
    };
    storage.store(collector, 48, node);
    ScriptFinalizerQueue {
        total,
        next,
        tail,
        tail_after_update,
        first,
        flags: u32::from(flags),
    }
}

#[repr(u8)]
pub enum ScriptGcKind {
    Leaf,
    Queued,
    Userdata,
    Upvalue,
    Unknown,
}

#[repr(C)]
pub struct ScriptGcMark {
    index: u64,
    target: u32,
    flags: u32,
    cleaned: u32,
    queue_link: u32,
    kind: ScriptGcKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_gc_object(
    base: *mut u8,
    node: u32,
    jump_table: u32,
) -> ScriptGcMark {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.byte(node, 5));
    let index = i64::from(storage.byte(node, 4)) - 4;
    let cleaned = flags & !3;
    storage.field(node, 5).write_volatile(cleaned as u8);
    let (kind, queue_link) = match index {
        0 => (ScriptGcKind::Leaf, 0),
        1 => (ScriptGcKind::Queued, 24),
        2 => (ScriptGcKind::Queued, 8),
        3 => (ScriptGcKind::Userdata, 0),
        4 => (ScriptGcKind::Queued, 88),
        5 => (ScriptGcKind::Queued, 68),
        6 => (ScriptGcKind::Upvalue, 0),
        _ => (ScriptGcKind::Unknown, 0),
    };
    let target = if matches!(kind, ScriptGcKind::Unknown) {
        0
    } else {
        storage.word(jump_table, index as u32 * 4)
    };
    ScriptGcMark {
        index: index as u64,
        target,
        flags,
        cleaned,
        queue_link,
        kind,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_queue_script_gc_object(
    base: *mut u8,
    collector: u32,
    node: u32,
    link: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let previous = storage.word(collector, 36);
    storage.store(node, link, previous);
    storage.store(collector, 36, node);
    previous
}

#[repr(C)]
pub struct ScriptGcUserdata {
    flags: u32,
    marked: u32,
    metatable: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_gc_userdata(
    base: *mut u8,
    node: u32,
) -> ScriptGcUserdata {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.byte(node, 5));
    let metatable = storage.word(node, 8);
    let marked = flags | 4;
    storage.field(node, 5).write_volatile(marked as u8);
    ScriptGcUserdata {
        flags,
        marked,
        metatable,
    }
}

#[repr(C)]
pub struct ScriptGcUpvalue {
    slot: u32,
    tag: i32,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_upvalue(base: *mut u8, node: u32) -> ScriptGcUpvalue {
    let storage = RecordStorage(base);
    let slot = storage.word(node, 8);
    let tag = storage.word(slot, 4) as i32;
    let value = if tag >= SCRIPT_STRING_TAG {
        storage.word(slot, 0)
    } else {
        0
    };
    ScriptGcUpvalue { slot, tag, value }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_script_gc_closed_upvalue(base: *mut u8, node: u32) -> u32 {
    let storage = RecordStorage(base);
    let flags = u32::from(storage.byte(node, 5));
    storage.field(node, 5).write_volatile((flags | 4) as u8);
    flags
}

#[repr(C)]
pub struct ScriptRootMark {
    flags: u32,
    active: u32,
}

#[repr(C)]
pub struct ScriptRootValue {
    owner: u32,
    tag: i32,
    value: u32,
}

#[repr(C)]
pub struct ScriptRootReset {
    collector: u32,
    first_root: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_script_root_lists(
    base: *mut u8,
    state: u32,
) -> ScriptRootReset {
    let storage = RecordStorage(base);
    let collector = storage.word(state, 16);
    let first_root = storage.word(collector, 100);
    for offset in [36, 40, 44] {
        storage.store(collector, offset, 0);
    }
    ScriptRootReset {
        collector,
        first_root,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_root_mark(base: *mut u8, root: u32) -> ScriptRootMark {
    let flags = u32::from(RecordStorage(base).byte(root, 5));
    ScriptRootMark {
        flags,
        active: flags & 3,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_root_value(
    base: *mut u8,
    state: u32,
    collector: u32,
    environment: bool,
) -> ScriptRootValue {
    let storage = RecordStorage(base);
    let (owner, offset) = if environment {
        (storage.word(state, 16), 92)
    } else {
        (storage.word(collector, 100), 68)
    };
    let tag = storage.word(owner, offset + 4) as i32;
    let value = if tag >= SCRIPT_STRING_TAG {
        storage.word(owner, offset)
    } else {
        0
    };
    ScriptRootValue { owner, tag, value }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_script_root_marking(base: *mut u8, collector: u32) {
    RecordStorage(base).field(collector, 21).write_volatile(1);
}

#[repr(u8)]
pub enum ScriptReleaseKind {
    String,
    Table,
    Closure,
    Userdata,
    Thread,
    Prototype,
    Upvalue,
    Unhandled,
}

#[repr(C)]
pub struct ScriptReleasePlan {
    index: u64,
    target: u32,
    kind: ScriptReleaseKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_release_plan(
    base: *mut u8,
    node: u32,
    jump_table: u32,
) -> ScriptReleasePlan {
    let storage = RecordStorage(base);
    let index = i64::from(storage.byte(node, 4)) - 4;
    let kind = match index {
        0 => ScriptReleaseKind::String,
        1 => ScriptReleaseKind::Table,
        2 => ScriptReleaseKind::Closure,
        3 => ScriptReleaseKind::Userdata,
        4 => ScriptReleaseKind::Thread,
        5 => ScriptReleaseKind::Prototype,
        6 => ScriptReleaseKind::Upvalue,
        _ => ScriptReleaseKind::Unhandled,
    };
    let target = if matches!(kind, ScriptReleaseKind::Unhandled) {
        0
    } else {
        storage.word(jump_table, index as u32 * 4)
    };
    ScriptReleasePlan {
        index: index as u64,
        target,
        kind,
    }
}

#[repr(C)]
pub struct ScriptStringRelease {
    remaining: u64,
    length: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_release_string(
    base: *mut u8,
    state: u32,
    node: u32,
) -> ScriptStringRelease {
    let storage = RecordStorage(base);
    let collector = storage.word(state, 16);
    let remaining = u64::from(storage.word(collector, 4)).wrapping_sub(1);
    storage.store(collector, 4, remaining as u32);
    ScriptStringRelease {
        remaining,
        length: storage.word(node, 12),
    }
}

#[repr(C)]
pub struct ScriptTableRelease {
    storage: u32,
    slots: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_release_table_buffer(
    base: *mut u8,
    node: u32,
    hash_buffer: bool,
    empty: u32,
) -> ScriptTableRelease {
    let storage = RecordStorage(base);
    if hash_buffer {
        let buffer = storage.word(node, 16);
        let slots = if buffer == empty {
            0
        } else {
            script_hash_bucket_count(storage.byte(node, 7))
        };
        ScriptTableRelease {
            storage: buffer,
            slots,
        }
    } else {
        let slots = storage.word(node, 28);
        ScriptTableRelease {
            storage: storage.word(node, 12),
            slots,
        }
    }
}

#[repr(C)]
pub struct ScriptClosureRelease {
    mode: u32,
    encoded_slots: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_release_closure(
    base: *mut u8,
    node: u32,
) -> ScriptClosureRelease {
    let storage = RecordStorage(base);
    let mode = u32::from(storage.byte(node, 6));
    let slots = u32::from(storage.byte(node, 7));
    let (encoded_slots, bytes) = if mode == 0 {
        (slots + 5, (slots + 5) * 4)
    } else {
        (slots * 8, slots * 8 + 20)
    };
    ScriptClosureRelease {
        mode,
        encoded_slots,
        bytes,
    }
}

#[repr(C)]
pub struct ScriptUpvalueRelease {
    owner: u32,
    next: u32,
    previous_after_unlink: u32,
    next_after_unlink: u32,
    shared_storage: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_release_upvalue(
    base: *mut u8,
    node: u32,
) -> ScriptUpvalueRelease {
    let storage = RecordStorage(base);
    let owner = storage.word(node, 8);
    if owner == node.wrapping_add(12) {
        return ScriptUpvalueRelease {
            owner,
            next: 0,
            previous_after_unlink: 0,
            next_after_unlink: 0,
            shared_storage: false,
        };
    }
    let next = storage.word(node, 16);
    let previous = storage.word(node, 12);
    storage.store(next, 12, previous);
    let previous_after_unlink = storage.word(node, 12);
    let next_after_unlink = storage.word(node, 16);
    storage.store(previous_after_unlink, 16, next_after_unlink);
    ScriptUpvalueRelease {
        owner,
        next,
        previous_after_unlink,
        next_after_unlink,
        shared_storage: true,
    }
}

fn script_hash_bucket_count(exponent: u8) -> u32 {
    if exponent & 0x20 == 0 {
        1u32.wrapping_shl(u32::from(exponent))
    } else {
        0
    }
}

#[repr(C)]
pub struct ScriptWeakTableState {
    bucket_cursor_or_mark: u64,
    array_cursor_or_mark: u64,
    tag_or_mark: u64,
    slot_or_exponent: u64,
    bucket_count: i32,
}

const SCRIPT_STRING_TAG: i32 = 4;
const SCRIPT_USERDATA_TAG: i32 = 7;
const SCRIPT_DEAD_KEY_TAG: u32 = 11;
const SCRIPT_MARK_MASK: u8 = 3;

impl ScriptWeakTableState {
    unsafe fn clear_array_values(&mut self, storage: &RecordStorage, table: u32, mut len: u32) {
        self.array_cursor_or_mark = u64::from(len.wrapping_mul(8));
        while len != 0 {
            let records = storage.word(table, 12);
            self.array_cursor_or_mark = self.array_cursor_or_mark.wrapping_sub(8);
            let slot_address = u64::from(records).wrapping_add(self.array_cursor_or_mark);
            let slot = slot_address as u32;
            self.slot_or_exponent = slot_address;
            let tag = storage.word(slot, 4) as i32;
            self.tag_or_mark = u64::from(tag as u32);
            if tag == SCRIPT_STRING_TAG {
                let string = storage.word(slot, 0);
                self.slot_or_exponent = u64::from(string);
                let mark = storage.byte(string, 5);
                self.tag_or_mark = u64::from(mark);
                self.bucket_cursor_or_mark = clear_weak_string_mark(storage, string, mark);
            } else if tag > SCRIPT_STRING_TAG {
                let value = storage.word(slot, 0);
                let mark = storage.byte(value, 5);
                self.bucket_cursor_or_mark = u64::from(mark);
                if is_expired_weak_value(tag, mark, &mut self.tag_or_mark) {
                    storage.store(slot, 4, 0);
                }
            }
            len -= 1;
        }
    }

    unsafe fn clear_bucket(&mut self, storage: &RecordStorage, entry_address: u64) {
        self.slot_or_exponent = entry_address;
        let entry = entry_address as u32;
        let value_tag = storage.word(entry, 4) as i32;
        self.tag_or_mark = u64::from(value_tag as u32);
        if value_tag == 0 {
            return;
        }

        let key_tag = storage.word(entry, 12) as i32;
        self.tag_or_mark = u64::from(key_tag as u32);
        let key_expired = if key_tag >= SCRIPT_STRING_TAG {
            let key = storage.word(entry, 8);
            let mark = storage.byte(key, 5);
            self.array_cursor_or_mark = u64::from(mark);
            if key_tag == SCRIPT_STRING_TAG {
                self.tag_or_mark = u64::from(key);
                self.array_cursor_or_mark = clear_weak_string_mark(storage, key, mark);
                false
            } else {
                self.tag_or_mark = u64::from(mark & SCRIPT_MARK_MASK);
                self.tag_or_mark != 0
            }
        } else {
            false
        };

        if !key_expired {
            let tag = storage.word(entry, 4) as i32;
            self.array_cursor_or_mark = u64::from(tag as u32);
            if tag < SCRIPT_STRING_TAG {
                return;
            }
            let value = storage.word(entry, 0);
            let mark = storage.byte(value, 5);
            self.tag_or_mark = u64::from(mark);
            if tag == SCRIPT_STRING_TAG {
                self.slot_or_exponent = u64::from(value);
                self.array_cursor_or_mark = clear_weak_string_mark(storage, value, mark);
                return;
            }
            if !is_expired_weak_value(tag, mark, &mut self.tag_or_mark) {
                return;
            }
        }

        let key_tag = storage.word(entry, 12) as i32;
        self.tag_or_mark = u64::from(key_tag as u32);
        storage.store(entry, 4, 0);
        if key_tag >= SCRIPT_STRING_TAG {
            storage.store(entry, 12, SCRIPT_DEAD_KEY_TAG);
        }
    }

    unsafe fn clear_hash_values(&mut self, storage: &RecordStorage, table: u32) {
        let exponent = storage.byte(table, 7);
        self.slot_or_exponent = u64::from(exponent);
        let count = script_hash_bucket_count(exponent);
        self.bucket_count = count as i32;
        if count == 0 {
            return;
        }
        self.bucket_cursor_or_mark = u64::from(count.wrapping_mul(20));
        for _ in 0..count {
            let records = storage.word(table, 16);
            self.bucket_cursor_or_mark = self.bucket_cursor_or_mark.wrapping_sub(20);
            self.clear_bucket(
                storage,
                u64::from(records).wrapping_add(self.bucket_cursor_or_mark),
            );
        }
    }
}

unsafe fn clear_weak_string_mark(storage: &RecordStorage, address: u32, mark: u8) -> u64 {
    let unmarked = mark & !SCRIPT_MARK_MASK;
    storage.field(address, 5).write_volatile(unmarked);
    u64::from(unmarked)
}

fn is_expired_weak_value(tag: i32, mark: u8, tag_or_mark: &mut u64) -> bool {
    if mark & SCRIPT_MARK_MASK != 0 {
        return true;
    }
    if tag == SCRIPT_USERDATA_TAG {
        *tag_or_mark = u64::from(mark & 8);
        return *tag_or_mark != 0;
    }
    false
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_weak_script_tables(
    base: *mut u8,
    mut table: u32,
    state: &mut ScriptWeakTableState,
) {
    let storage = RecordStorage(base);
    while table != 0 {
        let mark = storage.byte(table, 5);
        let array_len = storage.word(table, 28);
        state.tag_or_mark = u64::from(mark & 0x10);
        if mark & 0x10 != 0 && array_len != 0 {
            state.clear_array_values(&storage, table, array_len);
        }
        state.clear_hash_values(&storage, table);
        table = storage.word(table, 24);
    }
}

#[repr(C)]
pub struct ScriptSweepState {
    global: u32,
    first: u32,
    color: u32,
    mask: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_sweep_start(
    base: *mut u8,
    state: u32,
    link: u32,
) -> ScriptSweepState {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    let first = storage.word(link, 0);
    let color = u32::from(storage.byte(global, 20));
    ScriptSweepState {
        global,
        first,
        color,
        mask: color ^ 3,
    }
}

#[repr(C)]
pub struct ScriptSweepChildren {
    child_link: u64,
    kind: u32,
    recursive: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_sweep_children(
    base: *mut u8,
    node: u32,
) -> ScriptSweepChildren {
    let kind = u32::from(RecordStorage(base).byte(node, 4));
    ScriptSweepChildren {
        child_link: u64::from(node) + 84,
        kind,
        recursive: kind == 8,
    }
}

#[repr(C)]
pub struct ScriptSweepMark {
    previous: u32,
    matched: u32,
    recolored: u32,
    scratch: u64,
    retained: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_sweep_mark(
    base: *mut u8,
    node: u32,
    global: u32,
    mask: u32,
) -> ScriptSweepMark {
    let storage = RecordStorage(base);
    let previous = u32::from(storage.byte(node, 5));
    let recolored = previous ^ 3;
    let matched = recolored & mask;
    if matched == 0 {
        return ScriptSweepMark {
            previous,
            matched,
            recolored,
            scratch: 0,
            retained: false,
        };
    }
    let recolored = (previous & 0xf8) | (u32::from(storage.byte(global, 20)) & 7);
    let scratch = (u64::from(recolored) << 32) | u64::from(recolored & !4);
    storage.field(node, 5).write_volatile(scratch as u8);
    ScriptSweepMark {
        previous,
        matched,
        recolored,
        scratch,
        retained: true,
    }
}

#[repr(C)]
pub struct ScriptSweepUnlink {
    next: u32,
    watched: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_sweep_unlink(
    base: *mut u8,
    global: u32,
    previous: u32,
    node: u32,
) -> ScriptSweepUnlink {
    let storage = RecordStorage(base);
    let mut next = storage.word(node, 0);
    storage.store(previous, 0, next);
    let watched = storage.word(global, 28);
    if node == watched {
        next = storage.word(node, 0);
        storage.store(global, 28, next);
    }
    ScriptSweepUnlink { next, watched }
}

#[repr(C)]
pub struct ResetLinks {
    previous: u32,
    next: u32,
    pub(crate) root: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reset_tree(base: *mut u8, tree: u32) -> ResetLinks {
    let storage = RecordStorage(base);
    let previous = storage.word(tree, 4);
    storage.store(previous, 4, previous);
    let next = storage.word(tree, 4);
    storage.store(tree, 8, 0);
    storage.store(next, 0, next);
    let root = storage.word(tree, 4);
    storage.store(root, 8, root);
    ResetLinks {
        previous,
        next,
        root,
    }
}

#[repr(C)]
pub struct GlyphInterpolation {
    pub(crate) position: f32,
    span_wide: f64,
    elapsed_wide: f64,
    span: f64,
    elapsed: f64,
    delta: f64,
    progress: f64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_glyph_interpolate(
    from: f32,
    to: f32,
    span: u32,
    elapsed: u32,
) -> GlyphInterpolation {
    let span_wide = f64::from(span);
    let elapsed_wide = f64::from(elapsed);
    let span = span_wide as f32;
    let elapsed = elapsed_wide as f32;
    let delta = (f64::from(to) - f64::from(from)) as f32;
    let progress = (f64::from(elapsed) / f64::from(span)) as f32;
    let position = f64::from(progress).mul_add(f64::from(delta), f64::from(from)) as f32;
    GlyphInterpolation {
        position,
        span_wide,
        elapsed_wide,
        span: f64::from(span),
        elapsed: f64::from(elapsed),
        delta: f64::from(delta),
        progress: f64::from(progress),
    }
}

#[repr(C)]
pub struct WidgetCallback {
    receiver: u32,
    owner: u32,
    table: u32,
    target: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_callback(
    base: *mut u8,
    object: u32,
    link: u32,
    nested: bool,
    slot: u32,
) -> WidgetCallback {
    let storage = RecordStorage(base);
    let owner = storage.word(object, link);
    let receiver = if nested {
        storage.word(owner, 0)
    } else {
        owner
    };
    let mut callback = fable2_ui_widget_method(base, receiver, slot);
    callback.owner = owner;
    callback
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_method(
    base: *mut u8,
    receiver: u32,
    slot: u32,
) -> WidgetCallback {
    if receiver == 0 {
        return WidgetCallback {
            receiver,
            owner: receiver,
            table: 0,
            target: 0,
        };
    }
    let storage = RecordStorage(base);
    let table = storage.word(receiver, 0);
    WidgetCallback {
        receiver,
        owner: receiver,
        table,
        target: storage.word(table, slot),
    }
}

#[repr(C)]
pub struct TextFrameResult {
    elapsed: u64,
    completed: u64,
    timeout: bool,
    more: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_batch_size(bytes: u32, item_size: u32) -> u32 {
    bytes.checked_div(item_size).unwrap_or(0)
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_frame_step(
    start: u64,
    now: u64,
    budget: u32,
    completed: u64,
    total: u32,
) -> TextFrameResult {
    let elapsed = now.wrapping_sub(start);
    let timeout = elapsed as u32 > budget;
    let completed = completed.wrapping_add(u64::from(!timeout));
    TextFrameResult {
        elapsed,
        completed,
        timeout,
        more: !timeout && (completed as i32) < total as i32,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_bind_method_record(
    base: *mut u8,
    storage: u32,
    descriptor: u32,
    receiver: u32,
    second_argument: u32,
    binary: bool,
) {
    let records = RecordStorage(base);
    crate::ui_methods::write_method_descriptor(records, storage, descriptor);
    let arguments = [receiver, second_argument];
    let count = if binary { 2 } else { 1 };
    crate::ui_methods::write_method_arguments(records, storage, &arguments[..count]);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_erase_tree_branch(
    base: *mut u8,
    mut node: u64,
    nil_flag: u32,
    opaque: *mut c_void,
    compare_nil: unsafe extern "C" fn(*mut c_void, u64, u8),
    erase_right: unsafe extern "C" fn(*mut c_void, u32) -> bool,
    release_node: unsafe extern "C" fn(*mut c_void, u64, u32) -> bool,
) {
    let storage = RecordStorage(base);
    loop {
        let flag = storage.byte(node as u32, nil_flag);
        compare_nil(opaque, node, flag);
        if flag != 0 {
            return;
        }

        let right = storage.word(node as u32, 8);
        if !erase_right(opaque, right) {
            return;
        }
        let left = storage.word(node as u32, 0);
        if !release_node(opaque, node, left) {
            return;
        }
        node = u64::from(left);
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_descriptor_size(words: u32) -> u32 {
    words.wrapping_add(5).wrapping_mul(4)
}

#[repr(C)]
pub struct ScriptDescriptorNode {
    global: u32,
    old_head: u32,
    flags: u32,
    color: u32,
    cursor: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_create_script_descriptor(
    base: *mut u8,
    state: u32,
    node: u64,
    size: u32,
    words: u32,
    descriptor: u32,
) -> ScriptDescriptorNode {
    let storage = RecordStorage(base);
    let global = storage.word(state, 16);
    let old_head = storage.word(global, 28);
    storage.store(node as u32, 0, old_head);
    let flags = u32::from(storage.byte(global, 20));
    let color = flags & 3;
    storage.store(global, 28, node as u32);
    storage.field(node as u32, 5).write_volatile(color as u8);
    storage.field(node as u32, 4).write_volatile(6);
    storage.field(node as u32, 6).write_volatile(0);
    storage.store(node as u32, 12, descriptor);
    storage.field(node as u32, 7).write_volatile(words as u8);
    let mut cursor = node.wrapping_add(u64::from(size));
    for _ in 0..words {
        cursor = cursor.wrapping_sub(4);
        storage.store(cursor as u32, 0, 0);
    }
    ScriptDescriptorNode {
        global,
        old_head,
        flags,
        color,
        cursor,
    }
}

#[repr(C)]
pub struct ScriptDescriptorLink {
    link: u64,
    collector: u32,
    node: u32,
    key: u32,
    compare_left: u32,
    compare_right: u32,
    found: bool,
    tested_key: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_script_descriptor_link(
    base: *mut u8,
    state: u64,
    requested: u32,
) -> ScriptDescriptorLink {
    let storage = RecordStorage(base);
    let mut link = state.wrapping_add(84);
    let collector = storage.word(state as u32, 16);
    let mut node = storage.word(link as u32, 0);
    let mut tested_key = false;
    while node != 0 {
        let key = storage.word(node, 8);
        tested_key = true;
        if key <= requested {
            return ScriptDescriptorLink {
                link,
                collector,
                node,
                key,
                compare_left: key,
                compare_right: requested,
                found: key == requested,
                tested_key,
            };
        }
        link = u64::from(node);
        node = storage.word(node, 0);
    }
    ScriptDescriptorLink {
        link,
        collector,
        node: if tested_key { link as u32 } else { 0 },
        key: 0,
        compare_left: 0,
        compare_right: 0,
        found: false,
        tested_key,
    }
}

#[repr(C)]
pub struct ScriptDescriptorRecolor {
    current: u32,
    original_flags: u32,
    flags: u32,
    changed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_recolor_script_descriptor(
    base: *mut u8,
    collector: u32,
    node: u32,
) -> ScriptDescriptorRecolor {
    let storage = RecordStorage(base);
    let current = u32::from(storage.byte(collector, 20));
    let original_flags = u32::from(storage.byte(node, 5));
    let flags = original_flags & !current;
    let changed = flags & 3 != 0;
    if changed {
        storage
            .field(node, 5)
            .write_volatile((original_flags ^ 3) as u8);
    }
    ScriptDescriptorRecolor {
        current,
        original_flags,
        flags,
        changed,
    }
}

#[repr(C)]
pub struct InstalledScriptDescriptor {
    anchor: u64,
    flags: u32,
    head: u32,
    tail: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_insert_script_descriptor(
    base: *mut u8,
    collector: u32,
    link: u32,
    node: u32,
    key: u32,
) -> InstalledScriptDescriptor {
    let storage = RecordStorage(base);
    let anchor = u64::from(collector) + 104;
    storage.field(node, 4).write_volatile(10);
    let flags = u32::from(storage.byte(collector, 20));
    storage.field(node, 5).write_volatile((flags & 3) as u8);
    storage.store(node, 8, key);
    let head = storage.word(link, 0);
    storage.store(node, 0, head);
    storage.store(link, 0, node);
    storage.store(node, 12, anchor as u32);
    let tail = storage.word(collector, 120);
    storage.store(node, 16, tail);
    storage.store(tail, 12, node);
    storage.store(collector, 120, node);
    InstalledScriptDescriptor {
        anchor,
        flags,
        head,
        tail,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_handle_collection(owner: u64, offset: u32) -> u64 {
    owner.wrapping_add(u64::from(offset))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_handle_collection_owner(
    base: *mut u8,
    owner: u32,
    vtable: u32,
) {
    let storage = RecordStorage(base);
    storage.store(owner, 4, 0);
    storage.store_half(owner, 8, 0);
    storage.store_half(owner, 10, 0);
    storage.store(owner, 0, vtable);
    storage.store(owner, 12, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_handle_collection_header(
    base: *mut u8,
    allocation: u64,
) -> u64 {
    let storage = RecordStorage(base);
    storage.store(allocation as u32, 0, 0x1337_f1d0);
    storage.store(allocation as u32, 4, 28);
    allocation.wrapping_add(16)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_handle_collection_child(
    base: *mut u8,
    owner: u32,
    child: u32,
    live_flag: u32,
) {
    let storage = RecordStorage(base);
    storage.store(owner, 12, child);
    if live_flag != 0 {
        storage.field(owner, live_flag).write_volatile(1);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_serialized_collection(
    base: *mut u8,
    descriptor: u32,
    scale: u32,
) {
    let storage = RecordStorage(base);
    storage.store(descriptor, 44, scale);
    storage.store(descriptor, 32, 0);
    storage.store(descriptor, 36, 0);
    storage.store(descriptor, 40, 0);
}
