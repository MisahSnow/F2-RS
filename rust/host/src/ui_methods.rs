//! Text-widget method records and the state used to enqueue them.

use crate::ui_records::RecordStorage;

pub(crate) unsafe fn write_method_descriptor(storage: RecordStorage, record: u32, descriptor: u32) {
    if record != 0 {
        storage.store(record, 0, descriptor);
    }
}

pub(crate) unsafe fn write_method_arguments(storage: RecordStorage, record: u32, words: &[u32]) {
    for (index, value) in words.iter().copied().enumerate() {
        storage.store(record, 4 + index as u32 * 4, value);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_widget_method_descriptor(
    base: *mut u8,
    record: u32,
    descriptor: u32,
) {
    write_method_descriptor(RecordStorage(base), record, descriptor);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_widget_method_arguments(
    base: *mut u8,
    record: u32,
    words: *const u32,
    count: u32,
) {
    let words = std::slice::from_raw_parts(words, count as usize);
    write_method_arguments(RecordStorage(base), record, words);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_widget_number(
    base: *mut u8,
    record: u32,
    number: f64,
    receiver: u32,
    argument: u32,
    number_offset: u32,
) {
    let storage = RecordStorage(base);
    storage.store(record, number_offset, (number as f32).to_bits());
    match number_offset {
        4 => storage.store(record, 8, receiver),
        8 => {
            storage.store(record, 4, receiver);
            storage.store(record, 12, argument);
        }
        12 => {
            storage.store(record, 4, receiver);
            storage.store(record, 8, argument);
        }
        _ => unreachable!(),
    }
}

#[repr(C)]
pub struct WidgetPosition {
    x: f64,
    y: f64,
    z: f64,
}

pub(crate) unsafe fn spill_vector(storage: RecordStorage, address: u32, vector: &[u8; 16]) {
    let address = address & !15;
    for (offset, byte) in vector.iter().rev().copied().enumerate() {
        storage.field(address, offset as u32).write_volatile(byte);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_widget_position(
    base: *mut u8,
    record: u32,
    receiver: u32,
    vector: *const [u8; 16],
    stack: u32,
) -> WidgetPosition {
    let storage = RecordStorage(base);
    let vector = &*vector;
    storage.store(record, 4, receiver);
    spill_vector(storage, stack.wrapping_add(96), vector);
    let x = storage.word(stack, 96);
    spill_vector(storage, stack.wrapping_add(96), vector);
    let y = storage.word(stack, 100);
    spill_vector(storage, stack.wrapping_add(80), vector);
    let z = storage.word(stack, 88);
    storage.store(record, 8, x);
    storage.store(record, 16, z);
    storage.store(record, 12, y);
    WidgetPosition {
        x: f64::from(f32::from_bits(x)),
        y: f64::from(f32::from_bits(y)),
        z: f64::from(f32::from_bits(z)),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_method_enabled(base: *mut u8, flag: u32) -> u8 {
    RecordStorage(base).byte(flag, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_begin_widget_queue(base: *mut u8, state: u32) -> u32 {
    let storage = RecordStorage(base);
    let current = storage.word(state, 0);
    if current == 0 {
        storage.store(state, 0, 1);
    }
    current
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_wait_widget_queue(base: *mut u8, state: u32) -> u32 {
    let storage = RecordStorage(base);
    loop {
        let current = storage.word(state, 0);
        if current == 2 {
            return current;
        }
        std::hint::spin_loop();
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_transfer_widget_argument(
    base: *mut u8,
    record: u32,
    receiver: u32,
    owner: u32,
    event: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.store(record, 4, receiver);
    let argument = storage.word(owner, 4);
    storage.store(record, 8, argument);
    storage.store(owner, 4, 0);
    storage.store(record, 12, event);
    argument
}

#[repr(C)]
pub struct WidgetCompletion {
    event: u64,
    wait: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_widget_completion(frame: u64, deferred: u8) -> WidgetCompletion {
    let wait = deferred == 0;
    WidgetCompletion {
        event: if wait { frame.wrapping_add(80) } else { 0 },
        wait,
    }
}
