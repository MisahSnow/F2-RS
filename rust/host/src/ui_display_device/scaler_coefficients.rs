//! Select and evaluate the filter functions used by the scaler.

use super::scaler_filter::round_filter;
use super::*;

pub(super) const PARAMETERS: u64 = -2113273856_i64 as u64 - 27468;
pub(super) const SINE_PARAMETERS: u64 = -2113273856_i64 as u64;
pub(super) const SCALER_RATIOS: u64 = -2112880640_i64 as u64;
const FILTER_END_LIMIT: u64 = 0x1f_ffff;

pub(super) fn single(value: f64) -> f64 {
    f64::from(value as f32)
}

pub(super) fn rounded_mul_add(left: f64, right: f64, term: f64) -> f64 {
    single(left.mul_add(right, term))
}

#[cfg(target_arch = "x86_64")]
#[target_feature(enable = "sse4.1")]
unsafe fn dot(left: [f32; 4], right: [f32; 4]) -> [f32; 4] {
    use core::arch::x86_64::{_mm_dp_ps, _mm_loadu_ps, _mm_storeu_ps};

    // Match the recompiled vector dot product while the guest flush mode is active.
    let lhs = _mm_loadu_ps(left.as_ptr());
    let rhs = _mm_loadu_ps(right.as_ptr());
    let mut result = [0.0; 4];
    _mm_storeu_ps(result.as_mut_ptr(), _mm_dp_ps::<0xff>(lhs, rhs));
    result
}

#[cfg(not(target_arch = "x86_64"))]
unsafe fn dot(left: [f32; 4], right: [f32; 4]) -> [f32; 4] {
    let products = core::array::from_fn::<_, 4, _>(|i| left[i] * right[i]);
    [(products[0] + products[1]) + (products[2] + products[3]); 4]
}

impl DisplayDevice {
    pub(super) unsafe fn generate_filter_coefficients(&self, abi: &mut DisplayAbi) -> Option<()> {
        let output = abi.r3;
        abi.r30 = abi.r8;
        abi.r31 = output;
        abi.r7 = 1;
        abi.r8 = 0;
        if abi.compare(abi.r6, 0).is_eq() {
            abi.r11 = self.stack + 88;
            abi.r6 = abi.r11;
            self.memory.store_wide(abi.r11 as u32, 0, 0);
            self.put(abi.r11, 8, 0);
        }
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.r10 = PARAMETERS;
        abi.f9 = self.load_float(PARAMETERS, 18768).to_bits();
        abi.f11 = self.load_float(PARAMETERS, 12).to_bits();
        let first = self.clamp_filter_input(abi, self.load_float(abi.r6, 0));
        abi.r11 = SCALER_RATIOS;
        let full_height =
            !abi.compare_signed(abi.r9, 0).is_eq() && !abi.compare_signed(abi.r4, 0).is_eq();
        let slope = self.load_float(SCALER_RATIOS, 1784);
        let curvature = self.load_float(PARAMETERS, 10664);
        abi.f12 = slope.to_bits();
        abi.f13 = single(-first.mul_add(slope, -curvature)).to_bits();
        abi.f10 =
            rounded_mul_add(f64::from_bits(abi.f13), first, f64::from_bits(abi.f11)).to_bits();
        let scale = f64::from_bits(abi.f1);
        if full_height {
            self.adjust_interlaced_filter(abi, scale);
        } else {
            self.adjust_progressive_filter(abi, scale);
        }
        self.store_filter_dimensions(abi, output, scale);
        self.set_kernel_shape(abi);
        let use_default = !abi.compare_signed(abi.r7, 0).is_eq();
        abi.r3 = if use_default { 7 } else { abi.r5 };
        abi.r9 = self.stack + 112;
        abi.r6 = 1;
        abi.r5 = abi.r30;
        abi.r4 = 16;
        self.call(abi, Service::BuildFilterKernel, 0x82BA46B0)?;
        abi.r6 = 16;
        abi.r5 = abi.r30;
        abi.r4 = output.wrapping_add(8);
        abi.r3 = self.stack + 112;
        self.call(abi, Service::PackFilterCoefficients, 0x82BA46C4)
    }

    fn clamp_filter_input(&self, abi: &mut DisplayAbi, value: f64) -> f64 {
        let low = f64::from_bits(abi.f9);
        let high = f64::from_bits(abi.f11);
        let value = if abi.compare_float(value, low) == Some(Ordering::Less) {
            low
        } else {
            value
        };
        let value = if abi.compare_float(value, high) == Some(Ordering::Greater) {
            high
        } else {
            value
        };
        abi.f0 = value.to_bits();
        value
    }

    unsafe fn ratio_bound(&self, abi: &mut DisplayAbi, scale: f64, lower: f64, upper_offset: u32) {
        let in_range = if abi.compare_float(scale, lower) == Some(Ordering::Greater) {
            abi.r11 = SCALER_RATIOS;
            let upper = f64::from_bits(self.memory.wide(SCALER_RATIOS as u32, upper_offset));
            abi.f0 = upper.to_bits();
            abi.compare_float(scale, upper) == Some(Ordering::Less)
        } else {
            false
        };
        if !in_range {
            abi.r7 = abi.r8;
        }
    }

    unsafe fn adjust_interlaced_filter(&self, abi: &mut DisplayAbi, scale: f64) {
        let second = self.clamp_filter_input(abi, self.load_float(abi.r6, 4));
        abi.r11 = SCALER_RATIOS;
        let adjusted = rounded_mul_add(
            second,
            f64::from_bits(abi.f12),
            self.load_float(PARAMETERS, 18760),
        );
        abi.f8 = adjusted.to_bits();
        let bound = f64::from_bits(self.memory.wide(SCALER_RATIOS as u32, 1776));
        abi.f12 = bound.to_bits();
        abi.f13 = single(-adjusted.mul_add(second, -self.load_float(PARAMETERS, 24))).to_bits();
        self.ratio_bound(abi, scale, bound, 1768);
        self.use_default_cutoff(abi, f64::from_bits(abi.f10));
        self.use_default_cutoff(abi, f64::from_bits(abi.f13));
        let factor = self.limit_cutoff(abi, self.load_float(PARAMETERS, 8236), scale);
        abi.f13 =
            single(single(factor * f64::from_bits(abi.f13)) * f64::from_bits(abi.f10)).to_bits();
    }

    unsafe fn adjust_progressive_filter(&self, abi: &mut DisplayAbi, scale: f64) {
        abi.r11 = SCALER_RATIOS;
        let bound = f64::from_bits(self.memory.wide(SCALER_RATIOS as u32, 1760));
        abi.f0 = bound.to_bits();
        self.ratio_bound(abi, scale, bound, 1752);
        self.use_default_cutoff(abi, f64::from_bits(abi.f10));
        let factor = self.limit_cutoff(abi, f64::from_bits(abi.f11), scale);
        abi.f13 = single(factor * f64::from_bits(abi.f10)).to_bits();
    }

    fn use_default_cutoff(&self, abi: &mut DisplayAbi, value: f64) {
        if abi.compare_float(value, f64::from_bits(abi.f11)) == Some(Ordering::Less) {
            abi.r7 = abi.r8;
        }
    }

    fn limit_cutoff(&self, abi: &mut DisplayAbi, numerator: f64, scale: f64) -> f64 {
        let ratio = single(numerator / scale);
        let limit = f64::from_bits(abi.f11);
        let factor = if abi.compare_float(ratio, limit) == Some(Ordering::Less) {
            ratio
        } else {
            limit
        };
        abi.f0 = factor.to_bits();
        factor
    }

    unsafe fn store_filter_dimensions(&self, abi: &mut DisplayAbi, output: u64, scale: f64) {
        let bias = self.load_float(PARAMETERS.wrapping_sub(384), 0);
        abi.f10 = bias.to_bits();
        abi.r9 = SCALER_RATIOS;
        let frequency = single(f64::from_bits(abi.f13) * self.load_float(DEVICE_GLOBALS, 3216));
        self.put(output, 4, u64::from((frequency as f32).to_bits()));
        abi.r11 = FILTER_END_LIMIT;
        let phase = rounded_mul_add(scale, self.load_float(SCALER_RATIOS, 1744), bias);
        abi.f0 = round_filter(phase);
        self.memory.store_wide(self.stack as u32, 80, abi.f0);
        abi.r9 = self.word(self.stack, 84);
        let end = if abi.compare(abi.r9, abi.r11).is_gt() {
            abi.r11
        } else {
            abi.r9
        };
        self.put(output, 648, end);
        abi.f1 = self.load_float(output, 4).to_bits();
        self.put(output, 0, abi.r30);
    }

    unsafe fn set_kernel_shape(&self, abi: &mut DisplayAbi) {
        let shape = abi.r5;
        let mut terms = None;
        for (kind, coefficients) in [
            (2, (9556, 8228, 9716)),
            (3, (u32::MAX - 379, 9560, 0)),
            (5, (17816, 8812, 8216)),
        ] {
            if abi.compare_signed(shape, kind).is_eq() {
                terms = Some((kind, coefficients));
                break;
            }
        }
        let Some((kind, (slope, intercept, last))) = terms else {
            abi.f2 = self.load_float(PARAMETERS, 0).to_bits();
            return;
        };
        let strength = self.clamp_filter_input(abi, self.load_float(abi.r6, 8));
        let slope = self.load_float(PARAMETERS, slope);
        let intercept = self.load_float(PARAMETERS, intercept);
        let curvature = rounded_mul_add(strength, slope, intercept);
        if kind == 3 {
            abi.f13 = curvature.to_bits();
            abi.f12 = intercept.to_bits();
            abi.f2 = rounded_mul_add(curvature, strength, f64::from_bits(abi.f10)).to_bits();
        } else {
            abi.f12 = curvature.to_bits();
            abi.f13 = self.load_float(PARAMETERS, last).to_bits();
            abi.f2 = rounded_mul_add(curvature, strength, f64::from_bits(abi.f13)).to_bits();
        }
    }

    pub(super) unsafe fn evaluate_windowed_filter(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.f31 = abi.f1;
        let input = f64::from_bits(abi.f31);
        let absolute = input.abs();
        abi.r11 = SINE_PARAMETERS;
        abi.r31 = PARAMETERS;
        let threshold = self.load_float(PARAMETERS, 12);
        abi.f0 = threshold.to_bits();
        abi.f13 = absolute.to_bits();
        if abi.compare_float(absolute, threshold) == Some(Ordering::Less) {
            abi.f2 = self.load_float(PARAMETERS, 9556).to_bits();
            abi.f1 = absolute.to_bits();
            self.call(abi, Service::EvaluateFilterShape, 0x82BA3DEC)?;
            self.call(abi, Service::DisableFloatFlush, 0)?;
            abi.f30 = abi.f1;
            abi.f2 = self.load_float(PARAMETERS, 8236).to_bits();
            abi.f1 = abi.f31;
            self.call(abi, Service::EvaluateFilterShape, 0x82BA3DFC)?;
            self.call(abi, Service::DisableFloatFlush, 0)?;
            let weighted = single(f64::from_bits(abi.f1) * self.load_float(PARAMETERS, 9724));
            let end = self.load_float(PARAMETERS, 9716);
            let value = rounded_mul_add(
                f64::from_bits(abi.f30),
                self.load_float(PARAMETERS, 14432),
                -weighted,
            );
            abi.f12 = weighted.to_bits();
            abi.f13 = end.to_bits();
            abi.f0 = value.to_bits();
            abi.f1 = single(value + end).to_bits();
        } else {
            let threshold = self.load_float(PARAMETERS, 8236);
            abi.f0 = absolute.to_bits();
            abi.f30 = threshold.to_bits();
            if abi.compare_float(absolute, threshold) == Some(Ordering::Less) {
                self.evaluate_filter_tail(abi, absolute, threshold)?;
            } else {
                abi.f1 = self.load_float(PARAMETERS, 0).to_bits();
            }
        }
        Some(())
    }

    unsafe fn evaluate_filter_tail(
        &self,
        abi: &mut DisplayAbi,
        absolute: f64,
        threshold: f64,
    ) -> Option<()> {
        abi.f2 = abi.f30;
        abi.f1 = abi.f31;
        self.call(abi, Service::EvaluateFilterShape, 0x82BA3E34)?;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f29 = abi.f1;
        abi.f2 = self.load_float(PARAMETERS, 9556).to_bits();
        abi.f1 = absolute.to_bits();
        self.call(abi, Service::EvaluateFilterShape, 0x82BA3E44)?;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let weighted = single(f64::from_bits(abi.f1) * threshold);
        let slope = self.load_float(PARAMETERS, 23104);
        abi.r11 = -2112946176_i64 as u64;
        let end = self.load_float(abi.r11, 27524);
        let term = rounded_mul_add(
            f64::from_bits(abi.f29),
            self.load_float(PARAMETERS, 9724),
            -weighted,
        );
        let value = single(-absolute.mul_add(slope, -term));
        abi.f11 = weighted.to_bits();
        abi.f10 = absolute.to_bits();
        abi.f13 = slope.to_bits();
        abi.f12 = end.to_bits();
        abi.f0 = value.to_bits();
        abi.f1 = single(value + end).to_bits();
        Some(())
    }

    pub(super) unsafe fn read_filter_vector(&self, address: u64) -> [f32; 4] {
        [12, 8, 4, 0].map(|offset| f32::from_bits(self.word(address & !15, offset) as u32))
    }

    pub(super) unsafe fn store_filter_vector(&self, address: u64, value: [f32; 4]) {
        for (offset, value) in [12, 8, 4, 0].into_iter().zip(value) {
            self.put(address & !15, offset, u64::from(value.to_bits()));
        }
    }

    pub(super) unsafe fn evaluate_filter_sine(&self, abi: &mut DisplayAbi) -> Option<()> {
        const BIAS: u32 = (19136512u32 | 16237).rotate_right(2) & 0x7fff_ffff;
        let scalar = f64::from_bits(abi.f1);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let sign = (scalar as f32).to_bits() & 0x8000_0000;
        let biased = f64::from(f32::from_bits(BIAS | sign));
        let turn = single(single(biased + scalar) * self.load_float(SCALER_RATIOS, 420));
        abi.r5 = if turn.is_nan() { i32::MIN } else { turn as i32 } as i64 as u64;
        self.memory
            .store_wide(self.stack as u32, -32i32 as u32, abi.r5);
        let period = self.load_float(SINE_PARAMETERS.wrapping_sub(28508), 0);
        let residual = single(-single(abi.r5 as i64 as f64).mul_add(period, -scalar));
        let residual_squared = single(residual * residual);
        let residual_cubed = single(residual_squared * residual);
        let unity = self.load_float(SINE_PARAMETERS.wrapping_sub(27456), 0);
        let vector_address = self.stack.wrapping_sub(16);
        self.put(vector_address, 0, u64::from((unity as f32).to_bits()));
        self.put(vector_address, 4, u64::from((residual as f32).to_bits()));
        self.put(
            vector_address,
            8,
            u64::from((residual_squared as f32).to_bits()),
        );
        self.put(
            vector_address,
            12,
            u64::from((residual_cubed as f32).to_bits()),
        );
        abi.r6 = vector_address;
        abi.r7 = DEVICE_GLOBALS + 4752;
        abi.r8 = DEVICE_GLOBALS + 4800;
        abi.r9 = vector_address;
        abi.r10 = vector_address;
        abi.r11 = vector_address;
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let powers = self.read_filter_vector(vector_address);
        let central = powers.map(|power| (power * power) * powers[2]);
        let high_factor = central[0] * powers[2];
        let base = dot(central, self.read_filter_vector(DEVICE_GLOBALS + 4720));
        self.store_filter_vector(vector_address, base);
        self.call(abi, Service::DisableVectorFlush, 0)?;
        abi.f0 = self.load_float(vector_address, 0).to_bits();
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let higher = central.map(|power| power * high_factor);
        let medium = dot(higher, self.read_filter_vector(abi.r8));
        let tail = dot(
            higher.map(|power| power * high_factor),
            self.read_filter_vector(abi.r7),
        );
        self.store_filter_vector(vector_address, medium);
        self.call(abi, Service::DisableVectorFlush, 0)?;
        let medium_value = self.load_float(vector_address, 0);
        self.store_filter_vector(vector_address, tail);
        let tail_value = self.load_float(vector_address, 0);
        abi.f12 = tail_value.to_bits();
        abi.f13 = single(tail_value + medium_value).to_bits();
        abi.f1 = single(f64::from_bits(abi.f13) + f64::from_bits(abi.f0)).to_bits();
        abi.vectors[0] = tail.map(f32::to_bits);
        abi.vectors[9..].copy_from_slice(
            &[
                [central[0]; 4],
                central,
                self.read_filter_vector(abi.r7),
                self.read_filter_vector(abi.r8),
                medium,
            ]
            .map(|vector| vector.map(f32::to_bits)),
        );
        Some(())
    }
}
