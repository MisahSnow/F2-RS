//! Front menu controller events and their guest queue records.

use crate::ui_properties::fable2_ui_write_property;
use crate::ui_records::RecordStorage;

#[repr(C, packed)]
struct EventWord(u64);

unsafe fn read_time(storage: RecordStorage, address: u32, offset: u32) -> u64 {
    u64::from_be(
        storage
            .field(address, offset)
            .cast::<EventWord>()
            .read_volatile()
            .0,
    )
}

unsafe fn write_time(storage: RecordStorage, address: u32, offset: u32, value: u64) {
    storage
        .field(address, offset)
        .cast::<EventWord>()
        .write_volatile(EventWord(value.to_be()));
}

#[repr(C)]
pub struct MenuButton {
    matched: u32,
    kind: u32,
}

#[no_mangle]
pub extern "C" fn fable2_menu_button(mask: u16, buttons: u64) -> MenuButton {
    let matched = u32::from(mask) & (buttons as u32);
    MenuButton {
        matched,
        kind: if matched == 0 { 15 } else { 13 },
    }
}

#[repr(C)]
pub struct MenuClock {
    ticks: f64,
    elapsed: f64,
    seconds: f64,
    rounded: f64,
}

#[no_mangle]
pub extern "C" fn fable2_menu_clock(ticks: i64, origin: f64, frequency: f64) -> MenuClock {
    let ticks = ticks as f64;
    let elapsed = ticks - origin;
    let seconds = elapsed / frequency;
    MenuClock {
        ticks,
        elapsed,
        seconds,
        rounded: f64::from(seconds as f32),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_event_template(base: *mut u8, event: u32, default: u32) {
    let storage = RecordStorage(base);
    for offset in [44, 40, 36] {
        storage.store(event, offset, 0);
    }
    for offset in [48, 52] {
        storage.store(event, offset, default);
    }
    for offset in [0, 8, 16, 24] {
        write_time(storage, event, offset, 0);
    }
    storage.store(event, 32, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_stamp_payload(
    base: *mut u8,
    payload: u32,
    controller: u8,
    flags: u32,
    kind: u32,
) {
    let storage = RecordStorage(base);
    fable2_ui_write_property(storage.field(payload, 8), u32::from(controller), true);
    storage.store(payload, 36, 1);
    storage.store(payload, 44, kind);
    storage.store(payload, 40, flags);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_stamp_dispatch(base: *mut u8, payload: u32, timestamp: u64) {
    let storage = RecordStorage(base);
    write_time(storage, payload, 64, timestamp);
    fable2_ui_write_property(storage.field(payload, 56), 0, true);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_init_node(
    base: *mut u8,
    node: u32,
    sentinel: u32,
    previous: u32,
) {
    let storage = RecordStorage(base);
    if node != 0 {
        storage.store(node, 0, sentinel);
    }
    let previous_link = node.wrapping_add(4);
    if previous_link != 0 {
        storage.store(previous_link, 0, previous);
    }
}

#[repr(C)]
pub struct EnqueueResult {
    count: u64,
    previous: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_enqueue_node(
    base: *mut u8,
    queue: u32,
    sentinel: u32,
    node: u32,
) -> EnqueueResult {
    let storage = RecordStorage(base);
    let count = u64::from(storage.word(queue, 8)) + 1;
    storage.store(queue, 8, count as u32);
    storage.store(sentinel, 4, node);
    let previous = storage.word(node, 4);
    storage.store(previous, 0, node);
    EnqueueResult { count, previous }
}

#[repr(C)]
pub struct TimedInput {
    timestamp: f64,
    kind: u32,
    due: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_pending_input(
    base: *mut u8,
    address: u32,
    frame_time: f64,
) -> TimedInput {
    let storage = RecordStorage(base);
    let timestamp = f64::from_bits(read_time(storage, address, 64));
    let due = timestamp == frame_time;
    TimedInput {
        timestamp,
        kind: if due { storage.word(address, 44) } else { 0 },
        due,
    }
}

#[repr(C)]
pub struct HeldInput {
    node: u32,
    field: u32,
    controller: u32,
    current_sentinel: u32,
    trap_count: u32,
    examined: bool,
    read_controller: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_find_held_input(
    base: *mut u8,
    owner: u32,
    sentinel: u32,
    input: u32,
    mut node: u32,
) -> HeldInput {
    let storage = RecordStorage(base);
    let mut result = HeldInput {
        node,
        field: 0,
        controller: 0,
        current_sentinel: 0,
        trap_count: 0,
        examined: false,
        read_controller: false,
    };
    while node != sentinel {
        result.examined = true;
        result.current_sentinel = storage.word(owner, 4);
        let invalid = u32::from(node == result.current_sentinel);
        result.trap_count += invalid;
        result.field = storage.word(node, 52);
        if result.field == 14 {
            result.trap_count += invalid;
            result.field = u32::from(storage.byte(node, 16));
            result.controller = u32::from(storage.byte(input, 8));
            result.read_controller = true;
            if result.field == result.controller {
                break;
            }
        }
        result.trap_count += invalid;
        node = storage.word(node, 0);
    }
    result.node = node;
    result
}

#[repr(C)]
pub struct AppliedInput {
    controller: u32,
    features: u32,
    position: f64,
    transition: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_menu_apply_press(
    base: *mut u8,
    node: u32,
    input: u32,
) -> AppliedInput {
    let storage = RecordStorage(base);
    let controller = storage.byte(input, 8);
    let transition = storage.word(input, 52);
    let position = storage.word(input, 12);
    storage.store(node, 20, position);
    storage.store(node, 52, 14);
    storage.store(node, 60, transition);
    storage.store(node, 44, 1);
    storage.store(node, 56, transition);
    fable2_ui_write_property(storage.field(node, 16), u32::from(controller), true);
    let features = storage.word(input, 40);
    storage.store(node, 48, features);
    AppliedInput {
        controller: u32::from(controller),
        features,
        position: f64::from(f32::from_bits(position)),
        transition: f64::from(f32::from_bits(transition)),
    }
}
