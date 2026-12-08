//! Display diagnostic reports, buffer ownership, and memory retraining.

use super::scaler_coefficients::SCALER_RATIOS;
use super::*;

fn display_transfer_offset(address: u64) -> u64 {
    let address = address as u32;
    let alias = ((address >> 20) + 512) & 0x1000;
    u64::from((address & 0x1fff_ffff) + alias)
}

impl DisplayDevice {
    unsafe fn exchange_display_transfer_cursor(
        &self,
        abi: &mut DisplayAbi,
        replacement: u32,
    ) -> Option<()> {
        (self.invoke)(
            self.context,
            abi,
            Service::ExchangeDisplayTransferCursor,
            0,
            replacement,
        )
        .then_some(())
    }

    pub(super) unsafe fn read_display_debug_fallback(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r28 = abi.r4;
        abi.r6 = 16;
        abi.r5 = 112;
        abi.r4 = 0;
        abi.r30 = abi.r31 + 23360;
        self.call(abi, Service::SetFrameModeCommandState, 0x82BA29E0)?;
        self.flush_scaler_surface_state(
            abi,
            [
                0x82BA2A08, 0x82BA2A30, 0x82BA2A60, 0x82BA2AA4, 0x82BA2AE8, 0x82BA2B38, 0x82BA2B7C,
            ],
        )?;
        self.append_display_fallback_templates(abi)?;
        self.begin_display_fallback_transfer(abi)?;
        self.finish_display_fallback_capture(abi)?;
        self.submit_display_fallback_transfer(abi)
    }

    unsafe fn append_display_fallback_templates(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r11 = -2113339392_i64 as u64;
        abi.r10 = self.word(abi.r30, 604);
        abi.r24 = abi.r11 + 15524;
        abi.carry = abi.r10 & 0x8000_0000 != 0 && abi.r10 & 0x1fff_ffff != 0;
        abi.r11 = ((abi.r10 as i32) >> 29) as i64 as u64;
        let template = if abi.condition(abi.r11).is_eq() {
            Some((1548, 525, 21))
        } else if abi.compare_signed(abi.r11, 1).is_eq() {
            Some((3684, 933, 19))
        } else if abi.compare_signed(abi.r11, 2).is_eq() {
            Some((7452, 210, 15))
        } else {
            None
        };
        if let Some((offset, words, format)) = template {
            abi.r26 = abi.r24 + offset;
            abi.r29 = words;
            abi.r25 = 117440512 | format;
        } else {
            abi.r29 = self.word(self.stack, 80);
            abi.r26 = self.word(self.stack, 80);
            abi.r25 = self.word(self.stack, 80);
        }
        abi.r4 = abi.r29 + 5;
        abi.r3 = device;
        self.call(abi, Service::ReserveVideoCommands, 0x82BA2C00)?;
        abi.r11 = -1073741824_i64 as u64 | 15104;
        abi.r10 = 768;
        abi.r9 = (-1073741824_i64 as u64) | 11008;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r11 = abi.r29 + 1;
        abi.r22 = 0;
        abi.r9 = (abi.r9 & !0x3fff_0000) | ((abi.r11 << 16) & 0x3fff_0000);
        abi.r8 = abi.r22;
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r11 = abi.r29 & 0x3fff;
        abi.r27 = u64::from((abi.r29 as u32) << 2);
        abi.r4 = abi.r26;
        abi.r5 = abi.r27;
        self.push_mode_command(&mut abi.r3, abi.r9);
        self.push_mode_command(&mut abi.r3, abi.r8);
        abi.r29 = abi.r3;
        self.push_mode_command(&mut abi.r29, abi.r11);
        abi.r3 = abi.r29 + 4;
        self.call(abi, Service::CopyMemory, 0x82BA2C54)?;
        abi.r11 = self.word(device, 56);
        abi.r3 = abi.r27 + abi.r29;
        self.put(device, 48, abi.r3);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA2C70)?;
        }
        abi.r11 = -1072693248_i64 as u64 | 11008;
        abi.r10 = 1;
        abi.r9 = 15;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r4 = abi.r24;
        abi.r5 = 60;
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r29 = abi.r3;
        self.push_mode_command(&mut abi.r29, abi.r9);
        abi.r3 = abi.r29 + 4;
        self.call(abi, Service::CopyMemory, 0x82BA2CA0)?;

        abi.r11 = abi.r29 + 60;
        abi.r10 = 65536 | 8576;
        abi.r9 = abi.r25 | 268435456;
        abi.r8 = abi.r22;
        for word in [abi.r10, abi.r9, abi.r8] {
            self.push_mode_command(&mut abi.r11, word);
        }
        abi.r3 = abi.r11;
        abi.r10 = self.word(device, 56);
        self.put(device, 48, abi.r11);
        if abi.compare(abi.r11, abi.r10).is_gt() {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA2CDC)?;
        }

        let zero = abi.r22;
        abi.r10 = 131072 | 8708;
        abi.r9 = zero;
        abi.r8 = 8851;
        abi.r7 = zero;
        abi.r6 = 65536;
        abi.r5 = 65536;
        abi.r4 = 768;
        abi.r29 = 8978;
        abi.r27 = zero;
        abi.r26 = 8205;
        abi.r25 = 8704;
        abi.r24 = zero;
        for word in [
            131072 | 8448,
            65535,
            zero,
            zero,
            abi.r8,
            abi.r7,
            abi.r10,
            abi.r5,
            abi.r6,
            abi.r4,
            abi.r29,
            65535,
            abi.r26,
            abi.r27,
            abi.r25,
            abi.r24,
        ] {
            self.push_mode_command(&mut abi.r3, word);
        }
        abi.r11 = self.word(device, 56);
        let full = abi.compare(abi.r3, abi.r11).is_gt();
        self.put(device, 48, abi.r3);
        if full {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA2D84)?;
        }
        Some(())
    }

    unsafe fn begin_display_fallback_transfer(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        let queue = abi.r30;
        abi.r9 = 1;
        abi.r29 = queue + 392;
        self.push_mode_command(&mut abi.r3, 327680 | 18432);
        let stride = self.half(queue, 372) as u32;
        let format = self.word(abi.r28, 28) & 0x3fc;
        let extent = u64::from((stride << 17) & 0xffc0_0000);
        self.push_mode_command(&mut abi.r3, extent | format | 0x8000_0000 | 18434);
        let gpu_address = self.word(abi.r28, 32);
        self.push_mode_command(&mut abi.r3, display_transfer_offset(gpu_address));
        self.push_mode_command(&mut abi.r3, self.word(abi.r28, 36));
        let flags = self.word(abi.r28, 40);
        abi.carry = false;
        abi.r10 = 0x0100_0000_0100_0000 | ((flags as i32 & 0x7e000) as u64);
        self.push_mode_command(&mut abi.r3, (flags & 0x8100_1fff) | abi.r10);
        self.push_mode_command(&mut abi.r3, self.word(abi.r28, 44));
        self.push_mode_command(&mut abi.r3, self.word(abi.r28, 48));
        self.put(device, 48, abi.r3);

        abi.r11 = self.word(queue, 596);
        abi.r8 = self.word(queue, 604);
        abi.r10 = (self.word(queue, 584) << 2) & 4;
        abi.r27 = (abi.r11 >> 30) & 3;
        abi.r25 = self.word(queue, abi.r10 as u32);
        abi.r23 = abi.r27 & 1;
        abi.r11 = abi.r23 * 56 + 527;
        abi.r9 = (abi.r27 >> 1) * 1536;
        abi.r10 = abi.r9 + (abi.r11 & 0xffff_fe00);
        abi.carry = abi.r8 & 0x8000_0000 != 0 && abi.r8 & 0x1fff_ffff != 0;
        abi.r11 = ((abi.r8 as i32) >> 29) as i64 as u64;
        let mode = if abi.condition(abi.r11).is_eq() {
            Some(0)
        } else if abi.compare_signed(abi.r11, 1).is_eq() {
            Some(0)
        } else if abi.compare_signed(abi.r11, 2).is_eq() {
            Some(1)
        } else {
            None
        };
        abi.r28 = abi.r10 + abi.r25;
        if let Some(mode) = mode {
            abi.r9 = self.word(abi.r29, 8) & 49400;
            abi.condition(abi.r9);
            abi.r9 |= 1258291200 | if mode == 0 { 1536 } else { 2560 };
            abi.r8 = (self.word(queue, 388) & 0x007f_ffff) | (75 << 24);
            abi.r7 = (display_transfer_offset(abi.r28) & !3) >> 2 | 0x4000_0000;
            abi.r10 = 75;
            abi.r11 = 1258291200;
            self.put(abi.r29, 8, abi.r9);
            self.put(abi.r29, 0, abi.r7);
            self.put(abi.r29, 4, abi.r11);
            self.put(abi.r29, 12, abi.r8);
        }

        abi.r4 = 49;
        abi.r3 = device;
        self.call(abi, Service::ReserveVideoCommands, 0x82BA2ECC)?;
        abi.r11 = 3080192 | 16384;
        abi.r4 = abi.r29;
        abi.r5 = 192;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r29 = abi.r3;
        abi.r3 = abi.r29 + 4;
        self.call(abi, Service::CopyMemory, 0x82BA2EEC)?;
        abi.r11 = abi.r29 + 192;
        self.put(device, 48, abi.r11);
        abi.r11 = u64::from(self.memory.byte(queue as u32, 608) & 0x40);
        if !abi.condition(abi.r11).is_eq() {
            abi.r4 = u64::MAX;
            abi.r3 = self.word(queue, 364);
            self.call(abi, Service::WaitDisplayWorker, 0x82BA2F0C)?;
        }

        abi.r11 = self.half(queue, 14) << 9;
        abi.r7 = -2093875200_i64 as u64 + 5528;
        abi.r10 = abi.r11 + abi.r28;
        self.exchange_display_transfer_cursor(abi, abi.r10 as u32)?;
        abi.r11 = abi.r9;
        abi.r9 = self.word(queue, 8);
        abi.r8 = 6144;
        abi.r11 = u64::from((abi.r11.wrapping_sub(abi.r9) as u32) / 6144);
        abi.r24 = if abi.compare(abi.r11, 14).is_lt() {
            abi.r11
        } else {
            14
        };

        abi.r11 = self.word(queue, 584);
        abi.r9 = -1688731648_i64 as u64;
        self.put(queue, 8, abi.r10);
        abi.r8 = self.word(queue, 596);
        abi.r7 = abi.r9 | 59162;
        abi.r6 = self.word(queue, 16);
        abi.r3 = self.word(device, 48);
        abi.r8 = (abi.r8 >> 28) & 3;
        abi.r5 = self.word(device, 56);
        abi.r9 = (((abi.r28 as u32 >> 20) + 512) & 0x1000) as u64;
        abi.r11 = self.word(queue, (abi.r11.wrapping_sub(1) as u32 & 1) * 4);
        let full = abi.compare(abi.r3, abi.r5).is_gt();
        abi.r10 = display_transfer_offset(abi.r28);
        self.put(device, 10392, abi.r10);
        abi.r11 = abi.r11.wrapping_sub(4);
        for word in [abi.r7, abi.r8, abi.r6, abi.r24] {
            self.push_mode_command(&mut abi.r11, word);
        }
        if full {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA2FC8)?;
        }
        Some(())
    }

    unsafe fn finish_display_fallback_capture(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        let queue = abi.r30;
        abi.r11 = 8198;
        abi.r10 = abi.r22;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r28 = abi.r22;
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r11 = self.word(device, 13504) + 1;
        self.put(device, 48, abi.r3);
        self.put(device, 13504, abi.r11);
        abi.r29 = self.word(queue, 376);
        loop {
            self.frame_mode_cursor_in_r3(abi, 0x82BA3008)?;
            abi.r11 = 8450;
            abi.r10 = abi.r29;
            self.push_mode_command(&mut abi.r3, abi.r11);
            let large = abi.compare(abi.r29, 65535).is_gt();
            self.push_mode_command(&mut abi.r3, abi.r28);
            abi.r11 = abi.r3;
            if large {
                abi.r10 = 65534;
            }
            abi.r9 = -1073741824_i64 as u64 | 13825;
            abi.r8 = u64::from((abi.r10 as u32) << 16) | 129;
            self.push_mode_command(&mut abi.r11, abi.r9);
            abi.r29 = abi.r29.wrapping_sub(abi.r10);
            let done = abi.condition(abi.r29).is_eq();
            self.push_mode_command(&mut abi.r11, abi.r8);
            abi.r3 = abi.r11;
            self.put(device, 48, abi.r3);
            if done {
                break;
            }
            abi.r28 = abi.r10.wrapping_add(abi.r28);
        }

        abi.r11 = self.word(device, 56);
        self.put(device, 10392, abi.r22);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA3074)?;
        }
        abi.r11 = 8198;
        abi.r10 = abi.r22;
        self.push_mode_command(&mut abi.r3, abi.r11);
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r10 = self.word(device, 13504).wrapping_sub(1);
        abi.r9 = self.word(device, 56);
        abi.r11 = abi.r3;
        self.put(device, 48, abi.r11);
        let full = abi.compare(abi.r11, abi.r9).is_gt();
        self.put(device, 13504, abi.r10);
        if full {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA30AC)?;
            abi.r11 = abi.r3;
        }
        abi.r10 = -1073741824_i64 as u64 | 17920;
        abi.r9 = 6;
        abi.r3 = device;
        self.push_mode_command(&mut abi.r11, abi.r10);
        self.push_mode_command(&mut abi.r11, abi.r9);
        self.put(device, 48, abi.r11);

        abi.r11 = self.memory.wide(device as u32, 16);
        for mask in [8, 524288, 1048576] {
            abi.r11 |= mask;
            self.memory.store_wide(device as u32, 16, abi.r11);
        }
        abi.r11 = self.memory.wide(device as u32, 24) | 4261412864;
        self.memory.store_wide(device as u32, 24, abi.r11);
        abi.r11 = self.memory.wide(device as u32, 16);
        for mask in [2048, 256] {
            abi.r11 |= mask;
            self.memory.store_wide(device as u32, 16, abi.r11);
        }
        abi.r29 = self.word(device, 10908);
        abi.r26 = self.word(queue, 588);
        self.put(device, 10928, abi.r29);
        self.call(abi, Service::SynchronizeDevice, 0x82BA3118)?;
        self.put(queue, 588, abi.r29);
        for resume in [0x82BA3130, 0x82BA3144] {
            abi.r6 = 0;
            abi.r5 = 0;
            abi.r4 = 0;
            abi.r3 = device;
            self.call(abi, Service::SetFrameModeCommandState, resume)?;
        }
        Some(())
    }

    unsafe fn submit_display_fallback_transfer(&self, abi: &mut DisplayAbi) -> Option<()> {
        let queue = abi.r30;
        abi.r11 = self.word(queue, 596);
        abi.r28 = abi.r27 & 3;
        abi.r11 = (abi.r11 & !0x3000_0000) | ((abi.r27 & 3) << 28);
        abi.r29 = abi.r25 + 16;
        let extra = !abi.compare(abi.r23, 0).is_eq();
        self.put(queue, 596, abi.r11);
        if extra {
            abi.r5 = 56;
            abi.r4 = abi.r31 + 13724;
            abi.r3 = abi.r29;
            self.call(abi, Service::CopyMemory, 0x82BA3170)?;
            abi.r29 += 56;
        }
        abi.r11 = abi.r29.wrapping_sub(abi.r25);
        abi.r10 = abi.r27 & 2;
        let coefficients = !abi.condition(abi.r10).is_eq();
        abi.r11 = (abi.r11 + 511) & 0xffff_fe00;
        abi.r31 = abi.r11 + abi.r25;
        if coefficients {
            abi.r11 = u64::from(self.memory.byte(queue as u32, 600) & 0x80);
            abi.r5 = 1;
            abi.r3 = self.word(queue, 592);
            let convert = !abi.condition(abi.r11).is_eq();
            abi.r4 = abi.r3;
            if convert {
                self.call(abi, Service::ConvertDisplayCoefficients, 0x82BA31A8)?;
            } else {
                self.call(abi, Service::NormalizeDisplayCoefficients, 0x82BA31B0)?;
            }
            abi.r5 = 1536;
            abi.r4 = self.word(queue, 592);
            abi.r3 = abi.r31;
            self.call(abi, Service::CopyMemory, 0x82BA31C0)?;
            abi.r31 += 1536;
        }

        abi.r8 = self.word(queue, 584);
        abi.r10 = abi.r24 * 12;
        abi.r11 = self.half(queue, 12);
        abi.r7 = self.word(queue, 596);
        abi.r9 = self.half(queue, 14);
        abi.r6 = u64::from(self.memory.byte(queue as u32, 608) & 0x80);
        abi.r8 = self.word(queue, (abi.r8 as u32 & 1) * 4);
        abi.r11 += abi.r10;
        abi.r10 = ((abi.r28 << 26) & 0xfc00_0000) | abi.r7;
        abi.r29 = u64::from((abi.r11 as u32) << 9);
        let submit = !abi.condition(abi.r6).is_eq();
        abi.r11 = abi.r10 & 0x3fff_ffff;
        abi.r10 = abi.r31.wrapping_sub(abi.r8);
        self.put(queue, 596, abi.r11);
        abi.r11 = u64::from((abi.r10 as u32) >> 9) + abi.r9;
        self.put_half(queue, 12, abi.r11 as u16);
        if submit {
            abi.r11 = self.word(queue, 380);
            self.put(queue, 360, abi.r22);
            self.put(queue, 356, abi.r11);
            let system = self.system_process(abi, 0x82BA3224)?;
            abi.r11 = self.word(
                DEVICE_GLOBALS,
                if system { SYSTEM_DEVICE } else { TITLE_DEVICE },
            );
            abi.r3 = self.word(abi.r11, 0);
            if !abi.compare(abi.r26, 0).is_eq() {
                abi.r6 = 0;
                abi.r5 = 6;
                abi.r4 = abi.r26;
                self.call(abi, Service::WaitFramePacketFence, 0x82BA325C)?;
            }
            abi.r10 = self.word(queue, 596);
            abi.r7 = queue + 348;
            abi.r11 = self.word(queue, 584);
            abi.r6 = self.stack + 80;
            abi.r10 = (u64::from((abi.r10 as u32).rotate_left(12) & 0x3f) + 5) * 4;
            abi.r11 = (abi.r11.wrapping_sub(1) & 1) << 2;
            abi.r5 = abi.r29;
            abi.r4 = self.word(queue, abi.r11 as u32);
            abi.r3 = self.word(queue, abi.r10 as u32);
            self.call(abi, Service::SubmitDisplayTransfer, 0x82BA3290)?;
            abi.r11 = u64::from(self.memory.byte(queue as u32, 608)) | 64;
            abi.r4 = abi.r29;
            abi.r3 = queue;
            self.put_byte(queue, 608, abi.r11);
            self.call(abi, Service::AdvanceDisplayRing, 0x82BA32A8)?;
        }
        abi.r10 = u64::from(self.memory.byte(queue as u32, 608)) | 128;
        abi.r11 = self.word(queue, 584) + 1;
        self.put_byte(queue, 608, abi.r10);
        self.put(queue, 584, abi.r11);
        Some(())
    }

    pub(super) unsafe fn open_display_debug_transfer(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r24 = abi.r3;
        abi.r29 = abi.r4;
        abi.r30 = abi.r24 + 23360;
        abi.r11 = u64::from(self.memory.byte(abi.r24 as u32, 23968) & 0x10);
        if !abi.condition(abi.r11).is_eq() || !self.prepare_display_debug_path(abi)? {
            return self.abort_display_debug_transfer(abi);
        }

        let path = self.stack + 112;
        let full_path = self.stack + 480;
        let mut suffix = self.display_path_tail(abi);
        abi.r29 = suffix;
        if !abi.compare(abi.r29, path).is_lt() {
            loop {
                abi.r10 = i64::from(self.memory.byte(abi.r29 as u32, 0) as i8) as u64;
                if abi.compare_signed(abi.r10, 46).is_eq()
                    || abi.compare_signed(abi.r10, 92).is_eq()
                {
                    break;
                }
                abi.r29 = abi.r29.wrapping_sub(1);
                abi.r10 = path;
                if abi.compare(abi.r29, abi.r10).is_lt() {
                    break;
                }
            }
        }
        abi.r10 = u64::from(self.memory.byte(abi.r29 as u32, 0));
        if abi.compare(abi.r10, 46).is_eq() {
            suffix = abi.r29;
        } else {
            abi.r29 = suffix;
        }

        abi.r10 = self.word(abi.r30, 596) & 0x000f_c000;
        abi.r11 = SCALER_RATIOS;
        abi.r31 = abi.r25;
        let transfer_handles = !abi.condition(abi.r10).is_eq();
        abi.r27 = abi.r11 - 17436;
        if transfer_handles && !self.open_display_debug_handles(abi)? {
            return self.abort_display_debug_transfer(abi);
        }

        abi.r11 = suffix.wrapping_sub(path);
        abi.r10 = full_path;
        abi.r28 = abi.r11.wrapping_add(abi.r10);
        loop {
            abi.r4 = abi.r27;
            abi.r6 = abi.r28;
            abi.r5 = abi.r31;
            abi.r3 = abi.r29;
            self.call(abi, Service::FormatDisplayCommand, 0x82BA24A0)?;
            abi.r3 = path;
            abi.r31 += 1;
            self.call(abi, Service::CheckDisplayTransferPath, 0x82BA24AC)?;
            if abi.condition(abi.r3).is_eq() {
                break;
            }
        }

        let queue = abi.r30;
        abi.r6 = 0;
        abi.r5 = 0;
        abi.r4 = 0;
        abi.r31 = queue + 348;
        for offset in [348, 352, 356, 360, 364] {
            self.put(queue, offset, abi.r25);
        }
        self.call(abi, Service::CreateDisplayTransferEvent, 0x82BA24DC)?;
        let have_event = !abi.condition(abi.r3).is_eq();
        self.put(queue, 364, abi.r3);
        if !have_event {
            return self.abort_display_debug_transfer(abi);
        }
        abi.r5 = 2048;
        abi.r3 = self.word(queue, 0);
        abi.r4 = 0;
        self.put(queue, 356, abi.r25);
        self.put(queue, 360, abi.r25);
        self.call(abi, Service::FillMemory, 0x82BA2500)?;
        abi.r7 = abi.r31;
        abi.r6 = self.stack + 96;
        abi.r4 = self.word(queue, 0);
        abi.r5 = 2048;
        abi.r3 = self.word(queue, 20);
        self.call(abi, Service::SubmitDisplayTransfer, 0x82BA2518)?;
        abi.r4 = u64::MAX;
        abi.r3 = self.word(queue, 364);
        self.call(abi, Service::WaitDisplayWorker, 0x82BA2524)?;
        abi.r3 = self.stack + 384;
        self.call(abi, Service::ReadCurrentDisplayInformation, 0x82BA252C)?;
        abi.r11 = 2048;
        abi.r10 = u64::from(self.memory.byte(queue as u32, 600));
        abi.r3 = 1;
        self.put(queue, 380, abi.r11);
        let status = self.word(queue, 596);
        abi.r9 = ((status << 32) | status) & !0x03f0_0000;
        self.put(queue, 584, abi.r25);
        self.put(queue, 596, abi.r9);
        abi.r11 = u64::from(
            (u32::from(self.memory.byte(self.stack as u32, 389)).wrapping_sub(1)).leading_zeros(),
        );
        abi.r10 = ((abi.r11 << 2) & 0x80) | (abi.r10 & !0x80);
        self.put_byte(queue, 600, abi.r10);
        Some(())
    }

    unsafe fn abort_display_debug_transfer(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r3 = abi.r24;
        self.call(abi, Service::WaitForDisplay, 0x82BA2224)?;
        abi.r3 = 0;
        Some(())
    }

    unsafe fn prepare_display_debug_path(&self, abi: &mut DisplayAbi) -> Option<bool> {
        let path = self.stack + 112;
        let full_path = self.stack + 480;
        abi.r11 = DRIVER_STATE;
        abi.r5 = 260;
        abi.r4 = abi.r11 + 24472;
        abi.r3 = path;
        self.call(abi, Service::CopyDisplayMessage, 0x82BA2240)?;
        abi.r25 = 0;
        abi.r31 = self.display_path_tail(abi);
        if !abi.compare(abi.r31, path).is_lt() {
            loop {
                abi.r11 = u64::from(self.memory.byte(abi.r31 as u32, 0));
                if abi.compare(abi.r11, 92).is_eq() {
                    break;
                }
                abi.r31 = abi.r31.wrapping_sub(1);
                abi.r11 = path;
                if abi.compare(abi.r31, abi.r11).is_lt() {
                    break;
                }
            }
        }
        abi.r11 = u64::from(self.memory.byte(abi.r31 as u32, 0));
        if !abi.compare(abi.r11, 92).is_eq() {
            return Some(false);
        }

        self.put_byte(abi.r31, 0, abi.r25);
        abi.r4 = path;
        abi.r3 = self.stack + 88;
        self.call(abi, Service::InitializeDisplayPath, 0x82BA22BC)?;
        abi.r11 = TITLE_NOTIFICATIONS;
        abi.r4 = self.stack + 88;
        abi.r3 = abi.r11 + 23276;
        self.call(abi, Service::CreateDisplayLink, 0x82BA22CC)?;
        if abi.condition(abi.r3).is_lt() {
            return Some(false);
        }
        abi.r11 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r5 = abi.r11 - 17452;
        abi.r4 = abi.r10 - 17444;
        abi.r6 = abi.r31 + 1;
        abi.r3 = full_path;
        self.call(abi, Service::FormatDisplayCommand, 0x82BA22F0)?;
        abi.r5 = full_path;
        abi.r4 = abi.r29;
        abi.r3 = abi.r24;
        self.call(abi, Service::InitializeDisplayTransfer, 0x82BA2300)?;
        if abi.condition(abi.r3).is_lt() {
            return Some(false);
        }
        abi.r5 = 260;
        abi.r4 = full_path;
        abi.r3 = path;
        self.call(abi, Service::CopyDisplayMessage, 0x82BA2318)?;
        Some(true)
    }

    unsafe fn display_path_tail(&self, abi: &mut DisplayAbi) -> u64 {
        let path = self.stack + 112;
        abi.r11 = path;
        self.put_byte(self.stack, 371, abi.r25);
        abi.r10 = abi.r11;
        loop {
            abi.r9 = u64::from(self.memory.byte(abi.r11 as u32, 0));
            abi.r11 = abi.r11.wrapping_add(1);
            if abi.compare(abi.r9, 0).is_eq() {
                break;
            }
        }
        abi.r11 = abi.r11.wrapping_sub(abi.r10);
        abi.r10 = path;
        abi.r11 = abi.r11.wrapping_sub(1);
        abi.r9 = path;
        abi.r11 = u64::from(abi.r11 as u32).wrapping_add(abi.r10);
        abi.r11.wrapping_sub(1)
    }

    unsafe fn open_display_debug_handles(&self, abi: &mut DisplayAbi) -> Option<bool> {
        let queue = abi.r30;
        let path = self.stack + 112;
        let full_path = self.stack + 480;
        abi.r28 = queue + 20;
        abi.r26 = -2093613056_i64 as u64;
        loop {
            abi.r11 = u64::from(self.memory.byte(abi.r26 as u32, 986));
            if !abi.condition(abi.r11).is_eq() {
                return Some(false);
            }
            abi.r11 = abi.r29.wrapping_sub(path);
            abi.r10 = full_path;
            abi.r4 = abi.r27;
            abi.r6 = abi.r11.wrapping_add(abi.r10);
            abi.r5 = abi.r31;
            abi.r3 = abi.r29;
            self.call(abi, Service::FormatDisplayCommand, 0x82BA23E0)?;
            abi.r9 = 0;
            abi.r8 = 1744830464;
            abi.r7 = 2;
            abi.r6 = 0;
            abi.r5 = 0;
            abi.r4 = 1073741824;
            abi.r3 = path;
            self.call(abi, Service::OpenDisplayTransferFile, 0x82BA2400)?;
            self.put(abi.r28, 0, abi.r3);
            if abi.compare_signed(abi.r3, -1).is_eq() {
                return Some(false);
            }
            abi.r11 =
                u64::from((self.word(queue, 596) as u32).rotate_left(18) & 0x3f).wrapping_sub(1);
            if abi.compare(abi.r31, abi.r11).is_eq() {
                abi.r11 = self.word(queue, 384);
                if abi.compare(abi.r11, 0).is_eq() {
                    abi.r11 = 1 << 32;
                }
            } else {
                abi.r11 = 0xfff0_0000;
            }
            self.memory.store_wide(self.stack as u32, 80, abi.r11);
            abi.r6 = 0;
            abi.r5 = self.stack + 80;
            abi.r4 = u64::from(abi.r11 as u32);
            self.call(abi, Service::DrainDisplayTransfer, 0x82BA245C)?;
            abi.r3 = self.word(abi.r28, 0);
            self.call(abi, Service::FinishDisplayTransfer, 0x82BA2464)?;
            abi.r11 = u64::from((self.word(queue, 596) as u32).rotate_left(18) & 0x3f);
            abi.r31 += 1;
            abi.r28 += 4;
            if !abi.compare(abi.r31, abi.r11).is_lt() {
                return Some(true);
            }
        }
    }

    pub(super) unsafe fn wait_for_display_info(&self, abi: &mut DisplayAbi) -> Option<()> {
        const LINK: u64 = TITLE_NOTIFICATIONS + 23276;
        const TRANSFER_STATE: u64 = -2093613056_i64 as u64;
        abi.r26 = abi.r3;
        abi.r27 = 0;
        abi.r31 = abi.r26 + 23360;
        let queue = abi.r31;
        abi.r11 = u64::from(self.memory.byte(abi.r26 as u32, 23968));
        abi.r10 = abi.r11 & 0x10;
        if !abi.condition(abi.r10).is_eq() {
            abi.r3 = self.word(queue, 364);
            if !abi.compare(abi.r3, 0).is_eq() {
                abi.r10 = abi.r11 & 0xffff_ff80;
                let needs_start = !abi.condition(abi.r10).is_eq();
                abi.r28 = u64::MAX;
                if needs_start {
                    self.wait_for_initial_display_transfer(abi, queue)?;
                }
                self.drain_display_transfers(abi, queue)?;
                self.submit_final_display_info(abi, queue)?;
            }
            abi.r30 = abi.r27;
            abi.r31 = queue + 20;
            loop {
                abi.r3 = self.word(abi.r31, 0);
                if abi.compare_signed(abi.r3, -1).is_eq() {
                    break;
                }
                self.call(abi, Service::CloseDisplayWorker, 0x82BA2914)?;
                abi.r30 += 1;
                abi.r31 += 4;
                if !abi.compare(abi.r30, 41).is_lt() {
                    break;
                }
            }
        }

        abi.r11 = self.word(self.word(DEVICE_GLOBALS, PRIMARY_HANDLER), 0);
        let notify = if abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
            if abi.compare(abi.r11, 0).is_eq() {
                false
            } else {
                abi.r11 = self.word(abi.r11, 24);
                true
            }
        } else {
            abi.r11 = self.word(abi.r11, 0);
            !abi.compare(abi.r11, 0).is_eq()
        };
        if notify {
            abi.r10 = SCALER_RATIOS;
            abi.r3 = 27;
            abi.r4 = abi.r10 - 17428;
            self.indirect(abi, abi.r11, 0x82BA2974)?;
        }
        abi.r3 = abi.r26;
        self.call(abi, Service::ReleaseDisplayPacketBuffers, 0x82BA297C)?;
        abi.r11 = -2093940736_i64 as u64;
        abi.r3 = LINK;
        self.call(abi, Service::DeleteDisplayLink, 0x82BA2988)?;
        abi.r8 = TRANSFER_STATE;
        abi.r7 = DRIVER_STATE;
        abi.r6 = TRANSFER_STATE + 987;
        abi.r11 = abi.r27;
        abi.r10 = abi.r27;
        abi.r9 = abi.r27;
        self.put_byte(abi.r8, 987, abi.r10);
        self.put_byte(abi.r6, (-1i32) as u32, abi.r11);
        self.put_byte(abi.r7, 8085, abi.r9);
        Some(())
    }

    unsafe fn wait_for_initial_display_transfer(
        &self,
        abi: &mut DisplayAbi,
        queue: u64,
    ) -> Option<()> {
        abi.r11 &= 0x40;
        if !abi.condition(abi.r11).is_eq() {
            abi.r4 = abi.r28;
            self.call(abi, Service::WaitDisplayWorker, 0x82BA25B4)?;
        }
        abi.r29 = self.word(queue, 16);
        abi.r30 = self.word(queue, 588);
        let system = self.system_process(abi, 0x82BA25C0)?;
        abi.r11 = self.word(
            DEVICE_GLOBALS,
            if system { SYSTEM_DEVICE } else { TITLE_DEVICE },
        );
        abi.r3 = self.word(abi.r11, 0);
        if !abi.compare(abi.r30, 0).is_eq() {
            abi.r6 = 0;
            abi.r5 = 6;
            abi.r4 = abi.r30;
            self.call(abi, Service::WaitFramePacketFence, 0x82BA25F8)?;
        }

        abi.r10 = -2091909120_i64 as u64 - 18432;
        abi.r30 = -2093875200_i64 as u64 + 5528;
        abi.r7 = abi.r30;
        abi.r11 = self.word(abi.r10, 4);
        self.exchange_display_transfer_cursor(abi, abi.r11 as u32)?;
        let previous_cursor = abi.r9;
        abi.r9 = self.word(queue, 8);
        abi.r11 = previous_cursor.wrapping_sub(abi.r9);
        abi.r10 = u64::from((abi.r11 as u32) / 6144);
        if !abi.compare(abi.r10, 14).is_lt() {
            abi.r10 = 14;
        }
        abi.r11 = self.word(queue, 584);
        abi.r9 = abi.r10 * 12;
        abi.r6 = self.word(queue, 596);
        abi.r8 = self.half(queue, 12);
        abi.r5 = self.word(queue, 380);
        abi.r4 = (abi.r11.wrapping_sub(1) << 2) & 4;
        abi.r11 = ((abi.r6 as u32).rotate_left(12) & 0x3f) as u64 + 5;
        abi.r9 += abi.r8;
        abi.r8 = abi.r11 << 2;
        abi.r7 = -1688731648_i64 as u64;
        abi.r4 = self.word(queue, abi.r4 as u32);
        abi.r24 = (u64::from((abi.r6 as u32).rotate_left(4))) & 3;
        abi.r25 = abi.r7 | 59162;
        self.put(queue, 356, abi.r5);
        abi.r11 = abi.r4.wrapping_sub(4);
        self.put(queue, 360, abi.r27);
        abi.r23 = u64::from((abi.r9 as u32) << 9);
        abi.r3 = self.word(queue, abi.r8 as u32);
        abi.r7 = queue + 348;
        abi.r5 = abi.r23;
        abi.r6 = self.stack + 80;
        for word in [abi.r25, abi.r24, abi.r29, abi.r10] {
            abi.r11 =
                (abi.r11 & !u64::from(u32::MAX)) | u64::from((abi.r11 as u32).wrapping_add(4));
            self.put(abi.r11, 0, word);
        }
        self.call(abi, Service::SubmitDisplayTransfer, 0x82BA26B8)?;
        abi.r4 = abi.r23;
        abi.r3 = queue;
        self.call(abi, Service::AdvanceDisplayRing, 0x82BA26C4)?;
        abi.r4 = abi.r28;
        abi.r3 = self.word(queue, 364);
        self.call(abi, Service::WaitDisplayWorker, 0x82BA26D0)?;
        loop {
            abi.r11 = self.word(abi.r30, 0);
            if abi.compare(abi.r11, 6144).is_eq() {
                return Some(());
            }
            abi.r3 = 6;
            self.call(abi, Service::WaitDisplayRegister, 0x82BA26DC)?;
        }
    }

    unsafe fn drain_display_transfers(&self, abi: &mut DisplayAbi, queue: u64) -> Option<()> {
        abi.r11 = self.word(queue, 596);
        abi.r30 = abi.r27;
        self.put(self.stack, 84, abi.r27);
        abi.r11 &= 0x000f_c000;
        if abi.condition(abi.r11).is_eq() {
            return Some(());
        }
        abi.r29 = queue + 20;
        loop {
            abi.r11 = u64::from(self.memory.byte(queue as u32, 608) & 0x20);
            let use_entry = if abi.condition(abi.r11).is_eq() {
                abi.r11 = u64::from((self.word(queue, 596) as u32).rotate_left(12) & 0x3f);
                abi.compare(abi.r30, abi.r11).is_lt()
            } else {
                true
            };
            abi.r4 = if use_entry {
                self.word(abi.r29, 164)
            } else if abi.r30 == abi.r11 {
                self.word(queue, 380)
            } else {
                abi.r27
            };
            abi.r6 = 0;
            abi.r3 = self.word(abi.r29, 0);
            abi.r5 = self.stack + 84;
            self.call(abi, Service::DrainDisplayTransfer, 0x82BA2744)?;
            abi.r3 = self.word(abi.r29, 0);
            self.call(abi, Service::FinishDisplayTransfer, 0x82BA274C)?;
            abi.r11 = u64::from((self.word(queue, 596) as u32).rotate_left(18) & 0x3f);
            abi.r30 += 1;
            abi.r29 += 4;
            if !abi.compare(abi.r30, abi.r11).is_lt() {
                return Some(());
            }
        }
    }

    unsafe fn submit_final_display_info(&self, abi: &mut DisplayAbi, queue: u64) -> Option<()> {
        abi.r3 = self.stack + 96;
        self.call(abi, Service::ReadCurrentDisplayInformation, 0x82BA276C)?;
        abi.r11 = self.word(queue, 604);
        abi.carry = abi.r11 & 0x8000_0000 != 0 && abi.r11 & 0x1fff_ffff != 0;
        let mode = (abi.r11 as i32) >> 29;
        abi.r11 = i64::from(mode) as u64;
        let recognized = abi.condition(abi.r11).is_eq()
            || abi.compare_signed(abi.r11, 1).is_eq()
            || abi.compare_signed(abi.r11, 2).is_eq();
        if recognized {
            self.put(self.stack, 192, 1403453440 | (8884 + mode as u64));
        }
        abi.r10 = 65537;
        abi.compare_signed(abi.r11, 0);
        self.put(self.stack, 196, abi.r10);
        if mode == 0 || abi.compare_signed(abi.r11, 1).is_eq() {
            abi.r11 = self.half(queue, 368);
            abi.r10 = self.half(queue, 370);
            abi.r9 = self.half(self.stack, 168);
            abi.r8 = self.half(self.stack, 170);
            for (offset, value) in [(208, abi.r11), (212, abi.r10), (216, abi.r9), (220, abi.r8)] {
                self.put(self.stack, offset, value);
            }
        } else if abi.compare_signed(abi.r11, 2).is_eq() {
            abi.r10 = 400;
            abi.r11 = 224;
            for (offset, value) in [(208, 400), (212, 224), (216, 400), (220, 224)] {
                self.put(self.stack, offset, value);
            }
        }

        self.call(abi, Service::ReadDisplayPerformanceFrequency, 0x82BA2810)?;
        abi.r11 = self.word(queue, 596);
        abi.r9 = abi.r27;
        self.put(self.stack, 224, abi.r3);
        abi.r10 = u64::from((abi.r11 as u32).rotate_left(6) & 0x3f);
        abi.r8 = abi.r10 & 1;
        let low_flag = !abi.condition(abi.r8).is_eq();
        self.put(self.stack, 228, abi.r9);
        if low_flag {
            abi.r9 = 1;
            self.put(self.stack, 228, abi.r9);
        }
        abi.r10 &= 2;
        if !abi.condition(abi.r10).is_eq() {
            abi.r9 |= 2;
            self.put(self.stack, 228, abi.r9);
        }
        abi.r11 &= 0x8000_0000;
        abi.r4 = if abi.condition(abi.r11).is_eq() {
            abi.r26 + 15004
        } else {
            self.word(queue, 592)
        };
        abi.r11 = u64::from(self.memory.byte(self.stack as u32, 101));
        abi.r5 = 1;
        abi.r3 = self.stack + 288;
        if abi.compare(abi.r11, 1).is_eq() {
            abi.r11 = abi.r9 | 4;
            self.put(self.stack, 228, abi.r11);
            self.call(abi, Service::ConvertDisplayCoefficients, 0x82BA2878)?;
        } else {
            self.call(abi, Service::NormalizeDisplayCoefficients, 0x82BA2880)?;
        }
        abi.r30 = self.word(queue, 596);
        abi.r3 = self.stack + 232;
        abi.r5 = 56;
        abi.r11 = abi.r30 & 0x0400_0000;
        abi.r4 = if abi.condition(abi.r11).is_eq() {
            self.stack + 104
        } else {
            abi.r26 + 13724
        };
        self.call(abi, Service::CopyMemory, 0x82BA28A0)?;
        abi.r11 = u64::from(self.memory.byte(queue as u32, 608) & 0x20);
        if abi.condition(abi.r11).is_eq() {
            abi.r11 = 2048;
            self.put(self.stack, 204, abi.r27);
        } else {
            abi.r10 = u64::from((abi.r30 as u32).rotate_left(12) & 0x3f);
            abi.r11 = self.word(queue, 380);
            self.put(self.stack, 204, abi.r10);
        }
        self.put(self.stack, 200, abi.r11);
        abi.r7 = queue + 348;
        self.put(queue, 356, abi.r27);
        abi.r6 = self.stack + 80;
        self.put(queue, 360, abi.r27);
        abi.r5 = 2048;
        abi.r4 = self.stack + 192;
        abi.r3 = self.word(queue, 20);
        self.call(abi, Service::SubmitDisplayTransfer, 0x82BA28E8)?;
        abi.r4 = abi.r28;
        abi.r3 = self.word(queue, 364);
        self.call(abi, Service::WaitDisplayWorker, 0x82BA28F4)?;
        abi.r3 = self.word(queue, 364);
        self.call(abi, Service::CloseDisplayWorker, 0x82BA28FC)
    }

    pub(super) unsafe fn report_diagnostic_registers(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r26 = abi.r4;
        abi.r28 = abi.r3;
        abi.r11 = self.word(abi.r26, 152);
        if abi.compare(abi.r11, 0).is_eq() {
            abi.r5 = self.word(abi.r26, 172);
            abi.r6 = self.word(abi.r26, 164);
            self.report_register_section(abi, SCALER_RATIOS - 21000, 0x82BA0A8C)?;
        }
        self.report_register_section(abi, SCALER_RATIOS - 20872, 0x82BA0A9C)?;
        abi.r30 = self.word(abi.r26, 116);
        if !abi.compare(abi.r30, 0).is_eq() {
            abi.r11 = SCALER_RATIOS;
            abi.r27 = SCALER_RATIOS - 20740;
            loop {
                abi.r11 = self.word(abi.r30, 4);
                abi.r29 = 0;
                if abi.compare(abi.r11, 0).is_gt() {
                    abi.r31 = abi.r30 + 12;
                    self.report_register_rows(abi)?;
                }
                abi.r30 = self.word(abi.r30, 0);
                if abi.compare(abi.r30, 0).is_eq() {
                    break;
                }
            }
        }
        abi.r11 = self.word(abi.r26, 152);
        if abi.compare(abi.r11, 0).is_eq() {
            self.report_register_section(abi, SCALER_RATIOS - 20720, 0x82BA0B18)?;
            self.report_register_section(abi, SCALER_RATIOS - 20576, 0x82BA0B28)?;
        }
        Some(())
    }

    unsafe fn report_register_section(
        &self,
        abi: &mut DisplayAbi,
        format: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r3 = abi.r28;
        abi.r4 = format;
        self.call(abi, Service::ReportDisplayDiagnostic, resume)
    }

    unsafe fn report_register_rows(&self, abi: &mut DisplayAbi) -> Option<()> {
        loop {
            abi.r11 = self.word(abi.r31.wrapping_sub(4), 0);
            abi.r4 = abi.r27;
            abi.r3 = abi.r28;
            abi.r5 = self.word(abi.r31, 0);
            abi.r6 = abi.r11 & 0xff_ffff;
            self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0ADC)?;
            abi.r11 = self.word(abi.r30, 4);
            abi.r29 += 1;
            abi.r31 += 8;
            if !abi.compare(abi.r29, abi.r11).is_lt() {
                return Some(());
            }
        }
    }

    pub(super) unsafe fn capture_display_diagnostic(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        self.print_capture_status(abi, SCALER_RATIOS - 18016, 0x82BA0EA0)?;
        abi.r6 = 0;
        abi.r5 = 0;
        abi.r4 = self.word(abi.r31, 13432);
        abi.r3 = abi.r31;
        self.call(abi, Service::RunDeviceDiagnostics, 0x82BA0EB4)?;
        abi.r11 = self.word(abi.r31, 13432);
        if abi.compare(abi.r11, 0).is_eq() {
            self.print_capture_status(abi, SCALER_RATIOS - 17936, 0x82BA0F5C)?;
            self.print_capture_status(abi, SCALER_RATIOS - 17712, 0x82BA0F68)?;
            self.call(abi, Service::Trap, 22)?;
        } else {
            abi.r11 = self.word(DRIVER_STATE, 28540);
            if !abi.compare_signed(abi.r11, 0).is_eq() {
                abi.r3 = 0;
                return Some(());
            }
            self.publish_diagnostic_capture(abi)?;
        }
        abi.r3 = 1;
        Some(())
    }

    unsafe fn print_capture_status(
        &self,
        abi: &mut DisplayAbi,
        text: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r3 = text;
        self.call(abi, Service::PrintDisplayDiagnostic, resume)
    }

    unsafe fn publish_diagnostic_capture(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r9 = self.memory.byte(device as u32, 10941) as u64 | 3;
        abi.r10 = 0;
        abi.r11 = self.word(device, 10908).wrapping_sub(2);
        abi.r8 = self.word(device, 10896);
        abi.r5 = 255;
        abi.r4 = 0;
        abi.r3 = self.stack + 81;
        self.put_byte(device, 10941, abi.r9);
        self.put(abi.r8, 0, abi.r11);
        self.put_byte(self.stack, 80, 0);
        self.put(device, 11008, 0);
        self.call(abi, Service::FillMemory, 0x82BA0F10)?;
        abi.r11 = SCALER_RATIOS;
        abi.r5 = 256;
        abi.r4 = SCALER_RATIOS - 18032;
        abi.r3 = self.stack + 80;
        self.call(abi, Service::CopyDisplayMessage, 0x82BA0F24)?;
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 80;
            abi.r3 = 84;
            self.indirect(abi, abi.r11, 0x82BA0F4C)?;
        }
        Some(())
    }

    pub(super) unsafe fn release_display_packet_buffers(&self, abi: &mut DisplayAbi) -> Option<()> {
        const BUFFER_FLAGS: u32 = 612;
        const ALLOCATION_ID: u32 = 616;
        abi.r31 = abi.r3 + 23360;
        abi.r3 = self.word(abi.r3, 23952);
        if !abi.compare(abi.r3, 0).is_eq() {
            abi.r11 = self.word(abi.r31, BUFFER_FLAGS) & 0x0800_0000;
            if abi.condition(abi.r11).is_eq() {
                self.release_physical_packet(abi, 0x82BA13BC)?;
            } else {
                abi.r4 = RECORD_TAG;
                self.call(abi, Service::FreeTaggedResource, 0x82BA13C8)?;
            }
        }

        abi.r30 = POOL_TAG;
        for (slot, tagged, physical) in [(0, 0x82BA13F4, 0x82BA1404), (4, 0x82BA1430, 0x82BA1440)] {
            abi.r3 = self.word(abi.r31, slot);
            if !abi.compare(abi.r3, 0).is_eq() {
                let flags = (self.word(abi.r31, BUFFER_FLAGS) as u32) << (slot / 2);
                let kind = (flags as i32) >> 30;
                abi.r11 = kind as i64 as u64;
                abi.carry = (flags as i32) < 0 && flags & 0x3fff_ffff != 0;
                match abi.compare(abi.r11, 1) {
                    Ordering::Less => self.release_physical_packet(abi, physical)?,
                    Ordering::Equal => {
                        abi.r4 = abi.r30;
                        self.call(abi, Service::FreeTaggedResource, tagged)?;
                    }
                    Ordering::Greater => {}
                }
            }
        }

        abi.r5 = 620;
        abi.r30 = self.word(abi.r31, ALLOCATION_ID);
        abi.r4 = 0;
        abi.r3 = abi.r31;
        self.call(abi, Service::FillMemory, 0x82BA1454)?;
        abi.r11 = abi.r31 + 20;
        self.put(abi.r31, ALLOCATION_ID, abi.r30);
        abi.r9 = u64::MAX;
        abi.r10 = 41;
        abi.ctr = abi.r10;
        for _ in 0..41 {
            self.put(abi.r11, 0, abi.r9);
            abi.r11 += 4;
            abi.ctr = abi.ctr.wrapping_sub(1);
        }
        Some(())
    }

    unsafe fn release_physical_packet(&self, abi: &mut DisplayAbi, resume: u32) -> Option<()> {
        abi.r4 = abi.r3;
        abi.r3 = 2;
        self.call(abi, Service::FreeDisplayPhysicalMemory, resume)
    }

    pub(super) unsafe fn retrain_display_memory(&self, abi: &mut DisplayAbi) -> Option<()> {
        const MEMORY_LOCK: u32 = 2580;
        abi.r31 = abi.r3;
        abi.r30 = abi.r4;
        abi.r29 = abi.r5;
        self.call(abi, Service::EnterDisplayCriticalRegion, 0x82BA864C)?;
        abi.r28 = DEVICE_GLOBALS;
        abi.r3 = self.word(abi.r28, MEMORY_LOCK);
        self.call(abi, Service::AcquireDisplayMemoryLock, 0x82BA8658)?;
        if !abi.compare_signed(abi.r29, 0).is_eq() {
            abi.r3 = 0;
            self.call(abi, Service::PrepareDisplayMemoryTraining, 0x82BA8668)?;
        }
        abi.r11 = 0;
        self.put(self.stack, 84, 0);
        self.put(self.stack, 80, 0);
        self.run_display_memory_training(abi, 0x82BA8690)?;
        if !abi.condition(abi.r3).is_eq() {
            self.commit_display_memory_training(abi)?;
        }
        abi.r3 = self.word(abi.r28, MEMORY_LOCK);
        self.call(abi, Service::ReleaseDisplayMemoryLock, 0x82BA8704)?;
        self.call(abi, Service::LeaveDisplayCriticalRegion, 0x82BA8708)?;
        abi.r3 = 1;
        Some(())
    }

    unsafe fn run_display_memory_training(&self, abi: &mut DisplayAbi, resume: u32) -> Option<()> {
        abi.r8 = 2048;
        abi.r7 = self.stack + 96;
        abi.r6 = self.stack + 84;
        abi.r5 = 4096;
        abi.r4 = self.stack + 80;
        abi.r3 = abi.r30;
        self.call(abi, Service::TrainDisplayMemory, resume)
    }

    unsafe fn commit_display_memory_training(&self, abi: &mut DisplayAbi) -> Option<()> {
        if abi.compare_signed(abi.r29, 0).is_eq() {
            abi.r3 = abi.r31;
            self.call(abi, Service::FlushDevice, 0x82BA86A8)?;
        }
        loop {
            abi.r4 = 4096;
            abi.r3 = abi.r31;
            self.call(abi, Service::ReserveVideoCommands, 0x82BA86B4)?;
            abi.r11 = abi.r3.wrapping_add(4);
            self.put(self.stack, 80, abi.r11);
            self.run_display_memory_training(abi, 0x82BA86D8)?;
            abi.r29 = abi.r3;
            abi.r11 = self.word(self.stack, 80).wrapping_sub(4);
            abi.r3 = abi.r31;
            self.put(self.stack, 80, abi.r11);
            self.put(abi.r31, 48, abi.r11);
            self.call(abi, Service::FlushDevice, 0x82BA86F4)?;
            if abi.compare_signed(abi.r29, 0).is_eq() {
                return Some(());
            }
        }
    }

    pub(super) unsafe fn append_display_fence(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r11 = self.word(abi.r31, 21648);
        if !abi.compare(abi.r11, 2).is_eq() {
            return Some(());
        }
        abi.r11 = self.word(abi.r31, 21656);
        abi.r11 = if abi.compare(abi.r11, 3).is_eq() {
            0
        } else {
            abi.r11 + 1
        };
        abi.r10 = self.word(abi.r31, 21652);
        if abi.compare(abi.r11, abi.r10).is_eq() {
            return Some(());
        }
        abi.r30 = u64::from((abi.r11 as u32) << 1);
        if abi.compare_signed(abi.r4, 0).is_eq() {
            abi.r30 += 1;
        }
        abi.r11 = self.word(abi.r31, 56);
        abi.r3 = self.word(abi.r31, 48);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = abi.r31;
            self.call(abi, Service::SynchronizeDevice, 0x82BA81E0)?;
        }
        abi.r11 = (-1073610752_i64 as u64) | 22528;
        abi.r10 = (-2147483648_i64 as u64) | 3;
        self.append_word(&mut abi.r3, abi.r11);
        self.append_word(&mut abi.r3, abi.r10);
        abi.r8 = (-559087616_i64 as u64) | 48879;
        let buffer_address = self.word(abi.r31, 21644) + u64::from((abi.r30 as u32) << 2);
        abi.r9 = u64::from((buffer_address as u32).rotate_left(12) & 0xfff);
        abi.r10 = buffer_address & 0x1fff_ffff;
        abi.r11 = (((abi.r9 + 512) & 0x1000) + abi.r10) | 2;
        self.append_word(&mut abi.r3, abi.r11);
        self.append_word(&mut abi.r3, abi.r8);
        self.put(abi.r31, 48, abi.r3);
        Some(())
    }

    pub(super) unsafe fn initialize_display_packet_buffers(
        &self,
        abi: &mut DisplayAbi,
    ) -> Option<()> {
        abi.r30 = abi.r3;
        for (field, bytes, tag, resume) in [
            (21636, 1952, -1551892480_i64 as u64, 0x82BA8270),
            (21640, 64, RECORD_TAG, 0x82BA829C),
        ] {
            abi.r11 = self.word(abi.r30, field);
            if abi.compare(abi.r11, 0).is_eq() {
                abi.r4 = tag;
                abi.r3 = bytes;
                self.call(abi, Service::AllocateDisplayPacket, resume)?;
                abi.cr0 = abi.flags((abi.r3 as u32).cmp(&0));
                if abi.r3 as u32 == 0 {
                    abi.r3 = 0;
                    return Some(());
                }
                self.put(abi.r30, field, abi.r3);
            }
        }
        abi.r27 = 0;
        abi.r28 = 0;
        for _ in 0..4 {
            self.initialize_display_packet(abi)?;
            abi.r28 += 16;
            abi.r27 += 480;
            abi.compare_signed(abi.r28, 64);
        }
        abi.r3 = 1;
        Some(())
    }

    unsafe fn initialize_display_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = self.word(abi.r30, 21640);
        abi.r10 = self.word(abi.r30, 21636);
        abi.r31 = abi.r11 + abi.r28;
        abi.r29 = abi.r27 + abi.r10;
        if abi.condition(abi.r31).is_eq() {
            abi.r4 = RECORD_TAG;
            abi.r3 = 16;
            self.call(abi, Service::AllocateDisplayPacket, 0x82BA82D0)?;
            abi.r31 = abi.r3;
            if abi.condition(abi.r31).is_eq() {
                return Some(());
            }
        }
        if abi.compare(abi.r29, 0).is_eq() {
            abi.r4 = -1568669696_i64 as u64;
            abi.r3 = 480;
            self.call(abi, Service::AllocateDisplayPacket, 0x82BA8330)?;
            abi.cr0 = abi.flags((abi.r3 as u32).cmp(&0));
            self.put(abi.r31, 4, abi.r3);
            if abi.r3 as u32 == 0 {
                abi.r4 = RECORD_TAG;
                abi.r3 = abi.r31;
                return self.call(abi, Service::FreeTaggedResource, 0x82BA8348);
            }
        } else {
            self.put(abi.r31, 4, abi.r29);
        }
        abi.r3 = self.word(abi.r31, 4);
        abi.r5 = 0;
        abi.r4 = abi.r3 + 480;
        self.call(abi, Service::FlushDisplayPacketMemory, 0x82BA82F4)?;
        abi.r11 = 1;
        abi.r10 = 0;
        self.put(abi.r31, 8, abi.r30);
        self.put(abi.r31, 0, abi.r11);
        self.put(abi.r31, 12, abi.r10);
        Some(())
    }

    pub(super) unsafe fn service_display_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r30 = 0;
        let device = abi.r31;
        abi.r10 = self.word(device, 16720);
        abi.r11 = abi.r10 & 0x400;
        if !abi.condition(abi.r11).is_eq() {
            let callback = self.display_packet_callback(abi, 16);
            self.indirect(abi, callback, 0x82BA83A4)?;
            self.put(device, 16724, abi.r3);
            self.put(device, 16720, abi.r30);
        } else {
            abi.r11 = abi.r10 & 0x100;
            if !abi.condition(abi.r11).is_eq() {
                let callback = self.display_packet_callback(abi, 12);
                abi.r9 = scaler_coefficients::SCALER_RATIOS;
                abi.r4 = u64::from((abi.r10 as u32).rotate_left(20)) & 0x0ff0_0000;
                abi.r3 = abi.r9 - 17200;
                self.indirect(abi, callback, 0x82BA8540)?;
                self.put(device, 16724, abi.r3);
                if abi.condition(abi.r3).is_lt() {
                    self.put(device, 16720, abi.r30);
                } else {
                    abi.r11 = self.word(device, 16720);
                    abi.r10 = 1;
                    abi.r11 = (abi.r11 & !0x100) | 0x400;
                    self.put(device, 16720, abi.r11);
                }
            }
        }
        self.refresh_display_packet_timing(abi)?;
        if abi.compare(abi.r11, 1).is_eq() {
            self.start_display_packet_queue(abi)?;
        } else if abi.compare(abi.r11, 2).is_eq() {
            self.rotate_display_packet_queue(abi)?;
        }
        abi.r3 = device;
        self.call(abi, Service::PublishDisplayPacketStatus, 0x82BA85EC)?;
        let slot = self.word(DEVICE_GLOBALS, PRIMARY_HANDLER);
        abi.r11 = self.word(slot, 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(abi.r11, 4);
            if !abi.compare(abi.r11, 0).is_eq() {
                abi.r3 = 0;
                self.indirect(abi, abi.r11, 0x82BA8618)?;
            }
        }
        Some(())
    }

    unsafe fn display_packet_callback(&self, abi: &mut DisplayAbi, offset: u32) -> u64 {
        let handler = self.word(DEVICE_GLOBALS, EVENT_HANDLER);
        abi.r11 = self.word(handler, 0);
        abi.r11 = if abi.compare(abi.r11, 0).is_eq() {
            abi.r30
        } else {
            self.word(abi.r11, 32)
        };
        abi.r11 = self.word(abi.r11, offset);
        abi.r11
    }

    unsafe fn refresh_display_packet_timing(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r11 = self.word(device, 21584);
        abi.r10 = self.word(device, 21580);
        self.put(self.stack, 80, abi.r11);
        self.put(self.stack, 84, abi.r10);
        self.call(abi, Service::QueryDisplayTimebase, 0)?;
        abi.r10 = self.memory.wide(self.stack as u32, 80);
        self.memory.store_wide(self.stack as u32, 80, abi.r11);
        abi.cr6 = abi.flags((abi.r10 as i64).cmp(&0));
        if abi.r10 != 0 {
            abi.r10 = u64::from(abi.r10 as u32);
            abi.r11 = u64::from(abi.r11 as u32).wrapping_sub(abi.r10);
            self.put(device, 21576, abi.r11);
        }
        abi.r8 = self.memory.wide(device as u32, 21600);
        abi.r10 = self.memory.wide(device as u32, 21608);
        abi.r9 = self.word(self.stack, 80);
        abi.r7 = self.word(self.stack, 84);
        abi.r11 = self.word(device, 21648);
        self.put(device, 21616, abi.r8);
        self.memory.store_wide(device as u32, 21600, abi.r30);
        abi.compare(abi.r11, 1);
        self.put(device, 21584, abi.r9);
        self.put(device, 21580, abi.r7);
        self.put(device, 21620, abi.r10);
        self.memory.store_wide(device as u32, 21608, abi.r30);
        Some(())
    }

    unsafe fn start_display_packet_queue(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r3 = device;
        self.call(abi, Service::InitializeDisplayPacketBuffers, 0x82BA841C)?;
        abi.r11 = abi.r3 & 255;
        if abi.condition(abi.r11).is_eq() {
            self.put(device, 21648, abi.r30);
            return Some(());
        }
        abi.r5 = 240;
        abi.r4 = 0;
        abi.r3 = self.stack + 96;
        self.call(abi, Service::FillMemory, 0x82BA8434)?;
        for (offset, value) in [
            (156, 8),
            (160, 13),
            (164, 37),
            (312, 19),
            (316, 19),
            (320, 6),
            (324, 25),
            (96, abi.r30),
            (100, 1),
            (328, 26),
            (212, 200),
            (140, 30),
        ] {
            self.put(self.stack, offset, value);
        }
        abi.r11 = 26;
        abi.r10 = u64::from(self.memory.byte(device as u32, 10942)) & 1;
        abi.r9 = 30;
        abi.r8 = 200;
        abi.r7 = 1;
        if abi.condition(abi.r10).is_eq() {
            self.enable_display_packet_clock(abi, 0x82BA84B0, 0x82BA84B8)?;
        }
        abi.r5 = 0;
        abi.r4 = self.stack + 96;
        abi.r3 = device;
        self.call(abi, Service::QueueDisplayPacketSetup, 0x82BA84D4)?;
        abi.r11 = self.word(device, 21644);
        self.put(device, 21652, abi.r30);
        self.put(device, 21656, abi.r30);
        if abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(device, 21636) + 1920;
            self.put(device, 21644, abi.r11);
        }
        abi.r11 = 2;
        self.put(device, 21648, abi.r11);
        Some(())
    }

    unsafe fn enable_display_packet_clock(
        &self,
        abi: &mut DisplayAbi,
        flush: u32,
        enable: u32,
    ) -> Option<()> {
        let device = abi.r31;
        abi.r11 = u64::from(self.memory.byte(device as u32, 10942)) & 1;
        if !abi.compare(abi.r11, 1).is_eq() {
            abi.r3 = device;
            self.call(abi, Service::FlushDevice, flush)?;
            abi.r3 = 0;
            self.call(abi, Service::EnableDisplayClockGate, enable)?;
        }
        abi.r11 = u64::from(self.memory.byte(device as u32, 10942)) | 1;
        self.put_byte(device, 10942, abi.r11);
        Some(())
    }

    unsafe fn rotate_display_packet_queue(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r11 = u64::from(self.memory.byte(device as u32, 10942)) & 1;
        if abi.condition(abi.r11).is_eq() {
            self.enable_display_packet_clock(abi, 0x82BA8598, 0x82BA85A0)?;
        }
        abi.r11 = self.word(device, 21656);
        if !abi.compare(abi.r11, 3).is_eq() {
            abi.r30 = abi.r11 + 1;
        }
        abi.r11 = self.word(device, 21652);
        if !abi.compare(abi.r30, abi.r11).is_eq() {
            abi.r10 = self.word(device, 21640);
            abi.r11 = u64::from((abi.r30 as u32) << 4);
            abi.r5 = 0;
            abi.r4 = abi.r10 + abi.r11;
            abi.r3 = device;
            self.call(abi, Service::QueueDisplayPacketRecord, 0x82BA85E0)?;
            self.put(device, 21656, abi.r30);
        }
        Some(())
    }

    pub(super) unsafe fn publish_display_packet_status(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        self.call(abi, Service::ReadDisplayCapabilities, 0x82BA7BFC)?;
        abi.r11 = abi.r3 & 0x20;
        if !abi.condition(abi.r11).is_eq() {
            abi.r3 = abi.r31;
            self.call(abi, Service::RefreshDisplayPacketStatus, 0x82BA7C0C)?;
        }
        abi.r5 = 60;
        abi.r4 = 0;
        abi.r3 = self.stack + 84;
        self.call(abi, Service::FillMemory, 0x82BA7C1C)?;
        let device = abi.r31;
        abi.r30 = DEVICE_GLOBALS;
        abi.r4 = DRIVER_DATA;
        abi.r5 = DRIVER_DATA;
        abi.r6 = DRIVER_DATA;
        abi.r7 = DRIVER_DATA + 21064;
        abi.r8 = DRIVER_DATA + 20920;
        abi.r9 = DRIVER_DATA + 25168;
        abi.r10 = self.word(abi.r30, EVENT_HANDLER);
        for (offset, value) in [
            (80, self.word(device, 16560)),
            (84, 7645),
            (88, 1),
            (92, 4),
            (104, DRIVER_DATA + 31704),
            (108, device),
            (128, abi.r8),
            (132, abi.r7),
            (136, DRIVER_DATA + 21160),
            (140, abi.r9),
        ] {
            self.put(self.stack, offset, value);
        }
        let flags = u64::from(self.memory.byte(device as u32, 10943));
        self.put_byte(device, 10943, flags | 2);
        abi.r11 = self.word(abi.r10, 0);
        if abi.compare(abi.r11, 0).is_eq() {
            abi.r3 = 0;
        } else {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 80;
            abi.r3 = 82;
            self.indirect(abi, abi.r11, 0x82BA7CB0)?;
            abi.r10 = self.word(abi.r30, EVENT_HANDLER);
        }
        if abi.compare(abi.r3, 0).is_eq() {
            self.publish_packet_status_fallback(abi)?;
        }
        abi.r11 = self.word(self.stack, 120) >> 2;
        abi.r8 = self.word(self.stack, 124);
        abi.r10 = u64::from(self.memory.byte(device as u32, 10943)) & 253;
        abi.condition(abi.r10);
        abi.r9 = (self.word(device, 21536) & !0x4000_0000) | ((abi.r11 & 1) << 30);
        self.put_byte(device, 10943, abi.r10);
        self.put(device, 21540, abi.r8);
        self.put(device, 21536, abi.r9);
        Some(())
    }

    unsafe fn publish_packet_status_fallback(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, PRIMARY_HANDLER), 0);
        let default = abi.compare(abi.r11, 0).is_eq();
        abi.r11 = self.word(if default { abi.r10 } else { abi.r11 }, 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            if default {
                abi.r11 = self.word(abi.r11, 24);
            }
            abi.r4 = self.word(abi.r31, 16560);
            abi.r3 = 46;
            self.indirect(abi, abi.r11, 0x82BA7D08)?;
        }
        Some(())
    }
}
