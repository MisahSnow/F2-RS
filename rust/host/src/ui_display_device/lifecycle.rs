//! Coordinate display engines, driver notifications, and worker ownership.

use super::*;

const INTERRUPT_HANDLER: u64 = DRIVER_DATA - 18216;
const WORKER_EVENTS: u32 = 11356;
const WORKER_STRIDE: u64 = 80;
const WORKER_EVENT_COUNT: u64 = 6;

impl DisplayDevice {
    pub(super) unsafe fn start_display_device(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        let parameters = abi.r4;
        abi.r31 = device;
        abi.r30 = parameters;
        for (offset, resume) in [(14944, 0x82BA023C), (14972, 0x82BA0244)] {
            abi.r3 = device.wrapping_add(offset);
            self.call(abi, Service::InitializeLock, resume)?;
        }

        const ENGINE_ARGUMENTS: u64 = -2113339392_i64 as u64;
        abi.r11 = ENGINE_ARGUMENTS;
        abi.r10 = ENGINE_ARGUMENTS;
        abi.r7 = ENGINE_ARGUMENTS + 3544;
        abi.r9 = DRIVER_DATA;
        abi.r6 = ENGINE_ARGUMENTS + 2392;
        abi.r5 = 0;
        abi.r4 = DRIVER_DATA + 352;
        abi.r3 = 501022721;
        abi.r11 = u64::from(self.memory.byte(device as u32, 10942)) | 4;
        self.put_byte(device, 10942, abi.r11);
        self.call(abi, Service::InitializeEngines, 0x82BA0278)?;
        if !self.system_process(abi, 0x82BA027C)? {
            self.register_start_notifications(abi)?;
        }

        abi.r28 = 0;
        abi.r11 = DRIVER_DATA;
        self.put(device, 16712, 0);
        abi.r4 = device;
        abi.r3 = INTERRUPT_HANDLER;
        self.call(abi, Service::SetInterruptCallback, 0x82BA02BC)?;
        let system = self.system_process(abi, 0x82BA02C0)?;
        abi.r11 = self.process_device_slot(system);
        self.put(abi.r11, 0, device);
        abi.r7 = self.stack + 80;
        self.put_half(self.stack, 80, 0);
        abi.r6 = 4;
        abi.r5 = device.wrapping_add(16716);
        abi.r4 = 10;
        abi.r3 = 3;
        self.call(abi, Service::ReadVideoConfig, 0x82BA02FC)?;
        if abi.condition(abi.r3).is_lt() || !self.start_device_resources(abi, device, parameters)? {
            abi.r3 = 0;
            return Some(());
        }

        self.enable_device_exports(abi, device)?;
        self.configure_display_clock(abi, device)?;
        abi.r3 = device;
        self.call(abi, Service::NotifyDisplayStart, 0x82BA0438)?;
        abi.r5 = 1;
        abi.r4 = 1;
        abi.r3 = device;
        self.call(abi, Service::RetrainDisplayMemory, 0x82BA0448)?;
        abi.r4 = 0;
        abi.r3 = device;
        self.call(abi, Service::SetDisplayState, 0x82BA0454)?;
        abi.r30 = DRIVER_STATE;
        abi.r11 = self.word(DRIVER_STATE, 28520);
        if abi.compare_signed(abi.r11, 0).is_eq() {
            self.call(abi, Service::IsTrainingSuccessful, 0x82BA0468)?;
            abi.r11 = u64::from(abi.r3 as u32 == 0);
            self.put(DRIVER_STATE, 28520, abi.r11);
        }
        if !self.system_process(abi, 0x82BA0478)? {
            abi.r11 = device.wrapping_add(23380);
            abi.r9 = u64::MAX;
            abi.r10 = 41;
            abi.ctr = 41;
            for _ in 0..41 {
                self.put(abi.r11, 0, abi.r9);
                abi.r11 = abi.r11.wrapping_add(4);
                abi.ctr -= 1;
            }
        }
        abi.r3 = 1;
        Some(())
    }

    unsafe fn register_start_notifications(&self, abi: &mut DisplayAbi) -> Option<()> {
        for (offset, resume) in [(23736, 0x82BA0294), (23752, 0x82BA02A4)] {
            abi.r11 = TITLE_NOTIFICATIONS;
            abi.r4 = 1;
            abi.r3 = TITLE_NOTIFICATIONS + offset;
            self.call(abi, Service::RegisterTitleNotification, resume)?;
        }
        Some(())
    }

    unsafe fn start_device_resources(
        &self,
        abi: &mut DisplayAbi,
        device: u64,
        parameters: u64,
    ) -> Option<bool> {
        abi.r4 = parameters.wrapping_add(72);
        abi.r3 = device;
        self.call(abi, Service::SetRingParameters, 0x82BA0318)?;
        if !abi.condition(abi.r3).is_eq() {
            return Some(false);
        }
        for (service, resume) in [
            (Service::InitializeDeviceResources, 0x82BA0328),
            (Service::InitializeDeviceQueues, 0x82BA0338),
            (Service::InitializeDeviceState, 0x82BA0348),
        ] {
            abi.r3 = device;
            self.call(abi, service, resume)?;
            if abi.condition(abi.r3).is_eq() {
                return Some(false);
            }
        }
        abi.r11 = u64::MAX;
        abi.r3 = device;
        self.put(device, 21560, abi.r11);
        self.put(device, 21564, abi.r11);
        self.call(abi, Service::ResetDeviceState, 0x82BA0364)?;
        abi.r4 = parameters;
        abi.r3 = device;
        self.call(abi, Service::InitializeDisplayParameters, 0x82BA0370)?;
        if abi.condition(abi.r3).is_eq() {
            return Some(false);
        }
        abi.r3 = device;
        self.call(abi, Service::CommitDisplayParameters, 0x82BA0380)?;
        Some(true)
    }

    unsafe fn enable_device_exports(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        abi.r30 = self.word(abi.r13, 0);
        abi.r29 = 16;
        abi.r4 = POOL_TAG;
        abi.r3 = 0;
        abi.r11 = self.word(abi.r30, 16) + 1;
        self.put(abi.r30, 16, abi.r11);
        self.call(abi, Service::UpdateDisplayCache, 0x82BA03A0)?;
        abi.r10 = self.word(abi.r30, 16).wrapping_sub(1);
        self.put(abi.r30, 16, abi.r10);
        self.device_exports(abi, abi.r28);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r10 = self.word(abi.r11, 0);
            if abi.compare(abi.r10, 8).is_gt() {
                abi.r10 = device.wrapping_add(16720);
                abi.r9 = device.wrapping_add(16724);
                self.put(abi.r11, 4, abi.r10);
                self.put(abi.r11, 8, abi.r9);
            }
            abi.r10 = device.wrapping_add(16560);
            abi.r9 = device.wrapping_add(21576);
            self.put(abi.r11, 24, abi.r10);
            self.put(abi.r11, 28, abi.r9);
        }
        abi.r3 = device;
        self.call(abi, Service::SynchronizeDevice, 0x82BA0408)
    }

    unsafe fn configure_display_clock(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        const CLOCK_DATA: u64 = -2113273856_i64 as u64;
        abi.r3 = self.stack + 88;
        self.call(abi, Service::ReadClockFrequency, 0x82BA0410)?;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let raw_frequency = self.memory.wide(self.stack as u32, 88) as i64;
        abi.r11 = CLOCK_DATA;
        abi.r3 = device;
        let clock_scale = f32::from_bits(self.word(CLOCK_DATA.wrapping_sub(27456), 0) as u32);
        let frequency = (raw_frequency as f64) as f32;
        let period = (f64::from(clock_scale) / f64::from(frequency)) as f32;
        abi.f13 = f64::from(frequency).to_bits();
        abi.f0 = f64::from(period).to_bits();
        self.put(device, 21588, u64::from(frequency.to_bits()));
        self.put(device, 21592, u64::from(period.to_bits()));
        Some(())
    }

    unsafe fn device_exports(&self, abi: &mut DisplayAbi, fallback: u64) {
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
        abi.r11 = if abi.compare(abi.r11, 0).is_eq() {
            fallback
        } else {
            self.word(abi.r11, 32)
        };
    }

    pub(super) unsafe fn stop_display_device(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        abi.r11 = self.word(device, ACTIVE_BINDINGS);
        if !abi.compare(abi.r11, 0).is_eq() {
            self.call(abi, Service::QuiesceDevice, 0x82BA04C8)?;
        }
        abi.r30 = 0;
        abi.r27 = POOL_TAG;
        abi.r11 = u64::from(self.memory.byte(device as u32, 10940)) & 0x80;
        if abi.condition(abi.r11).is_eq() {
            self.clear_device_workers(abi, device);
            self.release_primary_device(abi, device)?;
        }

        abi.r3 = self.word(device, 16728);
        if !abi.compare(abi.r3, 0).is_eq() {
            abi.r4 = abi.r27;
            self.call(abi, Service::FreeTaggedResource, 0x82BA0710)?;
        }
        abi.r31 = self.word(device, 21572);
        if !abi.compare(abi.r31, 0).is_eq() {
            let root = abi.r31;
            abi.r3 = self.word(root, 12);
            self.call(abi, Service::ReleaseResourceChain, 0x82BA0724)?;
            self.put(root, 12, abi.r30);
            abi.r4 = abi.r27;
            abi.r3 = self.word(root, 8);
            self.call(abi, Service::FreeTaggedResource, 0x82BA0734)?;
            abi.r4 = RECORD_TAG;
            abi.r3 = root;
            self.call(abi, Service::FreeTaggedResource, 0x82BA0740)?;
        }
        Some(())
    }

    unsafe fn clear_device_workers(&self, abi: &mut DisplayAbi, device: u64) {
        abi.r11 = self.word(device, WORKER_RECORDS);
        if abi.compare(abi.r11, 0).is_eq() {
            return;
        }
        abi.r10 = self.word(device, WORKER_COUNT);
        abi.r11 = abi.r30;
        if !abi.compare(abi.r10, 0).is_gt() {
            return;
        }
        abi.r10 = 544;
        loop {
            abi.r9 = self.word(device, WORKER_RECORDS);
            abi.r11 += 1;
            self.put(abi.r9, abi.r10 as u32, abi.r30);
            abi.r10 += 4;
            abi.r9 = self.word(device, WORKER_COUNT);
            if !abi.compare(abi.r11, abi.r9).is_lt() {
                break;
            }
        }
    }

    unsafe fn release_primary_device(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        for resume in [0x82BA052C, 0x82BA0540] {
            abi.r11 = self.word(device, ACTIVE_BINDINGS);
            if !abi.compare(abi.r11, 0).is_eq() {
                abi.r3 = device;
                self.call(abi, Service::FlushDevice, resume)?;
            }
        }
        abi.r3 = self.word(device, 21640);
        if !abi.compare(abi.r3, 0).is_eq() {
            abi.r4 = RECORD_TAG;
            self.call(abi, Service::FreeTaggedResource, 0x82BA0554)?;
            self.put(device, 21640, abi.r30);
        }
        abi.r3 = self.word(device, 21636);
        if !abi.compare(abi.r3, 0).is_eq() {
            abi.r4 = abi.r27;
            self.call(abi, Service::FreeTaggedResource, 0x82BA056C)?;
            self.put(device, 21636, abi.r30);
            self.put(device, 21644, abi.r30);
        }
        self.put(device, 21648, abi.r30);
        if !self.system_process(abi, 0x82BA057C)? {
            abi.r3 = device;
            self.call(abi, Service::WaitForDisplay, 0x82BA058C)?;
            abi.r10 = DRIVER_STATE;
            abi.r11 = abi.r30;
            self.put_byte(DRIVER_STATE, 8084, abi.r11);
        }
        abi.r3 = device;
        self.call(abi, Service::NotifyDisplayStop, 0x82BA05A0)?;
        abi.r3 = 0;
        self.call(abi, Service::SetCommandIdentifier, 0x82BA05A8)?;
        abi.r3 = device;
        self.call(abi, Service::ReleaseDeviceBindings, 0x82BA05B0)?;

        abi.r4 = abi.r27;
        abi.r3 = self.word(device, WORKER_RECORDS);
        self.call(abi, Service::FreeTaggedResource, 0x82BA05BC)?;
        abi.r4 = RECORD_TAG;
        abi.r3 = self.word(device, 23992);
        self.call(abi, Service::FreeTaggedResource, 0x82BA05C8)?;
        self.put(device, WORKER_RECORDS, abi.r30);
        self.put(device, 23992, abi.r30);
        abi.r4 = abi.r27;
        self.put(device, 10948, abi.r30);
        abi.r3 = self.word(device, 11804);
        self.call(abi, Service::FreeTaggedResource, 0x82BA05E0)?;
        self.stop_workers(abi, device)?;

        self.put(device, 10984, abi.r30);
        abi.r4 = abi.r27;
        self.put(device, 10988, abi.r30);
        abi.r3 = self.word(device, 13780);
        self.call(abi, Service::FreeTaggedResource, 0x82BA0654)?;
        self.device_exports(abi, abi.r30);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r10 = self.word(abi.r11, 0);
            if abi.compare(abi.r10, 8).is_gt() {
                self.put(abi.r11, 4, abi.r30);
                self.put(abi.r11, 8, abi.r30);
            }
            self.put(abi.r11, 24, abi.r30);
            self.put(abi.r11, 28, abi.r30);
        }
        abi.r4 = 0;
        abi.r3 = 0;
        self.call(abi, Service::SetInterruptCallback, 0x82BA06A4)?;
        abi.r4 = 0;
        abi.r3 = device;
        self.call(abi, Service::SetRingParameters, 0x82BA06B0)?;
        self.finish_device_shutdown(abi)
    }

    unsafe fn stop_workers(&self, abi: &mut DisplayAbi, device: u64) -> Option<()> {
        abi.r29 = device.wrapping_add(u64::from(WORKER_EVENTS));
        abi.r28 = WORKER_EVENT_COUNT;
        for _ in 0..WORKER_EVENT_COUNT {
            abi.r11 = self.word(abi.r29, 16);
            if !abi.compare(abi.r11, 0).is_eq() {
                abi.r5 = 0;
                abi.r4 = 1;
                abi.r3 = abi.r29;
                self.call(abi, Service::SignalDisplayEvent, 0x82BA0604)?;
            }
            self.advance_worker(abi);
        }
        abi.r29 = device.wrapping_add(u64::from(WORKER_EVENTS + 16));
        abi.r28 = WORKER_EVENT_COUNT;
        for _ in 0..WORKER_EVENT_COUNT {
            abi.r3 = self.word(abi.r29, 0);
            if !abi.compare(abi.r3, 0).is_eq() {
                abi.r4 = u64::MAX;
                self.call(abi, Service::WaitDisplayWorker, 0x82BA062C)?;
                abi.r3 = self.word(abi.r29, 0);
                self.call(abi, Service::CloseDisplayWorker, 0x82BA0634)?;
            }
            self.advance_worker(abi);
        }
        Some(())
    }

    fn advance_worker(&self, abi: &mut DisplayAbi) {
        abi.carry = abi.r28 as u32 > 0;
        abi.r28 = abi.r28.wrapping_sub(1);
        abi.condition(abi.r28);
        abi.r29 = abi.r29.wrapping_add(WORKER_STRIDE);
    }

    unsafe fn finish_device_shutdown(&self, abi: &mut DisplayAbi) -> Option<()> {
        let system = self.system_process(abi, 0x82BA06B4)?;
        if system {
            abi.r11 = self.process_device_slot(true);
            self.put(abi.r11, 0, abi.r30);
        } else {
            abi.r10 = TITLE_NOTIFICATIONS;
            abi.r4 = 0;
            abi.r3 = TITLE_NOTIFICATIONS + 23736;
            abi.r11 = self.process_device_slot(false);
            self.put(abi.r11, 0, abi.r30);
            self.call(abi, Service::RegisterTitleNotification, 0x82BA06D8)?;
            abi.r11 = TITLE_NOTIFICATIONS;
            abi.r4 = 0;
            abi.r3 = TITLE_NOTIFICATIONS + 23752;
            self.call(abi, Service::RegisterTitleNotification, 0x82BA06E8)?;
        }
        self.call(abi, Service::ShutdownEngines, 0x82BA06FC)
    }
}
