//! Display driver diagnostics and timing helpers.

use super::scaler_coefficients::{single, SCALER_RATIOS};
use super::*;

const VERSION_READY: u32 = 65_537;
const VERSION_LIMIT: u32 = 163_800;
const REPORT_BYTES: u64 = 260;
const DEBUG_MESSAGE_FLAG: u32 = 8085;
const DEBUG_MESSAGE_BUFFER: u32 = 24472;
const RESULT_PENDING: u64 = 47_841_280;

impl DisplayDevice {
    pub(super) unsafe fn write_indexed_register(&self, abi: &mut DisplayAbi) -> Option<()> {
        let register_base = 535_953_408u32;
        abi.r11 = u64::from((abi.r3 as u32).wrapping_add(register_base) << 2);
        (self.invoke)(
            self.context,
            abi,
            Service::StoreRegisterArgument,
            0,
            abi.r11 as u32,
        )
        .then_some(())
    }

    pub(super) unsafe fn report_display_diagnostic(&self, abi: &mut DisplayAbi) -> Option<()> {
        for (index, value) in [abi.r5, abi.r6, abi.r7, abi.r8, abi.r9, abi.r10]
            .into_iter()
            .enumerate()
        {
            self.memory
                .store_wide(self.stack as u32, 416 + index as u32 * 8, value);
        }
        abi.r31 = abi.r3;
        abi.r11 = self.stack + 80;
        abi.r10 = self.stack + 416;
        abi.r5 = abi.r4;
        abi.r4 = REPORT_BYTES;
        abi.r3 = self.stack + 96;
        self.put(abi.r11, 0, abi.r10);
        abi.r6 = self.word(self.stack, 80);
        self.call(abi, Service::FormatDisplayDiagnostic, 0x82BA07BC)?;
        abi.r11 = self.word(abi.r31, 0);
        let use_default = abi.compare(abi.r11, 0).is_eq();
        abi.r3 = self.stack + 96;
        if use_default {
            self.call(abi, Service::PrintDisplayDiagnostic, 0x82BA07DC)
        } else {
            abi.ctr = abi.r11;
            self.call(abi, Service::Indirect, 0x82BA07D4)
        }
    }

    pub(super) unsafe fn is_display_version_ready(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.call(abi, Service::ParseDisplayDecimal, 0x82BA0FC8)?;
        let remaining = VERSION_READY.wrapping_sub(abi.r3 as u32);
        abi.r11 = u64::from(remaining.leading_zeros());
        abi.r3 = u64::from(abi.r11 == 32);
        Some(())
    }

    pub(super) unsafe fn set_display_version(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        self.call(abi, Service::ParseDisplayDecimal, 0x82BA1008)?;
        abi.r11 = u64::from(VERSION_LIMIT);
        if abi.compare(abi.r3, abi.r11).is_lt() {
            abi.r3 = abi.r31;
            self.call(abi, Service::ParseDisplayDecimal, 0x82BA1020)?;
            abi.r11 = abi.r3 as i32 as i64 as u64;
        }
        abi.r10 = TITLE_NOTIFICATIONS;
        abi.r3 = 1;
        self.put(abi.r10, 22116, abi.r11);
        Some(())
    }

    pub(super) unsafe fn set_display_debug_message(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = DRIVER_STATE;
        abi.r4 = abi.r3;
        abi.r11 = abi.r31 + u64::from(DEBUG_MESSAGE_FLAG);
        abi.r5 = REPORT_BYTES;
        abi.r3 = abi.r31 + u64::from(DEBUG_MESSAGE_BUFFER);
        self.call(abi, Service::CopyDisplayMessage, 0x82BA1070)?;
        abi.r11 = 1;
        abi.r3 = 1;
        self.put_byte(abi.r31, DEBUG_MESSAGE_FLAG, 1);
        Some(())
    }

    pub(super) unsafe fn forward_display_flush(&self, abi: &mut DisplayAbi) -> Option<()> {
        self.call(abi, Service::ForwardDisplayFlush, 0)
    }

    pub(super) unsafe fn describe_display_command(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r10 = abi.r3;
        if abi.compare(abi.r4, 0).is_eq() {
            abi.r3 = (-2099642368_i64 as u64) | 23;
            return Some(());
        }
        let command = self.memory.byte(abi.r10 as u32, 4) as i8;
        abi.r11 = command as i64 as u64;
        match Self::display_command_action(abi) {
            CommandAction::Describe => {
                abi.r11 = SCALER_RATIOS;
                abi.r3 = abi.r4;
                abi.r4 = SCALER_RATIOS - 17460;
                self.call(abi, Service::FormatDisplayCommand, 0x82BA7DB8)?;
            }
            CommandAction::Message => {
                abi.r3 = abi.r10;
                self.call(abi, Service::ReadDisplayCommandMessage, 0x82BA7DD8)?;
            }
            CommandAction::Ignore => {}
        }
        abi.r3 = RESULT_PENDING;
        Some(())
    }

    pub(super) unsafe fn read_display_command_message(&self, abi: &mut DisplayAbi) -> Option<()> {
        const SOURCE: u64 = SCALER_RATIOS - 17616;
        let table = self.stack + 80;
        abi.r10 = SCALER_RATIOS;
        abi.r11 = abi.r3;
        abi.r9 = SOURCE;
        abi.r29 = abi.r11 + 6;
        abi.r26 = abi.r4;
        abi.r10 = self.word(SOURCE, 0);
        abi.r25 = abi.r5;
        abi.r27 = -2099642368_i64 as u64 | 7;
        abi.r11 = self.word(SOURCE, 4);
        abi.r9 = self.half(SOURCE, 8);
        self.put(table, 0, abi.r10);
        self.put(table, 4, abi.r11);
        self.put_half(table, 8, abi.r9 as u16);
        self.clear_display_command_text(abi, table + 10, 54, 0x82BA1114)?;

        self.copy_display_command_words(abi, table + 68, SOURCE + 12, 3976, false);
        self.clear_display_command_text(abi, table + 68 + 13, 51, 0x82BA1158)?;

        let row = table + 68 * 2;
        self.put(row - 4, 0, DRIVER_DATA + 4000);
        abi.r11 = self.word(SOURCE, 28);
        abi.r10 = self.word(SOURCE, 32);
        abi.r9 = self.half(SOURCE, 36);
        self.put(row, 0, abi.r11);
        self.put(row, 4, abi.r10);
        self.put_half(row, 8, abi.r9 as u16);
        self.clear_display_command_text(abi, row + 10, 54, 0x82BA1194)?;

        let row = table + 68 * 3;
        self.put(row - 4, 0, DRIVER_DATA + 4024);
        abi.r9 = row;
        abi.r10 = SOURCE + 40;
        abi.ctr = 19;
        for _ in 0..19 {
            abi.r11 = u64::from(self.memory.byte(abi.r10 as u32, 0));
            abi.r10 += 1;
            self.put_byte(abi.r9, 0, abi.r11);
            abi.r9 += 1;
            abi.ctr -= 1;
        }
        self.clear_display_command_text(abi, row + 19, 45, 0x82BA11DC)?;

        for (index, source, handler, count, copy, clear) in [
            (4, SOURCE + 60, 4080, 27, 0x82BA11FC, 0x82BA120C),
            (5, SOURCE + 88, 4168, 25, 0x82BA122C, 0x82BA123C),
        ] {
            let row = table + index * 68;
            abi.r10 = DRIVER_DATA;
            abi.r4 = source;
            abi.r11 = DRIVER_DATA + handler;
            abi.r3 = row;
            abi.r5 = count;
            self.put(row - 4, 0, abi.r11);
            self.call(abi, Service::CopyMemory, copy)?;
            self.clear_display_command_text(abi, row + count, 64 - count, clear)?;
        }

        self.copy_display_command_words(abi, table + 68 * 6, SOURCE + 116, 4264, true);
        self.clear_display_command_text(abi, table + 68 * 6 + 15, 49, 0x82BA1288)?;
        self.copy_display_command_words(abi, table + 68 * 7, SOURCE + 132, 4240, false);
        self.clear_display_command_text(abi, table + 68 * 7 + 13, 51, 0x82BA12CC)?;

        abi.r11 = DRIVER_DATA + 4264;
        abi.r28 = 0;
        abi.r31 = table;
        self.put(table + 540, 0, abi.r11);
        while abi.r28 < 8 {
            abi.r11 = abi.r31;
            loop {
                abi.r10 = u64::from(self.memory.byte(abi.r11 as u32, 0));
                abi.r11 += 1;
                if abi.compare(abi.r10, 0).is_eq() {
                    break;
                }
            }
            abi.r4 = abi.r31;
            abi.r11 -= abi.r31 + 1;
            abi.r3 = abi.r29;
            abi.r30 = u64::from(abi.r11 as u32);
            abi.r5 = abi.r30;
            self.call(abi, Service::CompareDisplayCommandPrefix, 0x82BA1310)?;
            if abi.condition(abi.r3).is_eq() {
                abi.r10 = abi.r28 * 68;
                abi.r9 = table + 64;
                abi.r11 = abi.r30 + abi.r29;
                abi.r3 = abi.r11 + 1;
                abi.r11 = self.word(abi.r9 + abi.r10, 0);
                self.indirect(abi, abi.r11, 0x82BA1364)?;
                abi.r27 = 47841280;
                if !abi.condition(abi.r3).is_eq() {
                    return self.finish_display_command_message(abi, SCALER_RATIOS - 17468);
                }
                break;
            }
            abi.r28 += 1;
            abi.r31 += 68;
            abi.compare(abi.r28, 8);
        }
        self.finish_display_command_message(abi, SCALER_RATIOS - 17460)
    }

    unsafe fn copy_display_command_words(
        &self,
        abi: &mut DisplayAbi,
        row: u64,
        input: u64,
        handler: u64,
        has_half: bool,
    ) {
        self.put(row - 4, 0, DRIVER_DATA + handler);
        abi.r11 = self.word(input, 0);
        abi.r10 = self.word(input, 4);
        abi.r8 = self.word(input, 8);
        self.put(row, 0, abi.r11);
        self.put(row, 4, abi.r10);
        self.put(row, 8, abi.r8);
        let last = if has_half {
            abi.r7 = self.half(input, 12);
            self.put_half(row, 12, abi.r7 as u16);
            14
        } else {
            12
        };
        abi.r9 = u64::from(self.memory.byte(input as u32, last));
        self.put_byte(row, last, abi.r9);
    }

    unsafe fn clear_display_command_text(
        &self,
        abi: &mut DisplayAbi,
        start: u64,
        remaining: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r5 = remaining;
        abi.r4 = 0;
        abi.r3 = start;
        self.call(abi, Service::FillMemory, resume)
    }

    unsafe fn finish_display_command_message(
        &self,
        abi: &mut DisplayAbi,
        result: u64,
    ) -> Option<()> {
        abi.r11 = SCALER_RATIOS;
        abi.r4 = result;
        abi.r5 = abi.r25;
        abi.r3 = abi.r26;
        self.call(abi, Service::CopyDisplayMessage, 0x82BA133C)?;
        abi.r3 = abi.r27;
        Some(())
    }

    fn display_command_action(abi: &mut DisplayAbi) -> CommandAction {
        match abi.compare_signed(abi.r11, 107) {
            Ordering::Equal => return CommandAction::Describe,
            Ordering::Greater => {
                if abi.compare_signed(abi.r11, 109).is_eq() {
                    return CommandAction::Message;
                }
                return if abi.compare_signed(abi.r11, 116).is_eq() {
                    CommandAction::Describe
                } else {
                    CommandAction::Ignore
                };
            }
            Ordering::Less => {}
        }
        if abi.compare_signed(abi.r11, 97).is_eq() {
            return CommandAction::Describe;
        }
        if !abi.compare_signed(abi.r11, 98).is_gt() {
            return CommandAction::Ignore;
        }
        if !abi.compare_signed(abi.r11, 100).is_gt() {
            return CommandAction::Describe;
        }
        if !abi.compare_signed(abi.r11, 101).is_gt() {
            return CommandAction::Ignore;
        }
        if abi.compare_signed(abi.r11, 103).is_gt() {
            CommandAction::Ignore
        } else {
            CommandAction::Describe
        }
    }

    pub(super) unsafe fn scale_display_timing(&self, abi: &mut DisplayAbi) -> Option<()> {
        let denominator = abi.r4;
        abi.r31 = denominator;
        abi.r11 = 0x7fff_ffff;
        self.put(self.stack, 80, abi.r11);
        abi.cr6 = abi.flags(denominator.cmp(&0));
        if denominator == 0 {
            abi.f1 = self.load_float(self.stack, 80).to_bits();
            return Some(());
        }
        self.timing_integer_as_double(abi);
        abi.r11 = DEVICE_GLOBALS;
        abi.r3 = abi.r31;
        abi.f0 = self.memory.wide(DEVICE_GLOBALS as u32, 3544);
        abi.f31 = (f64::from_bits(abi.f1) * f64::from_bits(abi.f0)).to_bits();
        self.timing_integer_as_double(abi);
        abi.f0 = (f64::from_bits(abi.f31) / f64::from_bits(abi.f1)).to_bits();
        abi.f1 = single(f64::from_bits(abi.f0)).to_bits();
        Some(())
    }

    unsafe fn timing_integer_as_double(&self, abi: &mut DisplayAbi) {
        let zeros = abi.r3.leading_zeros();
        abi.r5 = u64::from(zeros);
        abi.r3 = abi.r3.checked_shl(zeros).unwrap_or_default();
        abi.cr0 = abi.flags((abi.r3 as i64).cmp(&0));
        if abi.r3 != 0 {
            abi.carry = true;
            abi.r5 = 1086 - abi.r5;
            abi.r3 = (abi.r5 << 52) | ((abi.r3 >> 11) & 0x000f_ffff_ffff_ffff);
        }
        self.memory
            .store_wide(self.stack as u32, (-8i32) as u32, abi.r3);
        abi.f1 = abi.r3;
    }
}

enum CommandAction {
    Describe,
    Message,
    Ignore,
}
