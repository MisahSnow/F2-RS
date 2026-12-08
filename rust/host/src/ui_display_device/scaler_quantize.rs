//! Quantize the scaler taps and keep the total weight of each phase constant.

use super::*;

const TAP_CLASSES: u32 = 96;
const ROUNDED_TAPS: u32 = 192;
const PHASE_TAPS: u32 = 240;
const SOURCE_TAPS: u32 = 288;
const TAP_STRIDE: u64 = 64;
const PHASE_COUNT: u64 = 16;
const TOTAL_WEIGHT: u64 = 512;

fn shift_word(word: u64, amount: u64) -> u64 {
    if amount & 32 != 0 {
        0
    } else {
        u64::from((word as u32) << (amount as u32 & 31))
    }
}

fn rounded_single(value: f64) -> f64 {
    f64::from(value as f32)
}

fn signed_word(word: u64) -> u64 {
    word as u32 as i32 as i64 as u64
}

fn narrow_tap(value: f64) -> u64 {
    if value.is_nan() {
        0x8000_0000
    } else {
        value as i32 as i64 as u64
    }
}

impl DisplayDevice {
    pub(super) unsafe fn pack_filter_coefficients(&self, abi: &mut DisplayAbi) -> Option<()> {
        const FLOATS: u64 = -2113273856_i64 as u64;
        let count = abi.r5;
        let output = abi.r4;
        abi.r30 = count;
        abi.r31 = output;
        abi.r11 = shift_word(count, 4);
        if abi.condition(abi.r11).is_gt() {
            abi.r4 = abi.r3;
            abi.r3 = self.stack + u64::from(SOURCE_TAPS);
            abi.r5 = shift_word(abi.r11, 2);
            self.call(abi, Service::CopyAligned, 0x82BA37E4)?;
        }
        self.assign_tap_classes(abi, count);
        abi.r4 = output;
        abi.r31 = (self.stack + u64::from(SOURCE_TAPS)).wrapping_sub(output);
        abi.r11 = FLOATS;
        abi.r10 = DEVICE_GLOBALS;
        abi.r9 = FLOATS - 17748;
        abi.r28 = PHASE_COUNT;
        abi.r5 = 4;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f12 = self.load_float(FLOATS - 17748, 0).to_bits();
        abi.f10 = self.memory.wide(DEVICE_GLOBALS as u32, 3368);
        abi.f11 = self.load_float(FLOATS - 17748 - 9720, 0).to_bits();
        for phase in 0..PHASE_COUNT {
            self.quantize_phase(abi, count);
            self.write_quantized_phase(abi, count);
            abi.carry = abi.r28 as u32 > 0;
            abi.r28 = PHASE_COUNT - 1 - phase;
            abi.condition(abi.r28);
            abi.r4 = abi.r4.wrapping_add(4);
        }
        Some(())
    }

    fn center_class_offset(&self, abi: &mut DisplayAbi, position: u64) -> u64 {
        let position = position as i32;
        let half = position >> 1;
        let adjusted = half + i32::from(position < 0 && position & 1 != 0);
        abi.carry = (adjusted as u32) < (half as u32);
        shift_word(adjusted as u64, 2)
    }

    unsafe fn assign_tap_classes(&self, abi: &mut DisplayAbi, count: u64) {
        if abi.compare_signed(count, 0).is_gt() {
            abi.r11 = self.stack + u64::from(TAP_CLASSES);
            abi.r10 = u64::MAX;
            abi.cr0 = abi.flags((count as u32).cmp(&0));
            abi.ctr = count;
            for _ in 0..count as u32 {
                self.put(abi.r11, 0, abi.r10);
                abi.r11 = abi.r11.wrapping_add(4);
                abi.ctr = abi.ctr.wrapping_sub(1);
            }
        }
        abi.r11 = self.center_class_offset(abi, count);
        abi.r10 = self.center_class_offset(abi, count.wrapping_sub(1));
        abi.r9 = self.stack + u64::from(TAP_CLASSES);
        abi.r8 = abi.r9;
        abi.r29 = 0;
        abi.r3 = 1;
        self.put(abi.r9, abi.r11 as u32, 0);
        let two_taps = abi.compare_signed(count, 2).is_eq();
        self.put(abi.r8, abi.r10 as u32, 0);
        if !two_taps {
            abi.r11 = self.center_class_offset(abi, count.wrapping_add(2));
            abi.r10 = self.center_class_offset(abi, count.wrapping_sub(3));
            self.put(abi.r9, abi.r11 as u32, 1);
            self.put(abi.r8, abi.r10 as u32, 1);
        }
        if abi.compare_signed(count, 0).is_gt() {
            abi.r11 = self.stack + u64::from(TAP_CLASSES);
            abi.r10 = count;
            for _ in 0..count as u32 {
                abi.r9 = self.word(abi.r11, 0);
                if abi.compare_signed(abi.r9, -1).is_eq() {
                    abi.r9 = 2;
                    self.put(abi.r11, 0, abi.r9);
                }
                abi.carry = abi.r10 as u32 > 0;
                abi.r10 = abi.r10.wrapping_sub(1);
                abi.condition(abi.r10);
                abi.r11 = abi.r11.wrapping_add(4);
            }
        }
    }

    unsafe fn quantize_phase(&self, abi: &mut DisplayAbi, count: u64) {
        abi.r7 = TOTAL_WEIGHT;
        if abi.compare_signed(count, 0).is_gt() {
            self.read_phase_taps(abi, count);
            abi.r11 = abi.r29;
            abi.r8 = count;
            for ordinal in 0..count as u32 {
                self.round_tap(abi, ordinal * 4);
            }
            if abi.compare_signed(abi.r7, 0).is_gt() {
                self.raise_taps(abi, count);
                abi.compare_signed(abi.r7, 0);
            }
        } else {
            self.raise_taps(abi, count);
            abi.compare_signed(abi.r7, 0);
        }
        if (abi.r7 as i32) < 0 {
            self.lower_taps(abi, count);
        }
    }

    unsafe fn read_phase_taps(&self, abi: &mut DisplayAbi, count: u64) {
        abi.r9 = self.stack + u64::from(PHASE_TAPS);
        abi.r10 = abi.r31.wrapping_add(abi.r4);
        abi.r11 = count;
        for _ in 0..count as u32 {
            let tap = self.load_float(abi.r10, 0);
            abi.f0 = tap.to_bits();
            abi.carry = abi.r11 as u32 > 0;
            abi.r11 = abi.r11.wrapping_sub(1);
            abi.condition(abi.r11);
            self.put(abi.r9, 0, u64::from((tap as f32).to_bits()));
            abi.r10 = abi.r10.wrapping_add(TAP_STRIDE);
            abi.r9 = abi.r9.wrapping_add(4);
        }
    }

    unsafe fn round_tap(&self, abi: &mut DisplayAbi, offset: u32) {
        let tap = self.load_float(self.stack, PHASE_TAPS + offset);
        abi.f0 = tap.to_bits();
        let positive = abi.compare_float(tap, f64::from_bits(abi.f11)) == Some(Ordering::Greater);
        abi.r10 = self.word(self.stack, TAP_CLASSES + offset);
        abi.r9 = signed_word(shift_word(abi.r3, abi.r10 + 7));
        let scale = rounded_single(abi.r9 as i64 as f64);
        self.memory
            .store_wide(self.stack as u32, if positive { 176 } else { 152 }, abi.r9);
        abi.f13 = scale.to_bits();
        let product = rounded_single(scale * tap);
        let bias = f64::from_bits(abi.f10);
        abi.f0 = narrow_tap(if positive {
            product + bias
        } else {
            product - bias
        });
        self.memory.store_wide(self.stack as u32, 80, abi.f0);
        abi.r9 = self.word(self.stack, 84);
        abi.r6 = self.stack + u64::from(ROUNDED_TAPS);
        abi.carry = abi.r8 as u32 > 0;
        abi.r8 = abi.r8.wrapping_sub(1);
        abi.condition(abi.r8);
        abi.r10 = shift_word(abi.r9, 2u64.wrapping_sub(abi.r10));
        self.put(abi.r6, offset, abi.r9);
        abi.r7 = abi.r7.wrapping_sub(abi.r10);
        abi.r11 = abi.r11.wrapping_add(4);
    }

    unsafe fn raise_taps(&self, abi: &mut DisplayAbi, count: u64) {
        loop {
            let best = self.best_tap_for_adjustment(abi, count, true);
            abi.r11 = shift_word(best, 2);
            abi.r9 = self.stack + u64::from(TAP_CLASSES);
            abi.r10 = self.stack + u64::from(ROUNDED_TAPS);
            abi.r8 = self.word(abi.r9, abi.r11 as u32);
            abi.r9 = self.word(abi.r10, abi.r11 as u32).wrapping_add(1);
            abi.carry = false;
            abi.r8 = abi.r5 >> (abi.r8 & 63).min(31);
            abi.r7 = abi.r7.wrapping_sub(abi.r8);
            let remaining = abi.condition(abi.r7).is_gt();
            self.put(abi.r10, abi.r11 as u32, abi.r9);
            if !remaining {
                return;
            }
        }
    }

    unsafe fn lower_taps(&self, abi: &mut DisplayAbi, count: u64) {
        loop {
            let best = self.best_tap_for_adjustment(abi, count, false);
            abi.r11 = shift_word(best, 2);
            abi.r10 = self.stack + u64::from(ROUNDED_TAPS);
            abi.r9 = self.stack + u64::from(TAP_CLASSES);
            abi.r8 = self.word(abi.r10, abi.r11 as u32).wrapping_sub(1);
            abi.r9 = self.word(abi.r9, abi.r11 as u32);
            abi.carry = false;
            abi.r9 = abi.r5 >> (abi.r9 & 63).min(31);
            abi.r7 = abi.r9.wrapping_add(abi.r7);
            let remaining = abi.condition(abi.r7).is_lt();
            self.put(abi.r10, abi.r11 as u32, abi.r8);
            if !remaining {
                return;
            }
        }
    }

    unsafe fn best_tap_for_adjustment(
        &self,
        abi: &mut DisplayAbi,
        count: u64,
        increase: bool,
    ) -> u64 {
        let mut selected = 0;
        abi.f13 = abi.f12;
        abi.r8 = abi.r29;
        if increase {
            abi.r9 = abi.r29;
        } else {
            abi.r6 = abi.r29;
        }
        if !abi.compare_signed(count, 0).is_gt() {
            return selected;
        }
        abi.r11 = abi.r29;
        for ordinal in 0..count as u32 {
            let offset = ordinal * 4;
            self.measure_tap_error(abi, offset, increase);
            let class = self.word(self.stack, TAP_CLASSES + offset);
            let value = self.word(self.stack, ROUNDED_TAPS + offset);
            let step = (abi.r5 >> (class & 63).min(31)) as i64;
            let difference = abi.r7 as u32 as i32 as i64;
            let room = if increase {
                (value as i32) < 255 && difference >= step
            } else if class == 0 {
                (value as i32) > 0 && difference <= -step
            } else {
                (value as i32) > -256 && (class as i32) > 0 && difference <= -step
            };
            if room
                && abi.compare_float(f64::from_bits(abi.f0), f64::from_bits(abi.f13))
                    == Some(Ordering::Less)
            {
                selected = u64::from(ordinal);
                abi.f13 = abi.f0;
            }
        }
        if !increase {
            abi.r6 = selected;
        }
        selected
    }

    unsafe fn measure_tap_error(&self, abi: &mut DisplayAbi, offset: u32, increase: bool) {
        let tap = self.load_float(self.stack, PHASE_TAPS + offset);
        abi.f9 = tap.abs().to_bits();
        if abi.compare_float(tap.abs(), f64::from_bits(abi.f11)) != Some(Ordering::Greater) {
            abi.f0 = abi.f12;
            return;
        }
        let value = self.word(self.stack, ROUNDED_TAPS + offset);
        let class = self.word(self.stack, TAP_CLASSES + offset);
        let scale = signed_word(shift_word(abi.r3, class + 7));
        let (value, value_offset, scale_offset) = if increase {
            abi.r6 = signed_word(value);
            (value, 168, 160)
        } else {
            abi.r27 = self.stack + u64::from(TAP_CLASSES);
            (value.wrapping_sub(1), 144, 136)
        };
        self.memory
            .store_wide(self.stack as u32, value_offset, signed_word(value));
        self.memory
            .store_wide(self.stack as u32, scale_offset, scale);
        let widened_value = signed_word(value) as i64 as f64;
        let rounded = rounded_single(widened_value);
        let scaled = rounded_single(rounded_single(scale as i64 as f64) * tap);
        abi.f8 = if increase {
            rounded_single(scale as i64 as f64)
        } else {
            widened_value
        }
        .to_bits();
        let error = rounded_single(rounded - scaled);
        abi.f9 = error.to_bits();
        abi.f0 = rounded_single(error / scaled).abs().to_bits();
    }

    unsafe fn write_quantized_phase(&self, abi: &mut DisplayAbi, count: u64) {
        if !abi.compare_signed(count, 0).is_gt() {
            return;
        }
        abi.r9 = abi.r4;
        abi.r11 = abi.r29;
        abi.r10 = count;
        for ordinal in 0..count as u32 {
            let offset = ordinal * 4;
            abi.r8 = self.word(self.stack, TAP_CLASSES + offset);
            abi.r7 = self.word(self.stack, ROUNDED_TAPS + offset);
            abi.r11 = abi.r11.wrapping_add(4);
            abi.carry = abi.r10 as u32 > 0;
            abi.r10 = abi.r10.wrapping_sub(1);
            abi.condition(abi.r10);
            abi.r8 = shift_word(abi.r7, 2u64.wrapping_sub(abi.r8));
            self.put(abi.r9, 0, abi.r8);
            abi.r9 = abi.r9.wrapping_add(TAP_STRIDE);
        }
    }
}
