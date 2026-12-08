//! Request clocks, worker state, and intrusive request lists used by the UI.

use crate::ui_records::RecordStorage;

const STATE: i64 = -2093809664;
const STARTED: u32 = 19248;
const STOPPING: u32 = 19249;
const REQUEST_LISTS: u32 = 19252;
const LOCKS: u32 = 19312;
const WORKERS: u32 = 19452;
const WORKER_SIZE: u64 = 36;
const INTERVAL: u32 = 24;
const LAST_CLOCK: u32 = 28;
const DEADLINE: u32 = 32;
const MAX_DRIFT: u32 = 100;

const TIMER_TICKS: u32 = 8;
const TIMER_FREQUENCY: u32 = 16;
const TIMER_RUNNING: u32 = 24;
const TIMER_VTABLE: u32 = 0x8200_1998;
const MICROSECONDS: u64 = 1_000_000;

#[repr(u32)]
#[derive(Clone, Copy)]
#[expect(dead_code, reason = "The guest adapter supplies the action")]
pub enum TimerAction {
    Start,
    Stop,
    Reset,
}

#[repr(C)]
pub struct TimerPlan {
    running: u8,
    read_clock: bool,
}

#[repr(C)]
pub struct TimerRead {
    ticks: u64,
    frequency: u64,
    previous: u64,
    multiplied: u64,
    clock: u64,
    result: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_timer(base: *mut u8, timer: u32) -> u32 {
    let storage = RecordStorage(base);
    storage.store_wide(timer, TIMER_TICKS, 0);
    storage.store(timer, 0, TIMER_VTABLE);
    storage.store_wide(timer, TIMER_FREQUENCY, 0);
    storage.field(timer, TIMER_RUNNING).write_volatile(0);
    TIMER_VTABLE
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_timer_frequency(
    base: *mut u8,
    timer: u32,
    clock_buffer: u32,
) -> u64 {
    let storage = RecordStorage(base);
    let frequency = storage.wide(clock_buffer, 0);
    storage.store_wide(timer, TIMER_FREQUENCY, frequency);
    frequency
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_plan_timer(
    base: *mut u8,
    timer: u32,
    action: TimerAction,
) -> TimerPlan {
    let storage = RecordStorage(base);
    let running = storage.byte(timer, TIMER_RUNNING);
    let read_clock = match action {
        TimerAction::Start => running == 0,
        TimerAction::Stop | TimerAction::Reset => running != 0,
    };
    if !read_clock {
        match action {
            TimerAction::Start => storage.field(timer, TIMER_RUNNING).write_volatile(1),
            TimerAction::Stop => storage.field(timer, TIMER_RUNNING).write_volatile(0),
            TimerAction::Reset => storage.store_wide(timer, TIMER_TICKS, 0),
        }
    }
    TimerPlan {
        running,
        read_clock,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_commit_timer(
    base: *mut u8,
    timer: u32,
    clock_buffer: u32,
    action: TimerAction,
) -> TimerRead {
    let storage = RecordStorage(base);
    let ticks = storage.wide(clock_buffer, 0);
    let frequency = storage.wide(timer, TIMER_FREQUENCY);
    let previous = if matches!(action, TimerAction::Stop) {
        storage.wide(timer, TIMER_TICKS)
    } else {
        0
    };
    match action {
        TimerAction::Start => storage.field(timer, TIMER_RUNNING).write_volatile(1),
        TimerAction::Stop => storage.field(timer, TIMER_RUNNING).write_volatile(0),
        TimerAction::Reset => {}
    }
    let multiplied = ticks.wrapping_mul(MICROSECONDS);
    let clock = (multiplied as i64)
        .checked_div(frequency as i64)
        .unwrap_or(0) as u64;
    let result = clock.wrapping_sub(previous);
    storage.store_wide(timer, TIMER_TICKS, result);
    TimerRead {
        ticks,
        frequency,
        previous,
        multiplied,
        clock,
        result,
    }
}

#[repr(C)]
pub struct PollResult {
    clock: u64,
    interval: u32,
    compare_left: u32,
    compare_right: u32,
    ready: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_interval(base: *mut u8, request: u32) -> u32 {
    RecordStorage(base).word(request, INTERVAL)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_poll(
    base: *mut u8,
    request: u32,
    now: u64,
) -> PollResult {
    let memory = RecordStorage(base);
    let tick = now as u32;
    let last = memory.word(request, LAST_CLOCK);
    let elapsed = |previous| PollResult {
        clock: now,
        interval: previous,
        compare_left: tick,
        compare_right: previous,
        ready: false,
    };
    if tick < last {
        memory.store(request, LAST_CLOCK, tick);
        memory.store(request, DEADLINE, tick);
        return elapsed(last);
    }
    let deadline = memory.word(request, DEADLINE);
    if tick < deadline {
        return elapsed(deadline);
    }

    let delay = tick - deadline;
    if delay > MAX_DRIFT {
        memory.store(request, DEADLINE, tick);
    }
    let deadline = memory.word(request, DEADLINE);
    let interval = memory.word(request, INTERVAL);
    let clock = u64::from(deadline) + u64::from(interval);
    memory.store(request, DEADLINE, clock as u32);
    PollResult {
        clock,
        interval,
        compare_left: delay,
        compare_right: MAX_DRIFT,
        ready: true,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_reset_clock(base: *mut u8, request: u32, tick: u32) {
    let memory = RecordStorage(base);
    memory.store(request, LAST_CLOCK, tick);
    memory.store(request, DEADLINE, tick);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_started(base: *mut u8) -> u8 {
    RecordStorage(base).byte(STATE as u32, STARTED)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_stopping(base: *mut u8) -> u8 {
    RecordStorage(base).byte(STATE as u32, STOPPING)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_prepare_workers(base: *mut u8, period: u32) -> u64 {
    let memory = RecordStorage(base);
    memory.field(STATE as u32, STOPPING).write_volatile(0);
    memory.store(STATE as u32, WORKERS + INTERVAL, period);
    (STATE + i64::from(WORKERS)) as u64
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_initialize_worker(
    base: *mut u8,
    worker: u64,
    index: u32,
) -> u64 {
    RecordStorage(base).store(worker as u32, 20, index);
    worker.wrapping_add(WORKER_SIZE)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_publish_workers(base: *mut u8) {
    RecordStorage(base)
        .field(STATE as u32, STARTED)
        .write_volatile(1);
}

#[repr(C)]
pub struct Channel {
    lock_offset: u64,
    index_sum: u64,
    list_offset: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_request_channel(index: u64) -> Channel {
    let index_sum = index.wrapping_add(u64::from((index as u32).wrapping_mul(2)));
    Channel {
        lock_offset: index.wrapping_mul(28),
        index_sum,
        list_offset: (index_sum as u32).wrapping_mul(4),
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_request_table(locks: bool) -> u64 {
    (STATE + i64::from(if locks { LOCKS } else { REQUEST_LISTS })) as u64
}

#[repr(C)]
pub struct RemovedLinks {
    previous: u32,
    next: u32,
    successor: u32,
    predecessor: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_unlink(base: *mut u8, node: u32) -> RemovedLinks {
    let memory = RecordStorage(base);
    let previous = memory.word(node, 4);
    let next = memory.word(node, 0);
    memory.store(previous, 0, next);
    // A cyclic link may alias the node's own fields.
    let successor = memory.word(node, 0);
    let predecessor = memory.word(node, 4);
    memory.store(successor, 4, predecessor);
    RemovedLinks {
        previous,
        next,
        successor,
        predecessor,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_decrement(base: *mut u8, list: u32) -> u32 {
    let memory = RecordStorage(base);
    let count = memory.word(list, 8);
    memory.store(list, 8, count.wrapping_sub(1));
    count
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_scan(base: *mut u8, node: u32, request: u32) -> u64 {
    let value = RecordStorage(base).word(node, 8);
    u64::from(value) << 32 | u64::from(value == request)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_prepare_node(
    base: *mut u8,
    node: u32,
    next: u32,
    previous: u32,
    input: u32,
) -> u32 {
    let memory = RecordStorage(base);
    if node != 0 {
        memory.store(node, 0, next);
    }
    if node.wrapping_add(4) != 0 {
        memory.store(node, 4, previous);
    }
    if node.wrapping_add(8) != 0 {
        let value = memory.word(input, 0);
        memory.store(node, 8, value);
        value
    } else {
        u32::MAX
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_commit_node(base: *mut u8, node: u32, next: u32) -> u32 {
    let memory = RecordStorage(base);
    memory.store(next, 4, node);
    let previous = memory.word(node, 4);
    memory.store(previous, 0, node);
    previous
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_read_clock(
    base: *mut u8,
    owner: u32,
    deadline: bool,
) -> u32 {
    RecordStorage(base).word(owner, if deadline { DEADLINE } else { LAST_CLOCK })
}
