//! Resolve video rectangles and build the display scaler's command packets.

use super::scaler_coefficients::single;
use super::scaler_filter::round_filter;
use super::*;

const VIDEO_WIDTH: u32 = 21544;
const VIDEO_HEIGHT: u32 = 21548;
const SCALED_WIDTH: u32 = 21552;
const COMMAND_CURSOR: u32 = 48;
const COMMAND_LIMIT: u32 = 56;
const SCALER_FORMAT: u32 = 21680;
const RECTANGLE_BYTES: u64 = 56;

pub(super) fn insert_high_half(low: u64, high: u64) -> u64 {
    (low & !0xffff_0000) | ((high & 0xffff) << 16)
}

fn word_bytes(words: u64) -> u64 {
    u64::from((words as u32).wrapping_shl(2))
}

fn half_width(width: u64) -> u64 {
    u64::from((width as u32) >> 1)
}

impl DisplayDevice {
    pub(super) unsafe fn resolve_video_rectangle(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        let rectangle = abi.r6;
        let destination = abi.r7;
        abi.r31 = rectangle;
        abi.r27 = destination;
        abi.r10 = self.stack + 80;
        abi.r26 = device;
        abi.r9 = self.word(rectangle, 4);
        abi.r11 = self.word(rectangle, 0);
        abi.r8 = self.word(rectangle, 8);
        abi.r7 = self.word(rectangle, 12);
        self.put(abi.r10, 4, abi.r9);
        self.put(abi.r10, 0, abi.r11);
        self.put(abi.r10, 8, abi.r8);
        self.put(abi.r10, 12, abi.r7);
        abi.r10 = self.word(self.stack, 80);
        let left_is_zero = abi.compare_signed(abi.r10, 0).is_eq();
        abi.r9 = self.word(self.stack, 84);
        if left_is_zero {
            abi.r11 = self.word(self.stack, 88);
            if abi.compare_signed(abi.r11, 0).is_eq() && abi.compare_signed(abi.r9, 0).is_eq() {
                abi.r11 = self.word(self.stack, 92);
                if abi.compare_signed(abi.r11, 0).is_eq() {
                    self.put(self.stack, 88, abi.r4);
                    self.put(self.stack, 92, abi.r5);
                }
            }
        }

        abi.r11 = self.word(rectangle, 16);
        abi.r8 = self.word(self.stack, 88);
        abi.r7 = self.word(self.stack, 92);
        let default_width = abi.compare(abi.r11, 0).is_eq();
        abi.r10 = abi.r8.wrapping_sub(abi.r10);
        abi.r29 = abi.r7.wrapping_sub(abi.r9);
        abi.r28 = if default_width {
            self.word(device, VIDEO_WIDTH)
        } else {
            abi.r11
        };
        abi.r30 = self.word(rectangle, 20);
        if abi.compare(abi.r30, 0).is_eq() {
            self.resolve_video_height(abi, device)?;
        }
        abi.r5 = RECTANGLE_BYTES;
        abi.r4 = rectangle;
        abi.r3 = destination;
        self.call(abi, Service::CopyMemory, 0x82BA4CF0)?;
        abi.r11 = self.stack + 80;
        self.put(destination, 16, abi.r28);
        self.put(destination, 20, abi.r30);
        abi.r10 = self.word(abi.r11, 0);
        abi.r9 = self.word(abi.r11, 4);
        abi.r8 = self.word(abi.r11, 8);
        abi.r11 = self.word(abi.r11, 12);
        for (offset, value) in [(0, abi.r10), (4, abi.r9), (8, abi.r8), (12, abi.r11)] {
            self.put(destination, offset, value);
        }
        Some(())
    }

    unsafe fn resolve_video_height(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        abi.r11 = self.word(device, 13588);
        abi.r9 = ((abi.r28 as i32 as i64) * (abi.r29 as i32 as i64)) as u64;
        abi.r11 &= 1;
        let force_height = !abi.condition(abi.r11).is_eq();
        let width = abi.r10 as u32;
        abi.r30 = (abi.r9 as u32).checked_div(width).map_or(0, u64::from);
        if width == 0 {
            self.call(abi, Service::Trap, 0)?;
        }
        if !force_height {
            self.call(abi, Service::ReadVideoFlags, 0x82BA4CC0)?;
            abi.r11 = abi.r3 & 1;
            if abi.condition(abi.r11).is_eq() && !abi.compare(abi.r30, abi.r29).is_gt() {
                abi.r11 = self.word(device, VIDEO_HEIGHT);
                if !abi.compare(abi.r30, abi.r11).is_gt() {
                    return Some(());
                }
            }
        }
        abi.r30 = self.word(device, VIDEO_HEIGHT);
        Some(())
    }

    pub(super) unsafe fn build_scaler_commands(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r8 = abi.r7;
        abi.r7 = self.stack + 128;
        abi.r31 = device;
        abi.r29 = abi.r4;
        abi.r30 = abi.r5;
        self.call(abi, Service::ResolveVideoRectangle, 0x82BA4D4C)?;

        self.prepare_filter_inputs(abi, device);
        self.call(abi, Service::BuildScalerFilters, 0x82BA4E28)?;
        abi.r5 = -2147483648_i64 as u64;
        abi.r4 = 800;
        abi.r3 = self.stack + 192;
        self.call(abi, Service::FillCommandWords, 0x82BA4E38)?;
        abi.r4 = 220;
        abi.r3 = device;
        self.call(abi, Service::ReserveVideoCommands, 0x82BA4E44)?;
        self.prepare_scaler_packet(abi);
        self.call(abi, Service::InitializeScalerCommands, 0x82BA4EAC)?;
        abi.r29 = word_bytes(abi.r3);
        abi.r4 = self.stack + 192;
        abi.r5 = abi.r29;
        abi.r3 = abi.r30.wrapping_add(4);
        self.call(abi, Service::CopyMemory, 0x82BA4EC0)?;
        abi.r11 = abi.r29.wrapping_add(abi.r30);
        abi.r3 = device;
        self.put(device, COMMAND_CURSOR, abi.r11);
        self.call(abi, Service::SynchronizeDevice, 0x82BA4ED0)
    }

    unsafe fn prepare_filter_inputs(&self, abi: &mut DisplayAbi, device: u64) {
        abi.r9 = self.word(self.stack, 128);
        abi.r11 = self.word(device, SCALED_WIDTH);
        abi.r4 = self.word(self.stack, 132);
        abi.r7 = abi.r9;
        abi.r8 = self.word(device, VIDEO_WIDTH);
        abi.r6 = self.word(self.stack, 136);
        abi.r5 = self.word(self.stack, 140);
        let same_width = abi.compare(abi.r11, abi.r8).is_eq();
        abi.r10 = self.word(self.stack, 144);
        abi.r9 = abi.r6.wrapping_sub(abi.r9);
        abi.r5 = abi.r5.wrapping_sub(abi.r4);
        if !same_width {
            let minimum = abi.r11;
            let maximum = abi.r8;
            if !abi.compare(abi.r10, minimum).is_lt() && !abi.compare(abi.r10, maximum).is_gt() {
                abi.r10 = minimum;
            }
            if !abi.compare(abi.r9, minimum).is_lt() && !abi.compare(abi.r9, maximum).is_gt() {
                abi.r8 = maximum.wrapping_sub(abi.r10);
                abi.r9 = minimum;
                abi.r7 = half_width(abi.r8);
            }
        }

        abi.r8 = self.word(self.stack, 152);
        abi.r11 = half_width(abi.r11.wrapping_sub(abi.r10));
        abi.r6 = self.word(device, VIDEO_HEIGHT);
        abi.r30 = insert_high_half(abi.r30, abi.r29);
        abi.r3 = self.word(self.stack, 168);
        abi.r28 = insert_high_half(0, abi.r10);
        abi.r5 = insert_high_half(abi.r5, abi.r9);
        self.put(self.stack, 116, abi.r8);
        abi.r10 = self.stack + 172;
        abi.r8 = self.word(self.stack, 148);
        abi.r9 = self.stack + 112;
        abi.r27 = abi.r30;
        self.put(self.stack, 112, abi.r3);
        abi.r6 = abi.r6.wrapping_sub(abi.r8);
        self.put(self.stack, 92, abi.r10);
        abi.r29 = abi.r8 & 0xffff;
        self.put(self.stack, 84, abi.r9);
        abi.r8 = half_width(abi.r6);
        abi.r4 = insert_high_half(abi.r4, abi.r7);
        abi.r8 = insert_high_half(abi.r8, abi.r11);
        abi.r11 = self.stack + 992;
        abi.r26 = abi.r8;
        abi.r8 = abi.r27;
        self.put(self.stack, 100, abi.r11);
        abi.r6 = abi.r26;
        abi.r10 = self.stack + 156;
        abi.r9 = self.stack + 116;
        abi.r7 = abi.r29 | abi.r28;
        abi.r3 = device;
    }

    unsafe fn prepare_scaler_packet(&self, abi: &mut DisplayAbi) {
        abi.r9 = self.word(self.stack, 132);
        abi.r11 = self.word(self.stack, 128);
        abi.r7 = 200;
        abi.r10 = self.word(self.stack, 136);
        abi.r25 = abi.r9;
        abi.r8 = self.word(self.stack, 140);
        abi.r30 = abi.r3;
        abi.r6 = abi.r10.wrapping_sub(abi.r11);
        self.put(self.stack, 108, abi.r7);
        abi.r4 = abi.r8.wrapping_sub(abi.r9);
        abi.r10 = self.word(self.stack, 112);
        abi.r7 = self.stack + 992;
        abi.r8 = self.word(self.stack, 116);
        abi.r4 = insert_high_half(abi.r4, abi.r6);
        abi.r6 = self.stack + 172;
        self.put(self.stack, 92, abi.r7);
        abi.r25 = insert_high_half(abi.r25, abi.r11);
        abi.r11 = self.stack + 192;
        self.put(self.stack, 84, abi.r6);
        abi.r9 = self.stack + 156;
        abi.r7 = abi.r27;
        self.put(self.stack, 100, abi.r11);
        abi.r6 = abi.r29 | abi.r28;
        abi.r5 = abi.r26;
        abi.r3 = abi.r25;
    }

    pub(super) unsafe fn apply_display_scaler_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        abi.r23 = abi.r5;
        abi.r20 = abi.r6;
        abi.r18 = abi.r8;
        abi.r19 = abi.r9;
        abi.r11 = abi.r4 & 1;
        let reset = !abi.condition(abi.r11).is_eq();
        abi.r21 = 0;
        if reset {
            abi.r30 = device + 21808;
            abi.r3 = abi.r30;
            abi.r4 = 0;
            abi.r5 = 1536;
            self.call(abi, Service::FillMemory, 0x82BA6290)?;
            abi.r11 = 1;
            self.put(device, 23344, 1);
            abi.r4 = abi.r30;
            abi.r3 = device;
            self.call(abi, Service::ClearScalerCoefficients, 0x82BA62A4)?;
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA62AC)?;
            abi.r3 = 0;
            return Some(());
        }

        abi.r11 = self.word(abi.r23, 0).wrapping_add(abi.r7);
        abi.r10 = (u64::from((abi.r11 as u32) >> 20) + 512) & 0x1000;
        abi.r11 = (abi.r11 & 0x1fff_ffff) + abi.r10;
        abi.r30 = abi.r11.wrapping_sub(0x4000_0000);
        let packet = abi.r30;
        abi.r11 = self.word(packet, 4);
        let mut valid = abi.compare(abi.r11, 0).is_eq();
        if valid {
            abi.r11 = self.word(packet, 8);
            valid = !abi.compare(abi.r11, 2).is_gt();
        }

        if !valid {
            abi.r21 = 6;
        } else {
            abi.r26 = self.word(device, 21684);
            abi.r28 = self.word(packet, 16);
            let width_fits = !abi.compare(abi.r28, abi.r26).is_gt();
            let height_fits = if width_fits {
                abi.r27 = self.word(device, 21688);
                abi.r29 = self.word(packet, 20);
                !abi.compare(abi.r29, abi.r27).is_gt()
            } else {
                false
            };
            if width_fits && height_fits {
                abi.r22 = abi.r7.wrapping_add(4096);
                if !abi.compare(abi.r22, 16384).is_lt() {
                    abi.r22 = abi.r21;
                    abi.r23 = abi.r23.wrapping_add(4);
                    abi.r20 = abi.r20.wrapping_sub(1);
                }
                self.prepare_display_scaler_rect(abi, device, packet)?;
                self.update_display_scaler_coefficients(abi, device, packet)?;
                self.finish_display_scaler_packet(abi, device, packet)?;
            } else {
                abi.r21 = 7;
            }
        }

        abi.r5 = 0;
        abi.r4 = packet + 1572;
        abi.r3 = packet;
        self.call(abi, Service::FlushDisplayPacketMemory, 0x82BA6648)?;
        abi.r3 = abi.r21;
        Some(())
    }

    unsafe fn prepare_display_scaler_rect(
        &self,
        abi: &mut DisplayAbi,
        device: u64,
        packet: u64,
    ) -> Option<()> {
        abi.r5 = 52;
        self.put(self.stack, 96, abi.r21);
        abi.r4 = 0;
        abi.r3 = self.stack + 100;
        self.call(abi, Service::FillMemory, 0x82BA6338)?;
        abi.r11 = self.word(device, 21708);
        abi.r10 = self.word(device, 21704);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let right = self.load_float(packet, 24);
        abi.f13 = self.load_float(packet, 28).to_bits();
        abi.r3 = device + 21752;
        self.put(self.stack, 104, abi.r28);
        self.put(self.stack, 108, abi.r29);
        self.memory.store_wide(self.stack as u32, 80, abi.r11);
        abi.f12 = single(abi.r11 as f64).to_bits();
        self.memory.store_wide(self.stack as u32, 80, abi.r10);
        abi.f11 = single(abi.r10 as f64).to_bits();
        abi.r11 = self.stack + 96;
        abi.r10 = abi.r3;
        abi.r9 = abi.r11 + 56;
        let right = round_filter(single(f64::from_bits(abi.f11) * right));
        self.memory.store_wide(self.stack as u32, 80, right);
        abi.r8 = u64::from((right as u32) >> 1);
        abi.f0 = round_filter(single(f64::from_bits(abi.f12) * f64::from_bits(abi.f13)));
        self.memory.store_wide(self.stack as u32, 80, abi.f0);
        abi.r7 = u64::from((abi.f0 as u32) >> 1);
        self.put(self.stack, 116, abi.r7);
        self.put(self.stack, 112, abi.r8);
        if !self.compare_scaler_bytes(abi, abi.r9, true) {
            abi.r4 = self.stack + 96;
            abi.r5 = 56;
            self.call(abi, Service::CopyMemory, 0x82BA63E4)?;
            abi.r7 = 1;
            abi.r6 = self.stack + 96;
            abi.r5 = abi.r27;
            abi.r4 = abi.r26;
            abi.r3 = device;
            self.call(abi, Service::BuildScalerCommands, 0x82BA63FC)?;
        }
        Some(())
    }

    unsafe fn compare_scaler_bytes(
        &self,
        abi: &mut DisplayAbi,
        end: u64,
        compare_rect: bool,
    ) -> bool {
        loop {
            let lhs = u64::from(self.memory.byte(abi.r11 as u32, 0));
            let rhs = u64::from(self.memory.byte(abi.r10 as u32, 0));
            let difference = lhs.wrapping_sub(rhs);
            if compare_rect {
                abi.r8 = difference;
                abi.r7 = rhs;
            } else {
                abi.r9 = difference;
                abi.r7 = rhs;
            }
            if !abi.condition(difference).is_eq() {
                return false;
            }
            abi.r11 = abi.r11.wrapping_add(1);
            abi.r10 = abi.r10.wrapping_add(1);
            if abi.compare_signed(abi.r11, end as i32).is_eq() {
                return true;
            }
        }
    }

    unsafe fn update_display_scaler_coefficients(
        &self,
        abi: &mut DisplayAbi,
        device: u64,
        packet: u64,
    ) -> Option<()> {
        abi.r11 = self.word(packet, 12);
        abi.r10 = abi.r11 & 1;
        if !abi.condition(abi.r10).is_eq() {
            abi.r24 = 1;
            abi.r25 = packet + 36;
        } else {
            abi.r11 &= 2;
            if !abi.condition(abi.r11).is_eq() {
                self.expand_display_scaler_coefficients(abi, packet);
            } else {
                abi.r24 = abi.r21;
                abi.r25 = abi.r21;
            }
        }
        abi.r11 = self.word(device, 23344);
        if abi.compare_signed(abi.r24, abi.r11 as i32).is_eq() {
            if abi.compare_signed(abi.r24, 0).is_eq() {
                return Some(());
            }
            abi.r10 = device + 21808;
            abi.r11 = abi.r25;
            abi.r8 = abi.r25 + 1536;
            if self.compare_scaler_bytes(abi, abi.r8, false) {
                return Some(());
            }
        }

        self.put(device, 23344, abi.r24);
        if abi.compare_signed(abi.r24, 0).is_eq() {
            abi.r4 = abi.r21;
        } else {
            abi.r3 = device + 21808;
            abi.r5 = 1536;
            abi.r4 = abi.r25;
            self.call(abi, Service::CopyMemory, 0x82BA6510)?;
            abi.r4 = abi.r25;
        }
        if abi.compare(abi.r4, 0).is_eq() {
            abi.r10 = abi.r21;
            abi.r11 = self.stack + 1184;
            for index in 0..256 {
                abi.r9 = ((abi.r10 as u32 / 255) as u64) << 6 & 0xffc0;
                abi.r8 = 261888;
                abi.r10 += 1023;
                for offset in [0, 512, 1024] {
                    self.put_half(self.stack, 160 + index * 2 + offset, abi.r9 as u16);
                }
                abi.compare(abi.r10, abi.r8);
                abi.r11 += 2;
            }
            abi.r5 = 0;
            abi.r4 = self.stack + 160;
            abi.r3 = abi.r4;
            self.call(abi, Service::NormalizeDisplayCoefficients, 0x82BA656C)?;
            abi.r4 = self.stack + 160;
        }
        abi.r3 = device;
        self.call(abi, Service::ClearScalerCoefficients, 0x82BA6578)
    }

    unsafe fn expand_display_scaler_coefficients(&self, abi: &mut DisplayAbi, packet: u64) {
        let source = packet + 36;
        let output = self.stack + 1728;
        abi.r29 = output.wrapping_sub(source);
        abi.r28 = abi.r29 + 2;
        abi.r27 = abi.r29 + 512;
        abi.r26 = abi.r29 + 514;
        abi.r24 = 1;
        abi.r25 = output;
        abi.r9 = output + 2;
        abi.r11 = source + 512;
        abi.r10 = 128;
        for index in 0..128 {
            let offset = index * 4;
            abi.r17 = self.half(source, offset);
            abi.r10 -= 1;
            abi.carry = true;
            abi.condition(abi.r10);
            abi.r16 = self.half(source, offset + 512);
            abi.r15 = self.half(source, offset + 1024);
            abi.r7 = self.half(source, offset + 2) + abi.r17;
            abi.r4 = self.half(source, offset + 514);
            abi.r6 = abi.r4 + abi.r16;
            abi.r8 = self.half(source, offset + 1026) + abi.r15;
            for (channel, first, last) in [
                (0, abi.r17, abi.r7),
                (512, abi.r16, abi.r6),
                (1024, abi.r15, abi.r8),
            ] {
                self.put_half(output, offset + channel, first as u16);
                self.put_half(output, offset + channel + 2, last as u16);
            }
            abi.r9 += 4;
            abi.r11 += 4;
        }
    }

    unsafe fn finish_display_scaler_packet(
        &self,
        abi: &mut DisplayAbi,
        device: u64,
        packet: u64,
    ) -> Option<()> {
        abi.r11 = self.word(device, 21536);
        abi.r6 = abi.r20;
        abi.r5 = abi.r23;
        abi.r10 = abi.r11 & 0x7fff_ffff;
        abi.r4 = abi.r22;
        self.put(device, 21536, abi.r10);
        abi.r3 = device;
        abi.r8 = self.word(packet, 20);
        abi.carry = abi.r11 & 0x8000_0000 != 0 && abi.r10 != 0;
        abi.r29 = ((abi.r11 as i32) >> 31) as u64;
        abi.r7 = self.word(packet, 16);
        self.call(abi, Service::SubmitDisplayScalerSurface, 0x82BA65A4)?;
        abi.r10 = self.word(device, 21536);
        abi.r11 = 1;
        abi.r9 = (self.word(device, 21692) << 12) & 0xffff_f000;
        abi.r10 = (abi.r10 & 0x7fff_ffff) | (abi.r29 & 0x8000_0000);
        self.put(self.stack, 160, abi.r21);
        self.put(self.stack, 164, abi.r11);
        self.put(device, 21536, abi.r10);
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let aspect = self.load_float(packet, 32);
        abi.f0 = aspect.to_bits();
        abi.r11 = self.word(packet, 12);
        self.put(self.stack, 180, u64::from((aspect as f32).to_bits()));
        abi.r10 = self.word(packet, 20);
        abi.r8 = abi.r11 & 1;
        let copy_source = !abi.condition(abi.r8).is_eq();
        abi.r7 = self.word(packet, 16);
        self.put(self.stack, 176, abi.r9);
        self.put(self.stack, 168, abi.r7);
        self.put(self.stack, 172, abi.r10);
        let coefficients = if copy_source {
            Some(packet + 36)
        } else {
            abi.r11 &= 2;
            (!abi.condition(abi.r11).is_eq()).then_some(self.stack + 1728)
        };
        if let Some(coefficients) = coefficients {
            abi.r4 = coefficients;
            abi.r5 = 1536;
            abi.r3 = self.stack + 184;
            self.call(abi, Service::CopyMemory, 0x82BA660C)?;
        }
        abi.r5 = if abi.compare(abi.r19, 1560).is_gt() {
            1560
        } else {
            abi.r19
        };
        abi.r4 = self.stack + 160;
        abi.r3 = abi.r18;
        self.call(abi, Service::CopyMemory, 0x82BA6628)
    }

    pub(super) unsafe fn publish_video_rectangle(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        let data = abi.r4;
        abi.r11 = self.word(data, 0);
        abi.r9 = self.stack + 80;
        abi.r8 = self.word(data, 4);
        abi.r31 = device;
        abi.r7 = self.word(data, 8);
        abi.r10 = 0;
        abi.r6 = self.word(data, 12);
        abi.r5 = self.word(data, 16);
        abi.r3 = self.word(data, 20);
        abi.r4 = self.word(data, 24);
        self.put(abi.r9, 0, abi.r11);
        self.put(abi.r9, 4, abi.r8);
        let plain = abi.compare(abi.r4, 0).is_eq();
        self.put(abi.r9, 8, abi.r7);
        self.put(abi.r9, 12, abi.r6);
        self.put(self.stack, 96, abi.r5);
        self.put(self.stack, 100, abi.r3);
        if !plain {
            abi.r11 = 3;
        }
        let filter = if plain { 0 } else { abi.r11 };
        self.put(self.stack, 104, filter);
        self.put(self.stack, 120, filter);
        abi.r9 = self.stack + 108;
        abi.r11 = self.word(device, 14828);
        abi.r8 = self.stack + 124;
        let have_surface = !abi.compare(abi.r11, 0).is_eq();
        for offset in [0, 4, 8] {
            self.put(abi.r9, offset, 0);
            self.put(abi.r8, offset, 0);
        }
        if have_surface {
            abi.r10 = self.word(abi.r11, 40);
            abi.r9 = self.word(abi.r11, 36);
            abi.r11 = 1 + ((abi.r10 >> 30) & 2);
            abi.r10 = abi.r9 & 0x1fff;
            abi.r9 = (abi.r9 >> 13) & 0x1fff;
            abi.r30 = abi.r10 + abi.r11;
            abi.r29 = abi.r9 + abi.r11;
        } else {
            abi.r30 = self.word(device, 13544);
            abi.r29 = self.word(device, 13548);
        }
        abi.r28 = device.wrapping_add(13724);
        abi.r4 = self.stack + 80;
        abi.r3 = abi.r28;
        abi.r5 = RECTANGLE_BYTES;
        self.call(abi, Service::CopyMemory, 0x82BA4FB0)?;

        abi.r11 = u64::from(self.memory.byte(device as u32, 10942)) | 16;
        abi.r8 = 0;
        abi.r7 = self.stack + 80;
        self.put_byte(device, 10942, abi.r11);
        abi.r6 = abi.r28;
        abi.r5 = abi.r29;
        abi.r4 = abi.r30;
        abi.r3 = device;
        self.call(abi, Service::ResolveVideoRectangle, 0x82BA4FD8)?;
        abi.r11 = self.word(device, VIDEO_WIDTH);
        abi.r10 = self.word(device, VIDEO_HEIGHT);
        abi.r3 = self.stack + 152;
        abi.r4 = self.stack + 80;
        self.put_half(self.stack, 144, abi.r30 as u16);
        abi.r5 = RECTANGLE_BYTES;
        self.put_half(self.stack, 146, abi.r29 as u16);
        self.put_half(self.stack, 148, abi.r11 as u16);
        self.put_half(self.stack, 150, abi.r10 as u16);
        self.call(abi, Service::CopyMemory, 0x82BA5000)?;
        abi.r4 = self.stack + 144;
        abi.r3 = 1;
        self.call(abi, Service::NotifyVideoRectangle, 0x82BA500C)
    }

    pub(super) unsafe fn append_word(&self, address: &mut u64, value: u64) {
        let next = (*address as u32).wrapping_add(4);
        self.put(u64::from(next), 0, value);
        *address = (*address & 0xffff_ffff_0000_0000) | u64::from(next);
    }

    pub(super) unsafe fn append_aligned_video_data(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = abi.r6;
        abi.r31 = abi.r4 & 0xffff_fffc;
        abi.r11 = abi.r4.wrapping_add(abi.r29);
        abi.r10 = abi.r4.wrapping_sub(abi.r31);
        abi.r11 = abi.r11.wrapping_add(3) & 0xffff_fffc;
        abi.r9 = word_bytes(abi.r29);
        abi.r28 = word_bytes(abi.r10);
        abi.r11 = abi.r11.wrapping_sub(abi.r31);
        abi.r25 = abi.r3;
        abi.r30 = word_bytes(abi.r11);
        abi.r26 = abi.r5;
        abi.r11 = abi.r30.wrapping_sub(abi.r9);
        abi.r4 = abi.r30 + 1;
        abi.r27 = abi.r11.wrapping_sub(abi.r28);
        self.call(abi, Service::ReserveVideoCommands, 0x82BA5064)?;
        let allocated = (abi.r3 as u32).cmp(&0);
        abi.cr0 = abi.flags(allocated);
        if allocated.is_eq() {
            return Some(());
        }
        abi.r11 = word_bytes(abi.r31.wrapping_add(4096));
        abi.r10 = insert_high_half(0, abi.r30.wrapping_sub(1));
        let needs_prefix = !abi.compare(abi.r28, 0).is_eq();
        abi.r11 |= abi.r10;
        self.append_word(&mut abi.r3, abi.r11);
        abi.r31 = abi.r3;
        if needs_prefix {
            self.append_video_padding(abi, abi.r28, 0x82BA50A4)?;
        }
        abi.r30 = u64::from((abi.r29 as u32).wrapping_shl(4));
        abi.r4 = abi.r26;
        abi.r5 = abi.r30;
        abi.r3 = abi.r31.wrapping_add(4);
        self.call(abi, Service::CopyMemory, 0x82BA50BC)?;
        abi.r31 = abi.r30.wrapping_add(abi.r31);
        if !abi.compare(abi.r27, 0).is_eq() {
            self.append_video_padding(abi, abi.r27, 0x82BA50DC)?;
        }
        self.put(abi.r25, COMMAND_CURSOR, abi.r31);
        abi.r3 = 1;
        Some(())
    }

    unsafe fn append_video_padding(
        &self,
        abi: &mut DisplayAbi,
        words: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r30 = word_bytes(words);
        abi.r4 = 0;
        abi.r5 = abi.r30;
        abi.r3 = abi.r31.wrapping_add(4);
        self.call(abi, Service::FillMemory, resume)?;
        abi.r31 = abi.r30.wrapping_add(abi.r31);
        Some(())
    }

    pub(super) unsafe fn append_video_descriptor(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r30 = device;
        abi.r29 = abi.r4;
        abi.r31 = abi.r5;
        abi.r11 = self.word(device, COMMAND_LIMIT);
        abi.r3 = self.word(device, COMMAND_CURSOR);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA5120)?;
        }
        abi.r11 = self.word(device, 12716) | 3221618688 | 11520;
        abi.r9 = 1;
        abi.r10 = (abi.r29.wrapping_mul(6) & !0xffff_f800) | 0x1_0000;
        self.append_word(&mut abi.r3, abi.r11);
        self.append_word(&mut abi.r3, abi.r10);
        for offset in [0, 4, 8, 12, 16, 20] {
            if offset == 4 || offset == 20 {
                abi.r9 = self.word(abi.r31, offset);
                abi.r11 = (u64::from((abi.r9 as u32).rotate_left(12)) & 0xfff) + 512;
                abi.r10 = abi.r9 & 0x1fff_f000;
                abi.r9 &= 0xfff;
                abi.r11 = ((abi.r11 & 0x1000) + abi.r10) | abi.r9;
            } else {
                abi.r11 = self.word(abi.r31, offset);
            }
            self.append_word(&mut abi.r3, abi.r11);
        }
        self.put(device, COMMAND_CURSOR, abi.r3);
        Some(())
    }

    pub(super) unsafe fn reset_scaler_state(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        abi.r5 = RECTANGLE_BYTES;
        abi.r4 = 0;
        abi.r3 = device.wrapping_add(21752);
        self.call(abi, Service::FillMemory, 0x82BA51D8)?;
        abi.r30 = device.wrapping_add(21808);
        self.clear_scaler_buffer(abi, 0x82BA51EC)?;
        abi.r11 = 673710080;
        abi.r29 = abi.r11 | 262;
        abi.r11 = self.word(device, SCALER_FORMAT);
        if !abi.compare_signed(abi.r11, abi.r29 as i32).is_eq() {
            self.clear_scaler_buffer(abi, 0x82BA5210)?;
            abi.r11 = 1;
            abi.r4 = abi.r30;
            self.put(device, 23344, 1);
            abi.r3 = device;
            self.call(abi, Service::ClearScalerCoefficients, 0x82BA5224)?;
            abi.r4 = abi.r29;
            abi.r3 = device;
            self.call(abi, Service::SetScalerFormat, 0x82BA5230)?;
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA5238)?;
        }
        abi.r3 = 0;
        Some(())
    }

    unsafe fn clear_scaler_buffer(&self, abi: &mut DisplayAbi, resume: u32) -> Option<()> {
        abi.r5 = 1536;
        abi.r4 = 0;
        abi.r3 = abi.r30;
        self.call(abi, Service::FillMemory, resume)
    }

    pub(super) unsafe fn restore_scaler_state(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        abi.r4 = self.word(device, SCALER_FORMAT);
        self.call(abi, Service::SetScalerFormat, 0x82BA5264)?;
        abi.r3 = device;
        abi.r6 = self.word(device, 21696);
        abi.r7 = 1;
        abi.r5 = self.word(device, 21688);
        abi.r4 = self.word(device, 21684);
        self.call(abi, Service::BuildScalerCommands, 0x82BA527C)?;
        abi.r3 = device;
        abi.r5 = self.word(device, 21700);
        abi.r4 = self.word(device, SCALER_FORMAT);
        self.call(abi, Service::RestoreScalerRegisters, 0x82BA528C)?;
        abi.r3 = device;
        self.call(abi, Service::SynchronizeDevice, 0x82BA5294)
    }

    pub(super) unsafe fn append_default_video_commands(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        abi.r3 = self.word(device, COMMAND_CURSOR);
        abi.r11 = self.word(device, COMMAND_LIMIT);
        if abi.compare(abi.r3, abi.r11).is_gt() {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA5318)?;
        }

        const RESET_PACKET: [u64; 14] = [
            0x22100, 0xffff, 0, 0, 8851, 0, 0x22204, 65536, 65536, 768, 8978, 0xffff, 8205, 0,
        ];
        for value in RESET_PACKET {
            self.append_word(&mut abi.r3, value);
        }
        abi.r30 = 0xffff;
        abi.r29 = 8978;
        abi.r28 = abi.r30;
        abi.r27 = 0;
        abi.r11 = abi.r3;
        abi.r10 = self.word(device, COMMAND_LIMIT);
        abi.r9 = 0;
        abi.r8 = 8851;
        abi.r7 = 0;
        abi.r6 = 0x22204;
        abi.r5 = 65536;
        abi.r4 = 768;
        let full = abi.compare(abi.r11, abi.r10).is_gt();
        self.put(device, COMMAND_CURSOR, abi.r11);
        if full {
            abi.r3 = device;
            self.call(abi, Service::SynchronizeDevice, 0x82BA53B8)?;
        }

        const RESTORE_PACKET: [u64; 16] = [
            8452,
            0xffff,
            8706,
            0,
            8705,
            65537,
            8962,
            1,
            8704,
            0,
            8712,
            4,
            8707,
            0,
            8578,
            u64::MAX,
        ];
        for value in RESTORE_PACKET {
            self.append_word(&mut abi.r3, value);
        }
        abi.r30 = 8712;
        abi.r29 = 4;
        abi.r28 = 8707;
        abi.r27 = 8578;
        abi.r26 = u64::MAX;
        abi.r11 = 0;
        abi.r10 = 0;
        abi.r9 = 8705;
        abi.r8 = 65537;
        abi.r7 = 8962;
        abi.r6 = 1;
        abi.r5 = 8704;
        abi.r4 = 0;
        self.put(device, COMMAND_CURSOR, abi.r3);
        Some(())
    }
}
