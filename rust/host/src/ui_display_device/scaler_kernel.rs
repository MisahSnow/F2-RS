//! Generate and normalize the floating-point weights for each scaler phase.

use super::scaler_coefficients::{rounded_mul_add, single, SINE_PARAMETERS};
use super::*;

const KERNEL_TABLE: u64 = SINE_PARAMETERS - 17744;
const PHASE_COUNT: u64 = 16;
const TAP_STRIDE: u64 = 64;

impl DisplayDevice {
    pub(super) unsafe fn build_filter_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f20 = abi.f1;
        abi.r27 = abi.r5;
        abi.f31 = abi.f2;
        abi.r28 = abi.r9;
        abi.r31 = u64::from((abi.r27 as u32) << 4);
        abi.r11 = KERNEL_TABLE;
        abi.f21 = self
            .load_float(KERNEL_TABLE.wrapping_sub(9724), 0)
            .to_bits();
        abi.f22 = self
            .load_float(KERNEL_TABLE.wrapping_sub(9712), 0)
            .to_bits();

        match abi.r3 as i32 {
            1 => self.cubic_kernel(abi)?,
            2 => self.bessel_kernel(abi)?,
            3 => self.gaussian_kernel(abi)?,
            4 => self.windowed_kernel(abi)?,
            5 => self.lanczos_kernel(abi)?,
            7 => self.box_kernel(abi),
            _ => self.linear_kernel(abi),
        }
        self.call(abi, Service::DisableFloatFlush, 0)?;
        self.put_weight(abi.r28, f64::from_bits(abi.f21));
        self.normalize_kernel(abi);
        Some(())
    }

    unsafe fn put_weight(&self, address: u64, value: f64) {
        self.put(address, 0, u64::from((value as f32).to_bits()));
    }

    unsafe fn normalize_kernel(&self, abi: &mut DisplayAbi) {
        abi.r10 = abi.r28;
        abi.r8 = PHASE_COUNT;
        for _ in 0..PHASE_COUNT {
            abi.f0 = abi.f21;
            if !abi.compare(abi.r27, 0).is_eq() {
                abi.r9 = abi.r10;
                abi.r11 = abi.r27;
                let mut total = f64::from_bits(abi.f21);
                for _ in 0..abi.r27 as u32 {
                    abi.f13 = self.load_float(abi.r9, 0).to_bits();
                    abi.carry = abi.r11 as u32 > 0;
                    abi.r11 = abi.r11.wrapping_sub(1);
                    abi.condition(abi.r11);
                    total = single(f64::from_bits(abi.f13) + total);
                    abi.r9 += TAP_STRIDE;
                }
                let factor = single(f64::from_bits(abi.f22) / total);
                abi.f0 = factor.to_bits();
                abi.r11 = abi.r10;
                abi.r9 = abi.r27;
                for _ in 0..abi.r27 as u32 {
                    let weight = single(factor * self.load_float(abi.r11, 0));
                    abi.carry = abi.r9 as u32 > 0;
                    abi.r9 = abi.r9.wrapping_sub(1);
                    abi.condition(abi.r9);
                    abi.f13 = weight.to_bits();
                    self.put_weight(abi.r11, weight);
                    abi.r11 += TAP_STRIDE;
                }
            }
            abi.carry = abi.r8 as u32 > 0;
            abi.r8 = abi.r8.wrapping_sub(1);
            abi.condition(abi.r8);
            abi.r10 += 4;
        }
    }

    unsafe fn box_kernel(&self, abi: &mut DisplayAbi) {
        if !abi.compare(abi.r31, 0).is_eq() {
            abi.r11 = abi.r28;
            abi.r10 = 0;
            abi.cr0 = abi.flags((abi.r31 as u32).cmp(&0));
            abi.ctr = abi.r31;
            for _ in 0..abi.r31 as u32 {
                self.put(abi.r11, 0, 0);
                abi.r11 += 4;
                abi.ctr = abi.ctr.wrapping_sub(1);
            }
        }
        abi.r11 = u64::from((abi.r31.wrapping_sub(16) as u32) >> 1);
        abi.r9 = u64::from((abi.r31.wrapping_add(16) as u32) >> 1);
        if abi.compare(abi.r11, abi.r9).is_lt() {
            abi.r10 = abi.r28 + abi.r11 * 4;
            abi.r11 = abi.r9 - abi.r11;
            abi.condition(abi.r11);
            abi.r9 = 1.0f32.to_bits() as u64;
            abi.ctr = abi.r11;
            for _ in 0..abi.r11 as u32 {
                self.put(abi.r10, 0, abi.r9);
                abi.r10 += 4;
                abi.ctr = abi.ctr.wrapping_sub(1);
            }
        }
    }

    unsafe fn linear_kernel(&self, abi: &mut DisplayAbi) {
        abi.r11 = 0;
        if abi.compare(abi.r31, 0).is_eq() {
            return;
        }
        let center = abi.r31 >> 1;
        let left = center.wrapping_sub(16);
        let right = center + 16;
        abi.r10 = center;
        abi.r9 = abi.r28;
        abi.r6 = left;
        abi.r7 = 16u64.wrapping_sub(center);
        abi.carry = center <= 16;
        for index in 0..abi.r31 {
            let weight = if index >= left && index < center {
                abi.r8 = u64::from((abi.r7.wrapping_add(index)) as u32);
                self.memory.store_wide(self.stack as u32, 96, abi.r8);
                abi.r8 as f32 as f64
            } else if index < right && index >= center {
                abi.r8 = u64::from(center.wrapping_sub(index).wrapping_add(16) as u32);
                self.memory.store_wide(self.stack as u32, 88, abi.r8);
                abi.r8 as f32 as f64
            } else {
                abi.r8 = right;
                f64::from_bits(abi.f21)
            };
            self.put_weight(abi.r9, weight);
            abi.r11 = index + 1;
            abi.r9 += 4;
            abi.compare(abi.r11, abi.r31);
        }
    }

    unsafe fn kernel_center(&self, abi: &mut DisplayAbi, scratch: u32) -> f64 {
        let step = self.load_float(KERNEL_TABLE.wrapping_sub(10108), 0);
        abi.r10 = abi.r31;
        abi.f0 = step.to_bits();
        self.memory.store_wide(self.stack as u32, scratch, abi.r10);
        abi.f13 = single(abi.r10 as f64).to_bits();
        single(f64::from_bits(abi.f13) * step)
    }

    unsafe fn kernel_index(&self, abi: &mut DisplayAbi, index: u64, scratch: u32) -> f64 {
        abi.r11 = u64::from(index as u32);
        self.memory.store_wide(self.stack as u32, scratch, abi.r11);
        single(abi.r11 as f64)
    }

    unsafe fn windowed_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = 0;
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        let center = self.kernel_center(abi, 96);
        abi.r30 = abi.r28;
        abi.f31 = center.to_bits();
        for index in 0..abi.r31 {
            let offset = single(self.kernel_index(abi, index, 96) - center);
            abi.f0 = offset.to_bits();
            abi.f1 = single(offset * f64::from_bits(abi.f20)).to_bits();
            self.call(abi, Service::EvaluateWindowedFilter, 0x82BA4100)?;
            self.put_weight(abi.r30, f64::from_bits(abi.f1));
            abi.r30 += 4;
            abi.r29 = index + 1;
            abi.compare(abi.r29, abi.r31);
        }
        Some(())
    }

    unsafe fn gaussian_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = 0;
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        let base = self.load_float(KERNEL_TABLE.wrapping_sub(1488), 0);
        let inverse = single(f64::from_bits(abi.f22) / f64::from_bits(abi.f31));
        let center = self.kernel_center(abi, 96);
        abi.r30 = abi.r28;
        abi.f29 = base.to_bits();
        abi.f30 = center.to_bits();
        abi.f31 = inverse.to_bits();
        for index in 0..abi.r31 {
            let offset = single(self.kernel_index(abi, index, 96) - center);
            let adjusted = single(single(offset * inverse) * f64::from_bits(abi.f20));
            abi.f0 = single(adjusted * adjusted).to_bits();
            abi.f2 = abi.f0 ^ (1u64 << 63);
            abi.f1 = abi.f29;
            self.call(abi, Service::EvaluateFilterShape, 0x82BA417C)?;
            self.put_weight(abi.r30, f64::from_bits(abi.f1));
            abi.r30 += 4;
            abi.r29 = index + 1;
            abi.compare(abi.r29, abi.r31);
        }
        Some(())
    }

    unsafe fn lanczos_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = 0;
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        let center = self.kernel_center(abi, 96);
        let angle = self.load_float(SINE_PARAMETERS.wrapping_sub(28512), 0);
        let inverse = single(f64::from_bits(abi.f22) / f64::from_bits(abi.f31));
        abi.r11 = SINE_PARAMETERS;
        abi.r30 = abi.r28;
        abi.f27 = center.to_bits();
        abi.f28 = inverse.to_bits();
        abi.f29 = angle.to_bits();
        for index in 0..abi.r31 {
            let offset = single(self.kernel_index(abi, index, 96) - center);
            let position = single(offset * f64::from_bits(abi.f20));
            abi.f0 = offset.to_bits();
            abi.f31 = position.to_bits();
            let weight =
                if abi.compare_float(position, f64::from_bits(abi.f21)) == Some(Ordering::Equal) {
                    f64::from_bits(abi.f22)
                } else {
                    let theta = single(position * angle);
                    abi.f30 = theta.to_bits();
                    abi.f1 = abi.f30;
                    self.call(abi, Service::EvaluateFilterSine, 0x82BA4070)?;
                    single(f64::from_bits(abi.f1) / theta)
                };
            abi.f30 = weight.to_bits();
            let window_position = single(inverse * position);
            abi.f0 = window_position.to_bits();
            let window = if abi.compare_float(window_position, f64::from_bits(abi.f21))
                == Some(Ordering::Equal)
            {
                f64::from_bits(abi.f22)
            } else {
                let theta = single(window_position * angle);
                abi.f31 = theta.to_bits();
                abi.f1 = abi.f31;
                self.call(abi, Service::EvaluateFilterSine, 0x82BA4094)?;
                single(f64::from_bits(abi.f1) / theta)
            };
            abi.f0 = single(window * weight).to_bits();
            self.put_weight(abi.r30, f64::from_bits(abi.f0));
            abi.r30 += 4;
            abi.r29 = index + 1;
            abi.compare(abi.r29, abi.r31);
        }
        Some(())
    }

    unsafe fn cubic_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = 0;
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        abi.r30 = abi.r28;
        let center = self.kernel_center(abi, 104);
        abi.f23 = center.to_bits();
        abi.f24 = self.load_float(KERNEL_TABLE, 0).to_bits();
        abi.f25 = self.load_float(KERNEL_TABLE.wrapping_sub(820), 0).to_bits();
        abi.f26 = self
            .load_float(KERNEL_TABLE.wrapping_sub(10120), 0)
            .to_bits();
        abi.f27 = self
            .load_float(KERNEL_TABLE.wrapping_sub(10128), 0)
            .to_bits();
        abi.f28 = self
            .load_float(KERNEL_TABLE.wrapping_sub(9596), 0)
            .to_bits();
        abi.f29 = self
            .load_float(KERNEL_TABLE.wrapping_sub(1488), 0)
            .to_bits();
        abi.f30 = self.load_float(KERNEL_TABLE.wrapping_sub(168), 0).to_bits();
        for index in 0..abi.r31 {
            let offset = single(self.kernel_index(abi, index, 104) - center);
            let position = single(offset * f64::from_bits(abi.f20));
            abi.f31 = position.to_bits();
            abi.f0 = position.abs().to_bits();
            let weight = self.evaluate_cubic_tap(abi, position)?;
            abi.f0 = weight.to_bits();
            self.put_weight(abi.r30, weight);
            abi.r30 += 4;
            abi.r29 = index + 1;
            abi.compare(abi.r29, abi.r31);
        }
        Some(())
    }

    unsafe fn evaluate_cubic_tap(&self, abi: &mut DisplayAbi, position: f64) -> Option<f64> {
        let magnitude = position.abs();
        let center = f64::from_bits(abi.f22);
        let tail = f64::from_bits(abi.f29);
        if abi.compare_float(magnitude, center) == Some(Ordering::Less) {
            abi.f2 = abi.f30;
            abi.f1 = magnitude.to_bits();
            self.call(abi, Service::EvaluateFilterShape, 0x82BA4340)?;
            abi.f19 = abi.f1;
            abi.f2 = abi.f29;
            abi.f1 = position.to_bits();
            self.call(abi, Service::EvaluateFilterShape, 0x82BA4350)?;
            let weighted = single(f64::from_bits(abi.f1) * f64::from_bits(abi.f28));
            let blended =
                rounded_mul_add(f64::from_bits(abi.f19), f64::from_bits(abi.f27), -weighted);
            return Some(single(blended + f64::from_bits(abi.f26)));
        }
        if abi.compare_float(magnitude, tail) != Some(Ordering::Less) {
            return Some(f64::from_bits(abi.f21));
        }
        abi.f2 = abi.f29;
        abi.f1 = position.to_bits();
        self.call(abi, Service::EvaluateFilterShape, 0x82BA4378)?;
        abi.f19 = abi.f1;
        abi.f2 = abi.f30;
        abi.f1 = magnitude.to_bits();
        self.call(abi, Service::EvaluateFilterShape, 0x82BA4388)?;
        let weighted = single(f64::from_bits(abi.f1) * f64::from_bits(abi.f30));
        abi.f13 = magnitude.to_bits();
        let blended = rounded_mul_add(f64::from_bits(abi.f19), f64::from_bits(abi.f28), -weighted);
        let tail_weight = single(-magnitude.mul_add(f64::from_bits(abi.f25), -blended));
        Some(single(tail_weight + f64::from_bits(abi.f24)))
    }

    unsafe fn bessel_kernel(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r30 = 0;
        let center = self.kernel_center(abi, 96);
        abi.f30 = center.to_bits();
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        abi.r11 = SINE_PARAMETERS;
        abi.vectors[0] = [1; 4];
        let zero = f64::from_bits(abi.f21);
        for offset in [80, 84, 88] {
            self.put_weight(self.stack + offset, zero);
        }
        let inverse = single(f64::from_bits(abi.f22) / center);
        abi.f28 = inverse.to_bits();
        abi.r29 = abi.r28;
        self.call(abi, Service::EnableVectorFlush, 0)?;
        abi.window_vector = [0.5f32.to_bits(); 4];
        self.call(abi, Service::DisableVectorFlush, 0)?;
        let angle = self.load_float(SINE_PARAMETERS.wrapping_sub(28512), 0);
        abi.f27 = angle.to_bits();

        for index in 0..abi.r31 {
            let offset = single(self.kernel_index(abi, index, 104) - center);
            abi.f29 = single(index as f64).to_bits();
            let position = single(offset * inverse);
            let unity = f64::from_bits(abi.f22);
            let radicand = single(-position.mul_add(position, -unity));
            abi.f0 = radicand.to_bits();
            self.put_weight(self.stack + 96, radicand);
            let root = self.kernel_root(abi, radicand as f32, zero as f32)?;
            abi.f0 = f64::from(root).to_bits();
            abi.f1 = single(f64::from(root) * f64::from_bits(abi.f31)).to_bits();
            self.call(abi, Service::EvaluateFilterBessel, 0x82BA4270)?;
            abi.f26 = abi.f1;
            abi.f1 = abi.f31;
            self.call(abi, Service::EvaluateFilterBessel, 0x82BA427C)?;
            let bessel = single(f64::from_bits(abi.f26) / f64::from_bits(abi.f1));
            abi.f29 = bessel.to_bits();
            let position = single(offset * f64::from_bits(abi.f20));
            abi.f0 = position.to_bits();
            let wave = if abi.compare_float(position, zero) == Some(Ordering::Equal) {
                unity
            } else {
                let theta = single(position * angle);
                abi.f26 = theta.to_bits();
                abi.f1 = abi.f26;
                self.call(abi, Service::EvaluateFilterSine, 0x82BA42A4)?;
                single(f64::from_bits(abi.f1) / theta)
            };
            abi.f0 = single(wave * bessel).to_bits();
            self.put_weight(abi.r29, f64::from_bits(abi.f0));
            abi.r29 += 4;
            abi.r30 = index + 1;
            abi.compare(abi.r30, abi.r31);
        }
        Some(())
    }

    unsafe fn kernel_root(&self, abi: &mut DisplayAbi, radicand: f32, zero: f32) -> Option<f32> {
        abi.r8 = self.stack + 88;
        abi.r9 = self.stack + 84;
        abi.r10 = self.stack + 112;
        abi.r11 = self.stack + 96;
        abi.vectors[11] = [0, 0, zero.to_bits(), zero.to_bits()];
        let lanes = [zero, zero, zero, radicand];
        self.call(abi, Service::EnableVectorFlush, 0)?;
        let roots = abi.estimate_filter_roots(lanes);
        abi.vectors[12] = lanes.map(f32::to_bits);
        self.store_filter_vector(abi.r10, roots);
        self.call(abi, Service::DisableVectorFlush, 0)?;
        Some(roots[3])
    }
}
