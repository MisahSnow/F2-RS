//! Matrix userdata operations for the Gameface script runtime.

use crate::ui_records::RecordStorage;
use crate::ui_script_values::{fable2_ui_script_step_top, fable2_ui_write_script_value};
use crate::ui_vectors::{load, single, store};

type Vector = [f64; 3];

#[repr(C)]
pub struct MatrixConstructor {
    key_page: i64,
    key: i64,
    constructor: i64,
    key_length: u32,
}

#[repr(C)]
pub struct MatrixRegistration {
    constructors: [MatrixConstructor; 4],
}

#[no_mangle]
pub extern "C" fn fable2_ui_matrix_constructors() -> *const MatrixRegistration {
    const SCRIPT_CODE: i64 = -2_101_608_448;
    static REGISTRATION: MatrixRegistration = MatrixRegistration {
        constructors: [
            MatrixConstructor {
                key_page: -2_113_142_784,
                key: 0x820b_dae8_u32 as i32 as i64,
                constructor: SCRIPT_CODE - 18752,
                key_length: 7,
            },
            MatrixConstructor {
                key_page: -2_112_946_176,
                key: 0x820f_3104_u32 as i32 as i64,
                constructor: SCRIPT_CODE - 18232,
                key_length: 10,
            },
            MatrixConstructor {
                key_page: -2_113_929_216,
                key: 0x8200_1064_u32 as i32 as i64,
                constructor: SCRIPT_CODE - 15040,
                key_length: 10,
            },
            MatrixConstructor {
                key_page: -2_113_142_784,
                key: 0x820c_3258_u32 as i32 as i64,
                constructor: SCRIPT_CODE - 16424,
                key_length: 4,
            },
        ],
    };
    &REGISTRATION
}

#[repr(C)]
pub struct MatrixRegistryEntry {
    name: u32,
    callback: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_registry_entry(
    base: *mut u8,
    address: u32,
) -> MatrixRegistryEntry {
    let memory = RecordStorage(base);
    let name = memory.word(address, 0);
    let callback = if name != 0 {
        memory.word(address, 4)
    } else {
        0
    };
    MatrixRegistryEntry { name, callback }
}

#[repr(C)]
pub struct MatrixRegistrationArguments {
    bottom: u32,
    top: u32,
    object: u64,
    key: u64,
    value: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_registration_arguments(
    base: *mut u8,
    state: u32,
    missing: u64,
) -> MatrixRegistrationArguments {
    let memory = RecordStorage(base);
    let bottom = memory.word(state, 12);
    let top = memory.word(state, 8);
    MatrixRegistrationArguments {
        bottom,
        top,
        object: if bottom < top { bottom.into() } else { missing },
        key: u64::from(top).wrapping_sub(16),
        value: u64::from(top).wrapping_sub(8),
    }
}

#[repr(C)]
pub struct BasisScale {
    factors: [Vector; 3],
    original: [Vector; 3],
    result: [Vector; 3],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_scale_basis(
    base: *mut u8,
    address: u32,
    vector: u32,
) -> BasisScale {
    let memory = RecordStorage(base);
    let mut scaled = BasisScale {
        factors: [[0.; 3]; 3],
        original: [[0.; 3]; 3],
        result: [[0.; 3]; 3],
    };
    for row in 0..3 {
        for col in 0..3 {
            let offset = (row * 16 + col * 4) as u32;
            let original = load(memory, address, offset);
            let factor = load(memory, vector, row as u32 * 4);
            let result = single(original * factor);
            store(memory, address, offset, result);
            scaled.original[row][col] = original;
            scaled.factors[row][col] = factor;
            scaled.result[row][col] = result;
        }
    }
    scaled
}

#[repr(u8)]
pub enum MatrixEditArguments {
    Vector,
    Scalars,
    Invalid,
}

#[no_mangle]
pub extern "C" fn fable2_ui_matrix_edit_arguments(count: i32) -> MatrixEditArguments {
    match count {
        2 => MatrixEditArguments::Vector,
        4 => MatrixEditArguments::Scalars,
        _ => MatrixEditArguments::Invalid,
    }
}

#[repr(C)]
pub struct MatrixRotation {
    angles: Vector,
    factor: f64,
    packed: [u64; 2],
    dispatch: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_prepare_rotation(
    base: *mut u8,
    components: u32,
    frame: u32,
    angle_constants: u32,
    jump_table: u32,
    application: u32,
) -> MatrixRotation {
    let memory = RecordStorage(base);
    let factor = load(memory, angle_constants, 0);
    let angles =
        std::array::from_fn(|index| single(load(memory, components, index as u32 * 4) * factor));
    let default_component = load(memory, angle_constants.wrapping_sub(18768), 0);
    for (index, value) in angles.into_iter().chain([default_component]).enumerate() {
        store(memory, frame, 80 + index as u32 * 4, value);
    }
    let packed = [memory.wide(frame, 80), memory.wide(frame, 88)];
    memory.store(frame, 96, application);
    MatrixRotation {
        angles,
        factor,
        packed,
        dispatch: memory.word(jump_table, 0),
    }
}

#[repr(C)]
pub struct MatrixComposition {
    volatile_floats: [f64; 14],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_compose(
    base: *mut u8,
    left: u32,
    right: u32,
    frame: u32,
) -> MatrixComposition {
    let memory = RecordStorage(base);
    let read_matrix = |address| {
        std::array::from_fn::<_, 4, _>(|row| {
            std::array::from_fn::<_, 4, _>(|col| load(memory, address, (row * 16 + col * 4) as u32))
        })
    };
    let lhs = read_matrix(left);
    let rhs = read_matrix(right);
    for (col, value) in lhs[1].into_iter().enumerate() {
        store(memory, frame, 80 + col as u32 * 4, value);
    }
    store(memory, frame, 96, rhs[2][3]);
    store(memory, frame, 100, rhs[3][3]);

    let mut last_row_before_third = [0.; 4];
    let mut last_row_before_fourth = [0.; 4];
    let mut last_row = [0.; 4];
    // The guest computes right × left, starting each dot product at term 1.
    // Preserve multiplicand order for nonfinite operands and round each step.
    for (row, factors) in rhs.into_iter().enumerate() {
        for col in 0..4 {
            let initial = if row == 0 {
                single(lhs[1][col] * factors[1])
            } else {
                single(factors[1] * lhs[1][col])
            };
            let second = if row == 0 {
                single(lhs[0][col].mul_add(factors[0], initial))
            } else {
                single(factors[0].mul_add(lhs[0][col], initial))
            };
            let third = if row == 0 && col != 0 {
                single(lhs[2][col].mul_add(factors[2], second))
            } else {
                single(factors[2].mul_add(lhs[2][col], second))
            };
            let result = if row == 0 && col != 0 {
                single(lhs[3][col].mul_add(factors[3], third))
            } else {
                single(factors[3].mul_add(lhs[3][col], third))
            };
            store(memory, frame, 112 + (row * 16 + col * 4) as u32, result);
            if row == 3 {
                last_row_before_third[col] = second;
                last_row_before_fourth[col] = third;
                last_row[col] = result;
            }
        }
    }
    MatrixComposition {
        volatile_floats: [
            last_row_before_fourth[1],
            last_row_before_fourth[0],
            rhs[3][2],
            lhs[2][2],
            last_row_before_third[3],
            last_row_before_third[2],
            last_row[3],
            last_row[2],
            last_row[1],
            lhs[3][3],
            last_row[0],
            rhs[3][3],
            last_row_before_fourth[3],
            last_row_before_fourth[2],
        ],
    }
}

#[repr(C)]
pub struct MatrixComponents {
    left: Vector,
    right: Vector,
    result: Vector,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_components(
    base: *mut u8,
    matrix: u32,
    vector: u32,
    numbers: *const f64,
    diagonal: bool,
    translate: bool,
) -> MatrixComponents {
    let memory = RecordStorage(base);
    let offsets = if diagonal { [0, 20, 40] } else { [48, 52, 56] };
    let mut result = MatrixComponents {
        left: [0.; 3],
        right: [0.; 3],
        result: [0.; 3],
    };
    for (i, offset) in offsets.into_iter().enumerate() {
        result.right[i] = if numbers.is_null() {
            load(memory, vector, i as u32 * 4)
        } else {
            *numbers.add(i)
        };
        result.result[i] = if translate {
            let left = load(memory, matrix, offset);
            result.left[i] = left;
            if numbers.is_null() {
                single(result.right[i] + left)
            } else {
                single(left + result.right[i])
            }
        } else {
            result.right[i]
        };
        store(memory, matrix, offset, result.result[i]);
    }
    result
}

#[repr(C)]
pub struct Transposed {
    lower: [f64; 6],
    upper: [f64; 6],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_transpose(base: *mut u8, matrix: u32) -> Transposed {
    let memory = RecordStorage(base);
    let upper_offsets = [4, 8, 12, 24, 28, 44];
    let lower_offsets = [16, 32, 48, 36, 52, 56];
    let lower = lower_offsets.map(|offset| load(memory, matrix, offset));
    let upper = upper_offsets.map(|offset| load(memory, matrix, offset));
    for i in 0..6 {
        store(memory, matrix, upper_offsets[i], lower[i]);
        store(memory, matrix, lower_offsets[i], upper[i]);
    }
    Transposed { lower, upper }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_return_number(
    base: *mut u8,
    state: u32,
    number: f64,
) -> u64 {
    let destination = RecordStorage(base).word(state, 8);
    fable2_ui_write_script_value(base, destination, (number as f32).to_bits(), 3);
    fable2_ui_script_step_top(base, state, 8)
}

#[repr(C)]
pub struct Determinant {
    rows: [Vector; 3],
    products: [f64; 6],
    value: f64,
    zero: f64,
    positive: f64,
    negative: f64,
    last_term: f64,
    epsilon: f64,
    spread: f64,
    ratio: f64,
    tested_epsilon: bool,
    skip_inversion: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_determinant(
    base: *mut u8,
    matrix: u32,
    zero: u32,
    epsilon: u32,
) -> Determinant {
    let memory = RecordStorage(base);
    let rows = core::array::from_fn(|row| {
        core::array::from_fn(|column| load(memory, matrix, (row * 16 + column * 4) as u32))
    });
    let [[a, b, c], [d, e, f], [g, h, i]] = rows;
    let products = [
        single(e * i),
        single(f * g),
        single(d * h),
        single(g * e),
        single(d * i),
        single(h * f),
    ];
    let [ei, fg, dh, ge, di, hf] = products;
    let zero = load(memory, zero, 0);
    let terms = [
        single(a * ei),
        single(b * fg),
        single(c * dh),
        -single(ge * c),
        -single(di * b),
        -single(hf * a),
    ];
    let mut positive = zero;
    let mut negative = zero;
    for (index, term) in terms.into_iter().enumerate() {
        // Match the original's separate sums and its assignment for the first term.
        let sum = if !term.is_nan() && !zero.is_nan() && term < zero {
            &mut negative
        } else {
            &mut positive
        };
        *sum = if index == 0 {
            term
        } else {
            single(term + *sum)
        };
    }
    let value = single(negative + positive);
    let tested_epsilon = !value.is_nan() && !zero.is_nan() && value == zero;
    let (epsilon, spread, ratio) = if tested_epsilon {
        let spread = single(positive - negative);
        (load(memory, epsilon, 0), spread, single(value / spread))
    } else {
        (0., 0., 0.)
    };
    let magnitude = ratio.abs();
    let skip_inversion =
        tested_epsilon && !magnitude.is_nan() && !epsilon.is_nan() && magnitude < epsilon;
    Determinant {
        rows,
        products,
        value,
        zero,
        positive,
        negative,
        last_term: terms[5],
        epsilon,
        spread,
        ratio,
        tested_epsilon,
        skip_inversion,
    }
}

#[repr(C)]
pub struct MatrixInverse {
    basis: [Vector; 3],
    offset: Vector,
    y_terms: Vector,
    xy_terms: Vector,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_write_inverse(
    base: *mut u8,
    matrix: u32,
    target: u32,
    unit: u32,
    determinant: *const Determinant,
) -> MatrixInverse {
    let memory = RecordStorage(base);
    let determinant = &*determinant;
    let [[a, b, c], [d, e, f], [g, h, i]] = determinant.rows;
    let [ei, fg, dh, ge, di, hf] = determinant.products;
    let factor = single(load(memory, unit, 0) / determinant.value);
    let adjugate = [
        [
            single(ei - hf),
            single(b.mul_add(i, -single(c * h))),
            single(b.mul_add(f, -single(c * e))),
        ],
        [
            single(di - fg),
            single(a.mul_add(i, -single(c * g))),
            single(f.mul_add(a, -single(c * d))),
        ],
        [
            single(dh - ge),
            single(h.mul_add(a, -single(b * g))),
            single(a.mul_add(e, -single(d * b))),
        ],
    ];
    let mut basis = adjugate.map(|row| row.map(|value| single(value * factor)));
    for (row, column) in [(0, 1), (1, 0), (1, 2), (2, 1)] {
        basis[row][column] = -basis[row][column];
    }
    let [x, y, z] = [48, 52, 56].map(|offset| load(memory, matrix, offset));
    let y_terms = basis[1].map(|entry| single(y * entry));
    let xy_terms = core::array::from_fn(|i| single(x.mul_add(basis[0][i], y_terms[i])));
    let offset = core::array::from_fn(|i| single(-z.mul_add(basis[2][i], xy_terms[i])));
    for (row, elements) in basis.into_iter().chain([offset]).enumerate() {
        for (column, value) in elements.into_iter().enumerate() {
            store(memory, target, (row * 16 + column * 4) as u32, value);
        }
    }
    MatrixInverse {
        basis,
        offset,
        y_terms,
        xy_terms,
    }
}

#[repr(C)]
pub struct MatrixFormat {
    last: f64,
    next: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_matrix_format_elements(
    base: *mut u8,
    matrix: u32,
    state: u32,
) -> MatrixFormat {
    let memory = RecordStorage(base);
    let mut result = MatrixFormat { last: 0.0, next: 0 };
    for offset in (0..64).step_by(4) {
        result.last = load(memory, matrix, offset);
        result.next = fable2_ui_matrix_return_number(base, state, result.last);
    }
    result
}
