//! Gameface array and hash table layout.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::{
    copy_value, fable2_ui_script_integer, object_barrier, ScriptInteger, ScriptOwner, ScriptValue,
    ScriptWriteBarrier,
};

use std::ffi::c_void;

#[repr(C)]
pub struct PackedRecordClear {
    last: u64,
    span: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_clear_packed_records(
    base: *mut u8,
    owner: u32,
    field: u32,
    count: i32,
    stride: u32,
    member: u32,
) -> PackedRecordClear {
    let storage = RecordStorage(base);
    let pointer = storage.word(owner, field);
    let mut last = u64::from(pointer);
    let mut span = 0u64;
    for _ in 0..count {
        last = u64::from(pointer) + span;
        storage.store(last as u32, member, 0);
        span += u64::from(stride);
    }
    PackedRecordClear { last, span }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_record_loop(
    opaque: *mut c_void,
    count: i32,
    stride: u32,
    read: unsafe extern "C" fn(*mut c_void, u64, u64) -> bool,
) {
    for index in 0..count {
        let offset = u64::from(index as u32) * u64::from(stride);
        if !read(opaque, index as u64, offset) {
            break;
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_update_packed_allocation(
    base: *mut u8,
    global: u32,
    bytes: u64,
) -> u64 {
    let storage = RecordStorage(base);
    let occupied = u64::from(storage.word(global, 68)) + bytes;
    storage.store(global, 68, occupied as u32);
    occupied
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_prototype_source(
    base: *mut u8,
    prototype: u32,
    source: u32,
    parent: u32,
) {
    RecordStorage(base).store(prototype, 32, if source == 0 { parent } else { source });
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_prototype_value(
    base: *mut u8,
    prototype: u32,
    field: u32,
    value: u32,
    byte: bool,
) {
    let storage = RecordStorage(base);
    if byte {
        storage.field(prototype, field).write_volatile(value as u8);
    } else {
        storage.store(prototype, field, value);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_visit_parser_parameters(
    opaque: *mut c_void,
    read: unsafe extern "C" fn(*mut c_void, u64) -> bool,
) {
    let mut parameter = 0u64;
    while read(opaque, parameter) {
        parameter += 1;
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_visit_parser_operands(
    base: *mut u8,
    parser: u32,
    opaque: *mut c_void,
    read: unsafe extern "C" fn(*mut c_void, u64) -> bool,
) {
    let storage = RecordStorage(base);
    let mut operands = 1u64;
    while storage.word(parser, 12) == u32::from(b',') && read(opaque, operands) {
        operands += 1;
    }
}

#[repr(C)]
pub struct ScriptParameterExtent {
    vararg: u32,
    active: u32,
    parameters: u64,
    function: u32,
    maximum: u32,
    required: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parameter_extent(
    base: *mut u8,
    compiler: u32,
    prototype: u32,
) -> ScriptParameterExtent {
    let storage = RecordStorage(base);
    let vararg = u32::from(storage.byte(prototype, 74));
    let active = u32::from(storage.byte(compiler, 50));
    let parameters = u64::from(active).wrapping_sub(u64::from(vararg & 1));
    storage
        .field(prototype, 73)
        .write_volatile(parameters as u8);
    let function = storage.word(compiler, 0);
    ScriptParameterExtent {
        vararg,
        active,
        parameters,
        function,
        maximum: u32::from(storage.byte(function, 75)),
        required: u64::from(storage.word(compiler, 36)) + u64::from(active),
    }
}

#[repr(C)]
pub struct ScriptReceiverLocal {
    compiler: u32,
    incremented: u64,
    locals: u32,
    table: u32,
    slot: u32,
    index: u32,
    offset: u32,
    target: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_add_receiver_local(
    base: *mut u8,
    parser: u32,
) -> ScriptReceiverLocal {
    let storage = RecordStorage(base);
    let compiler = storage.word(parser, 28);
    let incremented = u64::from(storage.byte(compiler, 50)) + 1;
    let active = incremented as u8;
    storage.field(compiler, 50).write_volatile(active);
    let locals = storage.word(compiler, 24);
    let table = storage.word(storage.word(compiler, 0), 24);
    let slot = u32::from(active) + 85;
    let index = u32::from(u16::from_be_bytes([
        storage.byte(compiler, slot * 2),
        storage.byte(compiler, slot * 2 + 1),
    ]));
    let offset = index * 12;
    let target = u64::from(table) + u64::from(offset);
    storage.store(target as u32, 4, locals);
    ScriptReceiverLocal {
        compiler,
        incremented,
        locals,
        table,
        slot,
        index,
        offset,
        target,
    }
}

#[repr(C)]
pub struct ScriptCallInstruction {
    arguments: u64,
    base_register: u32,
    argument_field: u32,
    instruction: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_call_instruction(
    function: u64,
    registers: u64,
    has_open_arguments: bool,
) -> ScriptCallInstruction {
    let arguments = if has_open_arguments {
        0
    } else {
        registers.wrapping_sub(function)
    };
    let base_register = (function as u32) << 6;
    let argument_field = (arguments as u32) << 23;
    ScriptCallInstruction {
        arguments,
        base_register,
        argument_field,
        instruction: base_register | argument_field | 32796,
    }
}

#[repr(C)]
pub struct ScriptCallResult {
    function: u32,
    next_instruction: u32,
    displacement: u32,
    line_slot: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_call_instruction(
    base: *mut u8,
    compiler: u32,
    result: u32,
    instruction: u32,
    function_register: u32,
    line: u32,
) -> ScriptCallResult {
    let storage = RecordStorage(base);
    storage.store(result, 4, instruction);
    storage.store(result, 12, u32::MAX);
    storage.store(result, 16, u32::MAX);
    storage.store(result, 0, 13);
    let function = storage.word(compiler, 0);
    let next_instruction = storage.word(compiler, 24);
    let displacement = next_instruction.wrapping_mul(4);
    let line_slot = u64::from(displacement) + u64::from(storage.word(function, 20));
    storage.store((line_slot as u32).wrapping_sub(4), 0, line);
    storage.store(compiler, 36, function_register.wrapping_add(1));
    ScriptCallResult {
        function,
        next_instruction,
        displacement,
        line_slot,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_unary_operator(token: u32) -> u32 {
    match token {
        45 => 0,
        270 => 1,
        35 => 2,
        _ => 3,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_expression_literal(
    base: *mut u8,
    record: u32,
    kind: u32,
    word: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 0, kind);
    storage.store(record, 4, word);
    storage.store(record, 12, u32::MAX);
    storage.store(record, 16, u32::MAX);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parse_binary_operators(
    base: *mut u8,
    pairs: u32,
    threshold: u32,
    mut operator: u64,
    opaque: *mut c_void,
    read: unsafe extern "C" fn(*mut c_void, u32) -> u64,
) -> u64 {
    let storage = RecordStorage(base);
    while operator as u32 != 15 {
        let offset = (operator as u32).wrapping_mul(2);
        let left = u32::from(storage.byte(pairs, offset));
        if left <= threshold {
            break;
        }
        operator = read(
            opaque,
            u32::from(storage.byte(pairs, offset.wrapping_add(1))),
        );
    }
    operator
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_leave_expression(base: *mut u8, owner: u32) -> u32 {
    let storage = RecordStorage(base);
    let depth = u16::from_be_bytes([storage.byte(owner, 52), storage.byte(owner, 53)]);
    let [high, low] = depth.wrapping_sub(1).to_be_bytes();
    storage.field(owner, 52).write_volatile(high);
    storage.field(owner, 53).write_volatile(low);
    u32::from(depth)
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_primary_kind(token: u32) -> u32 {
    match token {
        269 => 1,
        275 => 2,
        263 => 3,
        123 => 4,
        284 => 5,
        286 => 6,
        279 => 7,
        265 => 8,
        _ => 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_mark_vararg_used(base: *mut u8, function: u32) -> u32 {
    let storage = RecordStorage(base);
    let flags = storage.byte(function, 74);
    storage.field(function, 74).write_volatile(flags & !4);
    u32::from(flags)
}

#[repr(u32)]
pub enum ScriptExpressionSuffix {
    End,
    Call,
    Field,
    Index,
    Method,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parse_suffixes(
    base: *mut u8,
    parser: u32,
    opaque: *mut c_void,
    read: unsafe extern "C" fn(*mut c_void, u32, ScriptExpressionSuffix) -> bool,
) -> bool {
    let storage = RecordStorage(base);
    loop {
        let token = storage.word(parser, 12);
        let offset = token.wrapping_sub(40);
        if offset > 246 {
            return true;
        }
        let suffix = match token {
            40 | 123 | 286 => ScriptExpressionSuffix::Call,
            46 => ScriptExpressionSuffix::Field,
            91 => ScriptExpressionSuffix::Index,
            58 => ScriptExpressionSuffix::Method,
            _ => ScriptExpressionSuffix::End,
        };
        let end = matches!(suffix, ScriptExpressionSuffix::End);
        if !read(opaque, offset, suffix) {
            return false;
        }
        if end {
            return true;
        }
    }
}

const BYTE_ORDER_FIELD: u32 = 16;
const READ_STATUS: u32 = 12;

#[repr(C)]
pub struct PackedReadOrder {
    index: u64,
    order: u32,
    jump: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_read_span(count: i32, width: i32) -> i64 {
    i64::from(count) * i64::from(width)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_read_order(
    base: *mut u8,
    reader: u32,
    width: u64,
    switch_table: u32,
) -> PackedReadOrder {
    let storage = RecordStorage(base);
    let order = storage.word(reader, BYTE_ORDER_FIELD);
    let index = width.wrapping_sub(1);
    let jump = if order != 0 && index as u32 <= 7 {
        storage.word(switch_table, (index as u32) * 4)
    } else {
        0
    };
    PackedReadOrder { index, order, jump }
}

#[repr(C)]
pub struct PackedReadSwap {
    cursor: u64,
    last: [u8; 8],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_reverse_elements(
    base: *mut u8,
    mut cursor: u64,
    count: u32,
    width: u32,
) -> PackedReadSwap {
    let storage = RecordStorage(base);
    let mut last = [0; 8];
    for _ in 0..count {
        for index in 0..width {
            last[index as usize] = storage.byte(cursor as u32, index);
        }
        for index in 0..width {
            storage
                .field(cursor as u32, index)
                .write_volatile(last[(width - index - 1) as usize]);
        }
        cursor = cursor.wrapping_add(u64::from(width));
    }
    PackedReadSwap {
        cursor: cursor.wrapping_add(u64::from(width != 2)),
        last,
    }
}

#[repr(C)]
pub struct PackedReadError {
    owner: u32,
    status: u32,
    message: u64,
    detail: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_error(
    base: *mut u8,
    reader: u32,
    detail_offset: u32,
) -> PackedReadError {
    let storage = RecordStorage(base);
    let status = storage.word(reader, READ_STATUS);
    let owner = storage.word(reader, 0);
    let strings = -2_112_946_176_i64 as u64;
    PackedReadError {
        owner,
        status,
        message: strings + 14016,
        detail: strings + u64::from(detail_offset),
    }
}

#[repr(C)]
pub struct PackedReadCount {
    count: u32,
    remaining: u64,
    owner: u32,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_count(
    base: *mut u8,
    reader: u32,
    count: u32,
) -> PackedReadCount {
    let storage = RecordStorage(base);
    PackedReadCount {
        count,
        remaining: u64::from(count).wrapping_sub(1),
        owner: storage.word(reader, 0),
        limit: storage.word(reader, 8),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_expected(base: *mut u8, state: u32) -> u32 {
    RecordStorage(base).word(state, 12)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_log(base: *mut u8, state: u32) -> u32 {
    RecordStorage(base).word(state, 32)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prepare_tagged_record(
    base: *mut u8,
    parser: u32,
    scratch: u32,
    payload: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.store(scratch, 0, payload);
    let table = storage.word(parser, 28);
    storage.store(scratch, 4, STRING);
    table
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_tagged_record(
    base: *mut u8,
    record: u32,
    result: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 4, result);
    storage.store(record, 12, u32::MAX);
    storage.store(record, 16, u32::MAX);
    storage.store(record, 0, STRING);
}

#[repr(C)]
pub struct ScriptParserLocation {
    owner: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_location(
    base: *mut u8,
    parser: u32,
    offset: u64,
) -> ScriptParserLocation {
    let storage = RecordStorage(base);
    let owner = storage.word(parser, 28);
    let next = offset
        .wrapping_add(u64::from(storage.byte(owner, 50)))
        .wrapping_add(1);
    ScriptParserLocation { owner, next }
}

#[repr(C)]
pub struct ScriptLocationRecord {
    position: u64,
    offset: u64,
    displacement: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_location_record(
    base: *mut u8,
    owner: u32,
    index: u64,
    value: u16,
) -> ScriptLocationRecord {
    let storage = RecordStorage(base);
    let position = index.wrapping_add(u64::from(storage.byte(owner, 50)));
    let offset = position.wrapping_add(86);
    let displacement = (offset as u32).wrapping_mul(2);
    let [high, low] = value.to_be_bytes();
    storage.field(owner, displacement).write_volatile(high);
    storage
        .field(owner, displacement.wrapping_add(1))
        .write_volatile(low);
    ScriptLocationRecord {
        position,
        offset,
        displacement,
    }
}

#[repr(C)]
pub struct ScriptPackedReservation {
    minimum: u64,
    successor: u64,
    capacity: u32,
    pointer: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_reservation(
    base: *mut u8,
    record: u32,
    requested: u64,
) -> ScriptPackedReservation {
    let storage = RecordStorage(base);
    let capacity = storage.word(record, 8);
    let requested_count = requested as u32;
    let minimum = if requested_count < 32 { 32 } else { requested };
    let successor = minimum.wrapping_add(1);
    let pointer = if requested_count > capacity && successor as u32 <= u32::MAX - 2 {
        storage.word(record, 0)
    } else {
        0
    };
    ScriptPackedReservation {
        minimum,
        successor,
        capacity,
        pointer,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_reservation(
    base: *mut u8,
    record: u32,
    pointer: u32,
    capacity: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 0, pointer);
    storage.store(record, 8, capacity);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_reservation_pointer(base: *mut u8, record: u32) -> u32 {
    RecordStorage(base).word(record, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_precedence(base: *mut u8, state: u32) -> u32 {
    RecordStorage(base).word(state, 4)
}

#[repr(C)]
pub struct ScriptPackedHeader {
    source: u64,
    indicator: i64,
    prefix: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_header(
    base: *mut u8,
    parser: u32,
    scratch: u32,
    subject: u32,
    argument: u32,
    input: u64,
) -> ScriptPackedHeader {
    let storage = RecordStorage(base);
    let indicator = storage.byte(input as u32, 0) as i8 as i64;
    let (source, prefix) = match indicator {
        64 | 61 => (input.wrapping_add(1), 1),
        27 => ((-2_112_946_176_i64 + 14140) as u64, 2),
        _ => (input, 0),
    };
    storage.store(scratch, 12, source as u32);
    storage.store(scratch, 0, parser);
    storage.store(scratch, 4, subject);
    storage.store(scratch, 8, argument);
    ScriptPackedHeader {
        source,
        indicator,
        prefix,
    }
}

#[repr(C)]
pub struct ScriptPackedStream {
    available: u32,
    cursor: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_packed_stream(base: *mut u8, reader: u32) -> u32 {
    RecordStorage(base).word(reader, 4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stream_available(base: *mut u8, stream: u32) -> u32 {
    RecordStorage(base).word(stream, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stream_rewind(
    base: *mut u8,
    stream: u32,
) -> ScriptPackedStream {
    let storage = RecordStorage(base);
    let available = storage.word(stream, 0);
    let cursor = storage.word(stream, 4);
    storage.store(stream, 0, available.wrapping_add(1));
    storage.store(stream, 4, cursor.wrapping_sub(1));
    ScriptPackedStream { available, cursor }
}

#[repr(C)]
pub struct ScriptStreamChunk {
    source: u32,
    first: u32,
    available: u32,
    bytes: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stream_chunk(
    base: *mut u8,
    stream: u32,
    requested: u64,
) -> ScriptStreamChunk {
    let storage = RecordStorage(base);
    let source = storage.word(stream, 4);
    let first = u32::from(storage.byte(source, 0));
    let available = storage.word(stream, 0);
    let bytes = if requested as u32 <= available {
        requested
    } else {
        u64::from(available)
    };
    ScriptStreamChunk {
        source,
        first,
        available,
        bytes,
    }
}

#[repr(C)]
pub struct ScriptStreamAdvance {
    remaining: u64,
    destination: u64,
    cursor: u64,
    left: u64,
    available: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stream_advance(
    base: *mut u8,
    stream: u32,
    destination: u64,
    requested: u64,
    bytes: u64,
) -> ScriptStreamAdvance {
    let storage = RecordStorage(base);
    let cursor = u64::from(storage.word(stream, 4)).wrapping_add(bytes);
    let available = storage.word(stream, 0);
    let left = u64::from(available).wrapping_sub(bytes);
    storage.store(stream, 4, cursor as u32);
    storage.store(stream, 0, left as u32);
    let remaining = requested.wrapping_sub(bytes);
    let destination = destination.wrapping_add(bytes);
    ScriptStreamAdvance {
        remaining,
        destination,
        cursor,
        left,
        available,
    }
}

const SCRIPT_HEADER_LENGTH: u64 = 12;
const HEADER_BYTE_ORDER: u32 = 6;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_expected_header(
    base: *mut u8,
    output: u32,
    magic_address: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.field(output, 7).write_volatile(4);
    storage.field(output, 5).write_volatile(0);
    let magic = storage.word(magic_address, 0);
    storage.field(output, 4).write_volatile(81);
    storage.field(output, 6).write_volatile(0);
    storage.field(output, 8).write_volatile(4);
    storage.field(output, 9).write_volatile(4);
    storage.store(output, 0, magic);
    storage.field(output, 10).write_volatile(4);
    storage.field(output, 11).write_volatile(0);
    magic
}

#[repr(C)]
pub struct ScriptHeaderCheck {
    expected: u64,
    input: u64,
    difference: i32,
    last_input: u32,
    marker: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_check_header(
    base: *mut u8,
    reader: u32,
    expected: u64,
    input: u64,
) -> ScriptHeaderCheck {
    let storage = RecordStorage(base);
    let marker = u32::from(storage.byte(input as u32, HEADER_BYTE_ORDER));
    storage
        .field(input as u32, HEADER_BYTE_ORDER)
        .write_volatile(0);
    storage.store(reader, BYTE_ORDER_FIELD, u32::from(marker != 0));
    let mut last_input = 0;
    for offset in 0..SCRIPT_HEADER_LENGTH {
        let left = storage.byte(expected as u32, offset as u32);
        let right = storage.byte(input as u32, offset as u32);
        last_input = u32::from(right);
        if left != right {
            return ScriptHeaderCheck {
                expected: expected.wrapping_add(offset),
                input: input.wrapping_add(offset),
                difference: i32::from(left) - i32::from(right),
                last_input,
                marker,
            };
        }
    }
    ScriptHeaderCheck {
        expected: expected.wrapping_add(SCRIPT_HEADER_LENGTH),
        input: input.wrapping_add(SCRIPT_HEADER_LENGTH),
        difference: 0,
        last_input,
        marker,
    }
}

#[repr(C)]
pub struct ScriptStreamCallback {
    context: u32,
    user_data: u32,
    function: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stream_callback(
    base: *mut u8,
    stream: u32,
) -> ScriptStreamCallback {
    let storage = RecordStorage(base);
    ScriptStreamCallback {
        context: storage.word(stream, 16),
        user_data: storage.word(stream, 12),
        function: storage.word(stream, 8),
    }
}

#[repr(C)]
pub struct ScriptStreamRefill {
    remaining: u64,
    cursor: u64,
    byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_accept_refill(
    base: *mut u8,
    stream: u32,
    supplied: u64,
    count: u32,
) -> ScriptStreamRefill {
    let storage = RecordStorage(base);
    let remaining = u64::from(count).wrapping_sub(1);
    storage.store(stream, 4, supplied as u32);
    let cursor = supplied.wrapping_add(1);
    storage.store(stream, 0, remaining as u32);
    let byte = u32::from(storage.byte(supplied as u32, 0));
    storage.store(stream, 4, cursor as u32);
    ScriptStreamRefill {
        remaining,
        cursor,
        byte,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_state(base: *mut u8, parser: u32) -> u32 {
    RecordStorage(base).word(parser, 28)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_value(base: *mut u8, parser: u32) -> u32 {
    RecordStorage(base).word(parser, 16)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_branch_value(
    base: *mut u8,
    scratch: u32,
    value: u32,
) {
    let storage = RecordStorage(base);
    storage.store(scratch, 0, value);
    storage.store(scratch, 4, STRING);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_branch_result(
    base: *mut u8,
    record: u32,
    value: u32,
) {
    RecordStorage(base).store(record, 4, value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_instruction_result(
    base: *mut u8,
    record: u32,
    value: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 8, value);
    storage.store(record, 0, 9);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_count(base: *mut u8, record: u32) -> u32 {
    RecordStorage(base).word(record, 28)
}

#[repr(C)]
pub struct ScriptParserCounts {
    count: u64,
    auxiliary: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_increment_parser_counts(
    base: *mut u8,
    record: u32,
    count: u64,
) -> ScriptParserCounts {
    let storage = RecordStorage(base);
    let auxiliary = u64::from(storage.word(record, 32)).wrapping_add(1);
    let count = count.wrapping_add(1);
    storage.store(record, 28, count as u32);
    storage.store(record, 32, auxiliary as u32);
    ScriptParserCounts { count, auxiliary }
}

#[repr(C)]
pub struct ScriptParserDepth {
    owner: u32,
    next: u32,
    active: u32,
    depth: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_increment_parser_depth(
    base: *mut u8,
    parser: u32,
) -> ScriptParserDepth {
    let storage = RecordStorage(base);
    let read_depth = |owner| u16::from_be_bytes([storage.byte(owner, 52), storage.byte(owner, 53)]);
    let owner = storage.word(parser, 32);
    let next = u32::from(read_depth(owner)) + 1;
    let [high, low] = (next as u16).to_be_bytes();
    storage.field(owner, 52).write_volatile(high);
    storage.field(owner, 53).write_volatile(low);
    let active = storage.word(parser, 32);
    let depth = u32::from(read_depth(active));
    ScriptParserDepth {
        owner,
        next,
        active,
        depth,
    }
}

#[repr(C)]
pub struct ScriptParserOperands {
    left: u32,
    right: u32,
    state: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_operands(
    base: *mut u8,
    parser: u32,
    record: u32,
) -> ScriptParserOperands {
    let storage = RecordStorage(base);
    ScriptParserOperands {
        left: storage.word(record, 12),
        right: storage.word(record, 16),
        state: storage.word(parser, 28),
    }
}

const EMPTY_LOOK_AHEAD: u32 = 287;

#[repr(C)]
pub struct ScriptParserShift {
    position: u32,
    token: u32,
    payload: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_shift_parser_token(
    base: *mut u8,
    parser: u32,
) -> ScriptParserShift {
    let storage = RecordStorage(base);
    let position = storage.word(parser, 4);
    let token = storage.word(parser, 20);
    storage.store(parser, 8, position);
    let payload = if token == EMPTY_LOOK_AHEAD {
        0
    } else {
        let payload = storage.word(parser, 24);
        storage.store(parser, 12, token);
        storage.store(parser, 20, EMPTY_LOOK_AHEAD);
        storage.store(parser, 16, payload);
        payload
    };
    ScriptParserShift {
        position,
        token,
        payload,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_parser_token(
    base: *mut u8,
    parser: u32,
    token: u32,
) {
    RecordStorage(base).store(parser, 12, token);
}

#[repr(C)]
pub struct ScriptScopeExit {
    block: u32,
    compiler: u32,
    count: u32,
    limit: u32,
    restored: u32,
    location: u32,
    argument: u64,
    displacement: u64,
    index: u64,
    entry: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_exit_parser_scope(
    base: *mut u8,
    parser: u32,
) -> ScriptScopeExit {
    let storage = RecordStorage(base);
    let block = storage.word(parser, 20);
    let context = storage.word(parser, 12);
    let next = storage.word(block, 0);
    storage.store(parser, 20, next);
    let compiler = storage.word(context, 28);
    let limit = u32::from(storage.byte(block, 8));
    let mut count = u32::from(storage.byte(compiler, 50));
    let initial_count = count;
    let mut result = ScriptScopeExit {
        block,
        compiler,
        count,
        limit,
        restored: initial_count,
        location: 0,
        argument: 0,
        displacement: 0,
        index: 0,
        entry: u64::from(next),
    };
    while count > limit {
        let slot = storage.byte(compiler, 50).wrapping_sub(1);
        let object = storage.word(compiler, 0);
        let location = storage.word(compiler, 24);
        storage.field(compiler, 50).write_volatile(slot);
        let argument = u64::from(slot) + 86;
        let displacement = argument * 2;
        let start = storage.word(object, 24);
        let offset = displacement as u32;
        let index = u16::from_be_bytes([
            storage.byte(compiler, offset),
            storage.byte(compiler, offset.wrapping_add(1)),
        ]);
        let index = u64::from(index);
        let position = index * 3;
        let entry = u64::from(start) + position * 4;
        storage.store(entry as u32, 8, location);
        count = u32::from(storage.byte(compiler, 50));
        result.count = count;
        result.location = location;
        result.argument = argument;
        result.displacement = displacement;
        result.index = index;
        result.entry = entry;
    }
    result
}

#[repr(C)]
pub struct ScriptScopeInstruction {
    enabled: u32,
    slot: u32,
    context: u32,
    line: u32,
    encoded: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_exit_scope_instruction(
    base: *mut u8,
    parser: u32,
    block: u32,
) -> ScriptScopeInstruction {
    let storage = RecordStorage(base);
    let enabled = u32::from(storage.byte(block, 9));
    if enabled == 0 {
        return ScriptScopeInstruction {
            enabled,
            slot: 0,
            context: 0,
            line: 0,
            encoded: 0,
        };
    }
    let context = storage.word(parser, 12);
    let slot = u32::from(storage.byte(block, 8));
    let line = storage.word(context, 8);
    ScriptScopeInstruction {
        enabled,
        slot,
        context,
        line,
        encoded: (slot << 6) | 35,
    }
}

#[repr(C)]
pub struct ScriptScopeExitState {
    depth: u32,
    previous: u32,
    argument: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_scope_exit(
    base: *mut u8,
    parser: u32,
    block: u32,
) -> ScriptScopeExitState {
    let storage = RecordStorage(base);
    let depth = u32::from(storage.byte(parser, 50));
    let previous = storage.word(parser, 24);
    storage.store(parser, 36, depth);
    let argument = storage.word(block, 4);
    storage.store(parser, 28, previous);
    ScriptScopeExitState {
        depth,
        previous,
        argument,
    }
}

#[repr(C)]
pub struct ScriptScopeEntry {
    previous: u32,
    position: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_enter_parser_scope(
    base: *mut u8,
    parser: u32,
    scope: u32,
    owner: u32,
    compiler: u32,
) -> ScriptScopeEntry {
    let storage = RecordStorage(base);
    storage.store(scope, 0, compiler);
    let previous = storage.word(parser, 28);
    storage.store(scope, 8, previous);
    storage.store(scope, 12, parser);
    storage.store(scope, 16, owner);
    storage.store(parser, 28, scope);
    storage.store(scope, 24, 0);
    storage.store(scope, 28, u32::MAX);
    storage.store(scope, 32, u32::MAX);
    storage.store(scope, 36, 0);
    storage.store(scope, 40, 0);
    storage.store(scope, 44, 0);
    storage.field(scope, 48).write_volatile(0);
    storage.field(scope, 49).write_volatile(0);
    storage.field(scope, 50).write_volatile(0);
    storage.store(scope, 20, 0);
    let position = storage.word(parser, 44);
    storage.store(compiler, 32, position);
    storage.field(compiler, 75).write_volatile(2);
    ScriptScopeEntry { previous, position }
}

#[repr(C)]
pub struct ScriptScopeStack {
    slot: u64,
    current: u32,
    limit: u32,
    free: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_attach_scope_record(
    base: *mut u8,
    owner: u32,
    scope: u32,
    result: u32,
) -> ScriptScopeStack {
    let storage = RecordStorage(base);
    storage.store(scope, 4, result);
    let slot = storage.word(owner, 8);
    storage.store(slot, 0, result);
    storage.store(slot, 4, 5);
    let limit = storage.word(owner, 28);
    let current = storage.word(owner, 8);
    ScriptScopeStack {
        slot: u64::from(slot),
        current,
        limit,
        free: u64::from(limit).wrapping_sub(u64::from(current)),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_scope_record(
    base: *mut u8,
    owner: u32,
    compiler: u32,
) -> ScriptScopeStack {
    let storage = RecordStorage(base);
    let slot = u64::from(storage.word(owner, 8)) + 8;
    storage.store(owner, 8, slot as u32);
    storage.store(slot as u32, 0, compiler);
    storage.store(slot as u32, 4, 9);
    let current = storage.word(owner, 8);
    let limit = storage.word(owner, 28);
    ScriptScopeStack {
        slot,
        current,
        limit,
        free: u64::from(limit).wrapping_sub(u64::from(current)),
    }
}

#[repr(C)]
pub struct ScriptScopeGrowth {
    current: u32,
    size: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_scope_growth(
    base: *mut u8,
    owner: u32,
) -> ScriptScopeGrowth {
    let current = RecordStorage(base).word(owner, 44);
    let size = if (current as i32) < 1 {
        u64::from(current) + 1
    } else {
        u64::from(current.wrapping_mul(2))
    };
    ScriptScopeGrowth { current, size }
}

#[repr(C)]
pub struct ScriptParserCharacter {
    offset: u32,
    category: u32,
    owner: u32,
    printable: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_character(
    base: *mut u8,
    parser: u32,
    categories: u32,
    token: u32,
) -> ScriptParserCharacter {
    let storage = RecordStorage(base);
    let offset = token.wrapping_mul(2);
    let category = u16::from_be_bytes([
        storage.byte(categories, offset),
        storage.byte(categories, offset.wrapping_add(1)),
    ]);
    let category = u32::from(category);
    ScriptParserCharacter {
        offset,
        category,
        owner: storage.word(parser, 32),
        printable: category & 0x20,
    }
}

#[repr(C)]
pub struct ScriptParserKeyword {
    index: u64,
    offset: u32,
    name: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_keyword(
    base: *mut u8,
    token: u64,
    names: u32,
) -> ScriptParserKeyword {
    let index = token.wrapping_sub(257);
    let offset = (index as u32).wrapping_mul(4);
    let name = RecordStorage(base).word(names, offset);
    ScriptParserKeyword {
        index,
        offset,
        name,
    }
}

#[repr(C)]
pub struct ScriptParserCurrentName {
    descriptor: u32,
    name: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_current_name(
    base: *mut u8,
    parser: u32,
) -> ScriptParserCurrentName {
    let storage = RecordStorage(base);
    let descriptor = storage.word(parser, 40);
    ScriptParserCurrentName {
        descriptor,
        name: storage.word(descriptor, 0),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_source(base: *mut u8, parser: u32) -> u32 {
    RecordStorage(base).word(parser, 44)
}

#[repr(C)]
pub struct ScriptParserLimit {
    owner: u32,
    parser: u32,
    source_line: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_limit(
    base: *mut u8,
    scope: u32,
) -> ScriptParserLimit {
    let storage = RecordStorage(base);
    let owner = storage.word(scope, 0);
    let parser = storage.word(scope, 16);
    let source_line = storage.word(owner, 60);
    ScriptParserLimit {
        owner,
        parser,
        source_line,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_scope_diagnostic_parser(
    base: *mut u8,
    scope: u32,
) -> u32 {
    RecordStorage(base).word(scope, 12)
}

#[repr(C)]
pub struct ScriptDiagnosticBuffer {
    descriptor: u32,
    capacity: u32,
    needed: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_diagnostic_buffer(
    base: *mut u8,
    parser: u32,
) -> ScriptDiagnosticBuffer {
    let storage = RecordStorage(base);
    let descriptor = storage.word(parser, 40);
    let count = storage.word(descriptor, 4);
    let capacity = storage.word(descriptor, 8);
    ScriptDiagnosticBuffer {
        descriptor,
        capacity,
        needed: u64::from(count) + 1,
    }
}

#[repr(C)]
pub struct ScriptDiagnosticGrowth {
    capacity: u32,
    owner: u32,
    resized: u32,
    pointer: u32,
    needed: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_grow_diagnostic_buffer(
    base: *mut u8,
    parser: u32,
    descriptor: u32,
) -> ScriptDiagnosticGrowth {
    let storage = RecordStorage(base);
    let capacity = storage.word(descriptor, 8);
    let owner = storage.word(parser, 32);
    let resized = capacity.wrapping_mul(2);
    let needed = u64::from(resized) + 1;
    let pointer = if needed as u32 <= u32::MAX - 2 {
        storage.word(descriptor, 0)
    } else {
        0
    };
    ScriptDiagnosticGrowth {
        capacity,
        owner,
        resized,
        pointer,
        needed,
    }
}

#[repr(C)]
pub struct ScriptDiagnosticByte {
    index: u32,
    pointer: u32,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_diagnostic_byte(
    base: *mut u8,
    descriptor: u32,
    byte: u8,
) -> ScriptDiagnosticByte {
    let storage = RecordStorage(base);
    let position = storage.word(descriptor, 4);
    let pointer = storage.word(descriptor, 0);
    storage.field(pointer, position).write_volatile(byte);
    let index = storage.word(descriptor, 4);
    let next = u64::from(index) + 1;
    storage.store(descriptor, 4, next as u32);
    ScriptDiagnosticByte {
        index,
        pointer,
        next,
    }
}

const LOCATION_SLOT_BYTES: u32 = 12;

unsafe fn parser_location_count(storage: RecordStorage, scope: u32) -> u16 {
    u16::from_be_bytes([storage.byte(scope, 48), storage.byte(scope, 49)])
}

#[repr(C)]
pub struct ScriptLocationCapacity {
    scope: u32,
    source: u32,
    field: u64,
    count: i64,
    capacity: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_parser_location_capacity(
    base: *mut u8,
    parser: u32,
) -> ScriptLocationCapacity {
    let storage = RecordStorage(base);
    let scope = storage.word(parser, 28);
    let source = storage.word(scope, 0);
    let count = i64::from(parser_location_count(storage, scope) as i16);
    let field = u64::from(source) + 56;
    let capacity = storage.word(source, 56);
    ScriptLocationCapacity {
        scope,
        source,
        field,
        count,
        capacity,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_clear_location_slots(
    base: *mut u8,
    source: u32,
    mut current: u64,
) -> u64 {
    let storage = RecordStorage(base);
    let mut capacity = storage.word(source, 56);
    let mut offset = (current as u32).wrapping_mul(LOCATION_SLOT_BYTES);
    while (current as i32) < capacity as i32 {
        storage.store(storage.word(source, 24), offset, 0);
        offset = offset.wrapping_add(LOCATION_SLOT_BYTES);
        current = current.wrapping_add(1);
        capacity = storage.word(source, 56);
    }
    current
}

#[repr(C)]
pub struct ScriptLocationKey {
    count: i64,
    table: u32,
    doubled: u32,
    triple: u64,
    slot: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_write_location_key(
    base: *mut u8,
    scope: u32,
    source: u32,
    key: u32,
) -> ScriptLocationKey {
    let storage = RecordStorage(base);
    let raw = parser_location_count(storage, scope);
    let table = storage.word(source, 24);
    let count = i64::from(raw as i16);
    let doubled = (count as u32).wrapping_mul(2);
    let triple = (count as u64).wrapping_add(u64::from(doubled));
    let slot = (triple as u32).wrapping_mul(4);
    storage.store(table, slot, key);
    let flags = u32::from(storage.byte(key, 5));
    ScriptLocationKey {
        count,
        table,
        doubled,
        triple,
        slot,
        flags,
    }
}

#[repr(C)]
pub struct ScriptLocationBarrier {
    flags: u32,
    state: u32,
    global: u32,
    phase: u32,
    mixed: u32,
    cleared: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_location_barrier(
    base: *mut u8,
    parser: u32,
    source: u32,
) -> ScriptLocationBarrier {
    parser_key_barrier(RecordStorage(base), parser, 32, source)
}

unsafe fn parser_key_barrier(
    storage: RecordStorage,
    parser: u32,
    state_offset: u32,
    source: u32,
) -> ScriptLocationBarrier {
    let flags = u32::from(storage.byte(source, 5));
    if flags & 4 == 0 {
        return ScriptLocationBarrier {
            flags,
            state: 0,
            global: 0,
            phase: 0,
            mixed: 0,
            cleared: 0,
        };
    }
    let state = storage.word(parser, state_offset);
    let global = storage.word(state, 16);
    let phase = u32::from(storage.byte(global, 21));
    let mut mixed = 0;
    let mut cleared = 0;
    if phase != 1 {
        mixed = (flags & 0xf8) | u32::from(storage.byte(global, 20)) & 7;
        cleared = (u64::from(mixed) << 32) | u64::from(mixed & !4);
        storage.field(source, 5).write_volatile(cleared as u8);
    }
    ScriptLocationBarrier {
        flags,
        state,
        global,
        phase,
        mixed,
        cleared,
    }
}

#[repr(C)]
pub struct ScriptLocationIndex {
    previous: u32,
    sign_extended: i64,
    next: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_location_key(
    base: *mut u8,
    scope: u32,
) -> ScriptLocationIndex {
    let storage = RecordStorage(base);
    let previous = parser_location_count(storage, scope);
    let sign_extended = i64::from(previous as i16);
    let next = sign_extended + 1;
    let [high, low] = (next as u16).to_be_bytes();
    storage.field(scope, 48).write_volatile(high);
    storage.field(scope, 49).write_volatile(low);
    ScriptLocationIndex {
        previous: u32::from(previous),
        sign_extended,
        next,
    }
}

#[repr(C)]
pub struct ScriptOperandPlan {
    kind: u32,
    slots: u64,
    scope: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_operand_plan(
    base: *mut u8,
    parser: u32,
    current: u64,
    previous: u64,
    value: u32,
) -> ScriptOperandPlan {
    let storage = RecordStorage(base);
    let kind = storage.word(value, 0);
    let slots = current.wrapping_sub(previous);
    let scope = storage.word(parser, 28);
    ScriptOperandPlan { kind, slots, scope }
}

#[repr(C)]
pub struct ScriptOperandReservation {
    compiler: u32,
    current: u32,
    proposed: u64,
    maximum: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_operand_reservation(
    base: *mut u8,
    scope: u32,
    extra: u64,
) -> ScriptOperandReservation {
    let storage = RecordStorage(base);
    let compiler = storage.word(scope, 0);
    let current = storage.word(scope, 36);
    let proposed = u64::from(current).wrapping_add(extra);
    let maximum = u32::from(storage.byte(compiler, 75));
    ScriptOperandReservation {
        compiler,
        current,
        proposed,
        maximum,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_operand_limit(
    base: *mut u8,
    compiler: u32,
    proposed: u8,
) {
    RecordStorage(base)
        .field(compiler, 75)
        .write_volatile(proposed);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_advance_operands(
    base: *mut u8,
    scope: u32,
    extra: u64,
) -> u64 {
    let storage = RecordStorage(base);
    let next = u64::from(storage.word(scope, 36)).wrapping_add(extra);
    storage.store(scope, 36, next as u32);
    next
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_chunk_kind(base: *mut u8, record: u32) -> u32 {
    let storage = RecordStorage(base);
    let chunk = storage.word(record, 0);
    storage.field(chunk, 74).write_volatile(2);
    chunk
}

#[repr(C)]
pub struct ScriptChunkAllocation {
    global: u32,
    descriptor: u32,
    previous_size: u32,
    previous_bytes: u32,
    user_data: u32,
    allocator: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_chunk(
    base: *mut u8,
    parser: u32,
    state: u32,
    stream: u32,
    name: u32,
) -> ScriptChunkAllocation {
    let storage = RecordStorage(base);
    storage.store(parser, 44, name);
    storage.store(parser, 36, stream);
    storage.store(parser, 32, state);
    storage.field(parser, 48).write_volatile(b'.');
    storage.store(parser, 20, 287);
    storage.store(parser, 28, 0);
    storage.store(parser, 4, 1);
    storage.store(parser, 8, 1);

    let global = storage.word(state, 16);
    let descriptor = storage.word(parser, 40);
    ScriptChunkAllocation {
        global,
        descriptor,
        previous_size: storage.word(descriptor, 8),
        previous_bytes: storage.word(descriptor, 0),
        user_data: storage.word(global, 16),
        allocator: storage.word(global, 12),
    }
}

#[repr(C)]
pub struct ScriptChunkInput {
    usage: u64,
    bytes_descriptor: u32,
    size_descriptor: u32,
    stream: u32,
    count: u32,
    remaining: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_chunk_buffer(
    base: *mut u8,
    parser: u32,
    global: u32,
    previous_size: u64,
    buffer: u32,
) -> ScriptChunkInput {
    let storage = RecordStorage(base);
    let usage = u64::from(storage.word(global, 68))
        .wrapping_sub(previous_size)
        .wrapping_add(32);
    storage.store(global, 68, usage as u32);
    let bytes_descriptor = storage.word(parser, 40);
    storage.store(bytes_descriptor, 0, buffer);
    let size_descriptor = storage.word(parser, 40);
    storage.store(size_descriptor, 8, 32);

    let stream = storage.word(parser, 36);
    let count = storage.word(stream, 0);
    let remaining = u64::from(count).wrapping_sub(1);
    storage.store(stream, 0, remaining as u32);
    ScriptChunkInput {
        usage,
        bytes_descriptor,
        size_descriptor,
        stream,
        count,
        remaining,
    }
}

#[repr(C)]
pub struct ScriptChunkByte {
    stream: u32,
    cursor: u32,
    next: u64,
    byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_take_chunk_byte(
    base: *mut u8,
    parser: u32,
) -> ScriptChunkByte {
    let storage = RecordStorage(base);
    let stream = storage.word(parser, 36);
    let cursor = storage.word(stream, 4);
    let byte = u32::from(storage.field(cursor, 0).read_volatile());
    let next = u64::from(cursor) + 1;
    storage.store(stream, 4, next as u32);
    ScriptChunkByte {
        stream,
        cursor,
        next,
        byte,
    }
}

#[repr(C)]
pub struct ScriptBoundedCapacity {
    half: i64,
    threshold: i64,
    capacity: u32,
    doubled: u32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_bounded_capacity(
    base: *mut u8,
    field: u32,
    limit: i32,
) -> ScriptBoundedCapacity {
    let capacity = RecordStorage(base).word(field, 0);
    let half = i64::from(limit >> 1);
    let threshold = i64::from(limit / 2);
    ScriptBoundedCapacity {
        half,
        threshold,
        capacity,
        doubled: capacity.wrapping_mul(2),
        carry: (threshold as u32) < (half as u32),
    }
}

#[repr(C)]
pub struct ScriptAllocationLimit {
    next: u64,
    limit: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_allocation_limit(
    count: u64,
    width: u32,
) -> ScriptAllocationLimit {
    ScriptAllocationLimit {
        next: count.wrapping_add(1),
        limit: (u32::MAX - 2).checked_div(width).unwrap_or(0),
    }
}

#[repr(C)]
pub struct ScriptAllocationBytes {
    previous_count: u32,
    previous: i64,
    requested: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_allocation_bytes(
    base: *mut u8,
    field: u32,
    count: i32,
    width: i32,
) -> ScriptAllocationBytes {
    let previous_count = RecordStorage(base).word(field, 0);
    let width = i64::from(width);
    ScriptAllocationBytes {
        previous_count,
        previous: i64::from(previous_count as i32) * width,
        requested: i64::from(count) * width,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_increment_assignment_count(
    base: *mut u8,
    assignment: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let next = u64::from(storage.word(assignment, 24)) + 1;
    storage.store(assignment, 24, next as u32);
    next
}

#[repr(C)]
pub struct ScriptAssignmentInstruction {
    key: u32,
    source: u32,
    target: u32,
    line: u32,
    operands: u64,
    shifted: u32,
    combined: u64,
    encoded: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_encode_assignment(
    base: *mut u8,
    assignment: u32,
    compiler: u32,
    key: u32,
    value: u64,
) -> ScriptAssignmentInstruction {
    let storage = RecordStorage(base);
    let destination = storage.word(assignment, 20);
    let key = key << 9;
    let source = storage.word(compiler, 12);
    let operands = u64::from(key) | value;
    let target = storage.word(destination, 4);
    let shifted = (operands as u32) << 8;
    let line = storage.word(source, 8);
    let combined = u64::from(shifted | target);
    ScriptAssignmentInstruction {
        key,
        source,
        target,
        line,
        operands,
        shifted,
        combined,
        encoded: ((combined as u32) << 6) | 9,
    }
}

#[repr(C)]
pub struct ScriptLocalSearch {
    index: i64,
    slot: u64,
    depth: u32,
    names: u32,
    triple: u32,
    offset: u32,
    name: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_find_local(
    base: *mut u8,
    scope: u64,
    name: u32,
) -> ScriptLocalSearch {
    let storage = RecordStorage(base);
    let depth = u32::from(storage.byte(scope as u32, 50));
    let mut result = ScriptLocalSearch {
        index: i64::from(depth) - 1,
        slot: 0,
        depth,
        names: 0,
        triple: 0,
        offset: 0,
        name: 0,
    };
    if depth == 0 {
        return result;
    }

    let source = storage.word(scope as u32, 0);
    result.slot = scope.wrapping_add((result.index as u64 + 86) * 2);
    result.names = storage.word(source, 24);
    while result.index >= 0 {
        let slot = result.slot as u32;
        let ordinal = u16::from_be_bytes([storage.byte(slot, 0), storage.byte(slot, 1)]);
        result.triple = u32::from(ordinal) * 3;
        result.offset = result.triple * 4;
        result.name = storage.word(result.names, result.offset);
        if result.name == name {
            break;
        }
        result.index -= 1;
        result.slot = result.slot.wrapping_sub(2);
    }
    result
}

#[repr(C)]
pub struct ScriptCaptureBlock {
    block: u32,
    first: u32,
    depth: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_mark_captured_local(
    base: *mut u8,
    scope: u32,
    index: i32,
) -> ScriptCaptureBlock {
    let storage = RecordStorage(base);
    let first = storage.word(scope, 20);
    let mut block = first;
    let mut depth = 0;
    while block != 0 {
        depth = u32::from(storage.byte(block, 8));
        if depth as i32 <= index {
            storage.field(block, 9).write_volatile(1);
            break;
        }
        block = storage.word(block, 0);
    }
    ScriptCaptureBlock {
        block,
        first,
        depth,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_local_binding(
    base: *mut u8,
    record: u32,
    index: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 4, index);
    storage.store(record, 12, u32::MAX);
    storage.store(record, 16, u32::MAX);
    storage.store(record, 0, 6);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_missing_binding(base: *mut u8, record: u32) {
    let storage = RecordStorage(base);
    storage.store(record, 12, u32::MAX);
    storage.store(record, 16, u32::MAX);
    storage.store(record, 0, 8);
    storage.store(record, 4, 255);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_captured_binding(
    base: *mut u8,
    record: u32,
    index: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 4, index);
    storage.store(record, 0, 7);
}

#[repr(C)]
pub struct ScriptCaptureSearch {
    source: u32,
    count: u32,
    capacity: u32,
    kind: u32,
    index: u32,
    compared_index: u32,
    compared_value: u32,
    compared_slot: u32,
    key: u64,
    found: bool,
    compared_binding: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_find_capture(
    base: *mut u8,
    scope: u64,
    binding: u32,
) -> ScriptCaptureSearch {
    let storage = RecordStorage(base);
    let source = storage.word(scope as u32, 0);
    let count = u32::from(storage.byte(source, 72));
    let mut search = ScriptCaptureSearch {
        source,
        count,
        capacity: storage.word(source, 36),
        kind: 0,
        index: 0,
        compared_index: 0,
        compared_value: 0,
        compared_slot: 0,
        key: scope.wrapping_add(52),
        found: false,
        compared_binding: false,
    };
    if count == 0 {
        return search;
    }
    search.kind = storage.word(binding, 0);
    while search.index < count {
        search.compared_slot = u32::from(storage.byte(search.key as u32, u32::MAX));
        if search.compared_slot == search.kind {
            search.compared_slot = u32::from(storage.byte(search.key as u32, 0));
            search.compared_value = storage.word(binding, 4);
            search.compared_binding = true;
            if search.compared_slot == search.compared_value {
                search.found = true;
                break;
            }
        }
        search.compared_index = u32::from(storage.byte(source, 72));
        search.index += 1;
        search.key = search.key.wrapping_add(2);
    }
    search
}

#[repr(C)]
pub struct ScriptClearedWordSlots {
    end: u64,
    offset: u64,
    capacity: u32,
    array: u32,
    cleared: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_clear_word_slots(
    base: *mut u8,
    source: u32,
    current: u32,
    capacity_field: u32,
    array_field: u32,
) -> ScriptClearedWordSlots {
    let storage = RecordStorage(base);
    let mut result = ScriptClearedWordSlots {
        end: u64::from(current),
        offset: u64::from(current.wrapping_mul(4)),
        capacity: storage.word(source, capacity_field),
        array: 0,
        cleared: false,
    };
    while (result.end as i32) < result.capacity as i32 {
        result.array = storage.word(source, array_field);
        result.end += 1;
        storage.store(result.array, result.offset as u32, 0);
        result.offset += 4;
        result.capacity = storage.word(source, capacity_field);
        result.cleared = true;
    }
    result
}

#[repr(C)]
pub struct ScriptChildPrototypeCapacity {
    next: u64,
    outer: u32,
    owner: u32,
    capacity: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_child_prototype_capacity(
    base: *mut u8,
    parser: u32,
) -> ScriptChildPrototypeCapacity {
    let storage = RecordStorage(base);
    let outer = storage.word(parser, 28);
    let owner = storage.word(outer, 0);
    let next = u64::from(storage.word(outer, 44)) + 1;
    let capacity = storage.word(owner, 52);
    ScriptChildPrototypeCapacity {
        next,
        outer,
        owner,
        capacity,
    }
}

#[repr(C)]
pub struct ScriptChildPrototype {
    next: u64,
    array: u32,
    previous: u32,
    offset: u32,
    child: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_append_child_prototype(
    base: *mut u8,
    outer: u32,
    owner: u32,
    child_scope: u32,
) -> ScriptChildPrototype {
    let storage = RecordStorage(base);
    let position = storage.word(outer, 44);
    let array = storage.word(owner, 16);
    let previous = storage.word(child_scope, 0);
    let offset = position.wrapping_mul(4);
    storage.store(array, offset, previous);
    let next = u64::from(storage.word(outer, 44)) + 1;
    storage.store(outer, 44, next as u32);
    let child = storage.word(child_scope, 0);
    let flags = u32::from(storage.byte(child, 5));
    ScriptChildPrototype {
        next,
        array,
        previous,
        offset,
        child,
        flags,
    }
}

#[repr(C)]
pub struct ScriptClosureInstruction {
    position: i64,
    context: u32,
    line: u32,
    encoded: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_closure_instruction(
    base: *mut u8,
    scope: u32,
) -> ScriptClosureInstruction {
    let storage = RecordStorage(base);
    let position = i64::from(storage.word(scope, 44)) - 1;
    let context = storage.word(scope, 12);
    let line = storage.word(context, 8);
    let encoded = (position as u32).wrapping_shl(14) | 36;
    ScriptClosureInstruction {
        position,
        context,
        line,
        encoded,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_closure_operand(
    base: *mut u8,
    record: u32,
    instruction: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, 4, instruction);
    storage.store(record, 12, u32::MAX);
    storage.store(record, 16, u32::MAX);
    storage.store(record, 0, 11);
}

#[repr(C)]
pub struct ScriptClosureCapture {
    kind_delta: i64,
    index: u32,
    context: u32,
    line: u32,
    index_bits: u32,
    leading_bits: u32,
    opcode: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_closure_capture(
    base: *mut u8,
    scope: u32,
    fields: u32,
) -> ScriptClosureCapture {
    let storage = RecordStorage(base);
    let kind_delta = i64::from(storage.byte(fields, u32::MAX)) - 6;
    let index = u32::from(storage.byte(fields, 0));
    let context = storage.word(scope, 12);
    let line = storage.word(context, 8);
    let index_bits = index.rotate_left(23);
    let leading_bits = (kind_delta as u32).leading_zeros();
    let opcode = if kind_delta == 0 { 0 } else { 4 };
    ScriptClosureCapture {
        kind_delta,
        index,
        context,
        line,
        index_bits,
        leading_bits,
        opcode,
    }
}

#[repr(C)]
pub struct ScriptClosedLocals {
    depth: u32,
    names: u32,
    doubled: u32,
    line: u32,
    slot: u32,
    index_offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_close_compiler_locals(
    base: *mut u8,
    scope: u32,
) -> ScriptClosedLocals {
    let storage = RecordStorage(base);
    let mut depth = u32::from(storage.byte(scope, 50));
    let mut result = ScriptClosedLocals {
        depth,
        names: 0,
        doubled: 0,
        line: 0,
        slot: 0,
        index_offset: 0,
    };
    while depth != 0 {
        let source = storage.word(scope, 0);
        let line = storage.word(scope, 24);
        depth -= 1;
        storage.field(scope, 50).write_volatile(depth as u8);
        let slot = depth + 86;
        let names = storage.word(source, 24);
        let index_offset = slot * 2;
        let index = u32::from(u16::from_be_bytes([
            storage.byte(scope, index_offset),
            storage.byte(scope, index_offset + 1),
        ]));
        let doubled = index * 2;
        let triple = index + doubled;
        storage.store(names, triple * 4 + 8, line);
        result.names = names;
        result.doubled = doubled;
        result.line = line;
        result.slot = slot;
        result.index_offset = index_offset;
        depth = u32::from(storage.byte(scope, 50));
    }
    result
}

struct PrototypeArray {
    element_width: u32,
    array: u32,
    capacity: u32,
    count: u32,
}

const PROTOTYPE_ARRAYS: [PrototypeArray; 6] = [
    PrototypeArray {
        element_width: 4,
        array: 12,
        capacity: 44,
        count: 24,
    },
    PrototypeArray {
        element_width: 4,
        array: 20,
        capacity: 48,
        count: 24,
    },
    PrototypeArray {
        element_width: 8,
        array: 8,
        capacity: 40,
        count: 40,
    },
    PrototypeArray {
        element_width: 4,
        array: 16,
        capacity: 52,
        count: 44,
    },
    PrototypeArray {
        element_width: 12,
        array: 24,
        capacity: 56,
        count: 48,
    },
    PrototypeArray {
        element_width: 4,
        array: 28,
        capacity: 36,
        count: 72,
    },
];

#[repr(C)]
pub struct ScriptPrototypeResize {
    count: i64,
    raw: u32,
    found: u32,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prototype_resize(
    base: *mut u8,
    scope: u32,
    owner: u32,
    stage: usize,
) -> ScriptPrototypeResize {
    let storage = RecordStorage(base);
    let spec = &PROTOTYPE_ARRAYS[stage];
    let (count, raw) = match stage {
        4 => {
            let raw = parser_location_count(storage, scope);
            (i64::from(raw as i16), u32::from(raw))
        }
        5 => {
            let raw = u32::from(storage.byte(owner, spec.count));
            (i64::from(raw), raw)
        }
        _ => {
            let raw = storage.word(scope, spec.count);
            (i64::from(raw), raw)
        }
    };
    let mut found = 0;
    if stage == 5 {
        let local_count = parser_location_count(storage, scope);
        found = u32::from(local_count);
        storage.store(owner, 56, i32::from(local_count as i16) as u32);
    }
    let limit = u32::MAX / spec.element_width;
    ScriptPrototypeResize {
        count,
        raw,
        found,
        limit,
    }
}

#[repr(C)]
pub struct ScriptPrototypeAllocation {
    capacity: u32,
    array: u32,
    old_bytes: u32,
    new_bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prototype_allocation(
    base: *mut u8,
    owner: u32,
    stage: usize,
    count: u32,
) -> ScriptPrototypeAllocation {
    let storage = RecordStorage(base);
    let spec = &PROTOTYPE_ARRAYS[stage];
    let capacity = storage.word(owner, spec.capacity);
    let array = storage.word(owner, spec.array);
    let old_bytes = capacity.wrapping_mul(spec.element_width);
    let new_bytes = count.wrapping_mul(spec.element_width);
    ScriptPrototypeAllocation {
        capacity,
        array,
        old_bytes,
        new_bytes,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_prototype_resize(
    base: *mut u8,
    scope: u32,
    owner: u32,
    stage: usize,
    array: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let spec = &PROTOTYPE_ARRAYS[stage];
    if stage == 5 {
        let count = u32::from(storage.byte(owner, spec.count));
        storage.store(owner, spec.array, array);
        storage.store(owner, spec.capacity, count);
        return count;
    }
    storage.store(owner, spec.array, array);
    if stage == 4 {
        return 0;
    }
    let count = storage.word(scope, spec.count);
    storage.store(owner, spec.capacity, count);
    count
}

#[repr(C)]
pub struct ScriptRestoredCompilerScope {
    top: i64,
    previous: u32,
    token: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_restore_compiler_scope(
    base: *mut u8,
    parser: u32,
    scope: u32,
    state: u32,
) -> ScriptRestoredCompilerScope {
    let storage = RecordStorage(base);
    let previous = storage.word(scope, 8);
    storage.store(parser, 28, previous);
    let top = i64::from(storage.word(state, 8)) - 16;
    storage.store(state, 8, top as u32);
    let token = storage.word(parser, 12);
    ScriptRestoredCompilerScope {
        top,
        previous,
        token,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_table_constructor(
    base: *mut u8,
    frame: u32,
    output: u32,
    instruction: u32,
) {
    let storage = RecordStorage(base);
    storage.store(frame, 20, output);
    storage.store(frame, 32, 0);
    storage.store(output, 12, u32::MAX);
    storage.store(output, 4, instruction);
    storage.store(output, 16, u32::MAX);
    storage.store(output, 0, 11);
    storage.store(frame, 24, 0);
    storage.store(frame, 28, 0);
    storage.store(frame, 12, u32::MAX);
    storage.store(frame, 16, u32::MAX);
    storage.store(frame, 0, 0);
    storage.store(frame, 4, 0);
}

fn table_constructor_count(mut count: u32) -> (u32, u32, Option<u32>) {
    let mut shift = 0;
    while count >= 16 {
        count = count.wrapping_add(1) >> 1;
        shift += 1;
    }
    if count < 8 {
        (count, count, None)
    } else {
        let exponent = (shift + 1) * 8;
        (exponent | (count - 8), count, Some(exponent))
    }
}

#[repr(C)]
pub struct ScriptTableConstructorSize {
    encoded: u32,
    mantissa: u32,
    code: u32,
    offset: u32,
    instruction: u32,
    field: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_commit_table_constructor(
    base: *mut u8,
    frame: u32,
    scope: u32,
    instruction: u32,
) -> ScriptTableConstructorSize {
    let storage = RecordStorage(base);
    let (array, _, _) = table_constructor_count(storage.word(frame, 28));
    let code = storage.word(storage.word(scope, 0), 12);
    let offset = instruction.wrapping_mul(4);
    let word = storage.word(code, offset);
    let word = word & 0x007fffff | (array << 23);
    storage.store(code, offset, word);
    let (encoded, mantissa, exponent) = table_constructor_count(storage.word(frame, 24));
    let code = storage.word(storage.word(scope, 0), 12);
    let last = storage.word(code, offset);
    let instruction = last & !0x007fc000 | ((encoded << 14) & 0x007fc000);
    storage.store(code, offset, instruction);
    let field = exponent.unwrap_or(word);
    ScriptTableConstructorSize {
        encoded,
        mantissa,
        code,
        offset,
        instruction,
        field,
    }
}

#[repr(C)]
pub struct ScriptCaptureKey {
    count: u32,
    array: u32,
    offset: u32,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_write_capture_key(
    base: *mut u8,
    source: u32,
    name: u32,
) -> ScriptCaptureKey {
    let storage = RecordStorage(base);
    let count = u32::from(storage.byte(source, 72));
    let array = storage.word(source, 28);
    let offset = count * 4;
    storage.store(array, offset, name);
    let flags = u32::from(storage.byte(name, 5));
    ScriptCaptureKey {
        count,
        array,
        offset,
        flags,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_capture_barrier(
    base: *mut u8,
    scope: u32,
    source: u32,
) -> ScriptLocationBarrier {
    parser_key_barrier(RecordStorage(base), scope, 16, source)
}

#[repr(C)]
pub struct ScriptCaptureRecord {
    pair: u64,
    kind: u32,
    value: u32,
    second: u32,
    index: u32,
    offset: u32,
}

#[repr(C)]
pub struct ScriptScannerByte {
    next: i64,
    available: u32,
    stream: u32,
    cursor: u32,
    byte: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_take_scanner_byte(
    base: *mut u8,
    parser: u32,
) -> ScriptScannerByte {
    let storage = RecordStorage(base);
    let stream = storage.word(parser, 36);
    let available = storage.word(stream, 0);
    let remaining = i64::from(available) - 1;
    storage.store(stream, 0, remaining as u32);
    let stream = storage.word(parser, 36);
    if available == 0 {
        return ScriptScannerByte {
            next: remaining,
            available,
            stream,
            cursor: 0,
            byte: 0,
        };
    }
    let cursor = storage.word(stream, 4);
    let next = i64::from(cursor) + 1;
    let byte = u32::from(storage.byte(cursor, 0));
    storage.store(stream, 4, next as u32);
    ScriptScannerByte {
        next,
        available,
        stream,
        cursor,
        byte,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_advance_scanner_line(base: *mut u8, parser: u32) -> u64 {
    let storage = RecordStorage(base);
    let next = u64::from(storage.word(parser, 4)) + 1;
    storage.store(parser, 4, next as u32);
    next
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_delimiter_width(opening: u32, closing: u32, equals: u64) -> u64 {
    if closing == opening {
        equals
    } else {
        !equals
    }
}

#[repr(C)]
pub struct ScriptScannerRewrite {
    buffer: u32,
    count: u32,
    previous: u32,
    separator: u32,
    last: u32,
}

unsafe fn rewrite_scanner_decimal(
    storage: RecordStorage,
    descriptor: u32,
    previous: u8,
    separator: u8,
) -> ScriptScannerRewrite {
    let count = storage.word(descriptor, 4);
    let buffer = storage.word(descriptor, 0);
    let mut last = 0;
    for offset in (0..count).rev() {
        last = storage.byte(buffer, offset);
        if last == previous {
            storage.field(buffer, offset).write_volatile(separator);
        }
    }
    ScriptScannerRewrite {
        buffer,
        count,
        previous: u32::from(previous),
        separator: u32::from(separator),
        last: u32::from(last),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_localize_scanner_decimal(
    base: *mut u8,
    parser: u32,
    locale: u32,
) -> ScriptScannerRewrite {
    let storage = RecordStorage(base);
    let previous = storage.byte(parser, 48);
    let separator = if locale == 0 {
        b'.'
    } else {
        storage.byte(storage.word(locale, 0), 0)
    };
    let descriptor = storage.word(parser, 40);
    storage.field(parser, 48).write_volatile(separator);
    rewrite_scanner_decimal(storage, descriptor, previous, separator)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_restore_scanner_decimal(
    base: *mut u8,
    parser: u32,
    localized: bool,
) -> ScriptScannerRewrite {
    let storage = RecordStorage(base);
    let descriptor = storage.word(parser, 40);
    let separator = storage.byte(parser, 48);
    let (previous, replacement) = if localized {
        (separator, b'.')
    } else {
        (b'.', separator)
    };
    rewrite_scanner_decimal(storage, descriptor, previous, replacement)
}

#[repr(C)]
pub struct ScriptScannerClassification {
    category: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_classify_scanner_character(
    base: *mut u8,
    table: u32,
    character: u32,
) -> ScriptScannerClassification {
    let storage = RecordStorage(base);
    let offset = character.wrapping_mul(2);
    let category = u16::from_be_bytes([
        storage.byte(table, offset),
        storage.byte(table, offset.wrapping_add(1)),
    ]);
    ScriptScannerClassification {
        category: u32::from(category),
        offset,
    }
}

#[repr(u32)]
pub enum ScriptLongStringCharacter {
    Body,
    Newline,
    Opening,
    Closing,
    End,
}

#[repr(C)]
pub struct ScriptLongStringToken {
    jump_index: u64,
    character: u32,
    kind: ScriptLongStringCharacter,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_long_string_token(
    base: *mut u8,
    parser: u32,
) -> ScriptLongStringToken {
    let character = RecordStorage(base).word(parser, 0);
    let jump_index = u64::from(character) + 1;
    let kind = match character {
        10 | 13 => ScriptLongStringCharacter::Newline,
        91 => ScriptLongStringCharacter::Opening,
        93 => ScriptLongStringCharacter::Closing,
        u32::MAX => ScriptLongStringCharacter::End,
        _ => ScriptLongStringCharacter::Body,
    };
    ScriptLongStringToken {
        jump_index,
        character,
        kind,
    }
}

#[repr(C)]
pub struct ScriptLongStringSlice {
    start: u64,
    length: u64,
    end: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_long_string_slice(
    base: *mut u8,
    parser: u32,
    separator_width: u64,
) -> ScriptLongStringSlice {
    let storage = RecordStorage(base);
    let descriptor = storage.word(parser, 40);
    let end = storage.word(descriptor, 4);
    let buffer = storage.word(descriptor, 0);
    let start = separator_width.wrapping_add(u64::from(buffer));
    let delimiters = (separator_width as u32).wrapping_mul(2);
    let length = u64::from(end).wrapping_sub(u64::from(delimiters));
    ScriptLongStringSlice { start, length, end }
}

#[repr(u32)]
pub enum ScriptQuotedEscape {
    Literal,
    Line,
    DecimalOrLiteral,
    End,
}

#[repr(C)]
pub struct ScriptQuotedCharacter {
    byte: u32,
    action: ScriptQuotedEscape,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_quoted_character(character: u32) -> ScriptQuotedCharacter {
    let (byte, action) = match character {
        97 => (7, ScriptQuotedEscape::Literal),
        98 => (8, ScriptQuotedEscape::Literal),
        102 => (12, ScriptQuotedEscape::Literal),
        110 => (10, ScriptQuotedEscape::Literal),
        114 => (13, ScriptQuotedEscape::Literal),
        116 => (9, ScriptQuotedEscape::Literal),
        118 => (11, ScriptQuotedEscape::Literal),
        10 | 13 => (10, ScriptQuotedEscape::Line),
        u32::MAX => (0, ScriptQuotedEscape::End),
        _ => (character, ScriptQuotedEscape::DecimalOrLiteral),
    };
    ScriptQuotedCharacter { byte, action }
}

#[repr(C)]
pub struct ScriptQuotedDigit {
    times_five: u64,
    combined: u64,
    value: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_quoted_digit(previous: u64, digit: u64) -> ScriptQuotedDigit {
    let times_five = previous.wrapping_add(u64::from((previous as u32).wrapping_mul(4)));
    let combined = u64::from((times_five as u32).wrapping_mul(2)).wrapping_add(digit);
    let value = combined.wrapping_sub(u64::from(b'0'));
    ScriptQuotedDigit {
        times_five,
        combined,
        value,
    }
}

#[repr(C)]
pub struct ScriptQuotedSlice {
    length: i64,
    buffer: u32,
    count: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_quoted_slice(
    base: *mut u8,
    parser: u32,
) -> ScriptQuotedSlice {
    let storage = RecordStorage(base);
    let reader = storage.word(parser, 40);
    let count = storage.word(reader, 4);
    let buffer = storage.word(reader, 0);
    ScriptQuotedSlice {
        length: i64::from(count) - 2,
        buffer,
        count,
    }
}

#[repr(u32)]
pub enum ScriptLexerAction {
    Ordinary,
    Line,
    Minus,
    LongString,
    Operator,
    QuotedString,
    Dot,
    End,
}

#[repr(C)]
pub struct ScriptLexerToken {
    jump_index: u64,
    action: ScriptLexerAction,
    single: u32,
    double_token: u32,
    operator_index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lexer_token(
    base: *mut u8,
    parser: u32,
) -> ScriptLexerToken {
    let character = RecordStorage(base).word(parser, 0);
    let (action, double_token, operator_index) = match character {
        10 | 13 => (ScriptLexerAction::Line, 0, 0),
        45 => (ScriptLexerAction::Minus, 0, 0),
        91 => (ScriptLexerAction::LongString, 0, 0),
        61 => (ScriptLexerAction::Operator, 280, 0),
        60 => (ScriptLexerAction::Operator, 282, 1),
        62 => (ScriptLexerAction::Operator, 281, 2),
        126 => (ScriptLexerAction::Operator, 283, 3),
        34 | 39 => (ScriptLexerAction::QuotedString, 0, 0),
        46 => (ScriptLexerAction::Dot, 0, 0),
        u32::MAX => (ScriptLexerAction::End, 0, 0),
        _ => (ScriptLexerAction::Ordinary, 0, 0),
    };
    ScriptLexerToken {
        jump_index: u64::from(character) + 1,
        action,
        single: character,
        double_token,
        operator_index,
    }
}

#[repr(C)]
pub struct ScriptIdentifierToken {
    keyword: u32,
    token: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_lexer_identifier(
    base: *mut u8,
    string: u32,
    output: u32,
) -> ScriptIdentifierToken {
    let storage = RecordStorage(base);
    let keyword = u32::from(storage.byte(string, 6));
    let token = if keyword == 0 {
        storage.store(output, 0, string);
        285
    } else {
        256 + keyword
    };
    ScriptIdentifierToken { keyword, token }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_reset_scanner_buffer(
    base: *mut u8,
    parser: u32,
    length: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let buffer = storage.word(parser, 40);
    storage.store(buffer, 4, length);
    buffer
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_capture(
    base: *mut u8,
    scope: u64,
    source: u32,
    binding: u32,
) -> ScriptCaptureRecord {
    let storage = RecordStorage(base);
    let count = u32::from(storage.byte(source, 72));
    let kind = storage.word(binding, 0);
    let pair = scope.wrapping_add(u64::from(count) * 2);
    storage.field(pair as u32, 51).write_volatile(kind as u8);
    let value = storage.word(binding, 4);
    let second = u32::from(storage.byte(source, 72)) + 26;
    let offset = second * 2;
    storage
        .field(scope as u32, offset)
        .write_volatile(value as u8);
    let index = u32::from(storage.byte(source, 72));
    storage.field(source, 72).write_volatile((index + 1) as u8);
    ScriptCaptureRecord {
        pair,
        kind,
        value,
        second,
        index,
        offset,
    }
}

const ARRAY: u32 = 12;
const NODES: u32 = 16;
const FREE_CURSOR: u32 = 20;
const ARRAY_SIZE: u32 = 28;
const NODE_SIZE: u32 = 20;
const NODE_KEY: u32 = 8;
const NODE_NEXT: u32 = 16;
const NUMBER: u32 = 3;
const STRING: u32 = 4;

#[repr(C)]
pub struct ScriptArrayIndex {
    integer: ScriptInteger,
    rounded: f64,
    length: u32,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_array_index(
    base: *mut u8,
    table: u32,
    key: u32,
) -> ScriptArrayIndex {
    let integer = fable2_ui_script_integer(base, key);
    let request = integer.integer as i32;
    let rounded = f64::from(request as f32);
    if rounded != integer.number {
        return ScriptArrayIndex {
            integer,
            rounded,
            length: 0,
            stage: 0,
        };
    }
    if request <= 0 {
        return ScriptArrayIndex {
            integer,
            rounded,
            length: 0,
            stage: 1,
        };
    }
    let length = RecordStorage(base).word(table, ARRAY_SIZE);
    ScriptArrayIndex {
        integer,
        rounded,
        length,
        stage: if request > length as i32 { 2 } else { 3 },
    }
}

#[repr(C)]
pub struct ScriptHashBucket {
    node: u64,
    mask: u64,
    product: u64,
    quotient: u32,
    divisor: u32,
    end_offset: u32,
    four_times_index: u32,
    index: u32,
    nodes: u32,
    hash: u32,
    jump: u32,
    number: f64,
    bias: f64,
    biased_number: f64,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_hash_bucket(
    base: *mut u8,
    table: u32,
    key: u32,
    saved_float: u32,
    bias: u32,
    jump_table: u32,
) -> ScriptHashBucket {
    let storage = RecordStorage(base);
    let tag = storage.word(key, 4);
    let switch_index = tag.wrapping_sub(1);
    let jump = if switch_index <= 3 {
        storage.word(jump_table, switch_index * 4)
    } else {
        0
    };
    let exponent = storage.byte(table, 7) & 63;
    let buckets = 1u32.checked_shl(u32::from(exponent)).unwrap_or(0);
    let mask = u64::from(buckets).wrapping_sub(1);
    let nodes = storage.word(table, NODES);
    let payload = storage.word(key, 0);
    let mut result = ScriptHashBucket {
        node: 0,
        mask,
        product: 0,
        quotient: 0,
        divisor: mask as u32 | 1,
        end_offset: 0,
        four_times_index: 0,
        index: 0,
        nodes,
        hash: payload,
        jump,
        number: 0.0,
        bias: 0.0,
        biased_number: 0.0,
        tag,
    };
    result.index = match tag {
        1 => payload & mask as u32,
        STRING => {
            result.hash = storage.word(payload, 8);
            result.hash & mask as u32
        }
        _ => {
            if tag == NUMBER {
                result.number = f64::from(f32::from_bits(payload));
                result.bias = f64::from(f32::from_bits(storage.word(bias, 0)));
                let biased = (result.number + result.bias) as f32;
                result.biased_number = f64::from(biased);
                storage.store(saved_float, 0, biased.to_bits());
                result.hash = storage.word(saved_float, 0);
            }
            result.quotient = result.hash / result.divisor;
            result.product =
                (i64::from(result.quotient as i32) * i64::from(result.divisor as i32)) as u64;
            result.hash.wrapping_sub(result.product as u32)
        }
    };
    result.four_times_index = result.index.wrapping_mul(4);
    result.end_offset = result.index.wrapping_mul(NODE_SIZE);
    result.node = u64::from(nodes) + u64::from(result.end_offset);
    result
}

#[repr(C)]
pub struct ScriptArrayBoundary {
    last_occupied: u32,
    upper: u32,
    array: u32,
    inspected: u64,
    tag: u32,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_array_boundary(
    base: *mut u8,
    table: u32,
) -> ScriptArrayBoundary {
    let storage = RecordStorage(base);
    let upper = storage.word(table, ARRAY_SIZE);
    let mut result = ScriptArrayBoundary {
        last_occupied: 0,
        upper,
        array: 0,
        inspected: 0,
        tag: 0,
        stage: 0,
    };
    if upper == 0 {
        return result;
    }
    result.array = storage.word(table, ARRAY);
    result.inspected = u64::from(result.array) + u64::from(upper.wrapping_mul(8));
    result.tag = storage.word(result.inspected as u32, u32::MAX - 3);
    result.stage = 1;
    if result.tag != 0 {
        return result;
    }
    result.stage = 2;
    while result.upper - result.last_occupied > 1 {
        let midpoint = result.last_occupied.wrapping_add(result.upper) >> 1;
        result.inspected = u64::from(result.array) + u64::from(midpoint.wrapping_mul(8));
        result.tag = storage.word(result.inspected as u32, u32::MAX - 3);
        if result.tag == 0 {
            result.upper = midpoint;
        } else {
            result.last_occupied = midpoint;
        }
        result.stage = 3;
    }
    result
}

#[repr(C)]
pub struct ScriptTableProbe {
    tag: u32,
    completed: bool,
}

#[repr(C)]
pub struct ScriptTableBoundary {
    lower: u64,
    upper: u64,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_find_table_boundary(
    size: u64,
    context: *mut std::ffi::c_void,
    probe: unsafe extern "C" fn(*mut std::ffi::c_void, u64, u64, u64, u8) -> ScriptTableProbe,
) -> ScriptTableBoundary {
    let mut lower = size;
    let mut upper = lower.wrapping_add(1);
    let mut step = probe(context, lower, upper, upper, 0);
    while step.completed && step.tag != 0 {
        lower = upper;
        upper = u64::from((upper as u32).wrapping_mul(2));
        if upper > 2_147_483_645 {
            let mut cursor = 1u64;
            step = probe(context, lower, upper, cursor, 3);
            while step.completed && step.tag != 0 {
                cursor = cursor.wrapping_add(1);
                step = probe(context, lower, upper, cursor, 4);
            }
            return ScriptTableBoundary {
                lower: cursor.wrapping_sub(1),
                upper: cursor,
                stage: 1,
            };
        }
        step = probe(context, lower, upper, upper, 1);
    }

    while step.completed && (upper.wrapping_sub(lower) as u32) > 1 {
        let midpoint = u64::from((lower.wrapping_add(upper) as u32) >> 1);
        step = probe(context, lower, upper, midpoint, 2);
        if step.tag == 0 {
            upper = midpoint;
        } else {
            lower = midpoint;
        }
    }
    ScriptTableBoundary {
        lower,
        upper,
        stage: 0,
    }
}

#[repr(C)]
pub struct ScriptFreeNode {
    cursor: u64,
    compared: u32,
    node_base: u32,
    reload_base: bool,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_take_free_node(
    base: *mut u8,
    table: u32,
) -> ScriptFreeNode {
    let storage = RecordStorage(base);
    let mut cursor = u64::from(storage.word(table, FREE_CURSOR));
    let mut node_base = storage.word(table, NODES);
    let mut reload_base = false;
    let mut compared = cursor as u32;
    while (cursor as u32) > node_base {
        cursor = cursor.wrapping_sub(u64::from(NODE_SIZE));
        storage.store(table, FREE_CURSOR, cursor as u32);
        if storage.word(cursor as u32, NODE_KEY + 4) == 0 {
            return ScriptFreeNode {
                cursor,
                compared,
                node_base,
                reload_base,
                stage: 1,
            };
        }
        compared = cursor as u32;
        node_base = storage.word(table, NODES);
        reload_base = true;
    }
    cursor = u64::from(storage.word(table, FREE_CURSOR)).wrapping_sub(u64::from(NODE_SIZE));
    storage.store(table, FREE_CURSOR, cursor as u32);
    ScriptFreeNode {
        cursor,
        compared,
        node_base,
        reload_base,
        stage: if reload_base { 2 } else { 0 },
    }
}

#[repr(C)]
pub struct ScriptNodeMove {
    predecessor: u64,
    scratch: u32,
    moved: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_relocate_node(
    base: *mut u8,
    head: u64,
    slot: u32,
    free: u32,
) -> ScriptNodeMove {
    let storage = RecordStorage(base);
    if head as u32 == slot {
        let next = storage.word(slot, NODE_NEXT);
        storage.store(free, NODE_NEXT, next);
        storage.store(slot, NODE_NEXT, free);
        return ScriptNodeMove {
            predecessor: head,
            scratch: next,
            moved: false,
        };
    }

    let mut predecessor = head;
    let mut next = storage.word(predecessor as u32, NODE_NEXT);
    while next != slot {
        predecessor = u64::from(next);
        next = storage.word(predecessor as u32, NODE_NEXT);
    }
    storage.store(predecessor as u32, NODE_NEXT, free);
    let mut word = 0;
    for offset in (0..NODE_SIZE).step_by(4) {
        word = storage.word(slot, offset);
        storage.store(free, offset, word);
    }
    storage.store(slot, NODE_NEXT, 0);
    storage.store(slot, 4, 0);
    ScriptNodeMove {
        predecessor,
        scratch: word,
        moved: true,
    }
}

#[repr(C)]
pub struct ScriptNodeIdentity {
    tag: u32,
    other_tag: u32,
    stored: u32,
    requested: u32,
    next: u32,
    checked_tag: bool,
    checked_payload: bool,
    matched: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_identity(
    base: *mut u8,
    node: u32,
    key: u32,
) -> ScriptNodeIdentity {
    let storage = RecordStorage(base);
    let tag = storage.word(node, NODE_KEY + 4);
    let mut result = ScriptNodeIdentity {
        tag,
        other_tag: 0,
        stored: 0,
        requested: 0,
        next: 0,
        checked_tag: tag == 11,
        checked_payload: false,
        matched: false,
    };
    if result.checked_tag {
        result.other_tag = storage.word(key, 4);
        result.checked_payload = (result.other_tag as i32) >= STRING as i32;
        if result.checked_payload {
            result.stored = storage.word(node, NODE_KEY);
            result.requested = storage.word(key, 0);
            result.matched = result.stored == result.requested;
        }
    }
    if !result.matched {
        result.next = storage.word(node, NODE_NEXT);
    }
    result
}

#[repr(C)]
pub struct ScriptNodeIndex {
    length: u32,
    index: u32,
    distance: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_node_index(
    base: *mut u8,
    table: u32,
    node: u64,
) -> ScriptNodeIndex {
    let storage = RecordStorage(base);
    let nodes = storage.word(table, NODES);
    let length = storage.word(table, ARRAY_SIZE);
    let distance = node.wrapping_sub(u64::from(nodes));
    ScriptNodeIndex {
        length,
        index: ((distance as i32) / NODE_SIZE as i32) as u32,
        distance,
    }
}

#[repr(C)]
pub struct ScriptAssignedKey {
    key: ScriptValue,
    barrier: ScriptWriteBarrier,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_commit_table_key(
    base: *mut u8,
    state: u32,
    table: u32,
    bucket: u32,
    key: u32,
) -> ScriptAssignedKey {
    let storage = RecordStorage(base);
    let stored = copy_value(storage, bucket.wrapping_add(NODE_KEY), key);
    let tag = storage.word(key, 4);
    let reference = if (tag as i32) >= STRING as i32 {
        Some(storage.word(key, 0))
    } else {
        None
    };
    let barrier = object_barrier(
        storage,
        state,
        reference,
        ScriptOwner::Object(table),
        false,
        tag,
    );
    ScriptAssignedKey {
        key: stored,
        barrier,
    }
}

#[repr(C)]
pub struct ScriptTableArrayResize {
    last: u64,
    offset: u64,
    previous: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_table_array(
    base: *mut u8,
    table: u32,
    allocation: u32,
    count: u32,
) -> ScriptTableArrayResize {
    let storage = RecordStorage(base);
    let previous = storage.word(table, 28);
    storage.store(table, 12, allocation);
    let mut offset = u64::from(previous.wrapping_mul(8));
    let mut last = 0;
    if (previous as i32) < (count as i32) {
        let added = count.wrapping_sub(previous);
        for _ in 0..added {
            last = u64::from(storage.word(table, 12)) + offset;
            offset += 8;
            storage.store(last as u32, 4, 0);
        }
    }
    storage.store(table, 28, count);
    ScriptTableArrayResize {
        last,
        offset,
        previous,
    }
}

#[repr(C)]
pub struct ScriptHashExponent {
    exponent: i32,
    bias: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_hash_exponent(
    base: *mut u8,
    count: u32,
) -> ScriptHashExponent {
    let storage = RecordStorage(base);
    let mut index = count.wrapping_sub(1);
    let mut shift = 0;
    while index >= 256 {
        index >>= 8;
        shift += 8;
    }
    let exponent = shift + i32::from(storage.byte(0x8209_0760, index));
    ScriptHashExponent {
        exponent,
        bias: shift - 1,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_hash_power_of_two(exponent: u8) -> u32 {
    1u64.wrapping_shl(u32::from(exponent & 63)) as u32
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_hash_nodes(
    base: *mut u8,
    table: u32,
    nodes: u32,
    count: u32,
) {
    let storage = RecordStorage(base);
    storage.store(table, 16, nodes);
    for index in 0..count as i32 {
        let offset = (index as u32).wrapping_mul(20);
        let node = storage.word(table, 16).wrapping_add(offset);
        storage.store(node, 16, 0);
        storage.store(node, 12, 0);
        storage.store(node, 4, 0);
    }
}

#[repr(C)]
pub struct ScriptTableHashHeader {
    words: u64,
    end: u64,
    bytes: u32,
    nodes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_hash_header(
    base: *mut u8,
    table: u32,
    exponent: u8,
    count: u64,
) -> ScriptTableHashHeader {
    let storage = RecordStorage(base);
    let nodes = storage.word(table, 16);
    storage.field(table, 7).write_volatile(exponent);
    let words = count.wrapping_add(u64::from((count as u32).wrapping_mul(4)));
    let bytes = (words as u32).wrapping_mul(4);
    let end = u64::from(nodes) + u64::from(bytes);
    storage.store(table, 20, end as u32);
    ScriptTableHashHeader {
        words,
        end,
        bytes,
        nodes,
    }
}

#[repr(C)]
pub struct ScriptTableCreation {
    globals: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_table(
    base: *mut u8,
    state: u32,
    table: u32,
    empty_node: u32,
) -> ScriptTableCreation {
    let storage = RecordStorage(base);
    let globals = storage.word(state, 16);
    storage.store(table, 0, storage.word(globals, 28));
    let mark = u32::from(storage.byte(globals, 20));
    storage.store(globals, 28, table);
    storage.field(table, 6).write_volatile(255);
    storage.field(table, 5).write_volatile((mark & 3) as u8);
    storage.field(table, 4).write_volatile(5);
    for offset in [8, 12, 28] {
        storage.store(table, offset, 0);
    }
    storage.field(table, 7).write_volatile(0);
    storage.store(table, 16, empty_node);
    ScriptTableCreation { globals, mark }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_clear_table_histogram(base: *mut u8, histogram: u32) {
    let storage = RecordStorage(base);
    for bin in 0..27 {
        storage.store(histogram, bin * 4, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_add_table_histogram(
    base: *mut u8,
    bin: u32,
    addition: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let count = u64::from(storage.word(bin, 0)) + u64::from(addition);
    storage.store(bin, 0, count as u32);
    count
}

#[repr(C)]
pub struct ScriptArrayOccupancy {
    next_index: u64,
    next_tag: u64,
    occupied: u64,
    last_tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_count_array_slots(
    base: *mut u8,
    table: u32,
    first: u64,
    last: u64,
) -> ScriptArrayOccupancy {
    let storage = RecordStorage(base);
    let array = storage.word(table, 12);
    let mut next_tag = u64::from((first as u32).wrapping_mul(8)) + u64::from(array) - 4;
    let mut last_tag = 0;
    let mut occupied = 0;
    let slots = last.wrapping_sub(first).wrapping_add(1);
    for _ in 0..slots {
        last_tag = storage.word(next_tag as u32, 0);
        occupied += u64::from(last_tag != 0);
        next_tag += 8;
    }
    ScriptArrayOccupancy {
        next_index: first.wrapping_add(slots),
        next_tag,
        occupied,
        last_tag,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_read_mark(base: *mut u8, object: u32) -> u32 {
    u32::from(RecordStorage(base).byte(object, 5))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_clear_white(base: *mut u8, object: u32) -> u32 {
    let storage = RecordStorage(base);
    let previous = storage.byte(object, 5);
    storage.field(object, 5).write_volatile(previous & !3);
    u32::from(previous)
}

#[repr(C)]
pub struct ScriptGcThreadExtent {
    frame: u64,
    top: u32,
    frame_end: u32,
    live_limit: u32,
    last_limit: u32,
    walked_frames: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_thread_extent(
    base: *mut u8,
    thread: u32,
) -> ScriptGcThreadExtent {
    let storage = RecordStorage(base);
    let top = storage.word(thread, 8);
    let frame_end = storage.word(thread, 20);
    let mut frame = u64::from(storage.word(thread, 40));
    let mut live_limit = top;
    let mut last_limit = 0;
    let walked_frames = frame as u32 <= frame_end;
    while frame as u32 <= frame_end {
        last_limit = storage.word(frame as u32, 8);
        live_limit = live_limit.max(last_limit);
        frame += 24;
    }
    ScriptGcThreadExtent {
        frame,
        top,
        frame_end,
        live_limit,
        last_limit,
        walked_frames,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_clear_stack_tail(
    base: *mut u8,
    mut start: u64,
    limit: u32,
) -> u64 {
    let storage = RecordStorage(base);
    while start as u32 <= limit {
        storage.store(start as u32, 4, 0);
        start += 8;
    }
    start
}

#[repr(C)]
pub struct ScriptGcWeakTable {
    previous_table: u32,
    previous_mark: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_link_weak_table(
    base: *mut u8,
    collector: u32,
    table: u32,
    weak_keys: u32,
    weak_values: u32,
) -> ScriptGcWeakTable {
    let storage = RecordStorage(base);
    let previous_mark = u32::from(storage.byte(table, 5));
    let mark = (previous_mark & !24) | (weak_keys << 3) | (weak_values << 4);
    storage.field(table, 5).write_volatile(mark as u8);
    let previous_table = storage.word(collector, 44);
    storage.store(table, 24, previous_table);
    storage.store(collector, 44, table);
    ScriptGcWeakTable {
        previous_table,
        previous_mark,
        mark,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_transfer_gray_list(
    base: *mut u8,
    collector: u32,
    offset: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let list = storage.word(collector, offset);
    storage.store(collector, offset, 0);
    storage.store(collector, 36, list);
    list
}

#[repr(C)]
pub struct ScriptGcFinalizerLink {
    next: u32,
    bytes: u32,
    previous_tail: u32,
    previous_head: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_queue_finalizer(
    base: *mut u8,
    collector: u32,
    link: u32,
    object: u32,
) -> ScriptGcFinalizerLink {
    let storage = RecordStorage(base);
    let next = storage.word(object, 0);
    let bytes = storage.word(object, 16);
    storage
        .field(object, 5)
        .write_volatile(storage.byte(object, 5) | 8);
    storage.store(link, 0, next);
    let previous_tail = storage.word(collector, 48);
    let previous_head = if previous_tail == 0 {
        storage.store(object, 0, object);
        0
    } else {
        let head = storage.word(previous_tail, 0);
        storage.store(object, 0, head);
        storage.store(previous_tail, 0, object);
        head
    };
    storage.store(collector, 48, object);
    ScriptGcFinalizerLink {
        next,
        bytes,
        previous_tail,
        previous_head,
    }
}

#[repr(C)]
pub struct ScriptGcFinalizerColor {
    previous: u32,
    merged: u32,
    final_mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_recolor_finalizer(
    base: *mut u8,
    collector: u32,
    object: u32,
) -> ScriptGcFinalizerColor {
    let storage = RecordStorage(base);
    let previous = u32::from(storage.byte(object, 5));
    let merged = (previous & 0xf8) | (u32::from(storage.byte(collector, 20)) & 7);
    let final_mark = merged & !4;
    storage.field(object, 5).write_volatile(final_mark as u8);
    ScriptGcFinalizerColor {
        previous,
        merged,
        final_mark,
    }
}

#[repr(C)]
pub struct ScriptGcSweepStart {
    allocated: u32,
    white: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_start_sweep(
    base: *mut u8,
    collector: u32,
    marked_bytes: u64,
) -> ScriptGcSweepStart {
    let storage = RecordStorage(base);
    let white = u32::from(storage.byte(collector, 20));
    let allocated = storage.word(collector, 68);
    storage.store(collector, 24, 0);
    storage.store(collector, 32, collector.wrapping_add(28));
    storage.field(collector, 21).write_volatile(2);
    storage.store(collector, 72, allocated.wrapping_sub(marked_bytes as u32));
    storage.field(collector, 20).write_volatile(white as u8 ^ 3);
    ScriptGcSweepStart { allocated, white }
}

#[repr(C)]
pub struct ScriptGcStringBucket {
    next: u64,
    storage: u32,
    allocated: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_next_bucket(
    base: *mut u8,
    collector: u32,
) -> ScriptGcStringBucket {
    let memory = RecordStorage(base);
    let index = memory.word(collector, 24);
    let storage = memory.word(collector, 0);
    let next = u64::from(index) + 1;
    let allocated = memory.word(collector, 68);
    memory.store(collector, 24, next as u32);
    ScriptGcStringBucket {
        next,
        storage,
        allocated,
        offset: index.wrapping_mul(4),
    }
}

#[repr(C)]
pub struct ScriptGcSweepCost {
    delta: u64,
    total: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_gc_account_sweep(
    base: *mut u8,
    collector: u32,
    prior_bytes: u64,
) -> ScriptGcSweepCost {
    let storage = RecordStorage(base);
    let delta = u64::from(storage.word(collector, 72)).wrapping_sub(prior_bytes);
    let total = delta.wrapping_add(u64::from(storage.word(collector, 68)));
    storage.store(collector, 72, total as u32);
    ScriptGcSweepCost { delta, total }
}

#[repr(C)]
pub struct ScriptFrameRelocation {
    delta: u64,
    words: u64,
    index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_relocate_call_frames(
    base: *mut u8,
    state: u32,
    count: u64,
    old_frames: u32,
    new_frames: u64,
) -> ScriptFrameRelocation {
    let storage = RecordStorage(base);
    let active = storage.word(state, 20);
    let delta = u64::from(active).wrapping_sub(u64::from(old_frames));
    let index = ((delta as i32) / 24) as u32;
    let words = count.wrapping_add(u64::from((count as u32).wrapping_mul(2)));
    let used_bytes = index.wrapping_mul(24);
    let bytes = (words as u32).wrapping_mul(8);
    storage.store(state, 40, new_frames as u32);
    storage.store(state, 48, count as u32);
    storage.store(
        state,
        36,
        (new_frames as u32).wrapping_add(bytes).wrapping_sub(24),
    );
    storage.store(state, 20, (new_frames as u32).wrapping_add(used_bytes));
    ScriptFrameRelocation {
        delta,
        words,
        index,
    }
}

#[repr(C)]
pub struct ScriptDebugEvent {
    top_delta: u64,
    limit_delta: u64,
    frame_delta: u64,
    frame: u32,
    stack: u32,
    top: u32,
    frame_limit: u32,
    frames: u32,
    frame_index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_event(
    base: *mut u8,
    state: u32,
    event_record: u32,
    event: u32,
    line: u32,
) -> ScriptDebugEvent {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 20);
    let stack = storage.word(state, 32);
    let top = storage.word(state, 8);
    let frame_limit = storage.word(frame, 8);
    let frames = if event == 4 {
        0
    } else {
        storage.word(state, 40)
    };
    let frame_delta = u64::from(frame).wrapping_sub(u64::from(frames));
    let frame_index = if event == 4 {
        0
    } else {
        ((frame_delta as i32) / 24) as u32
    };
    storage.store(event_record, 0, event);
    storage.store(event_record, 20, line);
    storage.store(event_record, 96, frame_index);
    ScriptDebugEvent {
        top_delta: u64::from(top).wrapping_sub(u64::from(stack)),
        limit_delta: u64::from(frame_limit).wrapping_sub(u64::from(stack)),
        frame_delta,
        frame,
        stack,
        top,
        frame_limit,
        frames,
        frame_index,
    }
}

#[repr(C)]
pub struct ScriptDebugEventLimit {
    frame_limit: u64,
    frame: u32,
    top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_debug_event_limit(
    base: *mut u8,
    state: u32,
) -> ScriptDebugEventLimit {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let frame = storage.word(state, 20);
    let frame_limit = u64::from(top) + 160;
    storage.store(frame, 8, frame_limit as u32);
    storage.field(state, 55).write_volatile(0);
    ScriptDebugEventLimit {
        frame_limit,
        frame,
        top,
    }
}

#[repr(C)]
pub struct ScriptDebugEventRestored {
    limit_delta: u64,
    top_delta: u64,
    frame: u32,
    stack: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_restore_debug_event_limit(
    base: *mut u8,
    state: u32,
    frame_delta: u64,
    top_delta: u64,
) -> ScriptDebugEventRestored {
    let storage = RecordStorage(base);
    let stack = storage.word(state, 32);
    let frame = storage.word(state, 20);
    let limit_delta = u64::from(stack).wrapping_add(frame_delta);
    storage.field(state, 55).write_volatile(1);
    storage.store(frame, 8, limit_delta as u32);
    let stack = storage.word(state, 32);
    let top_delta = u64::from(stack).wrapping_add(top_delta);
    storage.store(state, 8, top_delta as u32);
    ScriptDebugEventRestored {
        limit_delta,
        top_delta,
        frame,
        stack,
    }
}

#[repr(C)]
pub struct ScriptInternRebucket {
    old_table: u32,
    old_count: u32,
    last_offset: u32,
    moved: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_rebucket_strings(
    base: *mut u8,
    globals: u32,
    replacement: u32,
    count: u64,
) -> ScriptInternRebucket {
    let storage = RecordStorage(base);
    for i in 0..(count as i32).max(0) as u32 {
        storage.store(replacement, i * 4, 0);
    }
    let old_table = storage.word(globals, 0);
    let old_count = storage.word(globals, 8);
    let mask = count.wrapping_sub(1);
    let mut last_offset = 0;
    let mut moved = false;
    for i in 0..(old_count as i32).max(0) as u32 {
        let mut entry = storage.word(old_table, i * 4);
        while entry != 0 {
            let hash = u64::from(storage.word(entry, 8));
            let next = storage.word(entry, 0);
            last_offset = ((hash & mask) as u32).wrapping_mul(4);
            storage.store(entry, 0, storage.word(replacement, last_offset));
            storage.store(replacement, last_offset, entry);
            entry = next;
            moved = true;
        }
    }
    ScriptInternRebucket {
        old_table,
        old_count,
        last_offset,
        moved,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_publish_intern_table(
    base: *mut u8,
    globals: u32,
    buckets: u32,
    count: u32,
) {
    let storage = RecordStorage(base);
    storage.store(globals, 8, count);
    storage.store(globals, 0, buckets);
}

#[repr(C)]
pub struct ScriptInternHeader {
    globals: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_intern_string(
    base: *mut u8,
    state: u32,
    string: u32,
    length: u32,
    hash: u32,
) -> ScriptInternHeader {
    let storage = RecordStorage(base);
    storage.store(string, 12, length);
    storage.store(string, 8, hash);
    let globals = storage.word(state, 16);
    let mark = u32::from(storage.byte(globals, 20));
    storage.field(string, 5).write_volatile((mark & 3) as u8);
    storage.field(string, 4).write_volatile(4);
    storage.field(string, 6).write_volatile(0);
    ScriptInternHeader { globals, mark }
}

#[repr(C)]
pub struct ScriptInternInsertion {
    mask: u64,
    bucket: u64,
    count: u64,
    globals: u32,
    buckets: u32,
    capacity: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_link_intern_string(
    base: *mut u8,
    state: u32,
    string: u32,
    length: u32,
    hash: u64,
) -> ScriptInternInsertion {
    let storage = RecordStorage(base);
    storage
        .field(string, length.wrapping_add(16))
        .write_volatile(0);
    let globals = storage.word(state, 16);
    let buckets = storage.word(globals, 0);
    let mask = u64::from(storage.word(globals, 8)).wrapping_sub(1);
    let bucket = hash & mask;
    let offset = (bucket as u32).wrapping_mul(4);
    storage.store(string, 0, storage.word(buckets, offset));
    let buckets = storage.word(globals, 0);
    storage.store(buckets, offset, string);
    let capacity = storage.word(globals, 8);
    let count = u64::from(storage.word(globals, 4)) + 1;
    storage.store(globals, 4, count as u32);
    ScriptInternInsertion {
        mask,
        bucket,
        count,
        globals,
        buckets,
        capacity,
    }
}

#[repr(C)]
pub struct ScriptMetamethod {
    table: u32,
    type_table: u32,
    type_offset: u32,
    registry: u32,
    key_offset: u32,
    key: u32,
    object_table: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_find_metamethod(
    base: *mut u8,
    state: u32,
    value: u32,
    event: u32,
) -> ScriptMetamethod {
    let storage = RecordStorage(base);
    let tag = storage.word(value, 4);
    let object_table = tag == 5 || tag == 7;
    let mut result = ScriptMetamethod {
        table: 0,
        type_table: 0,
        type_offset: 0,
        registry: 0,
        key_offset: 0,
        key: 0,
        object_table,
    };
    result.table = if object_table {
        storage.word(storage.word(value, 0), 8)
    } else {
        result.type_table = storage.word(state, 16);
        result.type_offset = tag.wrapping_add(31).wrapping_mul(4);
        storage.word(result.type_table, result.type_offset)
    };
    if result.table != 0 {
        result.registry = storage.word(state, 16);
        result.key_offset = event.wrapping_add(40).wrapping_mul(4);
        result.key = storage.word(result.registry, result.key_offset);
    }
    result
}

#[repr(C)]
pub struct MissingMetamethod {
    tag: u32,
    previous: u32,
    mask: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_mark_missing_method(
    base: *mut u8,
    table: u32,
    resolved: u32,
    event: u32,
) -> MissingMetamethod {
    let storage = RecordStorage(base);
    let tag = storage.word(resolved, 4);
    let mut result = MissingMetamethod {
        tag,
        previous: 0,
        mask: 0,
    };
    if tag == 0 {
        result.previous = u32::from(storage.byte(table, 6));
        result.mask = 1u32.checked_shl(event & 63).unwrap_or(0);
        storage
            .field(table, 6)
            .write_volatile((result.previous | result.mask) as u8);
    }
    result
}

#[repr(C)]
pub struct ScriptMetatableUpdate {
    table: u32,
    tag: u32,
    value_tag: u32,
    target: u32,
    global_state: u32,
    offset: u32,
    barrier: ScriptWriteBarrier,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_assign_metatable(
    base: *mut u8,
    state: u32,
    value: u32,
) -> ScriptMetatableUpdate {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let top_value = top.wrapping_sub(8);
    let value_tag = storage.word(top_value, 4);
    let table = if value_tag == 0 {
        0
    } else {
        storage.word(top_value, 0)
    };
    let tag = storage.word(value, 4);
    let (target, global_state, offset, referent) = if tag == 5 || tag == 7 {
        let object = storage.word(value, 0);
        storage.store(object, 8, table);
        (object, 0, 0, (table != 0).then_some(table))
    } else {
        let offset = tag.wrapping_add(31).wrapping_mul(4);
        let globals = storage.word(state, 16);
        storage.store(globals, offset, table);
        (0, globals, offset, None)
    };
    let barrier = object_barrier(
        storage,
        state,
        referent,
        ScriptOwner::Object(target),
        tag == 7,
        tag,
    );
    ScriptMetatableUpdate {
        table,
        tag,
        value_tag,
        target,
        global_state,
        offset,
        barrier,
    }
}

#[repr(C)]
pub struct ScriptString {
    object: u32,
    length: u32,
    data: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_string_data(
    base: *mut u8,
    value: u32,
    length_out: u32,
) -> ScriptString {
    let storage = RecordStorage(base);
    let length = if length_out == 0 {
        0
    } else {
        let first = storage.word(value, 0);
        let length = storage.word(first, 12);
        storage.store(length_out, 0, length);
        length
    };
    let object = storage.word(value, 0);
    ScriptString {
        object,
        length,
        data: u64::from(object) + 16,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_frame_string_length(base: *mut u8, value: u32) -> u64 {
    let storage = RecordStorage(base);
    u64::from(storage.word(storage.word(value, 0), 12))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_frame_user_size(base: *mut u8, value: u32) -> u64 {
    let storage = RecordStorage(base);
    u64::from(storage.word(storage.word(value, 0), 16))
}

#[repr(C)]
pub struct ScriptNameRecord {
    difference: u64,
    length: u64,
    start: u64,
    owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_name_record(
    base: *mut u8,
    builder: u64,
) -> ScriptNameRecord {
    let storage = RecordStorage(base);
    let difference = u64::from(storage.word(builder as u32, 0)).wrapping_sub(builder);
    ScriptNameRecord {
        difference,
        length: difference.wrapping_sub(12),
        start: builder.wrapping_add(12),
        owner: storage.word(builder as u32, 8),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_finish_name_record(
    base: *mut u8,
    builder: u32,
    start: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let count = u64::from(storage.word(builder, 4)) + 1;
    storage.store(builder, 0, start);
    storage.store(builder, 4, count as u32);
    count
}

#[repr(C)]
pub struct ScriptTypeName {
    name: u64,
    offset: u32,
    missing: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_type_name(
    base: *mut u8,
    value: u32,
    no_value: u32,
    names: u32,
    missing_name: u64,
) -> ScriptTypeName {
    let storage = RecordStorage(base);
    if value == no_value {
        return ScriptTypeName {
            name: missing_name,
            offset: 0,
            missing: true,
        };
    }
    let tag = storage.word(value, 4);
    if tag == u32::MAX {
        return ScriptTypeName {
            name: missing_name,
            offset: 0,
            missing: true,
        };
    }
    let offset = tag.wrapping_mul(4);
    ScriptTypeName {
        name: u64::from(storage.word(names, offset)),
        offset,
        missing: false,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_format_args(
    base: *mut u8,
    frame: u32,
    args: *const [u64; 6],
) {
    let storage = RecordStorage(base);
    #[repr(C, packed)]
    struct Word(u64);
    for (index, value) in (*args).iter().enumerate() {
        storage
            .field(frame, 32 + index as u32 * 8)
            .cast::<Word>()
            .write_volatile(Word(value.to_be()));
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_nil(base: *mut u8, state: u32) -> u64 {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    storage.store(top, 4, 0);
    crate::ui_script_values::fable2_ui_script_step_top(base, state, 8)
}

#[repr(C)]
pub struct ScriptLibraryArgument {
    slot: u64,
    top: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_library_argument(
    base: *mut u8,
    state: u32,
    offset: u32,
    no_value: u32,
) -> ScriptLibraryArgument {
    let storage = RecordStorage(base);
    let first = storage.word(state, 12);
    let top = storage.word(state, 8);
    let slot = u64::from(first) + u64::from(offset);
    let tag = if (slot as u32) < top && slot as u32 != no_value {
        storage.word(slot as u32, 4)
    } else {
        0
    };
    ScriptLibraryArgument { slot, top, tag }
}

#[repr(C)]
pub struct ScriptLibraryStack {
    initial_limit: u64,
    final_limit: u64,
    next: u64,
    top: u32,
    padded: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_pad_library_stack(
    base: *mut u8,
    state: u32,
    bytes: u32,
) -> ScriptLibraryStack {
    let storage = RecordStorage(base);
    let first = storage.word(state, 12);
    let top = storage.word(state, 8);
    let initial_limit = u64::from(first) + u64::from(bytes);
    let mut limit = initial_limit;
    let mut next = u64::from(top);
    while (next as u32) < limit as u32 {
        next = fable2_ui_script_push_nil(base, state);
        limit = u64::from(storage.word(state, 12)) + u64::from(bytes);
    }
    let final_limit = u64::from(storage.word(state, 12)) + u64::from(bytes);
    storage.store(state, 8, final_limit as u32);
    ScriptLibraryStack {
        initial_limit,
        final_limit,
        next,
        top,
        padded: top < initial_limit as u32,
    }
}

#[repr(C)]
pub struct ScriptLibraryBoolean {
    top: u64,
    slot: u32,
    leading: u32,
    boolean: u32,
}

unsafe fn push_library_status(
    base: *mut u8,
    state: u32,
    result: u32,
    invert: bool,
) -> ScriptLibraryBoolean {
    let storage = RecordStorage(base);
    let leading = result.leading_zeros();
    let boolean = u32::from((result != 0) ^ invert);
    let slot = storage.word(state, 8);
    storage.store(slot, 4, 1);
    storage.store(slot, 0, boolean);
    let top = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptLibraryBoolean {
        top,
        slot,
        leading,
        boolean,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_library_boolean(
    base: *mut u8,
    state: u32,
    result: u32,
) -> ScriptLibraryBoolean {
    push_library_status(base, state, result, false)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_protected_call_status(
    base: *mut u8,
    state: u32,
    result: u32,
) -> ScriptLibraryBoolean {
    push_library_status(base, state, result, true)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_protected_call_frame(
    base: *mut u8,
    state: u32,
    record: u32,
    function: u64,
) -> u64 {
    let storage = RecordStorage(base);
    storage.store(record, 0, function as u32);
    storage.store(record, 4, u32::MAX);
    function.wrapping_sub(u64::from(storage.word(state, 32)))
}

#[repr(C)]
pub struct ScriptLibraryMove {
    from: u64,
    next: u64,
    to: u32,
    value: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_library_pair(
    base: *mut u8,
    state: u32,
    source: u32,
) -> ScriptLibraryMove {
    let storage = RecordStorage(base);
    let (from, to, next, value, tag);
    if source == state {
        to = storage.word(state, 8);
        from = u64::from(to);
        value = storage.word(to, u32::MAX - 15);
        storage.store(to, 0, value);
        tag = storage.word(to, u32::MAX - 11);
        storage.store(to, 4, tag);
        next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    } else {
        from = u64::from(storage.word(source, 8)).wrapping_sub(8);
        storage.store(source, 8, from as u32);
        to = storage.word(state, 8);
        next = u64::from(to) + 8;
        storage.store(state, 8, next as u32);
        value = storage.word(from as u32, 0);
        storage.store(to, 0, value);
        tag = storage.word(from as u32, 4);
        storage.store(to, 4, tag);
    }
    ScriptLibraryMove {
        from,
        next,
        to,
        value,
        tag,
    }
}

#[repr(C)]
pub struct ScriptDebugFrame {
    address: u64,
    table: u32,
    doubled: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_frame(
    base: *mut u8,
    state: u32,
    record: u32,
) -> ScriptDebugFrame {
    let storage = RecordStorage(base);
    let index = storage.word(record, 96);
    let table = storage.word(state, 40);
    let doubled = index.wrapping_mul(2);
    let offset = index.wrapping_add(doubled).wrapping_mul(8);
    let address = u64::from(table) + u64::from(offset);
    ScriptDebugFrame {
        address,
        table,
        doubled,
        offset,
    }
}

#[repr(C)]
pub struct ScriptDebugLocalValue {
    limit: u64,
    slot: u64,
    next: u64,
    top: u32,
    value: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_get_debug_local(
    base: *mut u8,
    state: u32,
    frame: u32,
    index: u32,
) -> ScriptDebugLocalValue {
    let storage = RecordStorage(base);
    let values = storage.word(frame, 0);
    let top = storage.word(state, 8);
    let limit = u64::from(values) + u64::from(index.wrapping_mul(8));
    let slot = limit.wrapping_sub(8);
    let value = storage.word(slot as u32, 0);
    storage.store(top, 0, value);
    let tag = storage.word(slot as u32, 4);
    storage.store(top, 4, tag);
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptDebugLocalValue {
        limit,
        slot,
        next,
        top,
        value,
        tag,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_debug_local(
    base: *mut u8,
    state: u32,
    frame: u32,
    index: u32,
) -> ScriptDebugLocalValue {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let values = storage.word(frame, 0);
    let limit = u64::from(index.wrapping_mul(8)) + u64::from(values);
    let slot = limit.wrapping_sub(8);
    let value = storage.word(top, u32::MAX - 7);
    storage.store(slot as u32, 0, value);
    let tag = storage.word(top, u32::MAX - 3);
    storage.store(slot as u32, 4, tag);
    ScriptDebugLocalValue {
        limit,
        slot,
        next: 0,
        top,
        value,
        tag,
    }
}

#[repr(C)]
pub struct ScriptDebugClosure {
    first: u32,
    top: u32,
    slot: u32,
    tag: u32,
    closure: u32,
    native_closure: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_closure(
    base: *mut u8,
    state: u32,
    no_value: u32,
) -> ScriptDebugClosure {
    let storage = RecordStorage(base);
    let first = storage.word(state, 12);
    let top = storage.word(state, 8);
    let slot = if first < top { first } else { no_value };
    let tag = storage.word(slot, 4);
    let (closure, native_closure) = if tag == 6 {
        let closure = storage.word(slot, 0);
        (closure, u32::from(storage.byte(closure, 6)))
    } else {
        (0, 0)
    };
    ScriptDebugClosure {
        first,
        top,
        slot,
        tag,
        closure,
        native_closure,
    }
}

#[repr(C)]
pub struct ScriptDebugInfoField {
    key: i64,
    value: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_info_field(
    base: *mut u8,
    frame: u64,
    source: u64,
    field: usize,
) -> ScriptDebugInfoField {
    let storage = RecordStorage(base);
    let (key, value) = match field {
        0 => (
            -2112946176 + 11180,
            u64::from(storage.word(frame as u32, 16)),
        ),
        1 => (-2112946176 + 11188, frame.wrapping_add(36)),
        2 => (
            -2112946176 + 11200,
            u64::from(storage.word(frame as u32, 28)),
        ),
        3 => (
            -2112946176 + 11212,
            u64::from(storage.word(frame as u32, 32)),
        ),
        4 => (
            -2112946176 + 11228,
            u64::from(storage.word(frame as u32, 12)),
        ),
        5 => (
            -2112946176 + 11236,
            u64::from(storage.word(frame as u32, 20)),
        ),
        6 => (
            -2112946176 + 11248,
            u64::from(storage.word(frame as u32, 24)),
        ),
        7 => (
            -2113273856 + 30136,
            u64::from(storage.word(frame as u32, 4)),
        ),
        8 => (
            -2112946176 + 11256,
            u64::from(storage.word(frame as u32, 8)),
        ),
        9 => (-2112946176 + 11268, source),
        10 => (-2112946176 + 11280, source),
        _ => unreachable!(),
    };
    ScriptDebugInfoField { key, value }
}

#[repr(C)]
pub struct ScriptDebugRegistryKey {
    top: u64,
    global: u32,
    registry: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_registry_key(
    base: *mut u8,
    state: u32,
    key: u32,
    tag_first: bool,
) -> ScriptDebugRegistryKey {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8);
    if tag_first {
        storage.store(slot, 4, 2);
        storage.store(slot, 0, key);
    } else {
        storage.store(slot, 0, key);
        storage.store(slot, 4, 2);
    }
    let global = storage.word(state, 16);
    let top = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    let registry = storage.word(global, 92);
    ScriptDebugRegistryKey {
        top,
        global,
        registry,
    }
}

#[repr(C)]
pub struct ScriptDebugHookRecord {
    next: u64,
    slot: u32,
    registry: u32,
    payload: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_hook_record(
    base: *mut u8,
    state: u32,
    record: u32,
) -> ScriptDebugHookRecord {
    let storage = RecordStorage(base);
    let previous = storage.word(state, 8);
    let value = copy_value(storage, previous.wrapping_sub(8), record);
    let slot = storage.word(state, 8);
    storage.store(slot, 0, state);
    storage.store(slot, 4, 2);
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    let registry = storage.word(next as u32, u32::MAX - 15);
    ScriptDebugHookRecord {
        next,
        slot,
        registry,
        payload: value.payload,
        tag: value.kind,
    }
}

#[repr(C)]
pub struct ScriptDebugHookEvent {
    event: u32,
    offset: u32,
    name: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_hook_event(
    base: *mut u8,
    record: u32,
    names: u32,
) -> ScriptDebugHookEvent {
    let storage = RecordStorage(base);
    let event = storage.word(record, 0);
    let offset = event.wrapping_mul(4);
    let name = storage.word(names, offset);
    ScriptDebugHookEvent {
        event,
        offset,
        name,
    }
}

#[repr(C)]
pub struct ScriptDebugHookLine {
    line: i32,
    slot: u32,
    raw: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_hook_line(
    base: *mut u8,
    state: u32,
    record: u32,
    scratch: u32,
) -> ScriptDebugHookLine {
    let storage = RecordStorage(base);
    let line = storage.word(record, 20) as i32;
    let slot = storage.word(state, 8);
    let raw = (line as f32).to_bits();
    if line >= 0 {
        storage.store_wide(scratch, 0, line as u64);
        storage.store(slot, 0, raw);
        storage.store(slot, 4, 3);
    } else {
        storage.store(slot, 4, 0);
    }
    ScriptDebugHookLine { line, slot, raw }
}

#[repr(C)]
pub struct ScriptDebugTablePair {
    next: u64,
    payload: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_debug_table_pair(
    base: *mut u8,
    state: u32,
    key: u32,
) -> ScriptDebugTablePair {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8);
    storage.store(slot, 0, key);
    storage.store(slot, 4, 2);
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    let value = copy_value(storage, next as u32, (next as u32).wrapping_sub(16));
    let end = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptDebugTablePair {
        next: end,
        payload: value.payload,
        tag: value.kind,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_store_hook_settings(
    base: *mut u8,
    state: u32,
    callback: u32,
    count: u32,
    mask: u32,
) {
    let storage = RecordStorage(base);
    storage.store(state, 64, callback);
    storage.store(state, 56, count);
    storage.store(state, 60, count);
    storage.field(state, 54).write_volatile(mask as u8);
}

#[repr(C)]
pub struct ScriptDebugThreadReference {
    next: u64,
    slot: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_thread_reference(
    base: *mut u8,
    state: u32,
    tag_first: bool,
    tag: u32,
) -> ScriptDebugThreadReference {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8);
    if tag_first {
        storage.store(slot, 4, tag);
        storage.store(slot, 0, state);
    } else {
        storage.store(slot, 0, state);
        storage.store(slot, 4, tag);
    }
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptDebugThreadReference { next, slot }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_write_hook_mask(
    base: *mut u8,
    output: u32,
    mask: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let mut length = 0;
    for (flag, byte) in [(1, b'c'), (2, b'r'), (4, b'l')] {
        if mask & flag != 0 {
            storage.field(output, length).write_volatile(byte);
            length += 1;
        }
    }
    storage.field(output, length).write_volatile(0);
    length
}

#[repr(C)]
pub struct ScriptDebugHookCount {
    next: u64,
    before: u64,
    count: i32,
    slot: u32,
    raw: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_hook_count(
    base: *mut u8,
    state: u32,
    thread: u32,
    scratch: u32,
) -> ScriptDebugHookCount {
    let storage = RecordStorage(base);
    let count = storage.word(thread, 56) as i32;
    let slot = storage.word(state, 8);
    let raw = (count as f32).to_bits();
    storage.store_wide(scratch, 0, i64::from(count) as u64);
    storage.store(slot, 0, raw);
    storage.store(slot, 4, 3);
    let before = u64::from(storage.word(state, 8));
    let next = before + 8;
    storage.store(state, 8, next as u32);
    ScriptDebugHookCount {
        next,
        before,
        count,
        slot,
        raw,
    }
}

#[repr(C)]
pub struct ScriptDebugConsoleComparison {
    input: u64,
    command: u64,
    difference: i64,
    last: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_compare_debug_command(
    base: *mut u8,
    mut input: u64,
    mut command: u64,
) -> ScriptDebugConsoleComparison {
    let storage = RecordStorage(base);
    loop {
        let left = storage.byte(input as u32, 0);
        let last = u32::from(storage.byte(command as u32, 0));
        let difference = i64::from(left) - i64::from(last);
        if left != 0 {
            input = input.wrapping_add(1);
            command = command.wrapping_add(1);
        }
        if left == 0 || difference != 0 {
            return ScriptDebugConsoleComparison {
                input,
                command,
                difference,
                last,
            };
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prepare_debug_command(
    base: *mut u8,
    buffer: u32,
    descriptor: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let length = crate::ui_pool::fable2_ui_measure_pool_string(base, buffer);
    storage.store(descriptor, 0, buffer);
    storage.store(descriptor, 4, length);
    length
}

#[repr(C)]
pub struct ScriptDebugConsoleCall {
    function: i64,
    base: u32,
    displacement: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prepare_debug_call(
    base: *mut u8,
    state: u32,
    descriptor: u32,
) -> ScriptDebugConsoleCall {
    let storage = RecordStorage(base);
    let function = i64::from(storage.word(state, 8)) - 8;
    storage.store(descriptor, 4, 0);
    let stack_base = storage.word(state, 32);
    storage.store(descriptor, 0, function as u32);
    let displacement = (function as u64).wrapping_sub(u64::from(stack_base));
    ScriptDebugConsoleCall {
        function,
        base: stack_base,
        displacement,
    }
}

#[repr(C)]
pub struct ScriptLibraryPush {
    next: u64,
    top: u32,
    value: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_stack_relative(
    base: *mut u8,
    state: u32,
    offset: i32,
) -> ScriptLibraryPush {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let copied = copy_value(storage, top, top.wrapping_add_signed(offset));
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptLibraryPush {
        next,
        top,
        value: copied.payload,
        tag: copied.kind,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_library_value(
    base: *mut u8,
    state: u32,
    source: u32,
) -> ScriptLibraryPush {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let copied = copy_value(storage, top, source);
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptLibraryPush {
        next,
        top,
        value: copied.payload,
        tag: copied.kind,
    }
}

#[repr(C)]
pub struct ScriptLibraryNumericResult {
    next: u64,
    slot: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_library_number(
    base: *mut u8,
    state: u32,
    number: f64,
) -> ScriptLibraryNumericResult {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8);
    storage.store(slot, 0, (number as f32).to_bits());
    storage.store(slot, 4, 3);
    let next = crate::ui_script_values::fable2_ui_script_step_top(base, state, 8);
    ScriptLibraryNumericResult { next, slot }
}

#[repr(C)]
pub struct ScriptLibraryIteratorCapture {
    closure: u32,
    captures: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_library_iterator_capture(
    base: *mut u8,
    state: u32,
) -> ScriptLibraryIteratorCapture {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 20);
    let function = storage.word(frame, 4);
    let closure = storage.word(function, 0);
    let captures = u32::from(storage.byte(closure, 7));
    ScriptLibraryIteratorCapture { closure, captures }
}

#[repr(C)]
pub struct ScriptLibraryArrayNext {
    negated_tag: u64,
    nonempty: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_array_next_result(tag: u64) -> ScriptLibraryArrayNext {
    ScriptLibraryArrayNext {
        negated_tag: tag.wrapping_neg(),
        nonempty: if tag as u32 == 0 { 0 } else { u64::MAX },
    }
}

#[repr(C)]
pub struct ScriptLibraryArrayRange {
    delta: u64,
    count: u64,
    carry: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_library_array_range(
    first: u64,
    last: u64,
) -> ScriptLibraryArrayRange {
    let delta = last.wrapping_sub(first);
    ScriptLibraryArrayRange {
        delta,
        count: delta.wrapping_add(1),
        carry: delta as u32 == u32::MAX,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_library_select_index(index: u64, count: u64) -> u64 {
    if (index as i32) < 0 {
        index.wrapping_add(count)
    } else if (index as i32) > (count as i32) {
        count
    } else {
        index
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_set_library_load_buffer(
    base: *mut u8,
    record: u32,
    data: u32,
) -> u32 {
    let storage = RecordStorage(base);
    let length = storage.word(record, 0);
    storage.store(record, 0, data);
    storage.store(record, 4, length);
    length
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_gc_total(remainder: f64, scale: f64, blocks: f64) -> f64 {
    f64::from(remainder.mul_add(scale, blocks) as f32)
}

#[repr(C)]
pub struct ScriptLibraryNumberSuffix {
    string: u32,
    byte: u32,
    offset: u32,
    category: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_library_number_suffix(
    base: *mut u8,
    output: u32,
    table: u32,
) -> ScriptLibraryNumberSuffix {
    let storage = RecordStorage(base);
    let string = storage.word(output, 0);
    let byte = u32::from(storage.byte(string, 0));
    let classification = fable2_ui_script_classify_scanner_character(base, table, byte);
    ScriptLibraryNumberSuffix {
        string,
        byte,
        offset: classification.offset,
        category: classification.category,
    }
}

#[repr(C)]
pub struct ScriptTracebackLevel {
    difference: u64,
    leading: u32,
    depth: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_traceback_level(
    source: u64,
    state: u64,
) -> ScriptTracebackLevel {
    let difference = source.wrapping_sub(state);
    let leading = (difference as u32).leading_zeros();
    let depth = u32::from(difference as u32 == 0);
    ScriptTracebackLevel {
        difference,
        leading,
        depth,
    }
}

#[repr(u32)]
pub enum ScriptTracebackFrameKind {
    Named,
    MainChunk,
    Native,
    Lua,
}

#[repr(C)]
pub struct ScriptTracebackFrame {
    text: u32,
    character: u32,
    name: u32,
    definition_line: u32,
    kind: ScriptTracebackFrameKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_traceback_frame(
    base: *mut u8,
    record: u32,
) -> ScriptTracebackFrame {
    let storage = RecordStorage(base);
    let name_kind = storage.word(record, 8);
    let name_character = u32::from(storage.byte(name_kind, 0));
    if name_character != 0 {
        return ScriptTracebackFrame {
            text: name_kind,
            character: name_character,
            name: storage.word(record, 4),
            definition_line: 0,
            kind: ScriptTracebackFrameKind::Named,
        };
    }
    let what = storage.word(record, 12);
    let character = u32::from(storage.byte(what, 0));
    let kind = match character {
        109 => ScriptTracebackFrameKind::MainChunk,
        67 | 116 => ScriptTracebackFrameKind::Native,
        _ => ScriptTracebackFrameKind::Lua,
    };
    ScriptTracebackFrame {
        text: what,
        character,
        name: 0,
        definition_line: storage.word(record, 28),
        kind,
    }
}

#[repr(C)]
pub struct ScriptOptionMatch {
    index: u64,
    option: u64,
    input_cursor: u64,
    difference: u64,
    input_byte: u8,
    compared: bool,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_script_option(
    base: *mut u8,
    options: u32,
    input: u64,
) -> ScriptOptionMatch {
    let memory = RecordStorage(base);
    let mut result = ScriptOptionMatch {
        index: 0,
        option: 0,
        input_cursor: 0,
        difference: 0,
        input_byte: 0,
        compared: false,
        found: false,
    };
    loop {
        result.option = u64::from(memory.word(options, (result.index as u32) << 2));
        if result.option == 0 {
            return result;
        }
        result.input_cursor = input;
        result.compared = true;
        loop {
            let option_byte = memory.byte(result.option as u32, 0);
            result.input_byte = memory.byte(result.input_cursor as u32, 0);
            result.difference = u64::from(option_byte).wrapping_sub(u64::from(result.input_byte));
            if option_byte != 0 {
                result.option = result.option.wrapping_add(1);
                result.input_cursor = result.input_cursor.wrapping_add(1);
            }
            if option_byte == 0 || result.difference != 0 {
                break;
            }
        }
        if result.difference == 0 {
            result.found = true;
            return result;
        }
        result.index = result.index.wrapping_add(1);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_count_script_entries(base: *mut u8, entries: u32) -> u64 {
    let memory = RecordStorage(base);
    let mut count = 0_u64;
    while memory.word(entries, (count as u32).wrapping_mul(8)) != 0 {
        count += 1;
    }
    count
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_arithmetic(operation: u32, left: f64, right: f64) -> f64 {
    let result = match operation {
        0 => right + left,
        1 => left - right,
        2 => right * left,
        3 => left / right,
        6 => return f64::from_bits(left.to_bits() ^ (1 << 63)),
        _ => return 0.0,
    };
    f64::from(result as f32)
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_arithmetic_remainder(
    left: f64,
    right: f64,
    quotient: f64,
) -> f64 {
    -quotient.mul_add(right, -left)
}

#[repr(C)]
pub struct ScriptOpenUpvalueColor {
    white: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_pop_open_upvalue(
    base: *mut u8,
    state: u32,
    globals: u32,
    node: u32,
) -> ScriptOpenUpvalueColor {
    let storage = RecordStorage(base);
    storage.store(state, 84, storage.word(node, 0));
    let white = u32::from(storage.byte(globals, 20));
    let mark = u32::from(storage.byte(node, 5));
    ScriptOpenUpvalueColor { white, mark }
}

#[repr(C)]
pub struct ScriptOpenUpvalueLink {
    previous: u32,
    next: u32,
    previous_after: u32,
    next_after: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_unlink_open_upvalue(
    base: *mut u8,
    node: u32,
) -> ScriptOpenUpvalueLink {
    let storage = RecordStorage(base);
    let previous = storage.word(node, 12);
    let next = storage.word(node, 16);
    storage.store(next, 12, previous);
    let previous_after = storage.word(node, 12);
    let next_after = storage.word(node, 16);
    storage.store(previous_after, 16, next_after);
    ScriptOpenUpvalueLink {
        previous,
        next,
        previous_after,
        next_after,
    }
}

#[repr(C)]
pub struct ScriptClosedUpvalueValue {
    previous: u32,
    next: u32,
    source: u32,
    value: u32,
    tag: u32,
    globals: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_close_upvalue(
    base: *mut u8,
    state: u32,
    node: u32,
) -> ScriptClosedUpvalueValue {
    let storage = RecordStorage(base);
    let link = fable2_ui_script_unlink_open_upvalue(base, node);
    let source = storage.word(node, 8);
    let value = storage.word(source, 0);
    storage.store(node, 12, value);
    let tag = storage.word(source, 4);
    storage.store(node, 16, tag);
    storage.store(node, 8, node.wrapping_add(12));
    let globals = storage.word(state, 16);
    storage.store(node, 0, storage.word(globals, 28));
    storage.store(globals, 28, node);
    let mark = u32::from(storage.byte(node, 5));
    ScriptClosedUpvalueValue {
        previous: link.previous_after,
        next: link.next_after,
        source,
        value,
        tag,
        globals,
        mark,
    }
}

#[repr(C)]
pub struct ScriptPrototypeArray {
    count: u32,
    bytes: u32,
    pointer: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prototype_array(
    base: *mut u8,
    prototype: u32,
    pointer_field: u32,
    count_field: u32,
    stride: u32,
) -> ScriptPrototypeArray {
    let storage = RecordStorage(base);
    let count = storage.word(prototype, count_field);
    let pointer = storage.word(prototype, pointer_field);
    ScriptPrototypeArray {
        count,
        bytes: count.wrapping_mul(stride),
        pointer,
    }
}

#[repr(C)]
pub struct ScriptPrototypeCreation {
    allocated: u64,
    globals: u32,
    previous: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_initialize_prototype(
    base: *mut u8,
    state: u32,
    allocator: u32,
    prototype: u32,
) -> ScriptPrototypeCreation {
    let storage = RecordStorage(base);
    let allocated = u64::from(storage.word(allocator, 68)) + 76;
    storage.store(allocator, 68, allocated as u32);
    let globals = storage.word(state, 16);
    let previous = storage.word(globals, 28);
    storage.store(prototype, 0, previous);
    let mark = u32::from(storage.byte(globals, 20));
    storage.store(globals, 28, prototype);
    storage.field(prototype, 5).write_volatile((mark & 3) as u8);
    storage.field(prototype, 4).write_volatile(9);
    for offset in [8, 40, 16, 52, 12, 44, 48, 36, 28, 20, 56, 24, 60, 64, 32] {
        storage.store(prototype, offset, 0);
    }
    for byte in 72..=75 {
        storage.field(prototype, byte).write_volatile(0);
    }
    ScriptPrototypeCreation {
        allocated,
        globals,
        previous,
        mark,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_prepare_panic_stack(base: *mut u8, state: u32) -> u32 {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 40);
    storage.store(state, 20, frame);
    storage.store(state, 12, storage.word(frame, 0));
    frame
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_advance_call_frame(base: *mut u8, state: u32) -> u64 {
    let storage = RecordStorage(base);
    let next = u64::from(storage.word(state, 20)) + 24;
    storage.store(state, 20, next as u32);
    next
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_append_nil_values(
    base: *mut u8,
    state: u32,
    count: u32,
) -> u64 {
    let mut top = 0;
    for _ in 0..count {
        top = fable2_ui_script_push_nil(base, state);
    }
    top
}

#[repr(C)]
pub struct ScriptFixedArguments {
    source_end: u64,
    next: u64,
    payload: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_move_fixed_arguments(
    base: *mut u8,
    state: u32,
    mut source: u64,
    count: u32,
) -> ScriptFixedArguments {
    let storage = RecordStorage(base);
    let mut next = 0;
    let mut payload = 0;
    let mut tag = 0;
    for _ in 0..count {
        let destination = storage.word(state, 8);
        next = u64::from(destination) + 8;
        storage.store(state, 8, next as u32);
        let copied = copy_value(storage, destination, source as u32);
        payload = copied.payload;
        tag = copied.kind;
        storage.store(source as u32, 4, 0);
        source = source.wrapping_add(8);
    }
    ScriptFixedArguments {
        source_end: source,
        next,
        payload,
        tag,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_push_tail_table(
    base: *mut u8,
    state: u32,
    table: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let slot = storage.word(state, 8);
    let next = u64::from(slot) + 8;
    storage.store(state, 8, next as u32);
    storage.store(slot, 0, table);
    storage.store(slot, 4, 5);
    next
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_shift_call_arguments(
    base: *mut u8,
    bottom: u64,
    mut top: u64,
) -> crate::ui_script_values::ScriptValue {
    let storage = RecordStorage(base);
    let mut value = crate::ui_script_values::ScriptValue {
        payload: 0,
        kind: 0,
    };
    while top as u32 > bottom as u32 {
        let source = top.wrapping_sub(8);
        value = copy_value(storage, top as u32, source as u32);
        top = source;
    }
    value
}

#[repr(C)]
pub struct ScriptCallMethod {
    next: u64,
    position: u64,
    stack: u32,
    payload: u32,
    tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_insert_call_method(
    base: *mut u8,
    state: u32,
    relative: u64,
    method: u32,
) -> ScriptCallMethod {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let stack = storage.word(state, 32);
    let next = u64::from(top) + 8;
    let position = u64::from(stack).wrapping_add(relative);
    storage.store(state, 8, next as u32);
    let copied = copy_value(storage, position as u32, method);
    ScriptCallMethod {
        next,
        position,
        stack,
        payload: copied.payload,
        tag: copied.kind,
    }
}

#[repr(C)]
pub struct ScriptActiveCallFrame {
    delta: u64,
    active: u32,
    frames: u32,
    index: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_active_call_frame(
    base: *mut u8,
    state: u32,
) -> ScriptActiveCallFrame {
    let storage = RecordStorage(base);
    let active = storage.word(state, 20);
    let frames = storage.word(state, 40);
    let delta = u64::from(active).wrapping_sub(u64::from(frames));
    let index = ((delta as i32) / 24) as u32;
    ScriptActiveCallFrame {
        delta,
        active,
        frames,
        index,
    }
}

#[repr(C)]
pub struct ScriptRootUpvalue {
    allocated: u64,
    globals: u32,
    previous: u32,
    mark: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_create_root_upvalue(
    base: *mut u8,
    state: u32,
    allocator: u32,
    cell: u32,
    output: u32,
) -> ScriptRootUpvalue {
    let storage = RecordStorage(base);
    let allocated = u64::from(storage.word(allocator, 68)) + 20;
    storage.store(allocator, 68, allocated as u32);
    let globals = storage.word(state, 16);
    let previous = storage.word(globals, 28);
    storage.store(cell, 0, previous);
    let mark = u32::from(storage.byte(globals, 20));
    storage.store(globals, 28, cell);
    storage.field(cell, 5).write_volatile((mark & 3) as u8);
    storage.field(cell, 4).write_volatile(10);
    storage.store(cell, 8, cell.wrapping_add(12));
    storage.store(cell, 16, 0);
    storage.store(output, 0, cell);
    ScriptRootUpvalue {
        allocated,
        globals,
        previous,
        mark,
    }
}
