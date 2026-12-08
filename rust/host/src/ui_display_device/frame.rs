//! Display timing limits and frame notifications.

use super::scaler_coefficients::{single, SCALER_RATIOS, SINE_PARAMETERS};
use super::scaler_filter::round_filter;
use super::*;

const FRAME_OPTIONS: u32 = 28544;
const FRAME_OPTION_TABLE: u64 = TITLE_NOTIFICATIONS + 23056;
const MODE_LIMIT_TABLE: u64 = SCALER_RATIOS - 17296;
const MODE_TICK_RATE: u64 = SINE_PARAMETERS - 19236;
const MEASUREMENT_STAGE: u64 = DRIVER_STATE + 25304;
const MEASUREMENT_FLOAT_PAGE: u64 = -2113273856_i64 as u64;
const MEASUREMENT_FLOATS: u64 = MEASUREMENT_FLOAT_PAGE - 27456;

impl DisplayDevice {
    pub(super) unsafe fn read_display_timing_limits(&self, abi: &mut DisplayAbi) -> Option<()> {
        let format = self.word(abi.r3, 21680);
        let width = self.word(abi.r3, 21684) as i32;
        let height = self.word(abi.r3, 21688) as i32;
        let area = (i64::from(width) * i64::from(height)) as u64;
        let request = self.word(abi.r4, 0);
        let alternate = format == 673710390;
        abi.r6 = 1382400;
        abi.r7 = u64::from(height as u32);
        abi.r8 = area;
        abi.r9 = request;
        abi.r10 = u64::from(alternate);
        let size_class = if abi.compare(area, abi.r6).is_gt() {
            2
        } else {
            abi.carry = (area as u32) <= 518400;
            u64::from(!abi.carry)
        };
        abi.r11 = size_class;
        let request_is_default = abi.compare(request, 0).is_eq();
        if !request_is_default && !abi.compare(request, 1).is_eq() {
            return Some(());
        }
        let table = MODE_LIMIT_TABLE + request * 24;
        let index = (u64::from(alternate) * 3 + size_class) * 4;
        let mode = if request_is_default { 412 } else { 408 };
        abi.r7 = SCALER_RATIOS;
        abi.r9 = if request_is_default {
            MODE_LIMIT_TABLE
        } else {
            SCALER_RATIOS
        };
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let factor = self.load_float(SCALER_RATIOS, 416);
        let limit = self.load_float(table + index, 0);
        let conversion = self.load_float(SCALER_RATIOS, mode);
        let scaled_limit = single(limit * factor);
        let area_low = u64::from(area as u32);
        self.memory
            .store_wide(self.stack as u32, (-16i32) as u32, area_low);
        abi.f10 = single(area_low as f64).to_bits();
        abi.f11 = self.load_float(SCALER_RATIOS, 404).to_bits();
        abi.f13 = scaled_limit.to_bits();
        abi.r11 = MODE_TICK_RATE;
        abi.r10 = 12;
        let mode_ticks = single(conversion * self.load_float(MODE_TICK_RATE, 0));
        let constant = self.load_float(MODE_TICK_RATE.wrapping_sub(8232), 0);
        self.put(abi.r4, 8, u64::from((constant as f32).to_bits()));
        abi.f12 = round_filter(mode_ticks);
        self.put(abi.r4, 12, abi.f12);
        let pixels = single(f64::from_bits(abi.f10) * f64::from_bits(abi.f11));
        let output = single(pixels * scaled_limit);
        abi.f0 = output.to_bits();
        self.put(abi.r4, 4, u64::from((output as f32).to_bits()));
        Some(())
    }

    pub(super) unsafe fn dispatch_display_frame_command(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = self.word(DEVICE_GLOBALS, TITLE_DEVICE);
        abi.r31 = self.word(abi.r11, 0);
        if abi.compare(abi.r31, 0).is_eq() {
            return Some(());
        }
        abi.r11 = self.word(abi.r31, 60);
        if abi.compare(abi.r11, 0).is_eq() {
            return Some(());
        }
        abi.r11 = self.memory.wide(abi.r31 as u32, 10880);
        abi.cr6 = abi.flags(abi.r11.cmp(&0));
        if abi.r11 == 0 {
            return Some(());
        }
        let command = abi.r3;
        match abi.compare(command, 224) {
            Ordering::Less => self.update_frame_options(abi),
            Ordering::Equal => self.synchronize_frame_commands(abi)?,
            Ordering::Greater => {
                if abi.compare(command, 225).is_eq() || abi.compare(command, 226).is_eq() {
                    self.synchronize_frame_commands(abi)?;
                } else if abi.compare(command, 227).is_eq() {
                    abi.r3 = abi.r31;
                    self.call(abi, Service::ReadDisplayTimingLimits, 0x82BA7F80)?;
                } else if abi.compare(command, 255).is_eq() {
                    self.publish_frame_measurements(abi)?;
                }
            }
        }
        Some(())
    }

    unsafe fn update_frame_options(&self, abi: &mut DisplayAbi) {
        if !abi.compare(abi.r3, 1).is_gt() {
            abi.r10 = DRIVER_STATE;
            abi.r11 = 0;
            self.put(abi.r31, 21632, 0);
            self.put(DRIVER_STATE, FRAME_OPTIONS, 0);
            return;
        }
        if abi.compare(abi.r3, 16).is_eq() {
            abi.r10 = DRIVER_STATE;
            let clear_timestamps = abi.compare(abi.r4, 6).is_eq();
            abi.r9 = u64::from(1u32.checked_shl(abi.r4 as u32 & 63).unwrap_or(0));
            abi.r11 = self.word(DRIVER_STATE, FRAME_OPTIONS) & !abi.r9;
            self.put(DRIVER_STATE, FRAME_OPTIONS, abi.r11);
            if clear_timestamps {
                abi.r11 = 0;
                self.put(abi.r31, 21632, 0);
            }
        } else if abi.compare(abi.r3, 17).is_eq() {
            abi.r9 = DRIVER_STATE;
            abi.r10 = 1;
            let reset_timestamps = abi.compare(abi.r4, 6).is_eq();
            abi.r8 = u64::from(1u32.checked_shl(abi.r4 as u32 & 63).unwrap_or(0));
            abi.r11 = self.word(DRIVER_STATE, FRAME_OPTIONS) | abi.r8;
            self.put(DRIVER_STATE, FRAME_OPTIONS, abi.r11);
            if reset_timestamps {
                abi.r11 = 0;
                self.put(abi.r31, 21632, 1);
                self.put(abi.r31, 21624, 0);
                self.put(abi.r31, 21628, 0);
            }
        } else if abi.compare(abi.r3, 34).is_eq() {
            self.put(abi.r31, 23356, abi.r4);
        }
    }

    unsafe fn synchronize_frame_commands(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = self.word(abi.r31, 21532);
        if abi.compare(abi.r11, 0).is_eq() {
            return Some(());
        }
        self.call(abi, Service::ReadFrameOwner, 0x82BA7F94)?;
        abi.r11 = self.word(abi.r31, 10888);
        if abi.compare(abi.r11, abi.r3).is_eq() {
            abi.r11 = self.word(abi.r31, 56);
            abi.r3 = self.word(abi.r31, 48);
            if abi.compare(abi.r3, abi.r11).is_gt() {
                abi.r3 = abi.r31;
                self.call(abi, Service::SynchronizeDevice, 0x82BA7FB8)?;
            }
            self.put(abi.r31, 48, abi.r3);
        }
        Some(())
    }

    unsafe fn publish_frame_measurements(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r28 = DRIVER_STATE;
        abi.r11 = self.word(abi.r28, FRAME_OPTIONS) & 1;
        if !abi.condition(abi.r11).is_eq() {
            abi.r11 = self.word(abi.r31, 21576);
            self.call(abi, Service::DisableFloatFlush, 0)?;
            abi.r10 = SINE_PARAMETERS;
            abi.r3 = 131072;
            self.memory.store_wide(self.stack as u32, 80, abi.r11);
            let ticks = single(abi.r11 as f64);
            let factor = self.load_float(SINE_PARAMETERS.wrapping_sub(17748), 0);
            let measured = single(ticks * self.load_float(abi.r31, 21592));
            abi.f12 = ticks.to_bits();
            abi.f13 = measured.to_bits();
            abi.f0 = factor.to_bits();
            abi.f1 = single(measured * factor).to_bits();
            self.call(abi, Service::PublishDisplayMeasurement, 0x82BA7F34)?;
        }
        abi.r11 = FRAME_OPTION_TABLE;
        abi.r29 = 17;
        abi.r30 = FRAME_OPTION_TABLE + 8;
        for _ in 0..17 {
            abi.r10 = self.word(abi.r28, FRAME_OPTIONS);
            abi.r11 = self.word(abi.r30 - 8, 0) & abi.r10;
            if !abi.condition(abi.r11).is_eq() {
                abi.r3 = abi.r31;
                abi.r4 = self.word(abi.r30, 0);
                self.call(abi, Service::ReadDisplayMeasurement, 0x82BA7F60)?;
                abi.r3 = self.word(abi.r30 - 4, 0);
                self.call(abi, Service::PublishDisplayMeasurement, 0x82BA7F68)?;
            }
            abi.carry = abi.r29 as u32 > 0;
            abi.r29 = abi.r29.wrapping_sub(1);
            abi.condition(abi.r29);
            abi.r30 += 12;
        }
        Some(())
    }

    pub(super) unsafe fn service_display_debug_message(&self, abi: &mut DisplayAbi) -> Option<()> {
        const DEBUG_TRANSFER_STATE: u64 = -2093613056_i64 as u64;
        abi.r5 = DRIVER_STATE + 24472;
        abi.r11 = u64::from(self.memory.byte(DRIVER_STATE as u32, 8085));
        if abi.condition(abi.r11).is_eq() {
            return Some(());
        }
        abi.r11 = u64::from(self.memory.byte(abi.r3 as u32, 23968) & 0x10);
        if !abi.condition(abi.r11).is_eq() {
            abi.r11 = DEBUG_TRANSFER_STATE + 987;
            abi.r10 = u64::from(self.memory.byte(abi.r11 as u32 - 1, 0));
            if !abi.condition(abi.r10).is_eq() {
                return self.call(abi, Service::WaitForDisplay, 0x82BA3390);
            }
            abi.r11 = u64::from(self.memory.byte(abi.r11 as u32, 0));
            if !abi.condition(abi.r11).is_eq() {
                return self.call(abi, Service::ReadDisplayDebugFallback, 0x82BA33A4);
            }
            return Some(());
        }
        self.call(abi, Service::QueryDisplayDebugStatus, 0x82BA32F8)?;
        abi.r6 = if abi.condition(abi.r3).is_eq() {
            (-2147483648_i64 as u64) | 16389
        } else {
            0
        };
        abi.r11 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r5 = SCALER_RATIOS - 17408;
        abi.r4 = SCALER_RATIOS - 17376;
        abi.r3 = self.stack + 80;
        self.call(abi, Service::FormatDisplayCommand, 0x82BA3328)?;
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, PRIMARY_HANDLER), 0);
        let default_handler = abi.compare(abi.r11, 0).is_eq();
        abi.r11 = self.word(
            if default_handler {
                self.word(DEVICE_GLOBALS, EVENT_HANDLER)
            } else {
                abi.r11
            },
            0,
        );
        if !abi.compare(abi.r11, 0).is_eq() {
            if default_handler {
                abi.r11 = self.word(abi.r11, 24);
            }
            abi.r4 = self.stack + 80;
            abi.r3 = 27;
            self.indirect(abi, abi.r11, 0x82BA3374)?;
        }
        Some(())
    }

    pub(super) unsafe fn read_display_measurement(&self, abi: &mut DisplayAbi) -> Option<()> {
        const SELECTOR_TABLE: u64 = 0x820a_03f8;
        const SELECTOR_BASE: u64 = -2101739520_i64 as u64 + 30532;
        const NO_MEASUREMENT: u64 = 0x7fff_ffff;
        let device = abi.r3;
        abi.r31 = abi.r4;
        abi.r11 = NO_MEASUREMENT;
        let selector = abi.r31 as u32;
        let known = !abi.compare(abi.r31, 18).is_gt();
        self.put(self.stack, 80, NO_MEASUREMENT);
        if known {
            abi.r0 = self.half(SELECTOR_TABLE, selector * 2);
            abi.r12 = SELECTOR_BASE + abi.r0;
            abi.ctr = abi.r12;
        }
        match selector {
            0 | 1 => {
                abi.r11 = self.word(device, 21576);
                if selector == 1 && abi.compare(abi.r11, 0).is_eq() {
                    self.missing_display_measurement(abi);
                } else {
                    let value = self.load_float(device, if selector == 0 { 21592 } else { 21588 });
                    let ticks = self.measurement_scratch(88, abi.r11);
                    abi.f0 = value.to_bits();
                    abi.f13 = single(ticks).to_bits();
                    abi.f1 = single(if selector == 0 {
                        single(ticks) * value
                    } else {
                        value / single(ticks)
                    })
                    .to_bits();
                }
            }
            2 | 17 => {
                abi.r11 = self.word(device, if selector == 2 { 16560 } else { 23348 });
                let count = self.measurement_scratch(88, abi.r11);
                abi.f0 = count.to_bits();
                abi.f1 = single(count).to_bits();
            }
            3..=5 => self.display_counter_ratio(abi, device, selector),
            6 => self.display_ring_ratio(abi, device)?,
            7 | 18 => self.display_elapsed_ratio(abi, selector)?,
            8..=10 => self.display_stage_ratio(abi, selector)?,
            11..=16 => self.display_stage_timing(abi, selector)?,
            _ => self.missing_display_measurement(abi),
        }
        Some(())
    }

    unsafe fn measurement_scratch(&self, offset: u32, value: u64) -> f64 {
        self.memory.store_wide(self.stack as u32, offset, value);
        (value as i64) as f64
    }

    unsafe fn missing_display_measurement(&self, abi: &mut DisplayAbi) {
        abi.f1 = self.load_float(self.stack, 80).to_bits();
    }

    unsafe fn display_counter_ratio(&self, abi: &mut DisplayAbi, device: u64, selector: u32) {
        let ticks = self.word(device, 21576);
        let (count, denominator) = match selector {
            3 => {
                abi.r11 = self.word(device, 21616);
                abi.r9 = ticks;
                (
                    self.measurement_scratch(88, abi.r11),
                    self.measurement_scratch(88, ticks),
                )
            }
            4 => {
                abi.r9 = self.word(device, 21620);
                abi.r11 = ticks;
                (
                    self.measurement_scratch(88, abi.r9),
                    self.measurement_scratch(80, ticks),
                )
            }
            _ => {
                abi.r9 = self.word(device, 21620);
                abi.r7 = ticks;
                abi.r8 = self.word(device, 21616);
                abi.r11 = u64::from(
                    (ticks as u32)
                        .wrapping_sub(abi.r9 as u32)
                        .wrapping_sub(abi.r8 as u32),
                );
                let denominator = self.measurement_scratch(88, ticks);
                (self.measurement_scratch(88, abi.r11), denominator)
            }
        };
        abi.f11 = single(count).to_bits();
        abi.r10 = if selector == 5 {
            MEASUREMENT_FLOATS
        } else {
            MEASUREMENT_FLOAT_PAGE
        };
        if selector != 5 {
            abi.r11 = MEASUREMENT_FLOATS;
        }
        self.clamp_display_ratio(abi, single(single(count) / single(denominator)));
    }

    unsafe fn display_ring_ratio(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        abi.r11 = self.word(device, 21624);
        abi.r8 = self.word(device, 10896);
        abi.r6 = ((abi.r11 + 1) & 7) + 16;
        abi.r7 = abi.r6 * 4;
        let current = ((abi.r11 & 7) + 16) * 4;
        let previous = ((abi.r11.wrapping_sub(1) & 7) + 16) * 4;
        let tick =
            |offset: u64| u64::from(self.memory.word(abi.r8 as u32, offset as u32).swap_bytes());
        abi.r31 = tick(abi.r7);
        abi.r30 = tick(previous);
        abi.r10 = tick(current);
        abi.r9 = current;
        abi.cr6 = abi.flags(abi.r31.cmp(&0));
        if abi.r31 == 0 {
            self.missing_display_measurement(abi);
            return Some(());
        }
        abi.r11 += 2;
        self.put(device, 21624, abi.r11);
        for tick in [abi.r10, abi.r30] {
            abi.cr6 = abi.flags(tick.cmp(&0));
            if tick == 0 {
                self.missing_display_measurement(abi);
                return Some(());
            }
        }
        abi.r11 = 1 << 32;
        abi.cr6 = abi.flags(abi.r10.cmp(&abi.r30));
        if abi.r10 <= abi.r30 {
            abi.r10 += abi.r11;
        }
        abi.cr6 = abi.flags(abi.r31.cmp(&abi.r10));
        if abi.r31 <= abi.r10 {
            abi.r31 += abi.r11;
        }
        abi.r3 = abi.r31.wrapping_sub(abi.r10);
        self.call(abi, Service::ConvertDisplayTicks, 0x82BA7908)?;
        abi.r3 = abi.r31.wrapping_sub(abi.r30);
        self.finish_display_tick_ratio(abi)
    }

    unsafe fn display_elapsed_ratio(&self, abi: &mut DisplayAbi, selector: u32) -> Option<()> {
        self.call(abi, Service::AdvanceDisplayFramePacket, 0x82BA7924)?;
        if abi.condition(abi.r3).is_eq() {
            self.missing_display_measurement(abi);
            return Some(());
        }
        let time = |offset: i32| self.memory.wide(MEASUREMENT_STAGE as u32, offset as u32);
        abi.r7 = MEASUREMENT_STAGE;
        abi.r10 = 0;
        self.put(self.stack, 88, 0);
        abi.compare_signed(abi.r31, 7);
        abi.r9 = self.word(MEASUREMENT_STAGE, 0);
        abi.r11 = time(40);
        abi.r10 = time(-552);
        abi.r8 = time(48);
        abi.r7 = time(-544);
        abi.r31 = abi.r10.wrapping_sub(abi.r11);
        self.put(self.stack, 92, abi.r9);
        abi.r3 = abi.r7.wrapping_sub(abi.r8);
        if selector == 7 {
            abi.r11 = abi.r9;
            abi.r3 = abi.r3.wrapping_sub(abi.r11);
        }
        abi.cr6 = abi.flags(abi.r3.cmp(&0));
        if abi.r3 == 0 {
            self.missing_display_measurement(abi);
            return Some(());
        }
        self.call(abi, Service::ConvertDisplayTicks, 0x82BA7978)?;
        abi.r3 = abi.r31;
        abi.f31 = abi.f1;
        self.call(abi, Service::ConvertDisplayTicks, 0x82BA7984)?;
        let ratio = single(f64::from_bits(abi.f31) / f64::from_bits(abi.f1));
        abi.f11 = ratio.to_bits();
        abi.r11 = MEASUREMENT_FLOAT_PAGE;
        abi.r10 = MEASUREMENT_FLOATS;
        let one = self.load_float(MEASUREMENT_FLOATS, 0);
        self.clamp_display_ratio(abi, single(one - ratio));
        Some(())
    }

    unsafe fn display_stage_ratio(&self, abi: &mut DisplayAbi, selector: u32) -> Option<()> {
        let resume = [0x82BA79AC, 0x82BA7A0C, 0x82BA7A6C][(selector - 8) as usize];
        self.call(abi, Service::AdvanceDisplayFramePacket, resume)?;
        if abi.condition(abi.r3).is_eq() {
            self.missing_display_measurement(abi);
            return Some(());
        }
        let time = |offset: i32| self.memory.wide(MEASUREMENT_STAGE as u32, offset as u32);
        if selector == 9 {
            abi.r31 = MEASUREMENT_STAGE;
            abi.r11 = time(160);
            abi.r10 = time(-432);
            abi.r3 = abi.r10.wrapping_sub(abi.r11);
            abi.cr6 = abi.flags(abi.r3.cmp(&0));
            if abi.r3 == 0 {
                self.missing_display_measurement(abi);
                return Some(());
            }
            self.call(abi, Service::ConvertDisplayTicks, 0x82BA7A34)?;
            abi.r11 = time(168);
            abi.r10 = time(-424);
            abi.f31 = abi.f1;
            abi.r3 = abi.r10.wrapping_sub(abi.r11);
            self.call(abi, Service::ConvertDisplayTicks, 0x82BA7A48)?;
            abi.r11 = time(176);
            abi.r10 = time(-416);
            abi.f30 = (f64::from_bits(abi.f31) - f64::from_bits(abi.f1)).to_bits();
            abi.r3 = abi.r10.wrapping_sub(abi.r11);
            self.call(abi, Service::ConvertDisplayTicks, 0x82BA7A5C)?;
            let ratio =
                (f64::from_bits(abi.f30) - f64::from_bits(abi.f1)) / f64::from_bits(abi.f31);
            self.finish_display_ratio(abi, ratio);
            return Some(());
        }
        abi.r11 = MEASUREMENT_STAGE;
        abi.r10 = time(160);
        abi.r9 = time(-432);
        abi.r31 = abi.r9.wrapping_sub(abi.r10);
        abi.cr6 = abi.flags(abi.r31.cmp(&0));
        if abi.r31 == 0 {
            self.missing_display_measurement(abi);
            return Some(());
        }
        let offset = if selector == 8 { 168 } else { 176 };
        abi.r10 = time(offset);
        abi.r11 = time(offset - 592);
        abi.r3 = abi.r11.wrapping_sub(abi.r10);
        self.call(abi, Service::ConvertDisplayTicks, 0x82BA79E0)?;
        abi.r3 = abi.r31;
        self.finish_display_tick_ratio(abi)
    }

    unsafe fn finish_display_tick_ratio(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.f31 = abi.f1;
        self.call(abi, Service::ConvertDisplayTicks, 0x82BA79EC)?;
        let ratio = f64::from_bits(abi.f31) / f64::from_bits(abi.f1);
        self.finish_display_ratio(abi, ratio);
        Some(())
    }

    unsafe fn finish_display_ratio(&self, abi: &mut DisplayAbi, ratio: f64) {
        abi.r11 = MEASUREMENT_FLOATS;
        self.clamp_display_ratio(abi, single(ratio));
    }

    unsafe fn clamp_display_ratio(&self, abi: &mut DisplayAbi, ratio: f64) {
        let minimum = self.load_float(MEASUREMENT_FLOATS, (-12i32) as u32);
        let maximum = self.load_float(MEASUREMENT_FLOATS, 10656);
        let percentage = single(ratio * maximum);
        abi.f12 = minimum.to_bits();
        abi.f13 = percentage.to_bits();
        abi.f0 = if abi.compare_float(percentage, minimum) == Some(Ordering::Less) {
            minimum
        } else if abi.compare_float(percentage, maximum) == Some(Ordering::Greater) {
            maximum
        } else {
            percentage
        }
        .to_bits();
        abi.f1 = abi.f0;
    }

    unsafe fn display_stage_timing(&self, abi: &mut DisplayAbi, selector: u32) -> Option<()> {
        let resume = [
            0x82BA7AA0, 0x82BA7AE4, 0x82BA7B10, 0x82BA7B38, 0x82BA7B60, 0x82BA7B94,
        ];
        self.call(
            abi,
            Service::AdvanceDisplayFramePacket,
            resume[(selector - 11) as usize],
        )?;
        if abi.condition(abi.r3).is_eq() {
            self.missing_display_measurement(abi);
            return Some(());
        }
        let time = |offset: i32| self.memory.wide(MEASUREMENT_STAGE as u32, offset as u32);
        match selector {
            11 => {
                abi.r11 = time(480);
                abi.r10 = time(-112);
                abi.r9 = time(472);
                abi.r7 = abi.r10.wrapping_sub(abi.r11);
                abi.r11 = time(40);
                abi.r10 = time(-552);
                abi.r8 = time(-120);
                abi.r9 = abi.r7.wrapping_sub(abi.r9);
                abi.r3 = abi.r9.wrapping_add(abi.r8);
                abi.r4 = abi.r10.wrapping_sub(abi.r11);
            }
            12..=14 => {
                let offset = [488, 272, 128][(selector - 12) as usize];
                abi.r11 = time(40);
                abi.r10 = time(-552);
                abi.r9 = time(offset);
                abi.r8 = time(offset - 592);
                abi.r3 = abi.r8.wrapping_sub(abi.r9);
                abi.r4 = abi.r10.wrapping_sub(abi.r11);
            }
            _ => {
                let offset = if selector == 15 { 496 } else { 504 };
                abi.r11 = time(offset);
                abi.r10 = time(offset - 592);
                abi.r9 = time(40);
                abi.r11 = abi.r10.wrapping_sub(abi.r11);
                abi.r8 = time(-552);
                abi.r3 = abi.r11 << 1;
                abi.r4 = abi.r8.wrapping_sub(abi.r9);
            }
        }
        self.call(abi, Service::ScaleDisplayTiming, 0x82BA7ADC)
    }

    pub(super) unsafe fn refresh_display_packet_status(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r9 = device;
        self.initialize_display_packet_metrics(abi)?;
        abi.r3 = abi.r9;
        self.call(abi, Service::AdvanceDisplayFramePacket, 0x82BA73CC)?;
        if abi.condition(abi.r3).is_eq() {
            abi.r10 = self.word(self.stack, 136) | 0xffff_0000;
            abi.r11 = u64::MAX;
            self.put(self.stack, 136, abi.r10);
            for offset in [140, 144, 148, 152] {
                self.put(self.stack, offset, u64::MAX);
            }
        } else {
            self.append_display_packet_stage_metrics(abi)?;
        }
        self.put(self.stack, 156, abi.r11);
        abi.r3 = 1144193024 | 25703;
        abi.r5 = 64;
        abi.r4 = self.stack + 96;
        self.call(abi, Service::PublishDisplayPacketMetrics, 0x82BA76DC)
    }

    unsafe fn initialize_display_packet_metrics(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r9;
        let time = (self.word(device, 21584) << 32) | self.word(device, 21580);
        abi.r8 = 8;
        abi.ctr = 0;
        for offset in (96..160).step_by(8) {
            self.memory.store_wide(self.stack as u32, offset, 0);
        }
        abi.carry = (time as i64) < 0 && (time as u32) != 0;
        abi.r7 = ((time as i64) >> 32) as u64;
        abi.r5 = time;
        abi.r11 = self.word(device, 21624);
        abi.r6 = 65535;
        abi.r4 = self.word(device, 21576);
        abi.r3 = self.word(device, 16560);
        abi.r31 = self.word(device, 21616);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        abi.f0 = self.load_float(device, 21592).to_bits();
        abi.r30 = self.word(device, 21620);
        abi.r29 = self.word(device, 23348);
        abi.f13 = self.load_float(device, 21588).to_bits();
        abi.r27 = ((abi.r11 & 7) + 16) * 4;
        abi.r28 = self.word(device, 10896);
        for (offset, value) in [
            (100, abi.r7),
            (112, u64::from((f64::from_bits(abi.f0) as f32).to_bits())),
            (136, abi.r6),
            (116, u64::from((f64::from_bits(abi.f13) as f32).to_bits())),
            (108, abi.r4),
            (120, abi.r3),
            (124, abi.r31),
            (128, abi.r30),
            (104, abi.r5),
            (132, abi.r29),
        ] {
            self.put(self.stack, offset, value);
        }
        let next = ((abi.r11.wrapping_add(1) & 7) + 16) * 4;
        let previous = ((abi.r11.wrapping_sub(1) & 7) + 16) * 4;
        let read_timestamp =
            |index| u64::from(self.memory.word(abi.r28 as u32, index).swap_bytes());
        abi.r8 = read_timestamp(abi.r27 as u32);
        abi.r10 = read_timestamp(next as u32);
        abi.r5 = read_timestamp(previous as u32);
        abi.r7 = abi.r5;
        abi.cr6 = abi.flags(abi.r10.cmp(&0));
        if abi.r10 == 0 {
            return Some(());
        }
        abi.r11 += 2;
        self.put(device, 21624, abi.r11);
        abi.cr6 = abi.flags(abi.r8.cmp(&0));
        if abi.r8 == 0 {
            return Some(());
        }
        abi.cr6 = abi.flags(abi.r7.cmp(&0));
        if abi.r7 == 0 {
            return Some(());
        }
        abi.r11 = 1 << 32;
        abi.cr6 = abi.flags(abi.r8.cmp(&abi.r7));
        if abi.r8 <= abi.r7 {
            abi.r8 += abi.r11;
        }
        abi.cr6 = abi.flags(abi.r10.cmp(&abi.r8));
        if abi.r10 <= abi.r8 {
            abi.r10 += abi.r11;
        }
        abi.r4 = abi.r10 - abi.r7;
        abi.r3 = abi.r10 - abi.r8;
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA73BC)?;
        abi.r3 = (abi.r3 & !0xffff_0000) | (abi.r6 & 0xffff_0000);
        self.put(self.stack, 136, abi.r3);
        Some(())
    }

    unsafe fn append_display_packet_stage_metrics(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r9 = DRIVER_STATE + 25304;
        abi.r10 = 0;
        self.put(self.stack, 80, 0);
        abi.r11 = self.word(abi.r9, 0);
        abi.r10 = self.memory.wide(abi.r9 as u32, 40);
        abi.r8 = self.memory.wide(abi.r9 as u32, (-552i32) as u32);
        abi.r7 = self.memory.wide(abi.r9 as u32, 48);
        abi.r6 = self.memory.wide(abi.r9 as u32, (-544i32) as u32);
        abi.r8 = abi.r8.wrapping_sub(abi.r10);
        self.put(self.stack, 84, abi.r11);
        abi.r7 = abi.r6.wrapping_sub(abi.r7);
        abi.r11 = self.memory.wide(self.stack as u32, 80);
        abi.r4 = abi.r8;
        abi.r3 = abi.r7.wrapping_sub(abi.r11);
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA7414)?;
        abi.r11 = self.display_metric_pair(self.word(self.stack, 136), abi.r3);
        abi.r3 = abi.r7;
        self.put(self.stack, 136, abi.r11);
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA7428)?;

        abi.r11 = self.memory.wide(abi.r9 as u32, 160);
        abi.r10 = self.memory.wide(abi.r9 as u32, (-432i32) as u32);
        abi.r30 = abi.r3;
        abi.r7 = self.memory.wide(abi.r9 as u32, 168);
        abi.r6 = self.memory.wide(abi.r9 as u32, (-424i32) as u32);
        abi.r29 = abi.r10.wrapping_sub(abi.r11);
        abi.r4 = abi.r29;
        abi.r3 = abi.r6.wrapping_sub(abi.r7);
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA744C)?;
        abi.r5 = self.memory.wide(abi.r9 as u32, (-416i32) as u32);
        abi.r31 = self.memory.wide(abi.r9 as u32, 176);
        abi.r30 = self.display_metric_pair(abi.r30, abi.r3);
        abi.r11 = abi.r29.wrapping_sub(abi.r5);
        self.put(self.stack, 140, abi.r30);
        abi.r11 = abi.r11.wrapping_sub(abi.r6).wrapping_add(abi.r31);
        abi.r3 = abi.r11.wrapping_add(abi.r7);
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA7470)?;
        abi.r6 = abi.r3;
        abi.r3 = abi.r5.wrapping_sub(abi.r31);
        self.call(abi, Service::ComputeDisplayFixedFraction, 0x82BA747C)?;

        abi.r11 = self.memory.wide(abi.r9 as u32, 480);
        abi.r10 = self.memory.wide(abi.r9 as u32, (-112i32) as u32);
        abi.r6 = self.display_metric_pair(abi.r6, abi.r3);
        abi.r7 = self.memory.wide(abi.r9 as u32, 472);
        abi.r10 = abi.r10.wrapping_sub(abi.r11);
        abi.r11 = self.memory.wide(abi.r9 as u32, (-120i32) as u32);
        self.put(self.stack, 144, abi.r6);
        abi.r11 = abi.r10.wrapping_sub(abi.r7).wrapping_add(abi.r11);
        abi.r3 = 0;
        abi.r4 = 65535;
        abi.r5 = 43689;
        self.scale_display_metric_low(abi)?;
        self.append_display_metric_pair(abi, 148, -104, 488)?;
        abi.r7 = self.memory.wide(abi.r9 as u32, 272);
        abi.r6 = self.memory.wide(abi.r9 as u32, (-320i32) as u32);
        abi.r10 = abi.r6.wrapping_sub(abi.r7);
        abi.r11 = abi.r10;
        self.scale_display_metric_low(abi)?;
        self.append_display_metric_pair(abi, 152, -464, 128)?;

        abi.r7 = self.memory.wide(abi.r9 as u32, 496);
        abi.r6 = self.memory.wide(abi.r9 as u32, (-96i32) as u32);
        abi.r10 = abi.r6.wrapping_sub(abi.r7);
        abi.r11 = abi.r10 << 1;
        self.scale_display_metric_low(abi)?;

        abi.r10 = self.memory.wide(abi.r9 as u32, 504);
        abi.r9 = self.memory.wide(abi.r9 as u32, (-88i32) as u32);
        abi.r7 = self.word(self.stack, 156);
        abi.r10 = abi.r9.wrapping_sub(abi.r10) << 1;
        abi.r11 = (abi.r7 & 0xffff_0000) | (abi.r11 & !0xffff_0000);
        self.scale_display_metric_high(abi, true)?;
        abi.r11 = self.display_metric_pair(abi.r11, abi.r10);
        Some(())
    }

    fn display_metric_pair(&self, left: u64, right: u64) -> u64 {
        (left & !0xffff_0000) | ((right & 0xffff) << 16)
    }

    unsafe fn scale_display_metric_low(&self, abi: &mut DisplayAbi) -> Option<()> {
        let value = abi.r11;
        abi.cr6 = abi.flags((value as i64).cmp(&0));
        abi.r11 = if (value as i64) < 0 {
            0
        } else {
            abi.cr6 = abi.flags((abi.r8 as i64).cmp(&0));
            if abi.r8 == 0 {
                abi.r4
            } else {
                let scaled = value.wrapping_mul(abi.r5);
                let quotient = (scaled as i64).checked_div(abi.r8 as i64).unwrap_or(0);
                abi.r7 = scaled.rotate_left(1).wrapping_sub(1);
                abi.r10 = abi.r8 & !abi.r7;
                if abi.r10 == u64::MAX {
                    self.call(abi, Service::Trap, 0)?;
                }
                u64::from(quotient as u32)
            }
        };
        Some(())
    }

    unsafe fn scale_display_metric_high(&self, abi: &mut DisplayAbi, last: bool) -> Option<()> {
        let value = abi.r10;
        abi.cr6 = abi.flags((value as i64).cmp(&0));
        if (value as i64) < 0 {
            abi.r10 = 0;
        } else {
            abi.cr6 = abi.flags((abi.r8 as i64).cmp(&0));
            if abi.r8 == 0 {
                abi.r10 = abi.r4;
            } else {
                let scaled = value.wrapping_mul(abi.r5);
                let quotient = (scaled as i64).checked_div(abi.r8 as i64).unwrap_or(0);
                let bias = scaled.rotate_left(1).wrapping_sub(1);
                let remainder = abi.r8 & !bias;
                abi.r10 = u64::from(quotient as u32);
                if last {
                    abi.r7 = bias;
                    abi.r9 = remainder;
                } else {
                    abi.r6 = bias;
                    abi.r7 = remainder;
                }
                if remainder == u64::MAX {
                    self.call(abi, Service::Trap, 0)?;
                }
            }
        }
        Some(())
    }

    unsafe fn append_display_metric_pair(
        &self,
        abi: &mut DisplayAbi,
        offset: u32,
        before: i32,
        after: u32,
    ) -> Option<()> {
        let start = self.memory.wide(abi.r9 as u32, before as u32);
        abi.r10 = self.memory.wide(abi.r9 as u32, after);
        abi.r7 = start;
        abi.r6 = self.word(self.stack, offset);
        abi.r10 = start.wrapping_sub(abi.r10);
        abi.r11 = (abi.r6 & 0xffff_0000) | (abi.r11 & !0xffff_0000);
        self.scale_display_metric_high(abi, false)?;
        abi.r11 = self.display_metric_pair(abi.r11, abi.r10);
        self.put(self.stack, offset, abi.r11);
        Some(())
    }

    pub(super) unsafe fn advance_display_frame_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r30 = abi.r3;
        abi.r11 = self.word(abi.r30, 21660);
        abi.r10 = self.word(abi.r30, 16560);
        if abi.compare(abi.r10, abi.r11).is_eq() {
            abi.r3 = 1;
            return Some(());
        }
        self.call(abi, Service::ProcessType, 0x82BA7074)?;
        abi.r3 = if abi.compare_signed(abi.r3, 2).is_eq() {
            0
        } else {
            abi.r11 = self.word(abi.r30, 21648);
            if abi.compare(abi.r11, 2).is_eq() {
                u64::from(self.apply_pending_frame_packet(abi)?)
            } else {
                if abi.compare(abi.r11, 0).is_eq() {
                    abi.r11 = 1;
                    self.put(abi.r30, 21648, 1);
                }
                0
            }
        };
        Some(())
    }

    unsafe fn apply_pending_frame_packet(&self, abi: &mut DisplayAbi) -> Option<bool> {
        abi.r10 = self.word(abi.r30, 21656);
        abi.r11 = self.word(abi.r30, 21652);
        if abi.compare(abi.r11, abi.r10).is_eq() {
            return Some(false);
        }
        abi.r10 = (abi.r11 as u32).wrapping_shl(4) as u64;
        abi.r11 = abi.r10 + self.word(abi.r30, 21640);
        abi.r3 = self.word(abi.r11, 12);
        if !abi.compare(abi.r3, 0).is_eq() {
            self.call(abi, Service::ReadFramePacketFence, 0x82BA70D0)?;
            if !abi.condition(abi.r3).is_eq() {
                return Some(false);
            }
        }
        self.copy_frame_packet(abi)?;

        abi.r11 = self.word(abi.r30, 21652);
        abi.r10 = self.word(abi.r30, 21644);
        abi.r9 = (abi.r11 as u32).wrapping_shl(3) as u64;
        let wrap = abi.compare(abi.r11, 3).is_eq();
        abi.r10 += abi.r9;
        abi.r9 = self.word(abi.r10, 4);
        abi.r10 = abi.r9.wrapping_sub(self.word(abi.r10, 0));
        self.put(abi.r31, 0, abi.r10);
        abi.r11 = if wrap { 0 } else { abi.r11 + 1 };
        abi.r10 = self.word(abi.r30, 16560);
        self.put(abi.r30, 21652, abi.r11);
        self.put(abi.r30, 21660, abi.r10);
        Some(true)
    }

    unsafe fn copy_frame_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = DRIVER_STATE;
        abi.r31 = DRIVER_STATE + 25304;
        abi.r3 = abi.r31 + 40;
        abi.r4 = abi.r31 - 552;
        abi.r5 = 480;
        self.call(abi, Service::CopyMemory, 0x82BA70F0)?;
        abi.r11 = self.word(abi.r31, 0);
        self.put(abi.r31 - 556, 0, abi.r11);
        abi.r10 = self.word(abi.r30, 21640);
        abi.r11 = (self.word(abi.r30, 21652) as u32).wrapping_shl(4) as u64;
        abi.r29 = abi.r11 + abi.r10;
        abi.r28 = self.word(abi.r29, 12);
        if !abi.compare(abi.r28, 0).is_eq() {
            self.call(abi, Service::ProcessType, 0x82BA7118)?;
            let system = abi.compare_signed(abi.r3, 2).is_eq();
            abi.r11 = self.word(
                DEVICE_GLOBALS,
                if system { SYSTEM_DEVICE } else { TITLE_DEVICE },
            );
            abi.r3 = self.word(abi.r11, 0);
            if !abi.compare(abi.r28, 0).is_eq() {
                abi.r6 = 0;
                abi.r5 = 6;
                abi.r4 = abi.r28;
                self.call(abi, Service::WaitFramePacketFence, 0x82BA7150)?;
            }
        }
        abi.r29 = self.word(abi.r29, 4);
        abi.r3 = abi.r31 - 552;
        abi.r5 = 480;
        abi.r4 = abi.r29;
        self.call(abi, Service::CopyMemory, 0x82BA7164)?;
        abi.r4 = abi.r29 + 480;
        abi.r5 = 0;
        abi.r3 = abi.r29;
        self.call(abi, Service::FlushDisplayPacketMemory, 0x82BA7174)
    }

    pub(super) unsafe fn configure_display_frame_mode(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r25 = self.word(self.stack, 276);
        abi.r30 = abi.r6;
        abi.r29 = abi.r7;
        abi.r28 = abi.r8;
        abi.r27 = abi.r9;
        abi.r26 = abi.r10;
        abi.r24 = abi.r5;
        for (offset, value) in [
            (21680, abi.r29),
            (21684, abi.r28),
            (21688, abi.r27),
            (21692, abi.r30),
            (21696, abi.r26),
            (21700, abi.r25),
        ] {
            self.put(abi.r31, offset, value);
        }
        abi.r11 = abi.r4 & 8;
        if !abi.condition(abi.r11).is_eq() {
            abi.r3 = abi.r31 + 21704;
            self.call(abi, Service::ReadVideoMode, 0x82BA6F5C)?;
        }
        abi.r11 = self.word(abi.r31, 21536) & 0x4000_0000;
        if abi.condition(abi.r11).is_eq() {
            return Some(());
        }
        let mut query_mode = !abi.compare(abi.r24, 0).is_eq();
        if !query_mode {
            abi.r11 = u64::from(self.memory.byte(abi.r31 as u32, 10941) & 2);
            query_mode = !abi.condition(abi.r11).is_eq();
        }
        if query_mode {
            self.query_display_mode_packet(abi)?;
        } else {
            abi.r9 = abi.r25;
            abi.r8 = abi.r26;
            abi.r7 = abi.r27;
            abi.r6 = abi.r28;
            abi.r5 = abi.r29;
            abi.r4 = abi.r30;
            abi.r3 = abi.r31;
            self.call(abi, Service::SetDisplayFrameMode, 0x82BA6F9C)?;
            abi.r30 = abi.r3;
        }
        abi.r11 = self.word(abi.r31, 56);
        abi.r4 = self.word(abi.r31, 48);
        if abi.compare(abi.r4, abi.r11).is_gt() {
            abi.r3 = abi.r31;
            self.call(abi, Service::SynchronizeDevice, 0x82BA700C)?;
            abi.r4 = abi.r3;
        }
        abi.r11 = DRIVER_DATA;
        abi.r7 = abi.r30;
        abi.r6 = DRIVER_DATA + 26496;
        abi.r5 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::WriteDisplayFrameMode, 0x82BA7028)?;
        self.put(abi.r31, 48, abi.r3);
        Some(())
    }

    unsafe fn query_display_mode_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r5 = 24;
        abi.r4 = 0;
        abi.r3 = self.stack + 84;
        self.call(abi, Service::FillMemory, 0x82BA6FB4)?;
        abi.r9 = DEVICE_GLOBALS;
        abi.r10 = if abi.r24 as u32 == 0 { 4 } else { 5 };
        self.put(self.stack, 80, abi.r10);
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 80;
            abi.r3 = 92;
            self.indirect(abi, abi.r11, 0x82BA6FF0)?;
        }
        abi.r30 = self.word(self.stack, 104);
        Some(())
    }
}
