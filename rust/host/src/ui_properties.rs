//! Gameface and text-widget properties, counters, and record addressing.
//!
//! The compatibility exports take host pointers into BE storage. The caller
//! resolves addresses and guarantees the live storage for each accessed field.
//! No routine takes ownership of the storage or retains a pointer.

#[derive(Clone, Copy)]
#[repr(C, packed)]
struct BigEndianWord(u32);

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_property(field: *const u8, byte: bool) -> u32 {
    if byte {
        u32::from(field.read_volatile())
    } else {
        u32::from_be(field.cast::<BigEndianWord>().read_volatile().0)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_property(field: *mut u8, value: u32, byte: bool) {
    if byte {
        field.write_volatile(value as u8);
    } else {
        field
            .cast::<BigEndianWord>()
            .write_volatile(BigEndianWord(value.to_be()));
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_subobject_address(address: u64, offset: u32) -> u64 {
    address.wrapping_add(u64::from(offset))
}

#[no_mangle]
pub extern "C" fn fable2_ui_indexed_offset(index: u32, stride: u32) -> u32 {
    index.wrapping_mul(stride)
}

#[no_mangle]
pub extern "C" fn fable2_ui_position_difference(end: u64, start: u64) -> u64 {
    end.wrapping_sub(start)
}

#[repr(C)]
pub struct RecordIndex {
    value: i32,
    rounded_down: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_record_index(displacement: i32) -> RecordIndex {
    RecordIndex {
        value: displacement.div_euclid(8),
        rounded_down: displacement < 0 && displacement.rem_euclid(8) != 0,
    }
}

#[repr(C)]
pub struct FieldChange {
    previous: u32,
    pub(crate) current: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_update_flags(
    flags: *mut u8,
    mask: u64,
    byte: bool,
) -> FieldChange {
    let previous = fable2_ui_read_property(flags, byte);
    let current = u64::from(previous) | mask;
    fable2_ui_write_property(flags, current as u32, byte);
    FieldChange { previous, current }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_flagged_properties(
    flags: *mut u8,
    mask: u32,
    field: *mut u8,
    value: u32,
    byte: bool,
    second_field: *mut u8,
    second_value: u32,
    clear_when_zero: bool,
) -> FieldChange {
    let previous = fable2_ui_read_property(flags, false);
    fable2_ui_write_property(field, value, byte);
    if !second_field.is_null() {
        fable2_ui_write_property(second_field, second_value, false);
    }
    let current = if clear_when_zero && value == 0 {
        previous & !mask
    } else {
        previous | mask
    };
    fable2_ui_write_property(flags, current, false);
    FieldChange {
        previous,
        current: u64::from(current),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_change_counter(field: *mut u8, delta: i32) -> FieldChange {
    let previous = fable2_ui_read_property(field, false);
    let current = i64::from(previous) + i64::from(delta);
    fable2_ui_write_property(field, current as u32, false);
    FieldChange {
        previous,
        current: current as u64,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_bump_byte(field: *mut u8, reset: bool) -> FieldChange {
    if reset {
        fable2_ui_write_property(field, 0, true);
        return FieldChange {
            previous: 0,
            current: 0,
        };
    }
    let previous = fable2_ui_read_property(field, true);
    let current = (previous + 1).min(255);
    if previous < 255 {
        fable2_ui_write_property(field, current, true);
    }
    FieldChange {
        previous,
        current: u64::from(current),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_if_equal(field: *mut u8, value: u32) -> u32 {
    let previous = fable2_ui_read_property(field, false);
    if previous == value {
        fable2_ui_write_property(field, 0, false);
    }
    previous
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_fill_empty(field: *mut u8, value: u32) -> u32 {
    let previous = fable2_ui_read_property(field, false);
    if previous == 0 {
        fable2_ui_write_property(field, value, false);
    }
    previous
}

#[no_mangle]
pub extern "C" fn fable2_ui_index_in_range(index: u32, start: u32, length: u32) -> bool {
    index >= start && index <= start.wrapping_add(length)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_property(source: *const u8, target: *mut u8) -> u32 {
    let value = fable2_ui_read_property(source, false);
    fable2_ui_write_property(target, value, false);
    value
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_init_properties(
    fields: *const *mut u8,
    values: *const u32,
    count: usize,
) {
    for (&field, &value) in std::slice::from_raw_parts(fields, count)
        .iter()
        .zip(std::slice::from_raw_parts(values, count))
    {
        fable2_ui_write_property(field, value, false);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_guarded_counter(
    field: *mut u8,
    observed: u32,
    expected: u32,
    delta: i32,
) -> u64 {
    if observed == expected {
        fable2_ui_change_counter(field, delta).current
    } else {
        u64::from(observed)
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_counter_is_nonnegative(value: i32) -> bool {
    value >= 0
}
