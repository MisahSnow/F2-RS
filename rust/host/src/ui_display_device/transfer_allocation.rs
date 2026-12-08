//! Allocate the display debug transfer buffers and build their scaler descriptor.

use super::scaler_coefficients::{single, SCALER_RATIOS, SINE_PARAMETERS};
use super::*;

impl DisplayDevice {
    pub(super) unsafe fn initialize_display_transfer(&self, abi: &mut DisplayAbi) -> Option<()> {
        let queue = abi.r3 + 23360;
        let descriptor = abi.r4;
        abi.r31 = queue;
        self.put(self.stack, 580, abi.r5);
        self.put(self.stack, 96, queue);
        self.put(self.stack, 120, queue + 368);
        let flags = self.word(queue, 604) & 0x1fff_ffff;
        self.put(queue, 604, flags);
        // The guest masks off the mode bits before using them to select the template.
        abi.carry = false;
        abi.condition(0);
        let dimensions = self.word(descriptor, 36) as u32;
        let samples = (((self.word(descriptor, 40) as u32).rotate_left(2)) & 2) + 1;
        let width = (dimensions & 0x1fff) + samples;
        let height = ((dimensions >> 13) & 0x1fff) + samples;
        let width_aligned = (width + 31) & 0xffe0;
        let height_aligned = (height + 31) & 0xffe0;
        for (offset, value) in [
            (368, width),
            (370, height),
            (372, width_aligned),
            (374, height_aligned),
        ] {
            self.put_half(queue, offset, value as u16);
        }
        self.initialize_display_transfer_template(abi, width_aligned)?;
        let area = width_aligned.wrapping_mul(height_aligned);
        self.put(queue, 376, u64::from(area.rotate_left(27) & 0x07ff_ffe0));
        if !self.size_display_transfer_buffers(abi)? {
            abi.r3 = (-2147483648_i64 as u64) | 16389;
            return Some(());
        }
        self.allocate_display_transfer_buffers(abi)
    }

    unsafe fn initialize_display_transfer_template(
        &self,
        abi: &mut DisplayAbi,
        aligned_width: u32,
    ) -> Option<()> {
        const TEMPLATE: u64 = -2113339392_i64 as u64 + 24724;
        let queue = abi.r31;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let read = |address, offset| self.load_float(address, offset);
        let initial_scale = read(DEVICE_GLOBALS, 3216);
        let multiplier = read(DEVICE_GLOBALS, 3144);
        let x = read(TEMPLATE, 13356);
        let y = single(x / single(f64::from(aligned_width)));
        let weighted_width = single(single(f64::from(aligned_width)) * multiplier);
        let low = read(TEMPLATE, 19348);
        let high = read(TEMPLATE, 21580);
        let base = read(TEMPLATE, 13344);
        let source_x = read(SCALER_RATIOS, 1936);
        let source_y = read(SCALER_RATIOS, 1940);
        let origin_x = read(TEMPLATE, 21560);
        let origin_y = read(TEMPLATE, 21572);
        let start_x = read(TEMPLATE, 22708);
        let start_y = read(TEMPLATE, 23068);
        let alignment_scale = read(TEMPLATE, 0);
        let coefficient_scale = read(DEVICE_GLOBALS, 3128);
        let coefficient_bias = read(SINE_PARAMETERS, (-27400_i32) as u32);
        let final_scale = read(SCALER_RATIOS, 1076);
        let low_word = |value: f64| (value as f32).to_bits();
        let scratch_88 = self.word(self.stack, 88) as u32;
        let scratch_92 = self.word(self.stack, 92) as u32;
        let scratch_104 = self.word(self.stack, 104) as u32;
        let scratch_108 = self.word(self.stack, 108) as u32;

        for (offset, lanes) in [
            (408, [y, x, multiplier, initial_scale]),
            (472, [source_y, source_x, base, base]),
            (488, [base, x, origin_y, origin_x]),
            (504, [base, alignment_scale, start_x, start_y]),
            (520, [coefficient_scale, x, coefficient_bias, low]),
            (536, [weighted_width, y, high, low]),
            (552, [final_scale, base, multiplier, base]),
        ] {
            for (lane, element) in lanes.into_iter().enumerate() {
                self.put(
                    queue,
                    offset + (lane as u32) * 4,
                    u64::from(low_word(element)),
                );
            }
        }
        for word in 0..12 {
            self.put(
                queue,
                424 + word * 4,
                self.word(TEMPLATE, (-860i32) as u32 + word * 4),
            );
        }

        for (offset, value) in [
            (80, self.stack + 84),
            (84, u64::from(low_word(final_scale))),
            (92, u64::from(low_word(base))),
            (96, u64::from(low_word(multiplier))),
            (100, 12),
            (112, 48),
        ] {
            self.put(self.stack, offset, value);
        }
        self.memory
            .store_wide(self.stack as u32, 120, u64::from(aligned_width));
        abi.vectors[0] = [0, 0, 0, low_word(base)];
        abi.vectors[8] = [
            low_word(initial_scale),
            low_word(multiplier),
            low_word(x),
            low_word(y),
        ];
        abi.vectors[9] = [
            0,
            scratch_108,
            low_word(initial_scale),
            low_word(multiplier),
        ];
        abi.vectors[10] = [0, scratch_92, scratch_88, low_word(x)];
        abi.vectors[11] = [
            low_word(low),
            low_word(coefficient_bias),
            low_word(x),
            low_word(coefficient_scale),
        ];
        abi.vectors[12] = [
            low_word(base),
            low_word(multiplier),
            low_word(base),
            low_word(final_scale),
        ];
        abi.vectors[13] = [
            scratch_108,
            scratch_104,
            low_word(base),
            low_word(multiplier),
        ];

        abi.f0 = base.to_bits();
        abi.f8 = alignment_scale.to_bits();
        abi.f9 = start_x.to_bits();
        abi.f10 = coefficient_bias.to_bits();
        abi.f11 = coefficient_scale.to_bits();
        abi.f12 = multiplier.to_bits();
        abi.f13 = final_scale.to_bits();
        abi.r3 = u64::from((self.stack + 84) as u32);
        abi.r4 = SCALER_RATIOS;
        abi.r5 = self.stack + 96;
        abi.r6 = self.stack + 84;
        abi.r7 = self.stack + 92;
        abi.r8 = self.stack + 84;
        abi.r9 = queue + 504;
        // The callee-saved registers below are live until the allocation substeps.
        abi.r14 = DEVICE_GLOBALS;
        abi.r15 = self.stack + 96;
        abi.r16 = self.stack + 92;
        abi.r17 = self.stack + 84;
        abi.r18 = SINE_PARAMETERS - 2164;
        abi.r19 = self.stack + 96;
        abi.r20 = self.stack + 84;
        abi.r21 = self.stack + 96;
        abi.r22 = self.stack + 84;
        abi.r23 = self.stack + 96;
        abi.r24 = self.stack + 84;
        abi.r25 = self.stack + 96;
        abi.r26 = self.stack + 84;
        abi.r27 = self.stack + 84;
        abi.r28 = self.stack + 96;
        abi.r29 = self.stack + 84;
        abi.r30 = TEMPLATE - 860;
        Some(())
    }

    unsafe fn size_display_transfer_buffers(&self, abi: &mut DisplayAbi) -> Option<bool> {
        let queue = abi.r31;
        let path = self.stack + 128;
        abi.r9 = self.word(queue, 376);
        abi.r11 = self.word(self.stack, 112);
        abi.r5 = 260;
        abi.r8 = self.word(self.stack, 100);
        abi.r3 = path;
        abi.r11 = (abi.r9 as i32 as i64 * abi.r11 as i32 as i64) as u64;
        abi.r4 = self.word(self.stack, 580);
        abi.r10 = self.word(TITLE_NOTIFICATIONS, 22116);
        abi.r11 = abi.r11.wrapping_add(511);
        abi.r9 = (abi.r9 as i32 as i64 * abi.r8 as i32 as i64) as u64;
        self.put(queue, 388, abi.r9);
        abi.r11 = u64::from((abi.r11 as u32).rotate_left(23) & 0xffff);
        abi.r30 = abi.r10.rotate_left(20);
        self.put_half(queue, 14, abi.r11 as u16);
        abi.r11 += 172;
        abi.r25 = u64::from((abi.r11 as u32) << 9);
        self.call(abi, Service::CopyDisplayMessage, 0x82BA1F04)?;
        abi.r26 = 0;
        abi.r11 = path;
        self.put_byte(self.stack, 387, abi.r26);
        abi.r10 = abi.r11;
        loop {
            abi.r9 = u64::from(self.memory.byte(abi.r11 as u32, 0));
            abi.r11 = abi.r11.wrapping_add(1);
            if abi.compare(abi.r9, 0).is_eq() {
                break;
            }
        }
        abi.r11 = abi.r11.wrapping_sub(abi.r10).wrapping_sub(1);
        abi.r10 = path;
        abi.r9 = path;
        abi.r11 = u64::from(abi.r11 as u32).wrapping_add(path).wrapping_sub(1);
        if !abi.compare(abi.r11, abi.r9).is_lt() {
            loop {
                abi.r10 = u64::from(self.memory.byte(abi.r11 as u32, 0));
                if abi.compare(abi.r10, 92).is_eq() {
                    break;
                }
                abi.r11 = abi.r11.wrapping_sub(1);
                abi.r10 = path;
                if abi.compare(abi.r11, abi.r10).is_lt() {
                    break;
                }
            }
        }
        self.put_byte(abi.r11, 1, abi.r26);
        abi.r6 = 0;
        abi.r5 = 0;
        abi.r4 = self.stack + 120;
        abi.r3 = path;
        self.call(abi, Service::QueryDisplayTransferSpace, 0x82BA1F7C)?;
        if !abi.condition(abi.r3).is_eq() {
            abi.r10 = 41943040;
            abi.r11 = self.memory.wide(self.stack as u32, 120);
            abi.r9 = abi.r30 + abi.r10;
            abi.cr6 = abi.flags(abi.r11.cmp(&abi.r9));
            if abi.r11 < abi.r9 {
                abi.cr6 = abi.flags(abi.r11.cmp(&abi.r10));
                if abi.r11 > abi.r10 {
                    abi.r10 = -41943040_i64 as u64;
                    abi.r30 = abi.r11.wrapping_add(abi.r10);
                } else {
                    abi.r30 = abi.r26;
                }
            }
        }
        abi.r11 = (abi.r25 + 2048) & 0xffff_ffff;
        let capacity = abi.r11.cmp(&abi.r30);
        abi.cr6 = abi.flags(capacity);
        Some(!capacity.is_gt())
    }

    unsafe fn allocate_display_transfer_buffers(&self, abi: &mut DisplayAbi) -> Option<()> {
        let queue = abi.r31;
        abi.r9 = self.word(queue, 596);
        abi.r8 = 4293918720;
        abi.r10 = u64::from(abi.r30 as u32);
        abi.r11 = abi.r30 + u64::from((-1114112_i32 as u32) | 65535);
        abi.r28 = abi.r26;
        abi.r11 = u64::from((abi.r11 / abi.r8) as u32);
        abi.r27 = u64::MAX;
        abi.r9 = (abi.r9 & !0xfc000) | ((abi.r11 << 14) & 0xfc000);
        abi.r11 = u64::from((abi.r9 as u32).rotate_left(18) & 0x3f);
        self.put(queue, 596, abi.r9);
        abi.r11 = (abi.r11.wrapping_sub(1) << 20) & 0xfff0_0000;
        abi.r11 += abi.r10;
        self.put(queue, 384, abi.r11);

        while abi.r28 < 2 {
            let first = abi.compare(abi.r28, 0).is_eq();
            let use_saved_address = if first {
                false
            } else {
                abi.r11 = self.word(queue, 612);
                abi.r29 = abi.r26;
                abi.carry = abi.r11 & 0x8000_0000 != 0 && abi.r11 & 0x3fff_ffff != 0;
                abi.r11 = ((abi.r11 as i32) >> 30) as i64 as u64;
                abi.compare_signed(abi.r11, 2).is_eq()
            };
            if !use_saved_address {
                abi.r29 = self.word(queue, 616);
            }
            abi.r8 = 4096;
            abi.r7 = abi.r27;
            abi.r6 = 0;
            abi.r5 = 1028;
            abi.r4 = abi.r25;
            abi.r3 = 2;
            abi.r30 = abi.r26;
            self.call(abi, Service::AllocateDisplayPhysicalMemory, 0x82BA2058)?;
            if abi.condition(abi.r3).is_eq() {
                abi.r4 = -1182793728_i64 as u64;
                abi.r3 = abi.r25;
                self.call(abi, Service::AllocateDisplayPacket, 0x82BA206C)?;
                if !abi.condition(abi.r3).is_eq() {
                    abi.r30 = 1;
                } else if !abi.compare(abi.r29, 0).is_eq() {
                    abi.r3 = abi.r29;
                    abi.r30 = 2;
                }
            }
            abi.r11 = u64::from((abi.r28 as u32) << 2);
            let missing = abi.compare(abi.r3, 0).is_eq();
            self.put(queue, abi.r11 as u32, abi.r3);
            if missing {
                abi.r3 = (-2147024896_i64 as u64) | 14;
                return Some(());
            }
            abi.r11 = self.word(queue, 612);
            let shift = if abi.compare(abi.r28, 0).is_eq() {
                30
            } else {
                28
            };
            abi.r11 = (abi.r11 & !(3 << shift)) | ((abi.r30 & 3) << shift);
            abi.r28 += 1;
            self.put(queue, 612, abi.r11);
            abi.compare(abi.r28, 2);
        }

        abi.r8 = 4096;
        abi.r7 = abi.r27;
        abi.r6 = 0;
        abi.r5 = 4;
        abi.r4 = 1536;
        abi.r3 = 2;
        self.call(abi, Service::AllocateDisplayPhysicalMemory, 0x82BA20E0)?;
        let missing = abi.condition(abi.r3).is_eq();
        self.put(queue, 592, abi.r3);
        if missing {
            abi.r4 = RECORD_TAG;
            abi.r3 = 1536;
            self.call(abi, Service::AllocateDisplayPacket, 0x82BA2104)?;
            self.put(queue, 592, abi.r3);
            if abi.condition(abi.r3).is_eq() {
                abi.r3 = (-2147024896_i64 as u64) | 14;
                return Some(());
            }
            abi.r11 = self.word(queue, 612) | 0x0800_0000;
        } else {
            abi.r11 = self.word(queue, 612) & !0x0800_0000;
        }
        self.put(queue, 612, abi.r11);
        abi.r3 = 0;
        abi.r11 = u64::from(self.memory.byte(queue as u32, 608)) | 16;
        self.put_byte(queue, 608, abi.r11);
        Some(())
    }
}
