//! Derive scaler filters and encode the geometry and phase settings they use.

use super::*;

const FLOAT_TABLE: u64 = -2113273856_i64 as u64 - 27852;
const RATIO_TABLE: u64 = -2112880640_i64 as u64;
const FILTER_LIMIT: u32 = 2572;

fn low_half(word: u64) -> u64 {
    word & 0xffff
}

fn high_half(word: u64) -> u64 {
    (word >> 16) & 0xffff
}

fn resolution_word(width: u64, height: u64) -> u64 {
    ((width & 0xfff) << 16) | (height & 0xfff)
}

fn single(value: f64) -> f64 {
    f64::from(value as f32)
}

pub(super) fn round_filter(value: f64) -> u64 {
    // At exactly 2^63, the guest conversion returns the signed overflow value.
    if value.is_nan() || value == i64::MAX as f64 {
        i64::MIN as u64
    } else {
        (value as i64) as u64
    }
}

impl DisplayAbi {
    pub(super) fn compare_float(&mut self, value: f64, expected: f64) -> Option<Ordering> {
        let order = value.partial_cmp(&expected);
        self.cr6 = match order {
            Some(Ordering::Less) => 1,
            Some(Ordering::Greater) => 2,
            Some(Ordering::Equal) => 4,
            None => 8,
        };
        order
    }

    fn outside_ratio(&mut self, ratio: f64, low: f64, high: f64) -> bool {
        self.compare_float(ratio, low) == Some(Ordering::Less)
            || self.compare_float(ratio, high) == Some(Ordering::Greater)
    }
}

impl DisplayDevice {
    pub(super) unsafe fn load_float(&self, address: u64, offset: u32) -> f64 {
        f64::from(f32::from_bits(self.word(address, offset) as u32))
    }

    unsafe fn store_filter_scratch(&self, offset: u32, value: u64) {
        self.memory.store_wide(self.stack as u32, offset, value);
    }

    pub(super) unsafe fn build_scaler_filters(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r28 = abi.r3;
        self.put(self.stack, 412, abi.r10);
        abi.r3 = self.stack + 112;
        abi.r31 = abi.r4;
        abi.r30 = abi.r5;
        abi.r26 = abi.r6;
        abi.r25 = abi.r7;
        abi.r19 = abi.r8;
        abi.r14 = abi.r9;
        self.call(abi, Service::ReadVideoMode, 0x82BA471C)?;
        let missing_output = abi.compare(abi.r31, 0).is_eq();
        abi.r29 = self.word(self.stack, 120);
        abi.r11 = u64::from(abi.r29 != 0);
        abi.r10 = abi.r11 + 1;
        if missing_output && abi.compare(abi.r30, 0).is_eq() {
            abi.r30 = abi.r19;
        }

        self.resolve_filter_parameters(abi)?;
        self.select_filter_ratios(abi)?;
        self.limit_filter_taps(abi)?;
        self.generate_scaler_coefficients(abi)?;
        self.write_filter_geometry(abi);
        self.write_scaler_phases(abi);
        abi.r3 = 1;
        Some(())
    }

    unsafe fn resolve_filter_parameters(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r20 = self.word(self.stack, 420);
        abi.r24 = high_half(abi.r26);
        abi.r17 = self.word(abi.r28, 21552);
        abi.r18 = high_half(abi.r31);
        abi.r15 = self.word(abi.r28, 21548);
        abi.r16 = low_half(abi.r31);
        abi.r27 = high_half(abi.r30);
        abi.r23 = low_half(abi.r30);
        abi.r11 = self.word(abi.r20, 0);
        abi.r26 = low_half(abi.r26);
        abi.r22 = high_half(abi.r25);
        abi.r21 = low_half(abi.r25);
        if abi.compare_signed(abi.r11, 0).is_eq() {
            abi.r11 = if abi.compare(abi.r27, abi.r22).is_eq() {
                7
            } else {
                self.directional_filter(abi, abi.r27, abi.r22)
            };
            self.put(abi.r20, 0, abi.r11);
        }

        abi.r11 = self.word(abi.r14, 0);
        if abi.compare_signed(abi.r11, 0).is_eq() {
            abi.r11 = (abi.r21 as u32)
                .checked_div(abi.r10 as u32)
                .map_or(0, u64::from);
            if abi.r10 == 0 {
                self.call(abi, Service::Trap, 0)?;
            }
            let same_height = abi.compare(abi.r23, abi.r11).is_eq();
            abi.r11 = if same_height {
                abi.carry = abi.r29 == 0;
                if abi.carry {
                    7
                } else {
                    5
                }
            } else {
                self.directional_filter(abi, abi.r23, abi.r11)
            };
            self.put(abi.r14, 0, abi.r11);
        }
        Some(())
    }

    fn directional_filter(&self, abi: &mut DisplayAbi, source: u64, target: u64) -> u64 {
        abi.carry = source as u32 >= target as u32;
        if abi.carry {
            5
        } else {
            u64::from(u32::MAX - 3) + 5
        }
    }

    unsafe fn select_filter_ratios(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = abi.r22 as u32 as u64;
        abi.r9 = abi.r27 as u32 as u64;
        self.store_filter_scratch(80, abi.r11);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        self.store_filter_scratch(80, abi.r9);
        abi.r30 = FLOAT_TABLE;
        abi.r11 = RATIO_TABLE;
        let output_width = single(abi.r22 as f64);
        let source_width = single(abi.r27 as f64);
        let unity = self.load_float(FLOAT_TABLE, 8600);
        let unity_limit = f64::from_bits(self.memory.wide(RATIO_TABLE as u32, 1920));
        let horizontal = single(source_width / output_width);
        abi.f0 = unity.to_bits();
        abi.f13 = unity_limit.to_bits();
        abi.f30 = if abi.outside_ratio(horizontal, unity, unity_limit) {
            horizontal
        } else {
            unity
        }
        .to_bits();

        abi.r11 = abi.r10 as u32 as u64;
        abi.r10 = abi.r21 as u32 as u64;
        self.store_filter_scratch(88, abi.r11);
        abi.r11 = abi.r23 as u32 as u64;
        self.store_filter_scratch(96, abi.r10);
        self.store_filter_scratch(80, abi.r11);
        let output_height = single(abi.r21 as f64);
        let source_height = single(abi.r23 as f64);
        let field_factor = single(self.memory.wide(self.stack as u32, 88) as i64 as f64);
        let weighted_source_height = single(source_height * field_factor);
        let vertical = single(weighted_source_height / output_height);
        abi.f10 = output_height.to_bits();
        abi.f11 = field_factor.to_bits();
        abi.f12 = weighted_source_height.to_bits();
        abi.f31 = if abi.outside_ratio(vertical, unity, unity_limit) {
            self.select_vertical_ratio(abi, vertical)
        } else {
            unity
        }
        .to_bits();
        Some(())
    }

    unsafe fn select_vertical_ratio(&self, abi: &mut DisplayAbi, ratio: f64) -> f64 {
        for (lower, upper) in [(9940, 1912), (8620, 1768)] {
            let low = self.load_float(FLOAT_TABLE, lower);
            abi.f13 = low.to_bits();
            if abi.compare_float(ratio, low) == Some(Ordering::Less) {
                continue;
            }
            abi.r11 = RATIO_TABLE;
            let high = f64::from_bits(self.memory.wide(RATIO_TABLE as u32, upper));
            abi.f0 = high.to_bits();
            if abi.compare_float(ratio, high) != Some(Ordering::Greater) {
                return low;
            }
        }
        ratio
    }

    unsafe fn limit_filter_taps(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = DEVICE_GLOBALS;
        abi.r9 = self.word(self.stack, 140);
        if abi.r9 == 0 {
            self.call(abi, Service::Trap, 0)?;
        }
        abi.r11 = self.word(DEVICE_GLOBALS, FILTER_LIMIT);
        abi.r10 = self.word(abi.r11, 0);
        abi.r11 = (abi.r10 as u32)
            .checked_div(abi.r9 as u32)
            .map_or(0, u64::from);
        abi.r25 = u64::from((abi.r11 as u32).wrapping_shl(1));
        if abi.compare(abi.r25, 10).is_gt() {
            abi.r25 = 10;
        }
        abi.r11 = 7680;
        if abi.r27 == 0 {
            self.call(abi, Service::Trap, 0)?;
        }
        abi.r11 = (abi.r11 as u32)
            .checked_div(abi.r27 as u32)
            .map_or(0, u64::from);
        abi.r28 = abi.r11.wrapping_sub(1);
        abi.r11 = 6;
        if !abi.compare(abi.r28, 6).is_gt() {
            abi.r11 = abi.r28;
        }
        self.store_filter_scratch(88, abi.r10);
        self.store_filter_scratch(96, abi.r9);
        let hardware_limit = single(abi.r10 as f64);
        let line_height = single(abi.r9 as f64);
        let samples_per_line = single(line_height * f64::from_bits(abi.f30));
        abi.f13 = samples_per_line.to_bits();
        abi.f0 = hardware_limit.to_bits();
        abi.f12 = round_filter(single(hardware_limit / samples_per_line));
        self.store_filter_scratch(96, abi.f12);
        abi.r10 = self.word(self.stack, 100);
        if abi.compare(abi.r11, abi.r10).is_lt() {
            if abi.compare(abi.r28, 6).is_gt() {
                abi.r28 = 6;
            }
        } else {
            abi.f0 = round_filter(single(hardware_limit / samples_per_line));
            self.store_filter_scratch(96, abi.f0);
            abi.r28 = self.word(self.stack, 100);
        }
        Some(())
    }

    unsafe fn generate_scaler_coefficients(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = self.word(self.stack, 436);
        abi.r5 = 1408;
        abi.r4 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::FillMemory, 0x82BA4990)?;

        abi.r8 = abi.r28;
        abi.r9 = 1;
        abi.r5 = self.word(abi.r14, 0);
        abi.r4 = abi.r29;
        abi.r6 = self.word(self.stack, 412);
        abi.r3 = abi.r31;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f1 = abi.f31;
        abi.r28 = abi.r31.wrapping_add(652);
        self.call(abi, Service::GenerateFilterCoefficients, 0x82BA49B4)?;
        abi.r9 = 0;
        abi.r8 = abi.r25;
        abi.r5 = self.word(abi.r20, 0);
        abi.r4 = abi.r29;
        abi.r6 = self.word(self.stack, 428);
        abi.r3 = abi.r28;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f1 = abi.f30;
        self.call(abi, Service::GenerateFilterCoefficients, 0x82BA49D4)?;
        abi.r11 = 0;
        abi.r10 = 1;
        self.call(abi, Service::DisableFloatFlush, 0)
    }

    unsafe fn write_filter_geometry(&self, abi: &mut DisplayAbi) {
        let destination = abi.r31;
        abi.f0 = self.load_float(abi.r30, 396).to_bits();
        self.put(destination, 1348, 0);
        self.put(destination, 1360, 1);
        self.put(destination, 1356, resolution_word(abi.r27, abi.r23));
        self.put(destination, 1352, resolution_word(abi.r18, abi.r16));
        let command_width = u64::from(((abi.r27 + 3) as u32) >> 2);
        self.put(destination, 1404, command_width.wrapping_sub(1) & 0x3ff);
        self.put(destination, 1332, 0);
        self.put(destination, 1336, 0);

        abi.r28 = (low_half(abi.r19) + 1) & !1;
        abi.r27 = (high_half(abi.r19) + 31) & !31;
        self.put(destination, 1340, abi.r27);
        self.put(destination, 1344, abi.r28);
        self.put(destination, 1320, abi.r27);
        abi.r10 = self.word(destination, 0);
        abi.r9 = self.word(destination, 648);
        abi.r8 = self.word(destination, 652).wrapping_sub(1);
        abi.r25 = (abi.r10.wrapping_sub(1) & !0xf00) | ((abi.r8 & 15) << 8);
        abi.r8 = abi.r25 & 3847;
        abi.condition(abi.r8);
        self.put(destination, 1364, abi.r8);

        abi.r26 &= 0xfff;
        abi.r7 = abi.r15.wrapping_sub(abi.r21).wrapping_sub(abi.r26) & 0xfff;
        abi.r5 = abi.r24 & 0xfff;
        abi.r6 = abi.r17.wrapping_sub(abi.r22).wrapping_sub(abi.r24) & 0xfff;
        self.put(destination, 1304, abi.r26);
        self.put(destination, 1308, abi.r7);
        self.put(destination, 1312, abi.r5);
        self.put(destination, 1316, abi.r6);
        abi.r4 = u64::from((abi.r29 as u32).leading_zeros());
        abi.r8 = 4 + u64::from(abi.r29 as u32 == 0);
        self.put(
            destination,
            1392,
            u64::from((abi.r9 as u32) << abi.r8) & 0x03ff_ffff,
        );
        abi.r7 = self.word(destination, 1300);
        self.put(destination, 1376, (abi.r7 << 5) & 0x03ff_ffe0);
        self.put(destination, 1372, 0);
        abi.r8 = RATIO_TABLE;
        self.put(destination, 1388, 1 << 24);
    }

    unsafe fn write_scaler_phases(&self, abi: &mut DisplayAbi) {
        let destination = abi.r31;
        let bias = f64::from_bits(abi.f0);
        let gain = self.load_float(FLOAT_TABLE, 256);
        let base_phase = self.load_float(FLOAT_TABLE, 0);
        let vertical = self.load_float(RATIO_TABLE, 1904);
        abi.f13 = gain.to_bits();
        let progressive = abi.compare_signed(abi.r29, 0).is_eq();
        let horizontal_step = self.word(destination, 1300);
        self.store_filter_scratch(96, horizontal_step);
        let next = self.word(destination, 652);
        self.store_filter_scratch(96, next);
        let horizontal_step = single(horizontal_step as f64);
        let next = single(next as f64);
        abi.f9 = horizontal_step.to_bits();
        abi.f11 = vertical.to_bits();
        abi.f12 = base_phase.to_bits();
        let initial = single(horizontal_step.mul_add(vertical, next));
        abi.f10 = round_filter(single(single(initial + bias).mul_add(gain, base_phase)));
        self.store_filter_scratch(96, abi.f10);
        abi.r11 = (self.word(self.stack, 100) << 9) & 0xffe00;
        self.put(destination, 1380, abi.r11);

        if progressive {
            self.store_filter_scratch(88, abi.r9);
            self.store_filter_scratch(96, abi.r10);
            let width = single(abi.r9 as f64);
            let height = single(abi.r10 as f64);
            abi.f9 = width.to_bits();
            abi.f10 = height.to_bits();
            let phase = single(width.mul_add(vertical, height));
            abi.f11 = phase.to_bits();
            abi.f0 = round_filter(single(single(phase + bias).mul_add(gain, base_phase)));
            self.store_filter_scratch(96, abi.f0);
            abi.r11 = (self.word(self.stack, 100) << 9) & 0x7fe00;
            self.put(destination, 1396, abi.r11);
        } else {
            self.store_filter_scratch(96, abi.r10);
            self.store_filter_scratch(88, abi.r9);
            let width = single(abi.r9 as f64);
            let height = single(abi.r10 as f64);
            abi.f8 = width.to_bits();
            abi.f9 = height.to_bits();
            let first_scale = self.load_float(RATIO_TABLE, 1900);
            let second_scale = self.load_float(DEVICE_GLOBALS, 2688);
            let first = single(width.mul_add(first_scale, height));
            let second = single(width.mul_add(second_scale, height));
            abi.f10 = second.to_bits();
            let phase_one = single(single(first + bias).mul_add(gain, base_phase));
            abi.f11 = phase_one.to_bits();
            abi.f13 = round_filter(phase_one);
            self.store_filter_scratch(88, abi.f13);
            abi.f0 = round_filter(single(single(second + bias).mul_add(gain, base_phase)));
            self.store_filter_scratch(96, abi.f0);
            abi.r11 = (self.word(self.stack, 100) << 9) & 0x7fe00;
            abi.r10 = self.word(self.stack, 92);
            self.put(destination, 1396, abi.r11);
            abi.r11 = (abi.r10 << 9) & 0x7fe00;
            self.put(destination, 1400, abi.r11);
        }
    }
}
