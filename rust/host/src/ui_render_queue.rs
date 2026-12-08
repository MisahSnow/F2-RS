//! Text render queue storage, command payloads, and consumer cursor updates.

use crate::ui_methods::spill_vector;
use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};
use crate::ui_text_commands::{fable2_ui_text_position, TextPosition};
use std::sync::atomic::{AtomicU32, Ordering};

const QUEUE_HEADER: u64 = 272;
const TEXT_STATE: u32 = 0x8333_0000;
const RENDER_FUNCTION: u32 = 19096;
const GLOBAL_READY: u32 = 19100;
const TYPES: i64 = -2113863680;
const EMPTY_TEXT: u64 = (-2113339392_i64 + 63) as u64;
const DEFAULT_POSITION: u32 = 0x8200_0c0c;

#[repr(C)]
pub struct WorkerPlan {
    formatter: i64,
    thread_config: u32,
    worker_offset: u32,
    format_resume: u32,
    create_resume: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_render_queue_worker(consumer: bool) -> WorkerPlan {
    if consumer {
        WorkerPlan {
            formatter: TYPES - 22328,
            thread_config: 224,
            worker_offset: 0,
            format_resume: 0x82c0_3b30,
            create_resume: 0x82c0_3b6c,
        }
    } else {
        WorkerPlan {
            formatter: TYPES - 22292,
            thread_config: 352,
            worker_offset: 132,
            format_resume: 0x82c0_3b04,
            create_resume: 0x82c0_3b44,
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_reset(base: *mut u8, queue: u32) {
    let memory = RecordStorage(base);
    for field in (0..24).step_by(4) {
        memory.store(queue, field, 0);
    }
    memory.field(queue, 24).write_volatile(0);
}

#[repr(C)]
pub struct QueueLayout {
    entry_size: u64,
    commands: i64,
    header_and_commands: u64,
    allocation_size: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_layout(
    base: *mut u8,
    queue: u32,
    payload: u64,
    slots: u32,
) -> QueueLayout {
    let entry_size = payload.wrapping_add(4);
    let memory = RecordStorage(base);
    memory.store(queue, 16, slots);
    memory.store(queue, 20, entry_size as u32);
    let commands = i64::from(entry_size as i32) * i64::from(slots as i32);
    let header_and_commands = (commands as u64).wrapping_add(QUEUE_HEADER);
    QueueLayout {
        entry_size,
        commands,
        header_and_commands,
        allocation_size: header_and_commands.wrapping_add(entry_size),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_ready(base: *mut u8, queue: u32) -> u8 {
    RecordStorage(base).byte(queue, 24)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_publish(base: *mut u8, queue: u32, header: u32) {
    let memory = RecordStorage(base);
    memory.store(queue, 4, header);
    memory.field(queue, 24).write_volatile(1);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_is_global_ready(base: *mut u8) -> u8 {
    RecordStorage(base).byte(TEXT_STATE, GLOBAL_READY)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_publish_global(base: *mut u8) {
    RecordStorage(base)
        .field(TEXT_STATE, GLOBAL_READY)
        .write_volatile(1);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_attach(base: *mut u8, queue: u32, buffer: u32) {
    let memory = RecordStorage(base);
    memory.store(queue, 0, buffer);
    memory.store(queue, 8, buffer);
}

#[repr(C)]
pub struct RingInit {
    capacity: u32,
    zero: u32,
    input: u32,
    pending: u32,
    cursor: u32,
    count: u32,
    tail: u32,
    tail_cursor: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_ring_init(
    base: *mut u8,
    control: u32,
    stack: u32,
    size: u64,
) -> RingInit {
    let memory = RecordStorage(base);
    let input = memory.word(control, 0);
    memory.store(stack, 84, size.wrapping_sub(QUEUE_HEADER) as u32);
    memory.store(stack, 80, 0);
    let zero = memory.word(stack, 80);
    let capacity = memory.word(stack, 84);
    memory.store(input, 256, capacity);
    let pending = memory.word(control, 0);
    memory.store(pending, 268, zero);
    let cursor = memory.word(control, 0);
    let count = memory.word(cursor, 268);
    memory.store(cursor, 264, count);
    let tail = memory.word(control, 0);
    let tail_cursor = memory.word(tail, 264);
    memory.store(tail, 260, tail_cursor);
    RingInit {
        capacity,
        zero,
        input,
        pending,
        cursor,
        count,
        tail,
        tail_cursor,
    }
}

#[repr(C)]
pub struct QueueCursor {
    cursor: u64,
    limit_field: u64,
    next: u64,
    limit: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_cursor(
    base: *mut u8,
    control: u32,
    step: u64,
) -> QueueCursor {
    let memory = RecordStorage(base);
    let ring = memory.word(control, 0);
    QueueCursor {
        cursor: u64::from(ring) + 264,
        limit_field: u64::from(ring) + 256,
        next: u64::from(memory.word(ring, 264)).wrapping_add(step),
        limit: memory.word(ring, 256),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_advance(
    base: *mut u8,
    cursor: u32,
    bound: u32,
    next: u32,
    spill: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let limit = memory.word(bound, 0);
    memory.store(spill, 0, if limit == next { 0 } else { next });
    let consumed = memory.word(spill, 0);
    memory.store(cursor, 0, consumed);
    limit
}

#[repr(C)]
pub struct QueuePending {
    expected: u32,
    previous: u32,
    remaining: u64,
    stored: bool,
}

/// The adapter holds the shared ReX global lock for one reservation attempt.
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_release(
    base: *mut u8,
    pending: u32,
    increment: u64,
) -> QueuePending {
    let memory = RecordStorage(base);
    let count = AtomicU32::from_ptr(memory.field(pending, 0).cast());
    let expected = count.load(Ordering::Relaxed);
    let previous = u32::from_be(expected);
    let remaining = u64::from(previous).wrapping_add(increment);
    let stored = count
        .compare_exchange(
            expected,
            (remaining as u32).to_be(),
            Ordering::SeqCst,
            Ordering::SeqCst,
        )
        .is_ok();
    QueuePending {
        expected,
        previous,
        remaining,
        stored,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_pending(base: *mut u8, ring: u32) -> u32 {
    let memory = RecordStorage(base);
    let count = AtomicU32::from_ptr(memory.field(ring, 268).cast());
    u32::from_be(count.load(Ordering::Relaxed))
}

#[repr(C)]
pub struct QueueFront {
    control: u32,
    ring: u32,
    used: u32,
    stride: u32,
    record: u64,
    table: u32,
    dispatch: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_front(
    base: *mut u8,
    queue: u32,
    read_record: bool,
) -> QueueFront {
    let memory = RecordStorage(base);
    let control = memory.word(queue, 4);
    let stride = memory.word(queue, 20);
    let ring = memory.word(control, 0);
    let used = fable2_ui_render_queue_pending(base, ring);
    let (record, table, dispatch) = if read_record && used >= stride {
        let record = u64::from(ring) + QUEUE_HEADER + u64::from(memory.word(ring, 264));
        let table = memory.word(record as u32, 0);
        (record, table, memory.word(table, 8))
    } else {
        (0, 0, 0)
    };
    QueueFront {
        control,
        ring,
        used,
        stride,
        record,
        table,
        dispatch,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_renderer(base: *mut u8) -> u32 {
    RecordStorage(base).word(TEXT_STATE, RENDER_FUNCTION)
}

#[repr(C)]
pub struct DrawCommand {
    first: u64,
    second: u64,
    third: u64,
    first_ref: u32,
    flags: u32,
    color: u32,
    owner: u32,
    style: u32,
    scale: f64,
    position: TextPosition,
}

unsafe fn text_pointer(memory: RecordStorage, handle: u32) -> u64 {
    if handle == 0 {
        EMPTY_TEXT
    } else {
        u64::from(memory.word(handle, 0))
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_command(
    base: *mut u8,
    record: u32,
    stack: u32,
) -> DrawCommand {
    let memory = RecordStorage(base);
    let third = text_pointer(memory, memory.word(record, 12));
    let second = text_pointer(memory, memory.word(record, 8));
    let first_ref = memory.word(record, 4);
    let first = text_pointer(memory, first_ref);
    let style = memory.word(record, 36);
    let scale = fable2_ui_expand_float(memory.word(record, 40));
    let color = memory.word(record, 28);
    let flags = u32::from(memory.byte(record, 44));
    let owner = memory.word(record, 32);
    let position = fable2_ui_text_position(base, record.wrapping_add(16), stack.wrapping_add(112));
    DrawCommand {
        first,
        second,
        third,
        first_ref,
        flags,
        color,
        owner,
        style,
        scale,
        position,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_command_type(
    base: *mut u8,
    record: u32,
    live: bool,
) -> i64 {
    let descriptor = TYPES - if live { 22256 } else { 24312 };
    RecordStorage(base).store(record, 0, descriptor as u32);
    descriptor
}

#[repr(C)]
pub struct RenderArguments {
    owner: u32,
    style: u32,
    color: u32,
    flags: u32,
    scale: f64,
}

#[repr(C)]
pub struct CommandPosition {
    x: f64,
    y: f64,
    z: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_write(
    base: *mut u8,
    record: u32,
    stack: u32,
    vector: *const [u8; 16],
    arguments: *const RenderArguments,
) -> CommandPosition {
    let memory = RecordStorage(base);
    let vector = &*vector;
    let arguments = &*arguments;
    spill_vector(memory, stack.wrapping_add(96), vector);
    let x = fable2_ui_expand_float(memory.word(stack, 96));
    spill_vector(memory, stack.wrapping_add(96), vector);
    let y = fable2_ui_expand_float(memory.word(stack, 100));
    spill_vector(memory, stack.wrapping_add(80), vector);
    let z = fable2_ui_expand_float(memory.word(stack, 88));
    memory.store(record, 16, fable2_ui_float_bits(x));
    memory.store(record, 24, fable2_ui_float_bits(z));
    memory.store(record, 20, fable2_ui_float_bits(y));
    memory.store(record, 28, arguments.color);
    memory.store(record, 40, fable2_ui_float_bits(arguments.scale));
    memory.store(record, 32, arguments.owner);
    memory.store(record, 36, arguments.style);
    memory
        .field(record, 44)
        .write_volatile(arguments.flags as u8);
    CommandPosition { x, y, z }
}

#[repr(C)]
pub struct DefaultCommand {
    position: [u8; 16],
    scale: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_queue_default(
    base: *mut u8,
    stack: u32,
) -> DefaultCommand {
    let memory = RecordStorage(base);
    let address = stack.wrapping_add(128) & !15;
    let position = std::array::from_fn(|i| memory.byte(address, 15 - i as u32));
    DefaultCommand {
        position,
        scale: fable2_ui_expand_float(memory.word(DEFAULT_POSITION, 0)),
    }
}
