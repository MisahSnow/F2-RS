//! Vector userdata operations and affine transforms for the Gameface script runtime.

use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};

type Vector = [f64; 3];

#[repr(C)]
pub struct Components {
    value: Vector,
}

pub(crate) fn single(value: f64) -> f64 {
    f64::from(value as f32)
}

pub(crate) unsafe fn load(memory: RecordStorage, address: u32, offset: u32) -> f64 {
    fable2_ui_expand_float(memory.word(address, offset))
}

pub(crate) unsafe fn store(memory: RecordStorage, address: u32, offset: u32, value: f64) {
    memory.store(address, offset, fable2_ui_float_bits(value));
}

unsafe fn vector(memory: RecordStorage, address: u32) -> Vector {
    [0, 4, 8].map(|offset| load(memory, address, offset))
}

unsafe fn store_vector(memory: RecordStorage, address: u32, value: Vector) {
    for (offset, component) in [0, 4, 8].into_iter().zip(value) {
        store(memory, address, offset, component);
    }
}

#[repr(C)]
pub struct Comparison {
    left: f64,
    right: f64,
    delta: f64,
    limit: f64,
    visited: u32,
    equal: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_math_compare(
    base: *mut u8,
    left: u32,
    right: u32,
    tolerance: u32,
    matrix: bool,
) -> Comparison {
    let memory = RecordStorage(base);
    let limit = load(memory, tolerance, 0);
    let end = if matrix { 16 } else { 3 };
    for index in 0..end {
        let left = load(memory, left, index * 4);
        let right = load(memory, right, index * 4);
        let delta = single(left - right);
        // The matrix rejects strictly greater differences. Vector equality
        // requires a strictly smaller, ordered difference for every component.
        let failed = if matrix {
            delta.abs() > limit
        } else {
            delta.abs().partial_cmp(&limit) != Some(core::cmp::Ordering::Less)
        };
        if failed || index == end - 1 {
            return Comparison {
                left,
                right,
                delta,
                limit,
                visited: index + 1,
                equal: !failed,
            };
        }
    }
    unreachable!()
}

#[repr(C)]
pub struct VectorMetric {
    left: Vector,
    right: Vector,
    delta: Vector,
    y_product: f64,
    second_product: f64,
    squared: f64,
    length: f64,
}

fn dot_steps(left: Vector, right: Vector) -> (f64, f64, f64) {
    let y = single(right[1] * left[1]);
    let yz = single(right[2].mul_add(left[2], y));
    (y, yz, single(right[0].mul_add(left[0], yz)))
}

fn square_steps([x, y, z]: Vector) -> (f64, f64, f64) {
    let y_squared = single(y * y);
    let xy_squared = single(x.mul_add(x, y_squared));
    (y_squared, xy_squared, single(z.mul_add(z, xy_squared)))
}

// The bridge uses the intermediate values to reproduce volatile PPC registers.
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_metric(
    base: *mut u8,
    left: u32,
    right: u32,
    operation: u8,
    root: bool,
) -> VectorMetric {
    let memory = RecordStorage(base);
    let left = vector(memory, left);
    let right = if operation == 0 {
        left
    } else {
        vector(memory, right)
    };
    let delta = if operation == 2 {
        core::array::from_fn(|i| single(left[i] - right[i]))
    } else {
        left
    };
    let (y_product, second_product, squared) = if operation == 1 {
        dot_steps(left, right)
    } else {
        square_steps(delta)
    };
    let length = if root {
        single(squared.sqrt())
    } else {
        squared
    };
    VectorMetric {
        left,
        right,
        delta,
        y_product,
        second_product,
        squared,
        length,
    }
}

#[repr(C)]
pub struct Normalized {
    original: Vector,
    value: Vector,
    squared: f64,
    xy_squared: f64,
    tolerance: f64,
    unit: f64,
    difference: f64,
    length: f64,
    factor: f64,
    stage: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_normalize(
    base: *mut u8,
    address: u32,
    tolerance: u32,
    unit: u32,
) -> Normalized {
    let memory = RecordStorage(base);
    let original = vector(memory, address);
    let (_, xy_squared, squared) = square_steps(original);
    let tolerance = load(memory, tolerance, 0);
    let mut result = Normalized {
        original,
        value: original,
        squared,
        xy_squared,
        tolerance,
        unit: 0.0,
        difference: 0.0,
        length: 0.0,
        factor: 0.0,
        stage: 0,
    };
    if squared > tolerance {
        result.stage = 1;
        result.unit = load(memory, unit, 0);
        result.difference = single(squared - result.unit);
        if result.difference.abs() > tolerance {
            result.stage = 2;
            result.length = single(squared.sqrt());
            result.factor = single(result.unit / result.length);
            result.value = original.map(|component| single(component * result.factor));
            store_vector(memory, address, result.value);
        }
    }
    result
}

#[repr(C)]
pub struct Transformed {
    original: Vector,
    row: [Vector; 3],
    seed: Vector,
    partial: Vector,
    linear: Vector,
    translation: Vector,
    value: Vector,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_transform(
    base: *mut u8,
    address: u32,
    matrix: u32,
) -> Transformed {
    let memory = RecordStorage(base);
    let original = vector(memory, address);
    let mut result = Transformed {
        original,
        row: [[0.0; 3]; 3],
        seed: [0.0; 3],
        partial: [0.0; 3],
        linear: [0.0; 3],
        translation: [0.0; 3],
        value: [0.0; 3],
    };
    let [x, y, z] = original;
    for lane in 0..3 {
        let offset = lane as u32 * 4;
        let row = [0, 16, 32].map(|column| load(memory, matrix, column + offset));
        result.row[lane] = row;
        result.seed[lane] = single(row[1] * y);
        result.partial[lane] = single(row[2].mul_add(z, result.seed[lane]));
        result.linear[lane] = single(row[0].mul_add(x, result.partial[lane]));
        store(memory, address, offset, result.linear[lane]);
    }
    for lane in 0..3 {
        let offset = lane as u32 * 4;
        result.translation[lane] = load(memory, matrix, 48 + offset);
        result.value[lane] = single(result.translation[lane] + result.linear[lane]);
        store(memory, address, offset, result.value[lane]);
    }
    result
}

#[repr(C)]
pub struct VectorChange {
    left: Vector,
    right: Vector,
    intermediate: Vector,
    value: Vector,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_copy(
    base: *mut u8,
    address: u32,
    source: u32,
) -> Components {
    let memory = RecordStorage(base);
    let value = [0, 4, 8].map(|offset| {
        let value = load(memory, source, offset);
        store(memory, address, offset, value);
        value
    });
    Components { value }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_component(
    base: *mut u8,
    address: u32,
    component: u32,
    value: f64,
) {
    store(RecordStorage(base), address, component * 4, value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_change(
    base: *mut u8,
    left: u32,
    right: u32,
    factor: f64,
    operation: u8,
    destination: u32,
    write: bool,
    incremental: bool,
) -> VectorChange {
    let memory = RecordStorage(base);
    let mut result = VectorChange {
        left: vector(memory, left),
        right: [0.0; 3],
        intermediate: [0.0; 3],
        value: [0.0; 3],
    };
    for (lane, offset) in [0, 4, 8].into_iter().enumerate() {
        let a = result.left[lane];
        let b = if operation == 2 {
            factor
        } else {
            load(memory, right, offset)
        };
        result.right[lane] = b;
        result.value[lane] = match operation {
            0 => single(b + a),
            1 => single(a - b),
            2 => single(a * b),
            3 => {
                let delta = single(b - a);
                result.intermediate[lane] = delta;
                single(delta.mul_add(factor, a))
            }
            4 => {
                if a < b {
                    a
                } else {
                    b
                }
            }
            5 => {
                if a > b {
                    a
                } else {
                    b
                }
            }
            _ => unreachable!(),
        };
        if write && incremental {
            store(memory, destination, offset, result.value[lane]);
        }
    }
    if write && !incremental {
        store_vector(memory, destination, result.value);
    }
    result
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_cross(
    base: *mut u8,
    left: u32,
    right: u32,
) -> VectorChange {
    let memory = RecordStorage(base);
    let a = vector(memory, left);
    let b = vector(memory, right);
    let products = [
        single(b[1] * a[2]),
        single(a[0] * b[2]),
        single(a[1] * b[0]),
    ];
    let value = [
        single(a[1].mul_add(b[2], -products[0])),
        single(b[0].mul_add(a[2], -products[1])),
        single(b[1].mul_add(a[0], -products[2])),
    ];
    store_vector(memory, left, value);
    VectorChange {
        left: a,
        right: b,
        intermediate: products,
        value,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_format_args(
    base: *mut u8,
    address: u32,
    stack: u32,
) -> Components {
    let memory = RecordStorage(base);
    let components = vector(memory, address);
    for (offset, value) in [32, 40, 48].into_iter().zip(components) {
        let bits = value.to_bits();
        memory.store(stack, offset, (bits >> 32) as u32);
        memory.store(stack, offset + 4, bits as u32);
    }
    Components { value: components }
}

#[repr(C)]
pub struct VectorStackReturn {
    source: u32,
    payload: u32,
    tag: u32,
    previous_top: u32,
    next: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_stack_self(
    base: *mut u8,
    state: u32,
    missing: u32,
) -> VectorStackReturn {
    let memory = RecordStorage(base);
    let first = memory.word(state, 12);
    let top = memory.word(state, 8);
    let source = if first < top { first } else { missing };
    let payload = memory.word(source, 0);
    memory.store(top, 0, payload);
    let tag = memory.word(source, 4);
    memory.store(top, 4, tag);
    let previous_top = memory.word(state, 8);
    let next = previous_top.wrapping_add(8);
    memory.store(state, 8, next);
    VectorStackReturn {
        source,
        payload,
        tag,
        previous_top,
        next,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_vector_push_scalar(
    base: *mut u8,
    state: u32,
    value: u32,
    tag: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let top = memory.word(state, 8);
    memory.store(top, 4, tag);
    memory.store(top, 0, value);
    let previous_top = memory.word(state, 8);
    memory.store(state, 8, previous_top.wrapping_add(8));
    previous_top
}

#[repr(C)]
pub struct RotationInputs {
    x: f64,
    y: f64,
    z: f64,
    z_squared: f64,
    horizontal_squared: f64,
    horizontal: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rotation_direction_inputs(
    base: *mut u8,
    address: u32,
) -> RotationInputs {
    let [x, y, z] = vector(RecordStorage(base), address);
    let z_squared = single(z * z);
    let horizontal_squared = single(x.mul_add(x, z_squared));
    let horizontal = single(horizontal_squared.sqrt());
    RotationInputs {
        x,
        y,
        z,
        z_squared,
        horizontal_squared,
        horizontal,
    }
}

#[repr(C)]
pub struct RotationAngles {
    yaw: f64,
    roll: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rotation_from_angles(
    base: *mut u8,
    address: u32,
    pitch: f64,
    yaw: f64,
    default_roll: u32,
) -> RotationAngles {
    let memory = RecordStorage(base);
    let yaw = single(yaw);
    store(memory, address, 0, pitch);
    store(memory, address, 4, yaw);
    let roll = load(memory, default_roll, 0);
    store(memory, address, 8, roll);
    RotationAngles { yaw, roll }
}
