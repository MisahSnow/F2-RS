//! Polynomial coefficients and root normalization for the UI curve evaluator.

use crate::ui_records::RecordStorage;

const COEFFICIENTS: u32 = 0x820a_0000_u32.wrapping_sub(8700);
const CURVE_CONSTANTS: u32 = 0x8210_0000;

fn single(value: f64) -> f64 {
    f64::from(value as f32)
}

unsafe fn read(storage: RecordStorage, address: u32, offset: i32) -> f64 {
    f64::from(f32::from_bits(storage.word(address, offset as u32)))
}

unsafe fn write(storage: RecordStorage, address: u32, offset: u32, value: f64) {
    storage.store(address, offset, (value as f32).to_bits());
}

#[repr(C)]
pub struct CubicCoefficients {
    discriminant: f64,
    normalized: f64,
    cross: f64,
    first_cube: f64,
    second_linear: f64,
    quadratic_cross: f64,
    first_square: f64,
    first_linear: f64,
    reciprocal: f64,
    constant: f64,
    linear: f64,
    normalized_constant: f64,
    tolerance: f64,
    second_cube: f64,
    quadratic: f64,
    third: f64,
    half: f64,
    depressed_linear: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reduce_cubic(
    base: *mut u8,
    polynomial: u32,
) -> CubicCoefficients {
    let storage = RecordStorage(base);
    let constant = read(storage, polynomial, 0);
    let linear = read(storage, polynomial, 4);
    let quadratic = read(storage, polynomial, 8);
    let cubic = read(storage, polynomial, 12);
    let reciprocal = single(read(storage, COEFFICIENTS, -18756) / cubic);
    let third = read(storage, COEFFICIENTS, -9060);
    let tolerance = read(storage, CURVE_CONSTANTS, 832);
    let quadratic = single(quadratic * reciprocal);
    let first_linear = single(linear * reciprocal);
    let first_square = single(quadratic * quadratic);
    let quadratic_cross = single(first_linear * quadratic);
    let second_linear = single(-first_square.mul_add(third, -first_linear));
    let first_cube = single(first_square * quadratic);
    let cross = single(quadratic_cross * third);
    let depressed_linear = single(second_linear * third);
    let normalized = single(first_cube.mul_add(read(storage, CURVE_CONSTANTS, 836), -cross));
    let normalized_constant = single(reciprocal.mul_add(constant, normalized));
    let second_cube = single(single(depressed_linear * depressed_linear) * depressed_linear);
    let half = single(normalized_constant * read(storage, COEFFICIENTS, -19152));
    let discriminant = single(half.mul_add(half, second_cube));
    CubicCoefficients {
        discriminant,
        normalized,
        cross,
        first_cube,
        second_linear,
        quadratic_cross,
        first_square,
        first_linear,
        reciprocal,
        constant,
        linear,
        normalized_constant,
        tolerance,
        second_cube,
        quadratic,
        third,
        half,
        depressed_linear,
    }
}

#[repr(C)]
pub struct CurvePolynomial {
    quadratic: f64,
    zero: f64,
    second_product: f64,
    first_product: f64,
    third_product: f64,
    second_delta: f64,
    quadratic_delta: f64,
    cubic_delta: f64,
    constant: f64,
    cubic: f64,
    linear: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_curve_polynomial(
    base: *mut u8,
    stack: u32,
    first: f64,
    second: f64,
    third: f64,
    fourth: f64,
    fifth: f64,
) -> CurvePolynomial {
    let storage = RecordStorage(base);
    let table = 0x820a_0000_u32.wrapping_sub(19232);
    let weight = read(storage, table, 1320);
    let second_product = single(second * weight);
    let third_product = single(third * weight);
    let first_product = single(first * weight);
    let zero = read(storage, table, -8236);
    write(storage, stack, 80, zero);
    storage.store(stack, 84, 0);
    storage.store(stack, 88, 0);
    let constant = single(first - fifth);
    write(storage, stack, 96, constant);
    let linear = single(second_product - first_product);
    write(storage, stack, 100, linear);
    let second_delta = single(second_product - first);
    let quadratic_delta = single(-second.mul_add(read(storage, table, -8632), -first_product));
    let cubic_delta = single(second_delta - third_product);
    let quadratic = single(quadratic_delta + third_product);
    let cubic = single(cubic_delta + fourth);
    write(storage, stack, 104, quadratic);
    write(storage, stack, 108, cubic);
    CurvePolynomial {
        quadratic,
        zero,
        second_product,
        first_product,
        third_product,
        second_delta,
        quadratic_delta,
        cubic_delta,
        constant,
        cubic,
        linear,
    }
}

#[repr(C)]
pub struct CurveRoot {
    original: f64,
    shifted: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_shift_curve_root(
    base: *mut u8,
    output: u32,
    shift: f64,
) -> CurveRoot {
    let storage = RecordStorage(base);
    let original = read(storage, output, 0);
    let shifted = single(original - shift);
    write(storage, output, 0, shifted);
    CurveRoot { original, shifted }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_store_curve_root(
    base: *mut u8,
    output: u32,
    offset: u32,
    root: f64,
) {
    write(RecordStorage(base), output, offset, root);
}
