//! Entries in the UI script stack, closure metadata and debug name ranges.

use crate::ui_records::RecordStorage;

const REGISTRY: i32 = -10_000;
const ENVIRONMENT: i32 = -10_001;
const GLOBALS: i32 = -10_002;
const NO_VALUE: u64 = (-2113339392_i64 + 1876) as u64;
const EMPTY_NAME: u64 = (-2113929216_i64 + 3224) as u64;

#[repr(C)]
pub struct StackSlot {
    address: u64,
    position: u64,
    aligned_index: u32,
    anchor: u32,
    first_link: u32,
    second_link: u32,
    payload: u32,
    comparison_value: i32,
    bound: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_stack_slot(
    base: *mut u8,
    stack: u64,
    index: u64,
) -> StackSlot {
    let storage = RecordStorage(base);
    let state = stack as u32;
    let index32 = index as i32;
    let mut slot = StackSlot {
        address: NO_VALUE,
        position: 0,
        aligned_index: 0,
        anchor: 0,
        first_link: 0,
        second_link: 0,
        payload: 0,
        comparison_value: 0,
        bound: 0,
        kind: 0,
    };
    match index32 {
        1.. => {
            slot.anchor = storage.word(state, 12);
            slot.aligned_index = (index as u32).wrapping_mul(8);
            slot.bound = storage.word(state, 8);
            slot.position = u64::from(slot.anchor) + u64::from(slot.aligned_index);
            let candidate = slot.position.wrapping_sub(8);
            slot.comparison_value = candidate as i32;
            if (candidate as u32) < slot.bound {
                slot.address = candidate;
            }
        }
        -9999..=0 => {
            slot.kind = 1;
            slot.anchor = storage.word(state, 8);
            slot.aligned_index = (index as u32).wrapping_mul(8);
            slot.address = u64::from(slot.anchor) + u64::from(slot.aligned_index);
        }
        REGISTRY => {
            slot.kind = 2;
            slot.anchor = storage.word(state, 16);
            slot.address = u64::from(slot.anchor) + 92;
        }
        ENVIRONMENT => {
            slot.kind = 3;
            slot.anchor = storage.word(state, 20);
            slot.first_link = storage.word(slot.anchor, 4);
            slot.second_link = storage.word(slot.first_link, 0);
            slot.payload = storage.word(slot.second_link, 12);
            storage.store(state, 80, 5);
            storage.store(state, 76, slot.payload);
            slot.address = stack.wrapping_add(76);
        }
        GLOBALS => {
            slot.kind = 4;
            slot.address = stack.wrapping_add(68);
        }
        _ => {
            slot.kind = 5;
            slot.anchor = storage.word(state, 20);
            slot.first_link = storage.word(slot.anchor, 4);
            slot.second_link = storage.word(slot.first_link, 0);
            slot.bound = u32::from(storage.byte(slot.second_link, 7));
            slot.comparison_value = (GLOBALS as u64).wrapping_sub(index) as i32;
            if slot.comparison_value <= slot.bound as i32 {
                slot.aligned_index = (slot.comparison_value as u32).wrapping_mul(8);
                slot.position = u64::from(slot.second_link) + u64::from(slot.aligned_index);
                slot.address = slot.position + 12;
            }
        }
    }
    slot
}

#[repr(C)]
pub struct Upvalue {
    name: u64,
    record: u64,
    closure: u32,
    table: u32,
    count: u32,
    value_offset: u32,
    names_offset: u32,
    name_entry: u32,
    closure_test: u32,
    kind: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_upvalue(
    base: *mut u8,
    value: u32,
    index: u64,
    output: u32,
) -> Upvalue {
    let storage = RecordStorage(base);
    let mut result = Upvalue {
        name: 0,
        record: 0,
        closure: 0,
        table: 0,
        count: 0,
        value_offset: 0,
        names_offset: 0,
        name_entry: 0,
        closure_test: storage.word(value, 4),
        kind: 0,
    };
    if result.closure_test != 6 {
        return result;
    }
    result.closure = storage.word(value, 0);
    result.closure_test = u32::from(storage.byte(result.closure, 6));
    let index32 = index as i32;
    if result.closure_test != 0 {
        result.kind = 1;
        if index32 < 1 {
            return result;
        }
        result.kind = 2;
        result.count = u32::from(storage.byte(result.closure, 7));
        if index32 > result.count as i32 {
            return result;
        }
        result.kind = 3;
        result.value_offset = (index as u32).wrapping_mul(8);
        let entry = u64::from(result.closure) + u64::from(result.value_offset);
        result.name = EMPTY_NAME;
        result.record = entry + 12;
    } else {
        result.table = storage.word(result.closure, 16);
        result.kind = 4;
        if index32 < 1 {
            return result;
        }
        result.kind = 5;
        result.count = storage.word(result.table, 36);
        if index32 > result.count as i32 {
            return result;
        }
        result.kind = 6;
        result.table = storage.word(result.table, 28);
        result.value_offset = (index as u32).wrapping_mul(4);
        result.names_offset = (index as u32).wrapping_add(4).wrapping_mul(4);
        result.name_entry = storage.word(result.closure, result.names_offset);
        let entry = storage.word(result.table, result.value_offset.wrapping_sub(4));
        result.name = u64::from(entry) + 16;
        result.record = u64::from(storage.word(result.name_entry, 8));
    }
    storage.store(output, 0, result.record as u32);
    result
}

#[repr(C)]
pub struct LocalName {
    name: u64,
    cursor: u64,
    remaining: u64,
    array: u32,
    count: u32,
    index: u32,
    bound: u32,
    compared_left: i32,
    compared_right: i32,
    decremented: bool,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_local_name(
    base: *mut u8,
    function: u32,
    mut ordinal: u64,
    position: i32,
) -> LocalName {
    let storage = RecordStorage(base);
    let count = storage.word(function, 56);
    let mut result = LocalName {
        name: 0,
        cursor: 0,
        remaining: ordinal,
        array: 0,
        count,
        index: 0,
        bound: 0,
        compared_left: count as i32,
        compared_right: 0,
        decremented: false,
        carry: false,
    };
    if count as i32 <= 0 {
        return result;
    }
    result.array = storage.word(function, 24);
    result.cursor = u64::from(result.array) + 8;
    for entry in 0..count {
        result.bound = storage.word(result.cursor as u32, u32::MAX - 3);
        result.compared_left = result.bound as i32;
        result.compared_right = position;
        if result.compared_left > position {
            break;
        }
        result.bound = storage.word(result.cursor as u32, 0);
        result.compared_left = position;
        result.compared_right = result.bound as i32;
        if position < result.compared_right {
            result.carry = ordinal as u32 != 0;
            ordinal = ordinal.wrapping_sub(1);
            result.decremented = true;
            result.remaining = ordinal;
            if ordinal as u32 == 0 {
                result.index = entry.wrapping_mul(12);
                result.cursor = u64::from(storage.word(result.array, result.index));
                result.name = result.cursor + 16;
                break;
            }
        }
        result.index = entry + 1;
        result.cursor += 12;
        result.compared_left = result.index as i32;
        result.compared_right = count as i32;
    }
    result
}

#[repr(C)]
pub struct FixedFraction {
    value: u32,
    quotient: i64,
    remainder_mask: u64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_fixed_fraction(value: i64, total: i64) -> FixedFraction {
    let mut result = FixedFraction {
        value: 0,
        quotient: 0,
        remainder_mask: 0,
    };
    if value >= 0 {
        if total == 0 {
            result.value = 65535;
        } else if value >= total {
            result.value = 65534;
        } else {
            let scaled = value.wrapping_mul(65534);
            result.quotient = scaled / total;
            result.value = result.quotient as u32;
            result.remainder_mask =
                (total as u64) & !(scaled as u64).rotate_left(1).wrapping_sub(1);
        }
    }
    result
}

#[repr(C)]
pub struct HistogramBucket {
    mantissa: u32,
    coordinate: u64,
    byte_offset: u32,
    before: u32,
    after: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_numeric_bucket(
    base: *mut u8,
    histogram: u32,
    integer: u32,
    lookup: u32,
) -> HistogramBucket {
    let storage = RecordStorage(base);
    let mut mantissa = integer - 1;
    let mut shift = 0u64;
    while mantissa >= 256 {
        mantissa >>= 8;
        shift += 8;
    }
    let coordinate = u64::from(storage.byte(lookup, mantissa)) + shift;
    let byte_offset = (coordinate as u32).wrapping_mul(4);
    let before = storage.word(histogram, byte_offset);
    let after = u64::from(before) + 1;
    storage.store(histogram, byte_offset, after as u32);
    HistogramBucket {
        mantissa,
        coordinate,
        byte_offset,
        before,
        after,
    }
}
