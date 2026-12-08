//! Read display registers and format diagnostic reports.

use super::scaler_coefficients::SCALER_RATIOS;
use super::*;

const REPORT_TABLE: u64 = TITLE_NOTIFICATIONS + 23616;
const FORMAT_SEPARATOR: u64 = -2112946176_i64 as u64 + 7908;

impl DisplayDevice {
    pub(super) unsafe fn dump_display_register_tables(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r3 = 1488;
        self.read_dump_register(abi, 0x82BA0810)?;
        abi.r29 = abi.r3;
        abi.r11 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r5 = SCALER_RATIOS - 21264;
        abi.r4 = SCALER_RATIOS - 21252;
        abi.r6 = abi.r29;
        abi.r3 = abi.r31;
        abi.r28 = 0;
        self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0834)?;
        abi.r26 = 11;
        abi.r27 = REPORT_TABLE;
        abi.r11 = REPORT_TABLE - 328;
        abi.r30 = abi.r11 + 4;
        abi.r11 = -2112946176_i64 as u64;
        abi.r25 = FORMAT_SEPARATOR;
        for _ in 0..11 {
            abi.r11 = self.word(abi.r30 - 4, 0) & abi.r29;
            if !abi.condition(abi.r11).is_eq() {
                if !abi.compare_signed(abi.r28, 0).is_eq() {
                    abi.r4 = abi.r25;
                    abi.r3 = abi.r31;
                    self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0870)?;
                }
                abi.r3 = abi.r31;
                abi.r4 = self.word(abi.r30, 0);
                self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA087C)?;
                abi.r28 = 1;
            }
            abi.carry = abi.r26 as u32 > 0;
            abi.r26 = abi.r26.wrapping_sub(1);
            abi.condition(abi.r26);
            abi.r30 += 8;
        }
        if abi.compare_signed(abi.r28, 0).is_eq() {
            self.report_dump_header(abi, 21232, 0x82BA08A4)?;
        }
        self.report_dump_header(abi, 21212, 0x82BA08B4)?;
        abi.r11 = self.word(abi.r31, 8);
        abi.r4 = 0;
        abi.r3 = 3857;
        self.indirect(abi, abi.r11, 0x82BA08C8)?;
        abi.r3 = 1;
        self.call(abi, Service::WaitDisplayRegister, 0x82BA08D0)?;
        abi.r3 = 3858;
        self.read_dump_register(abi, 0x82BA08E0)?;
        abi.r11 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r28 = SCALER_RATIOS - 21188;
        abi.r6 = abi.r3;
        abi.r5 = SCALER_RATIOS - 21208;
        abi.r4 = abi.r28;
        abi.r3 = abi.r31;
        self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0900)?;
        self.report_display_status_registers(abi)?;
        self.report_display_indexed_registers(abi)
    }

    unsafe fn read_dump_register(&self, abi: &mut DisplayAbi, resume: u32) -> Option<()> {
        abi.r11 = self.word(abi.r31, 4);
        self.indirect(abi, abi.r11, resume)
    }

    unsafe fn report_dump_header(
        &self,
        abi: &mut DisplayAbi,
        offset: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r3 = abi.r31;
        abi.r4 = SCALER_RATIOS - offset;
        self.call(abi, Service::ReportDisplayDiagnostic, resume)
    }

    unsafe fn report_display_status_registers(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r30 = abi.r27 - 240;
        abi.r29 = 30;
        for _ in 0..30 {
            abi.r3 = self.word(abi.r30, 0);
            self.read_dump_register(abi, 0x82BA0918)?;
            abi.r6 = abi.r3;
            abi.r4 = abi.r28;
            abi.r5 = self.word(abi.r30, 4);
            abi.r3 = abi.r31;
            self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA092C)?;
            abi.carry = abi.r29 as u32 > 0;
            abi.r29 = abi.r29.wrapping_sub(1);
            abi.condition(abi.r29);
            abi.r30 += 8;
        }
        Some(())
    }

    unsafe fn report_display_indexed_registers(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r10 = SCALER_RATIOS;
        abi.r9 = SCALER_RATIOS;
        abi.r8 = DEVICE_GLOBALS;
        abi.r30 = abi.r27 + 16;
        abi.r23 = 5;
        abi.r26 = SCALER_RATIOS - 21148;
        abi.r27 = SCALER_RATIOS - 21156;
        abi.r25 = SCALER_RATIOS - 21168;
        abi.r24 = DEVICE_GLOBALS + 3200;
        for _ in 0..5 {
            abi.r4 = abi.r24;
            abi.r3 = abi.r31;
            self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA096C)?;
            abi.r11 = self.word(abi.r30, 0);
            abi.r29 = 0;
            if abi.compare(abi.r11, 0).is_gt() {
                self.report_indexed_register_rows(abi)?;
            }
            abi.carry = abi.r23 as u32 > 0;
            abi.r23 = abi.r23.wrapping_sub(1);
            abi.condition(abi.r23);
            abi.r30 += 24;
        }
        Some(())
    }

    unsafe fn report_indexed_register_rows(&self, abi: &mut DisplayAbi) -> Option<()> {
        loop {
            abi.r4 = abi.r25;
            abi.r5 = self.word(abi.r30, 4);
            abi.r6 = abi.r29;
            abi.r3 = self.stack + 112;
            self.call(abi, Service::FormatDisplayCommand, 0x82BA0990)?;
            abi.r28 = abi.r29;
            abi.r29 += 8;
            loop {
                abi.r11 = self.word(abi.r30, 0);
                if abi.compare(abi.r29, abi.r11).is_lt() {
                    abi.r11 = abi.r29;
                }
                if !abi.compare(abi.r28, abi.r11).is_lt() {
                    break;
                }
                self.read_indexed_report_value(abi)?;
                abi.r28 += 1;
            }
            abi.r4 = abi.r26;
            abi.r5 = self.stack + 112;
            abi.r3 = abi.r31;
            self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0A38)?;
            abi.r11 = self.word(abi.r30, 0);
            if !abi.compare(abi.r29, abi.r11).is_lt() {
                return Some(());
            }
        }
    }

    unsafe fn read_indexed_report_value(&self, abi: &mut DisplayAbi) -> Option<()> {
        let shift = self.word(abi.r30 - 4, 0) as u32 & 63;
        abi.r10 = self.word(abi.r30 - 8, 0);
        abi.r11 = u64::from((abi.r28 as u32).checked_shl(shift).unwrap_or(0));
        abi.r3 = self.word(abi.r30 - 16, 0);
        abi.r9 = self.word(abi.r31, 8);
        abi.r4 = abi.r11 | abi.r10;
        self.indirect(abi, abi.r9, 0x82BA09D0)?;
        abi.r3 = 1;
        self.call(abi, Service::WaitDisplayRegister, 0x82BA09D8)?;
        abi.r3 = self.word(abi.r30 - 12, 0);
        self.read_dump_register(abi, 0x82BA09E8)?;
        let start = self.stack + 112;
        abi.r11 = start;
        abi.r5 = abi.r3;
        loop {
            abi.r9 = u64::from(self.memory.byte(abi.r11 as u32, 0));
            abi.r11 += 1;
            if abi.compare(abi.r9, 0).is_eq() {
                break;
            }
        }
        abi.r10 = start;
        abi.r11 = u64::from(abi.r11.wrapping_sub(start).wrapping_sub(1) as u32);
        abi.r4 = abi.r27;
        abi.r3 = start + abi.r11;
        self.call(abi, Service::FormatDisplayCommand, 0x82BA0A20)
    }

    pub(super) unsafe fn run_device_diagnostics(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r11 = DRIVER_DATA;
        abi.r10 = DRIVER_DATA + 1864;
        abi.r9 = DRIVER_DATA + 1880;
        abi.r8 = abi.r4;
        self.read_diagnostic_register(abi, 1488, 0x82BA0B5C)?;
        abi.r29 = abi.r3;
        self.read_diagnostic_register(abi, 3878, 0x82BA0B68)?;
        self.read_diagnostic_register(abi, 448, 0x82BA0B70)?;
        abi.r27 = abi.r3;
        self.read_diagnostic_register(abi, 1403, 0x82BA0B7C)?;
        abi.r23 = abi.r3;
        self.read_diagnostic_register(abi, 1404, 0x82BA0B88)?;
        abi.r28 = abi.r3;
        self.read_diagnostic_register(abi, 1405, 0x82BA0B94)?;
        abi.r26 = abi.r3;
        self.read_diagnostic_register(abi, 1402, 0x82BA0BA0)?;
        abi.r30 = abi.r3;
        abi.r3 = 3200;
        abi.r4 = 12;
        self.call(abi, Service::WriteIndexedRegister, 0x82BA0BB0)?;
        self.read_diagnostic_register(abi, 3201, 0x82BA0BB8)?;
        abi.r24 = abi.r3;
        for (offset, resume) in [
            (160, 0x82BA0BC4),
            (164, 0x82BA0BD0),
            (168, 0x82BA0BDC),
            (172, 0x82BA0BE8),
        ] {
            self.read_diagnostic_register(abi, 3201, resume)?;
            self.put(self.stack, offset, abi.r3);
        }
        abi.r25 = 0;
        self.put(self.stack, 144, abi.r8);
        self.put(self.stack, 148, abi.r10);
        self.put(self.stack, 152, abi.r9);
        if !abi.compare(abi.r31, 0).is_eq() {
            self.report_device_diagnostic_state(abi)?;
        }
        abi.r11 = 0x8005_0110u32 as i32 as i64 as u64;
        if abi.compare(abi.r29, abi.r11).is_eq() {
            abi.r11 = 0x0bad_f00d;
            if !abi.compare(abi.r28, abi.r11).is_eq() && !abi.compare(abi.r27, 0).is_eq() {
                abi.r5 = abi.r28;
                abi.r6 = abi.r26;
                return self.report_diagnostic_result(abi, 20264, 0x82BA0CBC);
            }
        }
        abi.r11 = abi.r30 & 0xf800_0000;
        abi.r10 = 0x0800_0000;
        abi.r3 = self.stack + 144;
        if abi.compare(abi.r11, abi.r10).is_eq() {
            return self.report_unavailable_display_packet(abi);
        }
        self.call(abi, Service::DumpDisplayRegisterTables, 0x82BA0D14)?;
        self.report_device_diagnostic_result(abi)
    }

    unsafe fn read_diagnostic_register(
        &self,
        abi: &mut DisplayAbi,
        index: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = index;
        self.call(abi, Service::ReadIndexedRegister, resume)
    }

    unsafe fn report_device_diagnostic_state(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.report_diagnostic_result(abi, 20428, 0x82BA0C14)?;
        abi.r10 = SCALER_RATIOS;
        abi.r9 = self.word(abi.r31, 16560);
        abi.r7 = SCALER_RATIOS - 20436;
        abi.r4 = SCALER_RATIOS - 20396;
        abi.r6 = 1;
        abi.r5 = 7645;
        abi.r3 = self.stack + 144;
        abi.r11 = self.word(DEVICE_GLOBALS, 2208);
        abi.r8 = self.half(abi.r11, 4);
        self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0C44)?;
        abi.r7 = self.word(abi.r31, 10900);
        abi.r5 = abi.r31;
        abi.r6 = self.word(abi.r31, 10896);
        self.report_diagnostic_result(abi, 20352, 0x82BA0C60)?;
        abi.r5 = self.word(abi.r31, 10908);
        abi.r3 = self.stack + 144;
        abi.r4 = SCALER_RATIOS - 20304;
        abi.r11 = self.word(abi.r31, 10896);
        abi.r6 = self.word(abi.r11, 0);
        self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0C7C)
    }

    unsafe fn report_diagnostic_result(
        &self,
        abi: &mut DisplayAbi,
        offset: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r3 = self.stack + 144;
        abi.r4 = SCALER_RATIOS - offset;
        self.call(abi, Service::ReportDisplayDiagnostic, resume)
    }

    unsafe fn report_unavailable_display_packet(&self, abi: &mut DisplayAbi) -> Option<()> {
        if abi.compare(abi.r31, 0).is_eq() {
            return self.report_diagnostic_result(abi, 19928, 0x82BA0E74);
        }
        abi.r10 = self.word(abi.r31, 23992);
        abi.r9 = u64::from((abi.r30 as u32).rotate_left(4) & 0x3f0);
        abi.r11 = abi.r30.rotate_left(32) & 0x3f_0000_0000;
        abi.r8 = SCALER_RATIOS;
        abi.r4 = SCALER_RATIOS - 20104;
        abi.r10 = self.word(abi.r10 + abi.r9, 0);
        abi.r5 = abi.r10 + abi.r11;
        self.call(abi, Service::ReportDisplayDiagnostic, 0x82BA0D00)
    }

    unsafe fn report_device_diagnostic_result(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = 0x0401_0000;
        abi.r31 = abi.r29 & 0x7ffb_f0e0;
        if abi.compare(abi.r31, abi.r11).is_eq() {
            self.report_diagnostic_result(abi, 19768, 0x82BA0D3C)?;
            self.report_diagnostic_result(abi, 19632, 0x82BA0D4C)?;
            abi.r25 = 1;
        }
        self.report_diagnostic_scratch(abi)?;
        if abi.compare(abi.r31, 0).is_eq() {
            self.report_diagnostic_result(abi, 19168, 0x82BA0DB8)?;
            self.report_diagnostic_result(abi, 19024, 0x82BA0DC8)?;
            self.report_diagnostic_result(abi, 18872, 0x82BA0DD8)?;
            abi.r25 = 1;
        }
        abi.r11 = 0x0040_0020;
        let masked_status = abi.r31 & 0x007f_ffe0;
        abi.r10 = (masked_status << 32) | (masked_status & 0xffc0_003f);
        if abi.compare(abi.r10, abi.r11).is_eq() {
            self.report_diagnostic_result(abi, 18824, 0x82BA0E04)?;
            self.report_diagnostic_result(abi, 18664, 0x82BA0E14)?;
            self.report_diagnostic_result(abi, 18504, 0x82BA0E24)?;
            abi.r25 = 1;
        }
        if !abi.compare(abi.r23, 0).is_eq() {
            abi.r5 = abi.r23;
            self.report_diagnostic_result(abi, 21144, 0x82BA0E44)?;
            abi.r4 = abi.r23;
            abi.r3 = self.stack + 144;
            self.call(abi, Service::ReportDiagnosticRegisters, 0x82BA0E50)?;
        }
        let offset = if abi.compare_signed(abi.r25, 0).is_eq() {
            18176
        } else {
            18320
        };
        self.report_diagnostic_result(abi, offset, 0x82BA0E74)
    }

    unsafe fn report_diagnostic_scratch(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r11 = abi.r24 & 0x20;
        if !abi.condition(abi.r11).is_eq() {
            abi.r11 = abi.r24 & 0x7c0;
            if abi.condition(abi.r11).is_eq() {
                let offset = u64::from((abi.r24 as u32).rotate_left(21) & 12);
                abi.r10 = self.stack + 160;
                abi.r9 = 2097152;
                abi.r11 = self.word(abi.r10 + offset, 0) & 0x07f0_0000;
                if abi.compare(abi.r11, abi.r9).is_eq() {
                    self.report_diagnostic_result(abi, 19480, 0x82BA0D8C)?;
                    self.report_diagnostic_result(abi, 19344, 0x82BA0D9C)?;
                    abi.r25 = 1;
                }
            }
        }
        Some(())
    }
}
