//! Build the scaler packet for a display frame mode.

use super::scaler_coefficients::{single, SCALER_RATIOS, SINE_PARAMETERS};
use super::scaler_filter::round_filter;
use super::*;

const FRAME_MODE_PARAMETERS: u64 = SINE_PARAMETERS - 17912;
const FRAME_COMMAND_FLOATS: u64 = SINE_PARAMETERS - 27852;

fn guest_signed_divide(dividend: u64, divisor: u64) -> u64 {
    (dividend as i32)
        .checked_div(divisor as i32)
        .map_or(0, |quotient| u64::from(quotient as u32))
}

fn guest_float_to_word(value: f64) -> u64 {
    if value.is_nan() {
        0x8000_0000
    } else {
        (value as i32 as i64) as u64
    }
}

impl DisplayDevice {
    pub(super) unsafe fn finish_frame_mode_commands(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r21 = abi.r7;
        abi.r24 = abi.r8;
        abi.r27 = abi.r9;
        abi.r8 = self.stack + 128;
        abi.r7 = self.stack + 336;
        abi.r29 = 0;
        abi.r31 = abi.r3;
        abi.r23 = abi.r4;
        abi.r25 = abi.r5;
        abi.r22 = abi.r6;
        abi.r26 = abi.r10;
        abi.r11 = self.stack + 136;
        for (offset, value) in [
            (116, abi.r8),
            (108, abi.r7),
            (100, abi.r29),
            (92, abi.r29),
            (84, abi.r29),
            (124, abi.r11),
        ] {
            self.put(self.stack, offset, value);
        }
        abi.r10 = 2;
        abi.r9 = 134217728 | 74;
        abi.r8 = 0;
        abi.r7 = 1;
        abi.r6 = 1;
        abi.r5 = 4;
        abi.r4 = 2048;
        abi.r3 = 3;
        self.call(abi, Service::PrepareFrameModeSurface, 0x82BA5D6C)?;
        let address = self.word(abi.r25, 0);
        abi.r10 = (address & 0xffff_f000) | (self.word(self.stack, 368) & 0xfff);
        abi.r9 = self.word(self.stack, 384);
        abi.r6 = 16;
        abi.r5 = 112;
        abi.r11 = abi.r9 & 0xfff;
        self.put(self.stack, 368, abi.r10);
        abi.r4 = 0;
        self.put(self.stack, 384, abi.r11);
        abi.r3 = abi.r31;
        self.call(abi, Service::SetFrameModeCommandState, 0x82BA5D9C)?;
        abi.r6 = 0;
        abi.r5 = self.stack + 336;
        abi.r4 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::BindFrameModeSurface, 0x82BA5DB0)?;
        self.append_frame_mode_templates(abi)?;
        self.append_frame_mode_geometry(abi)?;
        self.append_frame_mode_tiles(abi)?;
        abi.r6 = 0;
        abi.r5 = self.stack + 336;
        abi.r4 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::RestoreFrameModeSurface, 0x82BA6228)?;
        abi.r6 = 64;
        abi.r5 = 64;
        abi.r4 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::SetFrameModeCommandState, 0x82BA623C)
    }

    unsafe fn append_frame_mode_templates(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        self.frame_mode_cursor_in_r11(abi, 0x82BA5DC8)?;
        abi.r10 = -1073741824_i64 as u64 | 15104;
        abi.r9 = 768;
        abi.r4 = 312;
        self.push_mode_command(&mut abi.r11, abi.r10);
        abi.r3 = device;
        self.push_mode_command(&mut abi.r11, abi.r9);
        self.put(device, 48, abi.r11);
        self.call(abi, Service::ReserveVideoCommands, 0x82BA5DF0)?;
        let reserved = !abi.condition(abi.r3).is_eq();
        abi.r11 = SINE_PARAMETERS;
        abi.r30 = FRAME_COMMAND_FLOATS;
        if reserved {
            self.copy_frame_mode_template(abi, 309, -21908, 0x82BA5E38)?;
            abi.r10 = abi.r28 + 1236;
            abi.r11 = 1;
            self.put(device, 48, abi.r10);
        } else {
            abi.r11 = abi.r29;
        }
        abi.r11 &= 0xff;
        if !abi.condition(abi.r11).is_eq() {
            abi.r5 = abi.r30 - 22100;
            abi.r6 = 12;
            abi.r4 = 244;
            abi.r3 = device;
            self.call(abi, Service::AppendAlignedVideoData, 0x82BA5E60)?;
        }
        abi.r4 = 12;
        abi.r3 = device;
        self.call(abi, Service::ReserveVideoCommands, 0x82BA5E6C)?;
        if !abi.condition(abi.r3).is_eq() {
            self.copy_frame_mode_template(abi, 9, -24696, 0x82BA5EA4)?;
            abi.r11 = abi.r28 + 36;
            self.put(device, 48, abi.r11);
        }

        self.frame_mode_cursor_in_r11(abi, 0x82BA5EC4)?;
        abi.r10 = 65536 | 8576;
        abi.r9 = 385875968 | 16;
        self.push_mode_command(&mut abi.r11, abi.r10);
        abi.r10 = abi.r29;
        abi.r3 = device;
        self.push_mode_command(&mut abi.r11, abi.r9);
        self.push_mode_command(&mut abi.r11, abi.r10);
        self.put(device, 48, abi.r11);
        self.call(abi, Service::AppendDefaultVideoCommands, 0x82BA5EF4)?;
        abi.r5 = abi.r24 + 28;
        abi.r4 = 0;
        abi.r3 = device;
        self.call(abi, Service::AppendVideoDescriptor, 0x82BA5F04)
    }

    unsafe fn copy_frame_mode_template(
        &self,
        abi: &mut DisplayAbi,
        words: u64,
        source: i32,
        resume: u32,
    ) -> Option<()> {
        let large = words != 9;
        abi.r11 = (if large {
            -1053425664_i64
        } else {
            -1073086464_i64
        }) as u64
            | 11008;
        abi.r10 = if large { abi.r29 } else { 1 };
        abi.r9 = words;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r4 = abi.r30.wrapping_add(source as i64 as u64);
        abi.r5 = words * 4;
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r28 = abi.r3;
        self.push_mode_command(&mut abi.r28, abi.r9);
        abi.r3 = abi.r28 + 4;
        self.call(abi, Service::CopyMemory, resume)
    }

    pub(super) unsafe fn frame_mode_cursor_in_r11(
        &self,
        abi: &mut DisplayAbi,
        resume: u32,
    ) -> Option<()> {
        abi.r11 = self.word(abi.r31, 48);
        abi.r10 = self.word(abi.r31, 56);
        if abi.compare(abi.r11, abi.r10).is_gt() {
            abi.r3 = abi.r31;
            self.call(abi, Service::SynchronizeDevice, resume)?;
            abi.r11 = abi.r3;
        }
        Some(())
    }

    pub(super) unsafe fn frame_mode_cursor_in_r3(
        &self,
        abi: &mut DisplayAbi,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = self.word(abi.r31, 48);
        abi.r11 = self.word(abi.r31, 56);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = abi.r31;
            self.call(abi, Service::SynchronizeDevice, resume)?;
        }
        Some(())
    }

    pub(super) unsafe fn push_mode_command(&self, cursor: &mut u64, word: u64) {
        let next = (*cursor as u32).wrapping_add(4);
        self.put(u64::from(next), 0, word);
        *cursor = (*cursor & !u64::from(u32::MAX)) | u64::from(next);
    }

    unsafe fn append_frame_mode_geometry(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.frame_mode_cursor_in_r3(abi, 0x82BA5F1C)?;
        abi.r24 = self.word(self.stack, 636);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let samples = abi.r24 as f64;
        let steps = self.word(self.stack, 628);
        let x_step = self.load_float(steps, 0);
        let y_step = self.load_float(steps, 4);
        let x_units = self.load_float(abi.r27, 0);
        let y_units = self.load_float(abi.r27, 4);
        let shade = self.load_float(FRAME_COMMAND_FLOATS, 384);
        let bias = self.load_float(FRAME_COMMAND_FLOATS, 396);
        let scale = self.load_float(FRAME_COMMAND_FLOATS, 8600);
        let reciprocal = single(bias / single(samples));
        let x_scale = single(x_step * scale);
        let y_scale = single(y_step * scale);
        let x_position = single(single(x_units / x_step) - bias);
        let y_position = single(single(y_units / y_step) - bias);
        let x_texels = single(x_units / x_scale);
        let pixel_height = self.load_float(abi.r26, 0);
        let pixel_width = self.load_float(abi.r26, 4);
        let margin = self.load_float(FRAME_COMMAND_FLOATS, 9748);
        let zero = abi.r29;

        for word in [131072 | 20480, zero, zero, zero] {
            self.push_mode_command(&mut abi.r3, word);
        }
        self.put(abi.r31, 48, abi.r3);
        self.put(self.stack, 144, u64::from((shade as f32).to_bits()));
        for offset in [148, 152, 156] {
            self.put(self.stack, offset, zero);
        }
        for (offset, value) in [
            (160, shade),
            (164, shade),
            (168, shade),
            (172, shade),
            (176, pixel_height),
            (180, pixel_width),
            (184, self.load_float(FRAME_COMMAND_FLOATS, 452)),
            (188, self.load_float(DEVICE_GLOBALS, 3216)),
            (192, x_step),
            (196, y_step),
            (200, x_position),
            (204, y_position),
            (208, scale),
            (212, scale),
            (216, margin),
            (220, margin),
            (224, x_scale),
            (228, y_scale),
            (232, x_texels),
            (236, single(bias / x_texels)),
            (240, single(samples)),
            (244, reciprocal),
            (
                248,
                single(reciprocal * self.load_float(FRAME_COMMAND_FLOATS, 256)),
            ),
            (
                252,
                single(single(samples) * self.load_float(SCALER_RATIOS, 1076)),
            ),
            (256, self.load_float(DEVICE_GLOBALS, 2948)),
            (260, self.load_float(SCALER_RATIOS, 2460)),
            (264, self.load_float(SCALER_RATIOS, 2456)),
            (268, shade),
            (272, self.load_float(SCALER_RATIOS, 2460)),
            (276, self.load_float(SCALER_RATIOS, 2452)),
            (280, self.load_float(SCALER_RATIOS, 2448)),
            (284, self.load_float(FRAME_COMMAND_FLOATS, 0)),
            (288, self.load_float(SCALER_RATIOS, 2444)),
            (292, self.load_float(SCALER_RATIOS, 2440)),
            (296, self.load_float(SCALER_RATIOS, 2460)),
            (300, self.load_float(FRAME_COMMAND_FLOATS, 0)),
        ] {
            self.put(self.stack, offset, u64::from((value as f32).to_bits()));
        }
        abi.f0 = round_filter(single(y_position + bias));
        abi.f1 = y_position.to_bits();
        abi.f2 = single(y_position + bias).to_bits();
        abi.f3 = x_position.to_bits();
        abi.f4 = single(reciprocal * self.load_float(FRAME_COMMAND_FLOATS, 256)).to_bits();
        abi.f5 = single(single(samples) * self.load_float(SCALER_RATIOS, 1076)).to_bits();
        abi.f6 = self.load_float(SCALER_RATIOS, 2440).to_bits();
        abi.f7 = self.load_float(SCALER_RATIOS, 2444).to_bits();
        abi.f8 = self.load_float(SCALER_RATIOS, 2448).to_bits();
        abi.f9 = self.load_float(SCALER_RATIOS, 2452).to_bits();
        abi.f10 = self.load_float(SCALER_RATIOS, 2456).to_bits();
        abi.f11 = self.load_float(SCALER_RATIOS, 2460).to_bits();
        abi.f12 = self.load_float(FRAME_COMMAND_FLOATS, 0).to_bits();
        abi.f13 = round_filter(single(x_position + bias));
        abi.f26 = reciprocal.to_bits();
        abi.f27 = single(bias / x_texels).to_bits();
        abi.f28 = y_scale.to_bits();
        abi.f29 = pixel_width.to_bits();
        abi.f30 = pixel_height.to_bits();
        abi.f31 = single(samples).to_bits();
        self.memory.store_wide(self.stack as u32, 136, abi.f0);
        self.memory.store_wide(self.stack as u32, 128, abi.f13);
        for offset in (304..336).step_by(8) {
            self.memory.store_wide(self.stack as u32, offset, zero);
        }

        abi.r10 = u64::from(abi.f0 as u32);
        abi.r11 = u64::from(abi.f13 as u32);
        abi.r28 = (abi.r10 as i32 as i64 * abi.r11 as i32 as i64) as u64;
        abi.r27 = zero;
        abi.r9 = SCALER_RATIOS;
        abi.r8 = SCALER_RATIOS;
        abi.r7 = SCALER_RATIOS;
        abi.r6 = 8;
        abi.r5 = self.stack + 208;
        abi.r4 = 4;
        abi.r3 = abi.r31;
        self.call(abi, Service::AppendAlignedVideoData, 0x82BA60FC)
    }

    unsafe fn append_frame_mode_tiles(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = abi.r29;
        if abi.compare(abi.r22, 0).is_eq() {
            return Some(());
        }
        loop {
            abi.r10 = self.word(abi.r25, 0);
            abi.r26 = abi.r11.wrapping_add(1);
            let last = abi.compare(abi.r26, abi.r22).is_eq();
            abi.r11 = abi.r10.wrapping_add(abi.r23);
            abi.r9 = if last { abi.r21 } else { 16384 };
            abi.r9 = abi.r9.wrapping_sub(abi.r11);
            abi.r10 = abi.r9.wrapping_add(abi.r10);
            let tiles = (abi.r10.wrapping_add(255) as u32) >> 8;
            abi.r30 = u64::from(tiles) * 42;
            if abi.compare(abi.r28, abi.r30).is_lt() {
                abi.r30 = abi.r28;
            }
            abi.r7 = u64::from(abi.r27 as u32);
            abi.r8 = self.word(self.stack, 152);
            abi.r9 = u64::from((abi.r11 as u32) >> 20);
            self.memory.store_wide(self.stack as u32, 128, abi.r7);
            abi.r11 &= 0x1fff_fffc;
            abi.r6 = abi.r9 + 512;
            abi.r9 = u64::from((abi.r10 as u32) >> 1).wrapping_sub(1);
            abi.r10 = abi.r6 & 0x1000;
            abi.r11 += abi.r10;
            abi.r10 = abi.r8 & 49400;
            abi.condition(abi.r10);
            self.call(abi, Service::DisableFloatFlush, 0)?;
            abi.r11 = (abi.r11 >> 2) | 0x4000_0000;
            abi.r9 &= 0x7f_ffff;
            abi.r10 |= 1258291200 | 2561;
            self.put(self.stack, 144, abi.r11);
            abi.r8 = 1258291200;
            abi.r11 = abi.r9 | 1258291200;
            self.put(self.stack, 148, abi.r8);
            self.put(self.stack, 152, abi.r10);
            self.put(self.stack, 156, abi.r11);
            abi.r6 = 4;
            abi.r5 = self.stack + 144;
            abi.r4 = 0;
            abi.r3 = abi.r31;
            abi.f0 = single(abi.r7 as f64).to_bits();
            self.put(
                self.stack,
                160,
                u64::from((f64::from_bits(abi.f0) as f32).to_bits()),
            );
            self.call(abi, Service::AppendAlignedVideoData, 0x82BA61C0)?;
            self.frame_mode_cursor_in_r3(abi, 0x82BA61D8)?;
            abi.r11 = -1073741824_i64 as u64 | 13824;
            abi.r10 = (abi.r30 as i32 as i64 * abi.r24 as i32 as i64) as u64;
            self.push_mode_command(&mut abi.r3, abi.r11);
            abi.r28 = abi.r28.wrapping_sub(abi.r30);
            abi.r9 = u64::from((abi.r10 as u32) << 16) | 129;
            abi.r27 = abi.r30.wrapping_add(abi.r27);
            abi.r23 = abi.r29;
            abi.r11 = abi.r26;
            self.push_mode_command(&mut abi.r3, abi.r9);
            abi.r25 += 4;
            self.put(abi.r31, 48, abi.r3);
            if !abi.compare(abi.r26, abi.r22).is_lt() {
                return Some(());
            }
        }
    }

    pub(super) unsafe fn set_display_frame_mode(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r24 = abi.r3;
        abi.r31 = abi.r4;
        abi.r15 = abi.r5;
        abi.r17 = 0;
        abi.r5 = 24;
        abi.r4 = 0;
        self.put(self.stack, 160, abi.r17);
        abi.r3 = self.stack + 164;
        abi.r30 = abi.r6;
        abi.r28 = abi.r7;
        abi.r29 = abi.r8;
        abi.r16 = abi.r9;
        self.call(abi, Service::FillMemory, 0x82BA686C)?;
        self.prepare_frame_mode_surface(abi)?;
        self.prepare_frame_mode_dimensions(abi)?;
        self.allocate_frame_mode_packet(abi)?;
        abi.r3 = self.word(self.stack, 184);
        Some(())
    }

    unsafe fn prepare_frame_mode_surface(&self, abi: &mut DisplayAbi) -> Option<()> {
        for (offset, value) in [
            (100, abi.r17),
            (92, abi.r17),
            (116, self.stack + 136),
            (108, self.stack + 208),
            (124, self.stack + 144),
            (84, abi.r17),
        ] {
            self.put(self.stack, offset, value);
        }
        abi.r11 = self.stack + 144;
        abi.r10 = 2;
        abi.r9 = abi.r15;
        abi.r8 = 0;
        abi.r7 = 1;
        abi.r6 = 1;
        abi.r5 = abi.r28;
        abi.r4 = abi.r30;
        abi.r3 = 3;
        self.call(abi, Service::PrepareFrameModeSurface, 0x82BA68B4)?;
        abi.r8 = (self.word(self.stack, 248) & !0x60_0000) | 0x20_0000;
        let high_address = !abi.compare(abi.r31, 0x2000_0000).is_lt();
        abi.r9 = (self.word(self.stack, 236) & !0xfc00) | (9 << 11);
        self.put(self.stack, 248, abi.r8);
        self.put(self.stack, 236, abi.r9);
        abi.r10 = self.word(self.stack, 240);
        let page = abi.r31.wrapping_sub(if high_address {
            0x4100_0000
        } else {
            0x4000_0000
        });
        abi.r14 = (page & !0xfff) | (abi.r10 & 0xfff);
        abi.r11 = abi.r14 & 0x3f;
        self.put(self.stack, 240, abi.r14);
        if abi.compare(abi.r11, 7).is_eq() {
            abi.r14 = (abi.r14 & !0x3f) | 54;
            self.put(self.stack, 240, abi.r14);
        }
        abi.r3 = self.stack + 272;
        abi.r5 = 56;
        abi.r4 = abi.r29;
        self.call(abi, Service::CopyMemory, 0x82BA6920)
    }

    unsafe fn prepare_frame_mode_dimensions(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r24;
        abi.r19 = self.word(self.stack, 288);
        if abi.compare(abi.r19, 0).is_eq() {
            abi.r19 = self.word(device, 21704);
        }
        abi.r20 = self.word(self.stack, 292);
        if abi.compare(abi.r20, 0).is_eq() {
            abi.r20 = self.word(device, 21708);
        }
        abi.r23 = self.word(self.stack, 280);
        abi.r25 = self.word(self.stack, 272);
        if abi.compare_signed(abi.r23, abi.r25 as i32).is_eq() {
            abi.r25 = abi.r17;
            abi.r23 = abi.r30;
        }
        abi.r26 = self.word(self.stack, 284);
        abi.r27 = self.word(self.stack, 276);
        if abi.compare_signed(abi.r26, abi.r27 as i32).is_eq() {
            abi.r27 = abi.r17;
            abi.r26 = abi.r28;
        }

        let width = self.word(device, 21704);
        let height = self.word(device, 21708);
        abi.r10 = height;
        abi.r9 = height;
        abi.r8 = abi.r19;
        abi.r11 = SINE_PARAMETERS;
        abi.r18 = FRAME_MODE_PARAMETERS;
        // The guest uses one stack slot for each conversion in sequence.
        self.memory.store_wide(self.stack as u32, 128, abi.r19);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let coverage = self.load_float(-2093875200_i64 as u64, 2248);
        let limit = self.load_float(FRAME_MODE_PARAMETERS, (-9544i32) as u32);
        let horizontal = single(single(abi.r19 as f64) / single(width as f64));
        let vertical = single(single(abi.r20 as f64) / single(height as f64));
        let width_limit = single(coverage - horizontal);
        abi.f9 = single(abi.r20 as f64).to_bits();
        abi.f11 = vertical.to_bits();
        abi.f12 = coverage.to_bits();
        abi.f10 = if abi
            .compare_float(width_limit, limit)
            .is_some_and(|value| value.is_lt())
        {
            width_limit
        } else {
            limit
        }
        .to_bits();
        let height_limit = single(coverage - vertical);
        abi.f13 = height_limit.to_bits();
        abi.f31 = if abi
            .compare_float(height_limit, limit)
            .is_some_and(|value| value.is_lt())
        {
            height_limit
        } else {
            limit
        }
        .to_bits();
        abi.r31 = abi.r23.wrapping_sub(abi.r25);
        abi.r28 = abi.r26.wrapping_sub(abi.r27);
        abi.r11 = abi.r31 as i32 as i64 as u64;
        self.memory.store_wide(self.stack as u32, 128, abi.r11);
        abi.f0 = single(abi.r31 as i32 as f64).to_bits();
        abi.f1 = single(f64::from_bits(abi.f0) * f64::from_bits(abi.f10)).to_bits();
        self.call(abi, Service::RoundFrameModeCoverage, 0x82BA6A34)?;
        abi.r11 = abi.r28 as i32 as i64 as u64;
        abi.f0 = guest_float_to_word(single(f64::from_bits(abi.f1)));
        abi.f13 = (abi.r28 as i32 as f64).to_bits();
        self.memory.store_wide(self.stack as u32, 128, abi.f0);
        abi.r30 = u64::from(abi.f0 as u32);
        abi.f0 = single(f64::from_bits(abi.f13)).to_bits();
        abi.f1 = single(f64::from_bits(abi.f0) * f64::from_bits(abi.f31)).to_bits();
        self.call(abi, Service::RoundFrameModeCoverage, 0x82BA6A60)?;
        self.align_frame_mode_dimensions(abi)?;
        self.frame_mode_packet_size(abi, device)
    }

    unsafe fn align_frame_mode_dimensions(&self, abi: &mut DisplayAbi) -> Option<()> {
        let flags = self.word(abi.r24, 21540);
        let mask = if flags == 0 { 0 } else { u64::MAX };
        abi.carry = flags == 0;
        abi.r11 = (mask & 0xf) + 35;
        abi.r9 = mask & 9;
        abi.condition(abi.r9);
        abi.r10 = abi.r11.wrapping_add(abi.r30);
        abi.f0 = guest_float_to_word(single(f64::from_bits(abi.f1)));
        abi.r8 = abi.r9 + 19;
        self.memory.store_wide(self.stack as u32, 128, abi.f0);
        abi.r9 = abi.r10.wrapping_sub(1);
        abi.r7 = u64::from(abi.f0 as u32);
        abi.r10 = (guest_signed_divide(abi.r9, abi.r11).wrapping_add(3)) & 0xffff_fffc;
        abi.r9 = u64::from((abi.r9 as u32).rotate_left(1)).wrapping_sub(1);
        abi.r11 &= !abi.r9;
        if !abi.compare_signed(abi.r10, 24).is_gt() {
            abi.r10 = 24;
        }
        self.check_frame_mode_adjustment(abi, abi.r11)?;

        abi.r11 = abi.r8.wrapping_add(abi.r7);
        abi.r9 = abi.r11.wrapping_sub(1);
        abi.r11 = (guest_signed_divide(abi.r9, abi.r8).wrapping_add(3)) & 0xffff_fffc;
        abi.r9 = abi.r8 & !u64::from((abi.r9 as u32).rotate_left(1)).wrapping_sub(1);
        if !abi.compare_signed(abi.r11, 24).is_gt() {
            abi.r11 = 24;
        }
        self.check_frame_mode_adjustment(abi, abi.r9)?;

        abi.r6 = abi.r11.wrapping_add(abi.r7).wrapping_sub(1);
        abi.r7 = abi.r10.wrapping_add(abi.r30).wrapping_sub(1);
        abi.r8 = u64::from((abi.r6 as u32).rotate_left(1)).wrapping_sub(1);
        abi.r9 = u64::from((abi.r7 as u32).rotate_left(1)).wrapping_sub(1);
        abi.r22 = ((abi.r10 as i32) / 4) as i64 as u64;
        abi.r30 =
            (guest_signed_divide(abi.r7, abi.r10) as i32 as i64 * abi.r10 as i32 as i64) as u64;
        abi.r5 = ((abi.r11 as i32) >> 2) as i64 as u64;
        abi.r9 = abi.r10 & !abi.r9;
        abi.r7 = guest_signed_divide(abi.r6, abi.r11);
        abi.r8 = abi.r11 & !abi.r8;
        self.check_frame_mode_divisor(abi, abi.r10)?;
        self.check_frame_mode_divisor(abi, abi.r11)?;
        let quarter = (abi.r11 as i32) / 4;
        abi.carry = (quarter as u32) < abi.r5 as u32;
        abi.r21 = quarter as i64 as u64;
        self.check_frame_mode_adjustment(abi, abi.r9)?;
        self.check_frame_mode_adjustment(abi, abi.r8)?;
        abi.r29 = (abi.r7 as i32 as i64 * abi.r11 as i32 as i64) as u64;
        if abi.compare_signed(abi.r30, abi.r31 as i32).is_gt() {
            abi.r9 = u64::from((abi.r31 as u32).rotate_left(1));
            abi.r8 = guest_signed_divide(abi.r31, abi.r10);
            abi.r9 = abi.r9.wrapping_sub(1);
            self.check_frame_mode_divisor(abi, abi.r10)?;
            abi.r30 = (abi.r8 as i32 as i64 * abi.r10 as i32 as i64) as u64;
            abi.r10 &= !abi.r9;
            self.check_frame_mode_adjustment(abi, abi.r10)?;
        }
        if abi.compare_signed(abi.r29, abi.r28 as i32).is_gt() {
            abi.r10 = u64::from((abi.r28 as u32).rotate_left(1));
            abi.r9 = guest_signed_divide(abi.r28, abi.r11);
            abi.r10 = abi.r10.wrapping_sub(1);
            self.check_frame_mode_divisor(abi, abi.r11)?;
            abi.r29 = (abi.r9 as i32 as i64 * abi.r11 as i32 as i64) as u64;
            abi.r11 &= !abi.r10;
            self.check_frame_mode_adjustment(abi, abi.r11)?;
        }
        Some(())
    }

    unsafe fn check_frame_mode_divisor(&self, abi: &mut DisplayAbi, value: u64) -> Option<()> {
        if value as u32 == 0 {
            self.call(abi, Service::Trap, 0)?;
        }
        Some(())
    }

    unsafe fn check_frame_mode_adjustment(&self, abi: &mut DisplayAbi, value: u64) -> Option<()> {
        if value as u32 == u32::MAX {
            self.call(abi, Service::Trap, 0)?;
        }
        Some(())
    }

    unsafe fn frame_mode_packet_size(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        let width = self.word(device, 21704);
        let height = self.word(device, 21708);
        let scaled_width = (abi.r30 as i32 as i64 * abi.r19 as i32 as i64) as u32;
        let scaled_height = (abi.r29 as i32 as i64 * abi.r20 as i32 as i64) as u32;
        let adjusted_width = scaled_width.checked_div(abi.r31 as u32).unwrap_or_default();
        let adjusted_height = scaled_height
            .checked_div(abi.r28 as u32)
            .unwrap_or_default();
        self.memory.store_wide(self.stack as u32, 136, width);
        self.memory
            .store_wide(self.stack as u32, 128, u64::from(adjusted_width));
        let center_x = abi.r25.wrapping_add(abi.r23) as i32 / 2;
        abi.r9 = ((abi.r27.wrapping_add(abi.r26) as i32) >> 1) as i64 as u64;
        let center_y = abi.r27.wrapping_add(abi.r26) as i32 / 2;
        let x = (abi.r30 as i32) / 2;
        let y = (abi.r29 as i32) / 2;
        abi.r20 = (center_x as i64 as u64).wrapping_sub(x as i64 as u64);
        abi.r19 = (center_y as i64 as u64).wrapping_sub(y as i64 as u64);
        abi.r10 = y as i64 as u64;
        abi.r11 = center_y as i64 as u64;
        abi.r8 = self.word(device, 21716);
        abi.carry = (y as u32) < ((abi.r29 as i32) >> 1) as u32;
        self.check_frame_mode_divisor(abi, abi.r28)?;
        self.check_frame_mode_divisor(abi, abi.r31)?;
        let alternate = !abi.compare_signed(abi.r8, 0).is_eq();
        abi.f11 = single(f64::from(adjusted_width)).to_bits();
        abi.f12 = single(width as f64).to_bits();
        abi.f31 = single(single(f64::from(adjusted_height)) / single(height as f64)).to_bits();
        abi.f30 = single(f64::from_bits(abi.f11) / f64::from_bits(abi.f12)).to_bits();
        let x_scale = self.load_float(
            FRAME_MODE_PARAMETERS,
            (if alternate { -9488i32 } else { -1340 }) as u32,
        );
        let y_scale = self.load_float(
            FRAME_MODE_PARAMETERS,
            (if alternate { -9960i32 } else { 0 }) as u32,
        );
        abi.r8 = guest_signed_divide(abi.r30, abi.r22);
        abi.f13 = single(f64::from_bits(abi.f31) * y_scale).to_bits();
        abi.r7 = guest_signed_divide(abi.r29, abi.r21);
        abi.f0 = single(f64::from_bits(abi.f30) * x_scale).to_bits();
        abi.r6 = (abi.r7 as i32 as i64 * abi.r8 as i32 as i64) as u64;
        abi.f29 = single(f64::from_bits(abi.f0) / f64::from_bits(abi.f13)).to_bits();
        abi.r9 = u64::from(abi.r6 as u32 / 42) + 1024;
        abi.r5 = u64::from((abi.r30 as u32).rotate_left(1)).wrapping_sub(1);
        abi.r4 = u64::from((abi.r29 as u32).rotate_left(1)).wrapping_sub(1);
        abi.r11 = u64::from((abi.r9 as u32) << 2);
        abi.r10 = abi.r6.wrapping_mul(6);
        abi.r9 = abi.r22 & !abi.r5;
        abi.r6 = abi.r21 & !abi.r4;
        abi.r31 = abi.r11.wrapping_add(abi.r10);
        self.check_frame_mode_divisor(abi, abi.r22)?;
        self.check_frame_mode_divisor(abi, abi.r21)?;
        self.check_frame_mode_adjustment(abi, abi.r9)?;
        self.check_frame_mode_adjustment(abi, abi.r6)?;
        abi.r26 = u64::from((abi.r8 as u32) << 1);
        abi.r25 = u64::from((abi.r7 as u32) << 1);
        if !abi.compare(abi.r31, 16384).is_gt() {
            abi.r31 = 16384;
        }
        Some(())
    }

    unsafe fn allocate_frame_mode_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r8 = self.stack + 336;
        abi.r10 = 4096;
        for (offset, value) in [
            (160, abi.r17),
            (164, abi.r31),
            (176, abi.r8),
            (168, abi.r10),
        ] {
            self.put(self.stack, offset, value);
        }
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
        if abi.compare(abi.r11, 0).is_eq() {
            abi.r3 = abi.r17;
        } else {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 160;
            abi.r3 = 92;
            self.indirect(abi, abi.r11, 0x82BA6D08)?;
            abi.r8 = self.word(self.stack, 176);
        }
        if abi.compare(abi.r3, 0).is_eq() {
            return Some(());
        }
        self.fill_frame_mode_packet(abi)?;
        self.submit_frame_mode_packet(abi)
    }

    unsafe fn fill_frame_mode_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = self.word(self.stack, 172);
        let coefficients = !abi.compare(abi.r16, 0).is_eq();
        abi.r28 = self.word(self.stack, 180);
        abi.r27 = abi.r11;
        abi.r31 = abi.r8;
        abi.r9 = abi
            .r11
            .wrapping_add(self.word(self.stack, 164))
            .wrapping_sub(1)
            & 0x3fff;
        abi.r23 = abi.r9 + 1;
        abi.r10 = if coefficients {
            1 + u64::from(abi.r15 as u32 == 673710390)
        } else {
            abi.r17
        };
        abi.r9 = self.word(abi.r8, 0);
        abi.r8 = 1349058560;
        abi.compare(abi.r16, 0);
        abi.r11 = abi.r9.wrapping_add(abi.r11);
        abi.r9 = self.word(abi.r24, 21540);
        for (offset, value) in [
            (0, 1349058560 | 30806),
            (4, abi.r17),
            (8, abi.r9),
            (12, abi.r10),
            (16, abi.r26),
            (20, abi.r25),
            (24, u64::from((f64::from_bits(abi.f30) as f32).to_bits())),
            (28, u64::from((f64::from_bits(abi.f31) as f32).to_bits())),
            (32, u64::from((f64::from_bits(abi.f29) as f32).to_bits())),
        ] {
            self.put(abi.r11, offset, value);
        }
        if coefficients {
            abi.r3 = abi.r11 + 36;
            abi.r5 = 1536;
            abi.r4 = abi.r16;
            self.call(abi, Service::CopyMemory, 0x82BA6DB0)?;
        }
        Some(())
    }

    unsafe fn submit_frame_mode_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r4 = abi.r27.wrapping_add(4096);
        if !abi.compare(abi.r4, 16384).is_lt() {
            abi.r4 = abi.r17;
            abi.r31 += 4;
            abi.r28 = abi.r28.wrapping_sub(1);
        }
        let width = abi.r30 as i32 as f64;
        let height = abi.r29 as i32 as f64;
        let x = abi.r20 as i32 as f64;
        let y = abi.r19 as i32 as f64;
        let x_step = abi.r22 as i32 as f64;
        let y_step = abi.r21 as i32 as f64;
        self.memory
            .store_wide(self.stack as u32, 192, abi.r22 as i32 as i64 as u64);
        abi.f9 = x_step.to_bits();
        abi.f10 = height.to_bits();
        abi.f11 = y_step.to_bits();
        abi.f12 = single(x).to_bits();
        abi.f13 = single(y).to_bits();
        abi.f0 = single(y_step).to_bits();
        for (offset, value) in [
            (128, width),
            (132, height),
            (136, x_step),
            (140, y_step),
            (144, x),
            (148, y),
        ] {
            self.put(self.stack, offset, u64::from((value as f32).to_bits()));
        }
        abi.r11 = (abi.r29 as i32 as i64 * abi.r30 as i32 as i64) as u64;
        let area_class = if abi.compare_signed(abi.r11, 1376256 | 6144).is_gt() {
            2
        } else if abi.compare_signed(abi.r11, 458752 | 59648).is_gt() {
            1
        } else {
            abi.r17
        };
        let format = u64::from(abi.r14 & 0x3f == 54);
        let flag = u64::from((self.word(abi.r24, 21540) as u32) << 1);
        let index =
            u64::from(((format + flag).wrapping_mul(3).wrapping_add(area_class) as u32) << 2);
        abi.r3 = SCALER_RATIOS - 17248;
        abi.r8 = self.stack + 136;
        self.put(self.stack, 84, abi.r8);
        abi.r10 = self.stack + 144;
        abi.r9 = self.stack + 128;
        abi.r8 = self.stack + 208;
        abi.r7 = abi.r23;
        abi.r6 = abi.r28;
        abi.r5 = abi.r31;
        abi.r11 = self.word(abi.r3, index as u32);
        abi.r3 = abi.r24;
        self.put(self.stack, 92, abi.r11);
        self.call(abi, Service::FinishFrameModePacket, 0x82BA6EEC)
    }
}
