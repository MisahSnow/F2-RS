//! Gameface widget record tables and data-driven transitions.

use crate::ui_records::{fable2_ui_expand_float, RecordStorage};
use crate::ui_vectors::{load, single, store};

#[repr(C)]
pub struct WidgetRecordLookup {
    cursor: u64,
    count: u32,
    table: u32,
    record: u32,
    record_key: u32,
    index: u32,
    found: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_widget_record(
    base: *mut u8,
    owner: u32,
    key: u32,
    transitions: bool,
) -> WidgetRecordLookup {
    let memory = RecordStorage(base);
    let (table_offset, count_offset) = if transitions { (88, 96) } else { (40, 48) };
    let count = memory.word(owner, count_offset);
    let mut result = WidgetRecordLookup {
        cursor: 0,
        count,
        table: 0,
        record: 0,
        record_key: 0,
        index: 0,
        found: false,
    };
    if count as i32 <= 0 {
        return result;
    }

    let table = memory.word(owner, table_offset);
    result.table = table;
    result.cursor = u64::from(table);
    for index in 0..count {
        let record = memory.word(result.cursor as u32, 0);
        let record_key = memory.word(record, 0);
        result.record = record;
        result.record_key = record_key;
        if record_key == key {
            result.index = index;
            result.found = true;
            return result;
        }
        result.cursor += 4;
    }
    result.index = count;
    result
}

#[repr(C)]
pub struct WidgetTransitionGroup {
    table: u32,
    index: u32,
    entry: u32,
    offset: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_transition_group(
    base: *mut u8,
    owner: u32,
    next: u32,
    update: bool,
) -> WidgetTransitionGroup {
    const ACTIVE_GROUP: u32 = 152;
    let memory = RecordStorage(base);
    let table = memory.word(owner, 88);
    let index = if !update {
        memory.word(owner, ACTIVE_GROUP)
    } else {
        memory.store(owner, ACTIVE_GROUP, next);
        next
    };
    let offset = index.wrapping_mul(4);
    let entry = memory.word(table, offset);
    WidgetTransitionGroup {
        table,
        index,
        entry,
        offset,
    }
}

#[repr(C)]
pub struct WidgetVisibility {
    target_flags: u64,
    previous: u8,
    current: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_visibility(
    base: *mut u8,
    widget: u32,
    hidden: bool,
) -> WidgetVisibility {
    let memory = RecordStorage(base);
    let previous = memory.byte(widget, 868);
    let current = if hidden { previous | 4 } else { previous & !4 };
    memory.field(widget, 868).write_volatile(current);
    WidgetVisibility {
        target_flags: u64::from(widget) + 852,
        previous,
        current,
    }
}
const WIDGET_TRANSITION_CACHE: u32 = 0x834c3310;
const WIDGET_SCRIPT_MESSAGES: i64 = -2112880640;
const SCRIPT_EVENT_NAMES: i64 = -2112946176;

#[repr(C)]
pub struct WidgetTransitionName {
    page: i64,
    offset: i32,
    bit: u32,
}

const WIDGET_TRANSITION_NAMES: [(i64, i32); 8] = [
    (SCRIPT_EVENT_NAMES, 10632),
    (WIDGET_SCRIPT_MESSAGES, -6760),
    (WIDGET_SCRIPT_MESSAGES, -6752),
    (WIDGET_SCRIPT_MESSAGES, -6744),
    (WIDGET_SCRIPT_MESSAGES, -11020),
    (SCRIPT_EVENT_NAMES, 8220),
    (WIDGET_SCRIPT_MESSAGES, -6736),
    (WIDGET_SCRIPT_MESSAGES, -6724),
];

#[no_mangle]
pub extern "C" fn fable2_ui_widget_transition_name(kind: u32) -> WidgetTransitionName {
    let (page, offset) = WIDGET_TRANSITION_NAMES[kind as usize];
    WidgetTransitionName {
        page,
        offset,
        bit: 1 << kind,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_transition_cached(base: *mut u8, flags: u32) {
    RecordStorage(base).store(WIDGET_TRANSITION_CACHE, 4, flags);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_transition_hash(base: *mut u8, kind: u32, hash: u32) {
    let address = WIDGET_TRANSITION_CACHE.wrapping_sub(kind * 4);
    RecordStorage(base).store(address, 0, hash);
}

#[repr(C)]
pub struct WidgetTransitionKind {
    match_or_last: u32,
    kind: u32,
    matched: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_transition_kind(
    base: *mut u8,
    command: u32,
    hash: u32,
) -> WidgetTransitionKind {
    let memory = RecordStorage(base);
    let mut last = 0;
    for kind in 0..WIDGET_TRANSITION_NAMES.len() as u32 {
        let address = WIDGET_TRANSITION_CACHE.wrapping_sub(kind * 4);
        last = memory.word(address, 0);
        if last == hash {
            memory.store(command, 0, kind);
            return WidgetTransitionKind {
                match_or_last: last,
                kind,
                matched: true,
            };
        }
    }
    WidgetTransitionKind {
        match_or_last: last,
        kind: 0,
        matched: false,
    }
}
#[repr(C)]
pub struct WidgetAssetPath {
    slash: i64,
    backslash: i64,
    last_step: i64,
    last_byte: u8,
    read_byte: bool,
    decremented: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_asset_path(
    base: *mut u8,
    path: u32,
    length: u16,
) -> WidgetAssetPath {
    let memory = RecordStorage(base);
    let mut slash = -1;
    let mut backslash = -1;
    let mut last_step = -1;
    let mut last_byte = 0;
    let mut decremented = false;
    for separator in [b'/', b'\\'] {
        let mut index = i64::from(length) - 1;
        while index >= 0 {
            last_byte = memory.byte(path, index as u32);
            if last_byte == separator {
                break;
            }
            index -= 1;
            last_step = index;
            decremented = true;
        }
        if separator == b'/' {
            slash = index;
        } else {
            backslash = index;
        }
    }
    WidgetAssetPath {
        slash,
        backslash,
        last_step,
        last_byte,
        read_byte: length != 0,
        decremented,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_widget_asset_array(
    base: *mut u8,
    array: u32,
    growth: f64,
) {
    fable2_ui_initialize_widget_asset_array_bits(base, array, (growth as f32).to_bits());
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_widget_asset_array_bits(
    base: *mut u8,
    array: u32,
    growth: u32,
) {
    let memory = RecordStorage(base);
    memory.store(array, 44, growth);
    memory.store(array, 32, 0);
    memory.store(array, 36, 0);
    memory.store(array, 40, 0);
}
#[repr(C)]
pub struct WidgetBoundsUpdate {
    floats: [f64; 3],
    comparison: [f64; 2],
    seeded: bool,
}

unsafe fn copy_bounds_point(memory: RecordStorage, destination: u32, source: u32) -> [f64; 3] {
    std::array::from_fn(|axis| {
        let offset = 4 * axis as u32;
        let bits = memory.word(source, offset);
        memory.store(destination, offset, bits);
        fable2_ui_expand_float(bits)
    })
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_copy_point(
    base: *mut u8,
    destination: u32,
    source: u32,
    values: *mut [f64; 3],
) {
    let memory = RecordStorage(base);
    let raw: [u32; 3] = std::array::from_fn(|axis| memory.word(source, axis as u32 * 4));
    for (axis, bits) in raw.into_iter().enumerate() {
        memory.store(destination, axis as u32 * 4, bits);
    }
    values.write(raw.map(|bits| fable2_ui_expand_float(bits)));
}

unsafe fn store_bounds_value(memory: RecordStorage, bounds: u32, offset: u32, value: f64) {
    let bits = (value as f32).to_bits();
    let quiet = if bits & 0x7fff_ffff > 0x7f80_0000 {
        0x0040_0000
    } else {
        0
    };
    memory.store(bounds, offset, bits | quiet);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_include_point(
    base: *mut u8,
    bounds: u32,
    point: u32,
) -> WidgetBoundsUpdate {
    let memory = RecordStorage(base);
    let upper = bounds.wrapping_add(12);
    let minimum = load(memory, bounds, 0);
    let maximum = load(memory, upper, 0);

    if minimum > maximum {
        let mut floats = [maximum, minimum, 0.];
        for destination in [bounds, upper] {
            if destination != point {
                floats = copy_bounds_point(memory, destination, point);
            }
        }
        return WidgetBoundsUpdate {
            floats,
            comparison: [0.; 2],
            seeded: true,
        };
    }

    for axis in 0..3 {
        let offset = 4 * axis;
        let old = load(memory, bounds, offset);
        let incoming = load(memory, point, offset);
        store_bounds_value(
            memory,
            bounds,
            offset,
            if old < incoming { old } else { incoming },
        );
    }

    let mut comparison = [0.; 2];
    let mut floats = [0.; 3];
    for axis in 0..3 {
        let offset = 4 * axis;
        let old = load(memory, upper, offset);
        let incoming = load(memory, point, offset);
        let result = if old > incoming { old } else { incoming };
        store_bounds_value(memory, upper, offset, result);
        comparison = [old, incoming];
        floats = [result, incoming, 0.];
    }
    WidgetBoundsUpdate {
        floats,
        comparison,
        seeded: false,
    }
}

#[repr(C)]
pub struct WidgetBoundsCorners {
    minimum: [f64; 3],
    maximum: [f64; 3],
    seeds: [f64; 2],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_bounds_corners(
    base: *mut u8,
    bounds: u32,
    frame: u32,
) -> WidgetBoundsCorners {
    let memory = RecordStorage(base);
    let min: [u32; 3] = std::array::from_fn(|axis| memory.word(bounds, 4 * axis as u32));
    let max: [u32; 3] = std::array::from_fn(|axis| memory.word(bounds, 12 + 4 * axis as u32));
    let upper_seed = memory.word(0x8209de04, 0);
    let lower_seed = memory.word(0x820994c0, 0);
    for axis in 0..3 {
        memory.store(frame, 80 + 4 * axis, lower_seed);
        memory.store(frame, 92 + 4 * axis, upper_seed);
    }
    for (corner, xyz) in [
        [min[0], min[1], min[2]],
        [min[0], min[1], max[2]],
        [min[0], max[1], min[2]],
        [min[0], max[1], max[2]],
        [max[0], min[1], min[2]],
        [max[0], min[1], max[2]],
        [max[0], max[1], min[2]],
        [max[0], max[1], max[2]],
    ]
    .into_iter()
    .enumerate()
    {
        for (axis, bits) in xyz.into_iter().enumerate() {
            memory.store(frame, 112 + 12 * corner as u32 + 4 * axis as u32, bits);
        }
    }
    WidgetBoundsCorners {
        minimum: min.map(|bits| fable2_ui_expand_float(bits)),
        maximum: max.map(|bits| fable2_ui_expand_float(bits)),
        seeds: [
            fable2_ui_expand_float(lower_seed),
            fable2_ui_expand_float(upper_seed),
        ],
    }
}

#[repr(C)]
pub struct WidgetTransformedPoint {
    floating_registers: [f64; 14],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_transform_corner(
    base: *mut u8,
    matrix: u32,
    corner: u32,
) -> WidgetTransformedPoint {
    let memory = RecordStorage(base);
    let [x, y, z] = std::array::from_fn(|axis| load(memory, corner, 4 * axis as u32));
    let at = |offset| load(memory, matrix, offset);
    let first_x = single(at(0) * x);
    let first_y = single(at(20) * y);
    let first_z = single(at(40) * z);
    let xy_x = single(at(16).mul_add(y, first_x));
    let xy_y = single(at(4).mul_add(x, first_y));
    let yz_z = single(at(24).mul_add(y, first_z));
    let transformed_x = single(z.mul_add(at(32), xy_x));
    let transformed_y = single(z.mul_add(at(36), xy_y));
    let transformed_z = single(x.mul_add(at(8), yz_z));
    let [dx, dy, dz] = [at(48), at(52), at(56)];
    let result_x = single(transformed_x + dx);
    let result_y = single(transformed_y + dy);
    let result_z = single(transformed_z + dz);
    store(memory, corner, 0, result_x);
    store(memory, corner, 4, result_y);
    store(memory, corner, 8, result_z);
    WidgetTransformedPoint {
        floating_registers: [
            result_z,
            result_y,
            result_x,
            transformed_z,
            transformed_y,
            transformed_x,
            yz_z,
            xy_y,
            dy,
            dz,
            dx,
            at(8),
            z,
            y,
        ],
    }
}
#[repr(C)]
pub struct WidgetVirtualMethod {
    table: u32,
    method: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_virtual_method(
    base: *mut u8,
    object: u32,
    slot: u32,
) -> WidgetVirtualMethod {
    let memory = RecordStorage(base);
    let table = memory.word(object, 0);
    let method = memory.word(table, slot);
    WidgetVirtualMethod { table, method }
}

#[repr(C)]
pub struct WidgetRemovalNotice {
    method: u32,
    context: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_removal_notice(
    base: *mut u8,
    owner: u32,
) -> WidgetRemovalNotice {
    let memory = RecordStorage(base);
    let method = memory.word(owner, 588);
    let context = if method != 0 {
        memory.word(owner, 592)
    } else {
        0
    };
    WidgetRemovalNotice { method, context }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_owned_resource(base: *mut u8, object: u32) -> u32 {
    RecordStorage(base).word(object, 32)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_owner_manager(base: *mut u8, owner: u32) -> u32 {
    RecordStorage(base).word(owner, 524)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_owner_asset(base: *mut u8, owner: u32) -> u32 {
    RecordStorage(base).word(owner, 584)
}
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_attach_widget_owner(base: *mut u8, owner: u32, parent: u32) {
    let memory = RecordStorage(base);
    memory.store(owner, 520, parent);
    memory.store(owner, 524, 0);
    memory.store(owner, 528, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_widget_owner_handlers(base: *mut u8, owner: u32) {
    let memory = RecordStorage(base);
    for field in [584, 588, 596] {
        memory.store(owner, field, 0);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_widget_owner(
    base: *mut u8,
    owner: u32,
    asset: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let parent = memory.word(owner, 520);
    memory.store(owner, 584, asset);
    memory.store(parent, 168, owner);
    parent
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_path_result(base: *mut u8, result: u32, value: u8) {
    RecordStorage(base).field(result, 0).write_volatile(value);
}

#[repr(C)]
pub struct WidgetBindingRange {
    last: u64,
    first: u32,
    count: u32,
    bytes: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_binding_range(
    base: *mut u8,
    range: u32,
) -> WidgetBindingRange {
    let memory = RecordStorage(base);
    let count = memory.word(range, 8);
    let first = memory.word(range, 0);
    let bytes = count << 2;
    WidgetBindingRange {
        last: u64::from(first) + u64::from(bytes),
        first,
        count,
        bytes,
    }
}

#[repr(C)]
pub struct WidgetBindingKey {
    record: u32,
    key: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_binding_key(
    base: *mut u8,
    entry: u32,
    offset: u32,
) -> WidgetBindingKey {
    let memory = RecordStorage(base);
    let record = memory.word(entry, 0);
    let key = memory.word(record, offset);
    WidgetBindingKey { record, key }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_binding_match(
    base: *mut u8,
    entry: u32,
    state: u32,
) -> WidgetBindingKey {
    let binding = fable2_ui_widget_binding_key(base, entry, 4);
    RecordStorage(base).store(state, 208, binding.key);
    binding
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_binding_batch_count(base: *mut u8, batches: u32) -> u32 {
    RecordStorage(base).word(batches, 1632)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_binding_batch_root(base: *mut u8, batch: u32) -> u32 {
    RecordStorage(base).word(batch, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_bindings_stopped(base: *mut u8, state: u32) -> u8 {
    RecordStorage(base).byte(state, 212)
}

#[repr(C)]
pub struct WidgetDisplayAsset {
    next_top: u64,
    state: u32,
    asset: u32,
    slot: u32,
    previous_top: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_push_widget_display_asset(
    base: *mut u8,
    owner: u32,
    script: u32,
) -> WidgetDisplayAsset {
    let memory = RecordStorage(base);
    let asset = memory.word(owner, 584);
    let state = memory.word(script, 4);
    let slot = memory.word(state, 8);
    crate::ui_script_values::fable2_ui_write_script_value(base, slot, asset, 2);
    let previous_top = memory.word(state, 8);
    let next_top = u64::from(previous_top) + 8;
    memory.store(state, 8, next_top as u32);
    WidgetDisplayAsset {
        next_top,
        state,
        asset,
        slot,
        previous_top,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clear_widget_display_name(base: *mut u8, name: u32) {
    let memory = RecordStorage(base);
    memory.store(name, 0, 0);
    memory.store_half(name, 4, 0);
    memory.store_half(name, 6, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_widget_display_resource(
    base: *mut u8,
    widget: u32,
    resource: u32,
) {
    RecordStorage(base).store(widget, 32, resource);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_widget_forwarding_member(base: *mut u8, widget: u32) -> u32 {
    RecordStorage(base).word(widget, 168)
}
