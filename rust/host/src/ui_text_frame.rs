//! Gameface frame traversal, element refresh timers, and resource startup.

use crate::ui_records::RecordStorage;

const GLOBALS: u32 = 0x8333_0000;
const MANAGER: u32 = 19756;
const ROOT: u32 = 0x832d_6060;
const STAMP: u32 = 160;
const STAMP_AGE: u32 = 168;
const STABLE: u32 = 172;
const MAX_STAMP_AGE: u32 = 7000;

#[repr(C)]
pub struct Stamp {
    incoming: u64,
    previous: u64,
    age: u64,
    changed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_stamp(
    base: *mut u8,
    element: u32,
    snapshot: u32,
    step: u64,
) -> Stamp {
    let memory = RecordStorage(base);
    let incoming = memory.wide(snapshot, 0);
    let previous = memory.wide(element, STAMP);
    let changed = incoming != previous;
    let age = if changed {
        memory.store_wide(element, STAMP, incoming);
        memory.store(element, STAMP_AGE, 0);
        memory.field(element, STABLE).write_volatile(0);
        0
    } else {
        let age = u64::from(memory.word(element, STAMP_AGE)).wrapping_add(step);
        memory.store(element, STAMP_AGE, age as u32);
        if age as u32 > MAX_STAMP_AGE {
            memory.field(element, STABLE).write_volatile(1);
        }
        age
    };
    Stamp {
        incoming,
        previous,
        age,
        changed,
    }
}

#[repr(C)]
pub struct ElementAction {
    ready: u8,
    follow: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_finish_draw(
    base: *mut u8,
    element: u32,
) -> ElementAction {
    let memory = RecordStorage(base);
    let ready = memory.byte(element, 158);
    let follow = memory.byte(element, if ready != 0 { STABLE } else { 159 });
    if ready != 0 && follow != 0 {
        memory.field(element, 92).write_volatile(1);
    }
    ElementAction { ready, follow }
}

#[repr(C)]
pub struct Refresh {
    delta: u64,
    compare_word: u64,
    group: u32,
    flagged: bool,
    enabled: bool,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_refresh(
    base: *mut u8,
    element: u32,
    short_limit: u32,
    long_limit: u32,
) -> Refresh {
    let memory = RecordStorage(base);
    let flagged = memory.byte(element, 156) != 0;
    let group = if flagged {
        memory.word(element, 152)
    } else {
        0
    };
    let (offset, limit) = match group {
        1 => (148, short_limit),
        2 => (144, long_limit),
        _ => {
            return Refresh {
                delta: 0,
                compare_word: 0,
                group,
                flagged,
                enabled: flagged,
                carry: false,
            }
        }
    };
    let time = memory.word(element, offset);
    let carry = time >= limit;
    let delta = u64::from(time).wrapping_sub(u64::from(limit));
    Refresh {
        delta,
        compare_word: if carry { 0 } else { u64::MAX },
        group,
        flagged,
        enabled: if group == 2 { carry } else { !carry },
        carry,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_manager(base: *mut u8) -> u32 {
    RecordStorage(base).word(GLOBALS, MANAGER)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_install_manager(base: *mut u8, manager: u32) {
    RecordStorage(base).store(GLOBALS, MANAGER, manager);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_bind_root(base: *mut u8, descriptor: u32) {
    RecordStorage(base).store(ROOT, 4, descriptor);
}

#[repr(C)]
pub struct ConfiguredElement {
    flags: u32,
    color: u32,
    weight: u32,
    key: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_configure(
    base: *mut u8,
    element: u32,
    input: u32,
) -> ConfiguredElement {
    let memory = RecordStorage(base);
    let raw = memory.word(input, 8);
    let selects = raw & 1 != 0 || raw & 32 == 0;
    memory.field(element, 156).write_volatile(u8::from(selects));
    let raw = memory.word(input, 8);
    let flags = raw & if selects { 0x3f } else { 0x37 };
    let color = memory.word(input, 0);
    memory.store(element, 132, color);
    let weight = memory.word(input, 4);
    memory.store(element, 136, weight);
    let key = memory.word(input, 12);
    memory.store(element, 140, key);
    ConfiguredElement {
        flags,
        color,
        weight,
        key,
    }
}

#[repr(C)]
pub struct Capacity {
    unaligned: u32,
    weight: u32,
    stride: u32,
    quotient: u32,
    product: i64,
    slack: u64,
    aligned: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_capacity(
    base: *mut u8,
    element: u32,
    descriptor: u32,
) -> Capacity {
    let memory = RecordStorage(base);
    let weight = memory.word(element, 136);
    let unaligned = memory.word(descriptor, 12);
    let stride = weight.wrapping_mul(2);
    let quotient = unaligned.checked_div(stride).unwrap_or(0);
    let product = i64::from(quotient as i32) * i64::from(stride as i32);
    let slack = u64::from(unaligned).wrapping_sub(product as u64);
    let aligned = u64::from(unaligned).wrapping_sub(slack);
    memory.store(element, 124, aligned as u32);
    Capacity {
        unaligned,
        weight,
        stride,
        quotient,
        product,
        slack,
        aligned,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_frame_publish(
    base: *mut u8,
    output: u32,
    object: u32,
    interface: u32,
) {
    let memory = RecordStorage(base);
    memory.store(output, 4, interface);
    memory.store(output, 0, object);
}
