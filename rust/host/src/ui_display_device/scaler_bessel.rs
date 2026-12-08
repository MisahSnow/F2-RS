//! Evaluate the two approximations used by the scaler's Bessel window.

use super::scaler_coefficients::{
    rounded_mul_add, single, PARAMETERS, SCALER_RATIOS, SINE_PARAMETERS,
};
use super::*;

const RECIPROCAL_TABLE: u64 = SCALER_RATIOS - 17360;
const FRACTION_TABLE: u64 = SCALER_RATIOS - 17344;

pub(super) fn integer_exp2(exponent: f32) -> f32 {
    if exponent.is_nan() {
        exponent
    } else if exponent < -126.0 {
        0.0
    } else if exponent >= 128.0 {
        f32::INFINITY
    } else {
        f32::from_bits(((exponent as i32 + 127) as u32) << 23)
    }
}

struct ExponentialLane {
    weighted: f32,
    integer_scale: f32,
    initial_reciprocal: f32,
    first_error: f32,
    final_error: f32,
    refined_mask: u32,
}

impl ExponentialLane {
    fn evaluate(input: f32, reciprocal: [f32; 4], fraction_table: [f32; 4]) -> Self {
        let whole = input.floor();
        let fraction = input - whole;
        let squared = fraction * fraction;
        let cubed = fraction * squared;
        let fourth = squared * squared;
        let low = ((fraction * reciprocal[2] + reciprocal[3]) + squared * reciprocal[1])
            + cubed * reciprocal[0];
        let high = ((fraction * fraction_table[2] + fraction_table[3])
            + squared * fraction_table[1])
            + cubed * fraction_table[0];
        let denominator = fourth * high + low;
        let unity = reciprocal[3];
        let initial_reciprocal = 1.0 / denominator;
        let first_error = -(denominator * initial_reciprocal - unity);
        let first_refinement = initial_reciprocal * first_error + initial_reciprocal;
        let final_error = -(denominator * first_refinement - unity);
        let valid = !first_refinement.is_nan();
        let refined = if valid {
            first_refinement * final_error + first_refinement
        } else {
            initial_reciprocal
        };
        let integer_scale = integer_exp2(whole);
        Self {
            weighted: integer_scale * refined,
            integer_scale,
            initial_reciprocal,
            first_error,
            final_error,
            refined_mask: if valid { u32::MAX } else { 0 },
        }
    }
}

impl DisplayAbi {
    pub(super) fn estimate_filter_roots(&mut self, lanes: [f32; 4]) -> [f32; 4] {
        let reciprocal_root = lanes.map(|value| 1.0 / value.sqrt());
        let squared = reciprocal_root.map(|value| value * value);
        let half = lanes.map(|value| value * 0.5);
        let errors = core::array::from_fn::<_, 4, _>(|i| -(half[i] * squared[i] - 0.5));
        let masks =
            core::array::from_fn::<_, 4, _>(|i| errors[i].is_nan() ^ reciprocal_root[i].is_nan());
        let roots = core::array::from_fn(|i| {
            if masks[i] {
                lanes[i]
            } else {
                let corrected = reciprocal_root[i] * errors[i] + reciprocal_root[i];
                lanes[i] * corrected
            }
        });
        self.vectors[0] = roots.map(f32::to_bits);
        self.vectors[8] = reciprocal_root.map(|value| if value.is_nan() { 0 } else { u32::MAX });
        self.vectors[9] = squared.map(f32::to_bits);
        self.vectors[10] = half.map(f32::to_bits);
        self.vectors[13] = masks.map(|active| if active { u32::MAX } else { 0 });
        roots
    }
}

impl DisplayDevice {
    unsafe fn put_filter_float(&self, address: u64, offset: u32, value: f64) {
        self.put(address, offset, u64::from((value as f32).to_bits()));
    }

    pub(super) unsafe fn evaluate_filter_exponential(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let input = f64::from_bits(abi.f1) as f32;
        let zero = self.load_float(PARAMETERS, 0);
        self.put_filter_float(self.stack, 20, f64::from(input));
        self.put_filter_float(self.stack, (-32i32) as u32, zero);
        self.put_filter_float(self.stack, (-28i32) as u32, zero);
        abi.f0 = zero.to_bits();
        abi.r6 = SCALER_RATIOS;
        abi.r7 = self.stack.wrapping_sub(28);
        abi.r8 = self.stack + 20;
        abi.r9 = self.stack.wrapping_sub(16);
        abi.r10 = FRACTION_TABLE;
        abi.r11 = RECIPROCAL_TABLE;
        let reciprocal = self.read_filter_vector(RECIPROCAL_TABLE);
        let fraction = self.read_filter_vector(FRACTION_TABLE);
        // The guest puts the scalar in the last lane and leaves results in all four lanes.
        let input = [zero as f32, zero as f32, zero as f32, input];
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let lanes = input.map(|value| ExponentialLane::evaluate(value, reciprocal, fraction));
        let output = core::array::from_fn(|i| lanes[i].weighted);
        let splat = |value: f32| [value.to_bits(); 4];
        abi.vectors[0] = output.map(f32::to_bits);
        abi.vectors[4..].copy_from_slice(&[
            splat(fraction[0]),
            splat(fraction[1]),
            splat(fraction[2]),
            splat(reciprocal[0]),
            core::array::from_fn(|i| lanes[i].initial_reciprocal.to_bits()),
            core::array::from_fn(|i| lanes[i].refined_mask),
            core::array::from_fn(|i| lanes[i].integer_scale.to_bits()),
            core::array::from_fn(|i| lanes[i].first_error.to_bits()),
            splat(reciprocal[3]),
            core::array::from_fn(|i| lanes[i].final_error.to_bits()),
        ]);
        self.store_filter_vector(abi.r9, output);
        self.call(abi, Service::DisableVectorFlush, 0)?;
        abi.f1 = self.load_float(abi.r9, 0).to_bits();
        Some(())
    }

    pub(super) unsafe fn evaluate_filter_bessel(&self, abi: &mut DisplayAbi) -> Option<()> {
        let magnitude = f64::from_bits(abi.f1).abs();
        self.put_filter_float(self.stack, 80, magnitude);
        let threshold = self.load_float(SCALER_RATIOS, 904);
        abi.r11 = SCALER_RATIOS;
        abi.f0 = magnitude.to_bits();
        abi.f13 = threshold.to_bits();
        if abi.compare_float(magnitude, threshold) == Some(Ordering::Less) {
            self.bessel_center(abi);
        } else {
            self.bessel_tail(abi, magnitude, threshold)?;
        }
        Some(())
    }

    unsafe fn bessel_center(&self, abi: &mut DisplayAbi) {
        let scaled = single(f64::from_bits(abi.f1) * self.load_float(SCALER_RATIOS, 900));
        let squared = single(scaled * scaled);
        let leading = self.load_float(SCALER_RATIOS, 896);
        let coefficients =
            [892, 888, 884, 880, 876].map(|offset| self.load_float(SCALER_RATIOS, offset));
        let unity = self.load_float(PARAMETERS, 12);
        abi.r7 = SCALER_RATIOS;
        abi.r8 = SCALER_RATIOS;
        abi.r9 = SINE_PARAMETERS;
        abi.r10 = SCALER_RATIOS;
        abi.r11 = PARAMETERS;
        let [c5, c4, c3, c2, c1] = coefficients.map(f64::to_bits);
        abi.f13 = c5;
        abi.f12 = c4;
        abi.f11 = c3;
        abi.f10 = c2;
        abi.f9 = c1;
        abi.f8 = unity.to_bits();
        abi.f7 = squared.to_bits();
        let polynomial = coefficients
            .into_iter()
            .fold(leading, |value, coefficient| {
                rounded_mul_add(value, squared, coefficient)
            });
        abi.f0 = polynomial.to_bits();
        abi.f1 = rounded_mul_add(polynomial, squared, unity).to_bits();
    }

    unsafe fn bessel_tail(
        &self,
        abi: &mut DisplayAbi,
        magnitude: f64,
        threshold: f64,
    ) -> Option<()> {
        let ratio = single(threshold / magnitude);
        let zero = self.load_float(PARAMETERS, 0);
        abi.f31 = ratio.to_bits();
        abi.f0 = zero.to_bits();
        abi.f1 = magnitude.to_bits();
        abi.r7 = self.stack + 88;
        abi.r8 = self.stack + 80;
        abi.r9 = self.stack + 88;
        abi.r10 = self.stack + 84;
        abi.r11 = self.stack + 96;
        self.put_filter_float(self.stack, 84, zero);
        self.put_filter_float(self.stack, 88, zero);
        let input = self.read_filter_vector(abi.r8)[3];
        let lanes = [zero as f32, zero as f32, zero as f32, input];
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let roots = abi.estimate_filter_roots(lanes);
        abi.vectors[11] = lanes.map(f32::to_bits);
        abi.vectors[12] = [0, 0, (zero as f32).to_bits(), (zero as f32).to_bits()];
        self.store_filter_vector(abi.r11, roots);
        self.call(abi, Service::EvaluateFilterExponential, 0x82BA3D1C)?;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        self.scale_bessel_tail(abi, ratio);
        Some(())
    }

    unsafe fn scale_bessel_tail(&self, abi: &mut DisplayAbi, ratio: f64) {
        let root = self.load_float(self.stack, 96);
        let exponential = single(f64::from_bits(abi.f1) / root);
        abi.r7 = SCALER_RATIOS;
        abi.r8 = SCALER_RATIOS;
        abi.r9 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r11 = SCALER_RATIOS;
        let highest = self.load_float(SCALER_RATIOS, 872);
        let second = self.load_float(SCALER_RATIOS, 868);
        let leading = rounded_mul_add(ratio, highest, -second);
        let coefficients = [864, 860, 856, 852, 848, 844, 840]
            .map(|offset| self.load_float(SCALER_RATIOS, offset));
        let [_, c5, c4, c3, c2, c1, c0] = coefficients.map(f64::to_bits);
        abi.f13 = c5;
        abi.f12 = c4;
        abi.f11 = c3;
        abi.f10 = c2;
        abi.f9 = c1;
        abi.f8 = c0;
        abi.f7 = exponential.to_bits();
        abi.f6 = leading.to_bits();
        let [c6, c5, c4, c3, c2, c1, c0] = coefficients;
        let polynomial = [c6, -c5, c4, -c3, c2, c1, c0]
            .into_iter()
            .fold(leading, |value, coefficient| {
                rounded_mul_add(value, ratio, coefficient)
            });
        abi.f0 = polynomial.to_bits();
        abi.f1 = single(exponential * polynomial).to_bits();
    }
}
