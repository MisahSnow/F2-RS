//! Evaluate the scaler's exponent-shaped filter curve.

use super::scaler_bessel::integer_exp2;
use super::scaler_coefficients::{PARAMETERS, SCALER_RATIOS};
use super::*;

struct ShapeTables {
    log_low: [f32; 4],
    log_high: [f32; 4],
    exp_low: [f32; 4],
    exp_high: [f32; 4],
}

fn mask(condition: bool) -> u32 {
    if condition {
        u32::MAX
    } else {
        0
    }
}

fn polynomial(x: f32, low: [f32; 4], high: [f32; 4]) -> f32 {
    let squared = x * x;
    let cubed = x * squared;
    let fourth = squared * squared;
    let first = (low[2] * x + low[3]) + low[1] * squared + low[0] * cubed;
    let second = (high[2] * x + high[3]) + high[1] * squared + high[0] * cubed;
    fourth * second + first
}

struct ShapeLane {
    value: f32,
    negative_exponent: u32,
    has_zero: u32,
    floor: f32,
    zero_positive_power: u32,
    initial_reciprocal: f32,
    refined_mask: u32,
    first_error: f32,
    sign: u32,
    integral_power: f32,
    corner_result: u32,
    corner_mask: u32,
    final_error: f32,
    truncated_exponent: f32,
}

impl ShapeLane {
    fn evaluate(input: f32, exponent: f32, table: &ShapeTables) -> Self {
        let magnitude = input.abs();
        let logarithm = magnitude.log2().floor();
        let normal = f32::from_bits((magnitude.to_bits() & 0x007f_ffff) | 0x3f80_0000);
        let fraction = normal - 1.0;
        let fractional_power =
            (fraction * exponent) * polynomial(fraction, table.log_low, table.log_high);
        let power = fractional_power + logarithm * exponent;
        let floor = power.floor();
        let integral_power = integer_exp2(floor);
        let denominator = polynomial(power - floor, table.exp_low, table.exp_high);
        let inverse = 1.0 / denominator;
        let first_error = -(denominator * inverse - table.exp_low[3]);
        let first_refinement = inverse * first_error + inverse;
        let final_error = -(denominator * first_refinement - table.exp_low[3]);
        let valid = !first_refinement.is_nan();
        let refined = if valid {
            first_refinement * final_error + first_refinement
        } else {
            inverse
        };
        let truncated = exponent.trunc();
        let integral_exponent = exponent == truncated;
        let sign = (input.to_bits() & 0x8000_0000) & (((exponent as i32) as u32) << 31);
        let zero_base = input == 0.0;
        let zero_exponent = exponent == 0.0;
        let negative_exponent = exponent < 0.0;
        let corner = (input < 0.0 && !integral_exponent) || zero_exponent || zero_base;
        let zero_positive_power = zero_base && !negative_exponent;
        let corner_result = if zero_exponent {
            1.0f32.to_bits()
        } else if zero_positive_power {
            sign
        } else {
            f32::NAN.to_bits()
        };
        let value = f32::from_bits(if corner {
            corner_result
        } else {
            (integral_power * refined).to_bits() | sign
        });
        Self {
            value,
            negative_exponent: mask(negative_exponent),
            has_zero: mask(zero_exponent || zero_base),
            floor,
            zero_positive_power: mask(zero_positive_power),
            initial_reciprocal: inverse,
            refined_mask: mask(valid),
            first_error,
            sign,
            integral_power,
            corner_result,
            corner_mask: mask(corner),
            final_error,
            truncated_exponent: truncated,
        }
    }
}

impl DisplayDevice {
    pub(super) unsafe fn evaluate_filter_shape(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let zero = self.load_float(PARAMETERS, 0);
        let input = f64::from_bits(abi.f1) as f32;
        let exponent = f64::from_bits(abi.f2) as f32;
        self.put(self.stack, 20, u64::from(input.to_bits()));
        self.put(self.stack, 28, u64::from(exponent.to_bits()));
        for offset in [-48i32, -44, -40, -36, -32, -28] {
            self.put(
                self.stack,
                offset as u32,
                u64::from((zero as f32).to_bits()),
            );
        }
        abi.f0 = zero.to_bits();
        abi.r3 = self.stack.wrapping_sub(28);
        abi.r4 = self.stack.wrapping_sub(32);
        abi.r5 = self.stack.wrapping_sub(36);
        abi.r6 = self.stack + 28;
        abi.r7 = self.stack.wrapping_sub(40);
        abi.r8 = self.stack.wrapping_sub(44);
        abi.r9 = self.stack.wrapping_sub(48);
        abi.r10 = self.stack.wrapping_sub(16);
        abi.r11 = SCALER_RATIOS - 17344;
        let tables = ShapeTables {
            log_low: self.read_filter_vector(SCALER_RATIOS - 17328),
            log_high: self.read_filter_vector(SCALER_RATIOS - 17312),
            exp_low: self.read_filter_vector(SCALER_RATIOS - 17360),
            exp_high: self.read_filter_vector(SCALER_RATIOS - 17344),
        };
        let exponents = [zero as f32, zero as f32, zero as f32, exponent];
        let arguments = [zero as f32, zero as f32, zero as f32, input];
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let lanes = core::array::from_fn::<_, 4, _>(|i| {
            ShapeLane::evaluate(arguments[i], exponents[i], &tables)
        });
        let splat = |value: f32| [value.to_bits(); 4];
        let output = core::array::from_fn(|i| lanes[i].value);
        abi.vectors = [
            output.map(f32::to_bits),
            core::array::from_fn(|i| lanes[i].negative_exponent),
            core::array::from_fn(|i| lanes[i].has_zero),
            core::array::from_fn(|i| lanes[i].floor.to_bits()),
            core::array::from_fn(|i| lanes[i].zero_positive_power),
            core::array::from_fn(|i| lanes[i].initial_reciprocal.to_bits()),
            core::array::from_fn(|i| lanes[i].refined_mask),
            core::array::from_fn(|i| lanes[i].first_error.to_bits()),
            core::array::from_fn(|i| lanes[i].sign),
            core::array::from_fn(|i| lanes[i].integral_power.to_bits()),
            core::array::from_fn(|i| lanes[i].corner_result),
            core::array::from_fn(|i| lanes[i].corner_mask),
            splat(tables.exp_low[3]),
            core::array::from_fn(|i| lanes[i].final_error.to_bits()),
        ];
        abi.vectors_high = [
            splat(tables.exp_low[0]),
            [0, 0, (zero as f32).to_bits(), (zero as f32).to_bits()],
            splat(tables.exp_low[1]),
            exponents.map(f32::to_bits),
            splat(tables.exp_low[2]),
            splat(tables.exp_high[0]),
            splat(tables.exp_high[1]),
            splat(tables.exp_high[2]),
            splat(tables.exp_high[3]),
            core::array::from_fn(|i| lanes[i].truncated_exponent.to_bits()),
        ];
        self.store_filter_vector(abi.r10, output);
        self.call(abi, Service::DisableVectorFlush, 0)?;
        abi.f1 = self.load_float(abi.r10, 0).to_bits();
        Some(())
    }
}
