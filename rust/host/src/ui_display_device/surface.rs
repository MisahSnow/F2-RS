//! Preserve display bindings while submitting a scaler surface.

use super::scaler_coefficients::{rounded_mul_add, single, SCALER_RATIOS, SINE_PARAMETERS};
use super::*;

const SURFACE_FLOATS: u64 = SINE_PARAMETERS - 18104;
const SURFACE_TEMPLATES: u64 = -2113339392_i64 as u64 + 13616;

struct SurfaceRegisterGroup {
    field: u32,
    mask: u64,
    rotation: u32,
    selection: u64,
    source: u64,
    destination: u64,
    resume: u32,
    update_mask_register: bool,
}

impl DisplayDevice {
    pub(super) unsafe fn submit_display_scaler_surface(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r29 = 0;
        abi.r25 = abi.r7;
        abi.r24 = abi.r8;
        abi.r20 = u64::from((abi.r25 as u32).wrapping_add(7) & !7);
        abi.r19 = u64::from((abi.r24 as u32).wrapping_add(7) & !7);
        for offset in [144, 148, 152, 156] {
            self.put(self.stack, offset, abi.r29);
        }
        abi.r31 = abi.r3;
        abi.r22 = abi.r4;
        abi.r27 = abi.r5;
        abi.r23 = abi.r6;
        for offset in (688..736).step_by(8) {
            self.memory.store_wide(self.stack as u32, offset, abi.r29);
        }
        abi.ctr = 0;
        abi.r11 = 6;
        abi.r10 = self.stack + 128;
        abi.r9 = self.stack + 136;
        abi.r8 = self.stack + 688;
        abi.r7 = self.stack + 144;
        abi.r6 = 0;
        abi.r5 = 673710342;
        abi.r4 = abi.r19;
        abi.r3 = abi.r20;
        self.call(abi, Service::BuildDisplaySurfaceDescriptor, 0x82BA54DC)?;
        self.save_scaler_surface_bindings(abi)?;
        self.flush_scaler_surface_state(
            abi,
            [
                0x82BA5594, 0x82BA55BC, 0x82BA55EC, 0x82BA5630, 0x82BA5674, 0x82BA56C4, 0x82BA5708,
            ],
        )?;
        self.append_scaler_surface_templates(abi)?;
        self.build_scaler_surface_geometry(abi)?;
        self.append_scaler_surface_textures(abi)?;
        self.draw_scaler_surface(abi)?;
        self.restore_scaler_surface_bindings(abi)?;
        abi.r3 = 1;
        Some(())
    }

    unsafe fn save_scaler_surface_bindings(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r21 = self.word(device, 12456);
        if !abi.compare(abi.r21, 0).is_eq() {
            abi.r3 = abi.r21;
            self.call(abi, Service::RetainReference, 0x82BA54F0)?;
        }
        abi.r4 = 0;
        abi.r3 = device;
        self.call(abi, Service::ClearDeviceBinding, 0x82BA54FC)?;
        abi.r30 = abi.r29;
        abi.r28 = self.stack + 608;
        abi.r26 = device + 12440;
        for _ in 0..4 {
            abi.r8 = self.word(abi.r26, 0);
            if !abi.compare(abi.r8, 0).is_eq() {
                abi.r3 = abi.r8;
                self.call(abi, Service::RetainReference, 0x82BA551C)?;
            }
            abi.r5 = self.stack + 688;
            self.put(abi.r28, 0, abi.r8);
            abi.r4 = abi.r30;
            abi.r3 = device;
            self.call(abi, Service::ClearTextureSlot, 0x82BA5530)?;
            abi.r30 += 1;
            abi.r26 += 4;
            abi.r28 += 4;
            abi.compare(abi.r30, 4);
        }

        abi.r11 = self.word(device, 10688);
        abi.r10 = 1;
        abi.r9 = abi.r11;
        abi.r11 |= 1;
        abi.r26 = 1 << 35;
        self.put(device, 10688, abi.r11);
        abi.r18 = abi.r9 & 1;
        abi.r11 = self.memory.wide(device as u32, 32) | abi.r26;
        self.memory.store_wide(device as u32, 32, abi.r11);
        Some(())
    }

    pub(super) unsafe fn flush_scaler_surface_state(
        &self,
        abi: &mut DisplayAbi,
        resumes: [u32; 7],
    ) -> Option<()> {
        let device = abi.r31;
        abi.r4 = self.memory.wide(device as u32, 16);
        abi.cr6 = abi.flags(abi.r4.cmp(&0));
        if abi.r4 != 0 {
            abi.r11 = self.memory.wide(device as u32, 40) & abi.r4;
            abi.cr6 = abi.flags(abi.r11.cmp(&0));
            if abi.r11 != 0 {
                abi.r3 = device;
                abi.r5 = self.word(device, 10560);
                self.call(abi, Service::UpdateDisplaySurfaceState, resumes[0])?;
                self.memory.store_wide(device as u32, 16, abi.r3);
            }
            abi.r11 = self.memory.wide(device as u32, 16);
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 16,
                    mask: 0xfff,
                    rotation: 52,
                    selection: 0xfff0_0000_0000_0000,
                    source: 10548,
                    destination: 8704,
                    resume: resumes[1],
                    update_mask_register: false,
                },
            )?;
            abi.r11 = self.memory.wide(device as u32, 16);
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 16,
                    mask: 0x1f000,
                    rotation: 47,
                    selection: 0xf800_0000_0000_0000,
                    source: 10528,
                    destination: 8576,
                    resume: resumes[2],
                    update_mask_register: true,
                },
            )?;
            abi.r11 = self.memory.wide(device as u32, 16);
            abi.r12 = 0xffffu64 << 42;
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 16,
                    mask: 0xffffu64 << 42,
                    rotation: 6,
                    selection: 0xffff_0000_0000_0000,
                    source: 10368,
                    destination: 8192,
                    resume: resumes[3],
                    update_mask_register: true,
                },
            )?;
            abi.r11 = self.memory.wide(device as u32, 16);
            abi.r12 = (-2097152_i64 as u64) & 0x3ff_ffff_ffff;
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 16,
                    mask: (-2097152_i64 as u64) & 0x3ff_ffff_ffff,
                    rotation: 22,
                    selection: 0xffff_f800_0000_0000,
                    source: 10444,
                    destination: 8448,
                    resume: resumes[4],
                    update_mask_register: true,
                },
            )?;
        }
        abi.r11 = self.memory.wide(device as u32, 24);
        abi.cr6 = abi.flags(abi.r11.cmp(&0));
        if abi.r11 != 0 {
            abi.r12 = 0x1f_ffffu64 << 34;
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 24,
                    mask: 0x1f_ffffu64 << 34,
                    rotation: 9,
                    selection: 0xffff_f800_0000_0000,
                    source: 10596,
                    destination: 8832,
                    resume: resumes[5],
                    update_mask_register: true,
                },
            )?;
        }
        abi.r11 = self.memory.wide(device as u32, 32);
        abi.cr6 = abi.flags(abi.r11.cmp(&0));
        if abi.r11 != 0 {
            self.flush_scaler_surface_mask(
                abi,
                SurfaceRegisterGroup {
                    field: 32,
                    mask: 0x3f_ffff_ffff,
                    rotation: 26,
                    selection: 0xffff_ffff_fc00_0000,
                    source: 10680,
                    destination: 8960,
                    resume: resumes[6],
                    update_mask_register: false,
                },
            )?;
        }
        Some(())
    }

    unsafe fn flush_scaler_surface_mask(
        &self,
        abi: &mut DisplayAbi,
        group: SurfaceRegisterGroup,
    ) -> Option<()> {
        let device = abi.r31;
        abi.r10 = abi.r11 & group.mask;
        abi.cr6 = abi.flags(abi.r10.cmp(&0));
        if abi.r10 != 0 {
            abi.r6 = device + group.source;
            abi.r5 = group.destination;
            abi.r4 = abi.r11.rotate_left(group.rotation) & group.selection;
            abi.r3 = device;
            self.call(abi, Service::WriteDisplaySurfaceState, group.resume)?;
            if group.update_mask_register {
                abi.r12 = !group.mask;
            }
            abi.r11 = self.memory.wide(device as u32, group.field) & !group.mask;
            self.memory.store_wide(device as u32, group.field, abi.r11);
        }
        Some(())
    }

    unsafe fn append_scaler_surface_templates(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        self.frame_mode_cursor_in_r11(abi, 0x82BA572C)?;
        abi.r10 = -1073741824_i64 as u64 | 15104;
        abi.r9 = 768;
        abi.r4 = 27;
        self.push_mode_command(&mut abi.r11, abi.r10);
        abi.r3 = device;
        self.push_mode_command(&mut abi.r11, abi.r9);
        self.put(device, 48, abi.r11);
        self.call(abi, Service::ReserveVideoCommands, 0x82BA5754)?;
        let reserved = !abi.condition(abi.r3).is_eq();
        abi.r11 = -2113339392_i64 as u64;
        abi.r28 = SURFACE_TEMPLATES;
        if reserved {
            self.copy_scaler_surface_template(abi, false)?;
        } else {
            abi.r11 = abi.r29;
        }
        abi.r11 &= 0xff;
        if !abi.condition(abi.r11).is_eq() {
            abi.r5 = abi.r28 - 160;
            abi.r6 = 4;
            abi.r4 = 252;
            abi.r3 = device;
            self.call(abi, Service::AppendAlignedVideoData, 0x82BA57C4)?;
        }
        abi.r4 = 432;
        abi.r3 = device;
        self.call(abi, Service::ReserveVideoCommands, 0x82BA57D0)?;
        if !abi.condition(abi.r3).is_eq() {
            self.copy_scaler_surface_template(abi, true)?;
        } else {
            abi.r11 = abi.r29;
        }
        abi.r11 &= 0xff;
        if !abi.condition(abi.r11).is_eq() {
            abi.r5 = abi.r28;
            abi.r6 = 12;
            abi.r4 = 500;
            abi.r3 = device;
            self.call(abi, Service::AppendAlignedVideoData, 0x82BA5838)?;
        }
        self.frame_mode_cursor_in_r11(abi, 0x82BA5850)?;
        abi.r10 = 65536 | 8576;
        abi.r9 = 268435456 | 2048;
        self.push_mode_command(&mut abi.r11, abi.r10);
        abi.r10 = 4;
        abi.r3 = device;
        self.push_mode_command(&mut abi.r11, abi.r9);
        self.push_mode_command(&mut abi.r11, abi.r10);
        self.put(device, 48, abi.r11);
        self.call(abi, Service::AppendDefaultVideoCommands, 0x82BA5880)
    }

    unsafe fn copy_scaler_surface_template(&self, abi: &mut DisplayAbi, large: bool) -> Option<()> {
        let (header, offset, words, resume) = if large {
            (-1045561344_i64, 192_i32, 429, 0x82BA5810)
        } else {
            (-1072103424_i64, -96_i32, 24, 0x82BA579C)
        };
        abi.r11 = header as u64 | 11008;
        abi.r10 = if large { 1 } else { abi.r29 };
        abi.r9 = words;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r4 = abi.r28.wrapping_add(offset as i64 as u64);
        abi.r5 = words * 4;
        self.push_mode_command(&mut abi.r3, abi.r10);
        abi.r30 = abi.r3;
        self.push_mode_command(&mut abi.r30, abi.r9);
        abi.r3 = abi.r30 + 4;
        self.call(abi, Service::CopyMemory, resume)?;
        abi.r10 = abi.r30 + (words * 4);
        abi.r11 = 1;
        self.put(abi.r31, 48, abi.r10);
        Some(())
    }

    unsafe fn build_scaler_surface_geometry(&self, abi: &mut DisplayAbi) -> Option<()> {
        let width = single((abi.r25 as u32) as f64);
        let height = single((abi.r24 as u32) as f64);
        let ratio = single(((abi.r22 as u32) >> 1) as f64);
        self.memory
            .store_wide(self.stack as u32, 128, u64::from(abi.r25 as u32));
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let low = self.load_float(SURFACE_FLOATS, (-9364i32) as u32);
        let high = self.load_float(SURFACE_FLOATS, (-9352i32) as u32);
        let extent = self.load_float(SURFACE_FLOATS, (-1148i32) as u32);
        let width_adjust = rounded_mul_add(
            width,
            self.load_float(SURFACE_FLOATS, (-9748i32) as u32),
            -high,
        );
        let x = single(width * self.load_float(DEVICE_GLOBALS, 3128));
        let inverse = single(high / x);
        let p = |offset| self.load_float(SCALER_RATIOS, offset);
        let edge = self.load_float(SURFACE_FLOATS, 0);
        for (offset, value) in [
            (160, low),
            (164, low),
            (168, low),
            (172, high),
            (176, width),
            (180, height),
            (184, low),
            (188, high),
            (192, low),
            (196, low),
            (200, low),
            (204, high),
            (208, width),
            (212, height),
            (216, low),
            (220, high),
            (288, low),
            (304, low),
            (308, ratio),
            (312, p(2664)),
            (316, p(2660)),
            (320, low),
            (324, low),
            (328, self.load_float(SURFACE_FLOATS, (-9296i32) as u32)),
            (332, self.load_float(DEVICE_GLOBALS, 3216)),
            (336, low),
            (340, low),
            (344, width_adjust),
            (348, width_adjust),
            (352, extent),
            (356, extent),
            (360, edge),
            (364, edge),
            (368, low),
            (372, low),
            (376, x),
            (380, inverse),
            (384, low),
            (388, low),
            (392, low),
            (396, low),
            (400, high),
            (404, p(2656)),
            (408, p(2652)),
            (412, p(2648)),
            (416, high),
            (420, p(2644)),
            (424, p(2640)),
            (428, p(2636)),
            (432, high),
            (436, p(2632)),
            (440, p(2628)),
            (444, p(2624)),
        ] {
            self.put(self.stack, offset, u64::from((value as f32).to_bits()));
        }
        for offset in [292, 296, 300] {
            self.put(self.stack, offset, abi.r29);
        }
        abi.f31 = low.to_bits();
        abi.f0 = high.to_bits();
        abi.f2 = inverse.to_bits();
        abi.f3 = x.to_bits();
        abi.f4 = width_adjust.to_bits();
        abi.f5 = p(2624).to_bits();
        abi.f6 = p(2628).to_bits();
        abi.f7 = p(2632).to_bits();
        abi.f8 = p(2636).to_bits();
        abi.f9 = p(2640).to_bits();
        abi.f10 = p(2644).to_bits();
        abi.f11 = p(2648).to_bits();
        abi.f12 = p(2652).to_bits();
        abi.f13 = p(2656).to_bits();
        abi.r3 = self.stack + 448;
        abi.r4 = 0;
        abi.r5 = 160;
        abi.r6 = SCALER_RATIOS;
        abi.r7 = SCALER_RATIOS;
        abi.r8 = SCALER_RATIOS;
        abi.r9 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r11 = SCALER_RATIOS;
        self.call(abi, Service::FillMemory, 0x82BA5A44)
    }

    unsafe fn append_scaler_surface_textures(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r30 = abi.r29;
        if abi.compare(abi.r23, 0).is_eq() {
            return Some(());
        }
        abi.r28 = self.stack + 452;
        loop {
            abi.r11 = u64::from(abi.r30 as u32);
            self.call(abi, Service::DisableFloatFlush, 0)?;
            self.put(
                abi.r28,
                (-4i32) as u32,
                u64::from((f64::from_bits(abi.f31) as f32).to_bits()),
            );
            abi.r8 = self.stack + 128;
            self.put(self.stack, 84, abi.r29);
            self.memory.store_wide(self.stack as u32, 144, abi.r11);
            abi.r7 = self.stack + 224;
            self.put(self.stack, 116, abi.r8);
            abi.r11 = self.stack + 136;
            self.put(self.stack, 108, abi.r7);
            abi.r10 = 2;
            abi.r9 = 134217728 | 74;
            abi.f0 = single((abi.r30 as u32) as f64).to_bits();
            self.put(
                abi.r28,
                0,
                u64::from((f64::from_bits(abi.f0) as f32).to_bits()),
            );
            abi.r8 = 0;
            self.put(self.stack, 124, abi.r11);
            abi.r7 = 1;
            self.put(self.stack, 100, abi.r29);
            abi.r6 = 1;
            self.put(self.stack, 92, abi.r29);
            abi.r5 = 4;
            abi.r4 = 2048;
            abi.r3 = 3;
            self.call(abi, Service::PrepareFrameModeSurface, 0x82BA5ABC)?;
            abi.r11 = self.word(abi.r27, 0);
            abi.r8 = (self.word(self.stack, 256) & 0xfff) | (abi.r11 & 0xffff_f000);
            abi.r10 = 73;
            abi.r7 = self.word(self.stack, 264);
            abi.r5 = self.stack + 252;
            abi.r9 = (self.word(self.stack, 252) & 0xfff8_03ff) | ((abi.r10 << 11) & 0x7fc00);
            abi.r11 = abi.r7 & 0xff87_ffff;
            self.put(self.stack, 256, abi.r8);
            self.put(self.stack, 252, abi.r9);
            abi.r4 = abi.r30;
            self.put(self.stack, 264, abi.r11);
            abi.r3 = device;
            self.call(abi, Service::AppendVideoDescriptor, 0x82BA5AF8)?;
            abi.r30 += 1;
            abi.r28 += 16;
            abi.r27 += 4;
            if !abi.compare(abi.r30, abi.r23).is_lt() {
                return Some(());
            }
        }
    }

    unsafe fn draw_scaler_surface(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        self.frame_mode_cursor_in_r3(abi, 0x82BA5B24)?;
        abi.r11 = 131072 | 20480;
        abi.r10 = abi.r29;
        abi.r9 = abi.r29;
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r11 = abi.r29;
        abi.r6 = 4;
        abi.r8 = abi.r3;
        abi.r5 = self.stack + 160;
        abi.r4 = 0;
        abi.r3 = device;
        for word in [abi.r10, abi.r9, abi.r11] {
            self.push_mode_command(&mut abi.r8, word);
        }
        self.put(device, 48, abi.r8);
        self.call(abi, Service::AppendAlignedVideoData, 0x82BA5B64)?;
        abi.r6 = 20;
        abi.r5 = self.stack + 288;
        abi.r4 = 256;
        abi.r3 = device;
        self.call(abi, Service::AppendAlignedVideoData, 0x82BA5B78)?;
        self.frame_mode_cursor_in_r3(abi, 0x82BA5B90)?;

        abi.r11 = -1073741824_i64 as u64 | 13824;
        abi.r8 = 196608 | 136;
        for offset in [100, 84, 92] {
            self.put(self.stack, offset, abi.r29);
        }
        self.push_mode_command(&mut abi.r3, abi.r11);
        abi.r11 = self.stack + 136;
        abi.r7 = self.stack + 128;
        abi.r30 = abi.r3;
        self.put(self.stack, 124, abi.r11);
        abi.r9 = 673710342;
        self.put(self.stack, 116, abi.r7);
        abi.r11 = self.stack + 624;
        abi.r10 = 2;
        self.put(self.stack, 108, abi.r11);
        self.push_mode_command(&mut abi.r30, abi.r8);
        abi.r8 = 0;
        abi.r7 = 1;
        abi.r5 = self.word(device, 21688);
        abi.r6 = 1;
        abi.r4 = self.word(device, 21684);
        abi.r3 = 3;
        self.put(device, 48, abi.r30);
        self.call(abi, Service::PrepareFrameModeSurface, 0x82BA5BFC)?;
        abi.r11 = self.word(device, 21692);
        abi.r10 = 0x2000_0000;
        let adjustment = if abi.compare(abi.r11, abi.r10).is_lt() {
            0x4000_0000
        } else {
            0x4100_0000
        };
        abi.r8 = self.word(self.stack, 656);
        abi.r10 = 0;
        abi.r9 = 0;
        abi.r11 = (abi.r11.wrapping_sub(adjustment) & !0xfff) | (abi.r8 & 0xfff);
        self.put(self.stack, 656, abi.r11);
        for (offset, value) in [
            (156, abi.r19),
            (148, abi.r29),
            (100, abi.r29),
            (92, abi.r29),
            (152, abi.r20),
            (144, abi.r29),
        ] {
            self.put(self.stack, offset, value);
        }
        abi.r8 = 0;
        abi.r7 = 0;
        abi.r6 = self.stack + 624;
        abi.r5 = self.stack + 144;
        abi.r4 = 0;
        abi.r3 = device;
        abi.f1 = abi.f31;
        self.call(abi, Service::DrawDisplayScalerSurface, 0x82BA5C64)
    }

    unsafe fn restore_scaler_surface_bindings(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r31;
        abi.r4 = abi.r21;
        abi.r3 = device;
        self.call(abi, Service::ClearDeviceBinding, 0x82BA5C70)?;
        if !abi.compare(abi.r21, 0).is_eq() {
            abi.r3 = abi.r21;
            self.call(abi, Service::ReleaseReference, 0x82BA5C80)?;
        }
        abi.r28 = self.stack + 608;
        for _ in 0..4 {
            abi.r30 = self.word(abi.r28, 0);
            abi.r4 = abi.r29;
            abi.r3 = device;
            abi.r5 = abi.r30;
            self.call(abi, Service::ClearTextureSlot, 0x82BA5C98)?;
            if !abi.compare(abi.r30, 0).is_eq() {
                abi.r3 = abi.r30;
                self.call(abi, Service::ReleaseReference, 0x82BA5CA8)?;
            }
            abi.r29 += 1;
            abi.r28 += 4;
            abi.compare(abi.r29, 4);
        }
        abi.r11 = self.word(device, 10688);
        abi.r3 = device;
        abi.r18 = (abi.r11 & !1) | (abi.r18 & 1);
        self.put(device, 10688, abi.r18);
        abi.r11 = self.memory.wide(device as u32, 32) | abi.r26;
        self.memory.store_wide(device as u32, 32, abi.r11);
        self.call(abi, Service::FlushDevice, 0x82BA5CD8)
    }
}
