//! Display device startup, shutdown, and timing for the UI runtime.

mod diagnostics;
mod frame;
mod frame_mode;
mod lifecycle;
mod recovery;
mod registers;
mod scaler_bessel;
mod scaler_coefficients;
mod scaler_commands;
mod scaler_filter;
mod scaler_kernel;
mod scaler_quantize;
mod scaler_shape;
mod surface;
mod transfer_allocation;

use std::cmp::Ordering;
use std::ffi::c_void;

use crate::ui_records::RecordStorage;

const DEVICE_GLOBALS: u64 = -2113929216_i64 as u64;
const DRIVER_DATA: u64 = -2101739520_i64 as u64;
const DRIVER_STATE: u64 = -2092367872_i64 as u64;
const EVENT_HANDLER: u32 = 2316;
const SYSTEM_DEVICE: u32 = 2472;
const TITLE_DEVICE: u32 = 2476;
const PRIMARY_HANDLER: u32 = 2504;
const TITLE_NOTIFICATIONS: u64 = -2093940736_i64 as u64;
const POOL_TAG: u64 = -1317011456_i64 as u64;
const RECORD_TAG: u64 = 612368384;
const ACTIVE_BINDINGS: u32 = 48;
const WORKER_RECORDS: u32 = 23984;
const WORKER_COUNT: u32 = 23996;
const DISPLAY_TIMEBASE: u32 = 21676;

#[repr(u8)]
#[allow(dead_code)] // Constructed by the guest entry-point adapter.
pub enum DisplayWork {
    ReleaseDeviceBindings,
    ReleaseResourceChain,
    ProgramInterruptRegisters,
    ClearTerminatedTitleSlots,
    ShutdownTerminatedTitle,
    StartDisplayDevice,
    StopDisplayDevice,
    AdvanceDisplayRing,
    ReadDisplayElapsed,
    PublishDisplayTimestamp,
    NotifyDisplayStart,
    NotifyDisplayStop,
    BuildScalerFilters,
    ResolveVideoRectangle,
    BuildScalerCommands,
    PublishVideoRectangle,
    AppendAlignedVideoData,
    AppendVideoDescriptor,
    ResetScalerState,
    RestoreScalerState,
    AppendDefaultVideoCommands,
    EvaluateFilterSine,
    PackFilterCoefficients,
    EvaluateWindowedFilter,
    GenerateFilterCoefficients,
    EvaluateFilterExponential,
    EvaluateFilterBessel,
    EvaluateFilterShape,
    BuildFilterKernel,
    WriteIndexedRegister,
    ReportDisplayDiagnostic,
    IsDisplayVersionReady,
    SetDisplayVersion,
    SetDisplayDebugMessage,
    ForwardDisplayFlush,
    DescribeDisplayCommand,
    ScaleDisplayTiming,
    ReportDiagnosticRegisters,
    CaptureDisplayDiagnostic,
    ReleaseDisplayPacketBuffers,
    RetrainDisplayMemory,
    AppendDisplayFence,
    InitializeDisplayPacketBuffers,
    PublishDisplayPacketStatus,
    ReadDisplayTimingLimits,
    DispatchDisplayFrameCommand,
    ServiceDisplayDebugMessage,
    AdvanceDisplayFramePacket,
    ConfigureDisplayFrameMode,
    DumpDisplayRegisterTables,
    ReadDisplayCommandMessage,
    RunDeviceDiagnostics,
    ServiceDisplayPacket,
    RefreshDisplayPacketStatus,
    ReadDisplayMeasurement,
    ApplyDisplayScalerPacket,
    WaitForDisplay,
    QueryDisplayDebugStatus,
    SetDisplayFrameMode,
    FinishFrameModePacket,
    SubmitDisplayScalerSurface,
    ReadDisplayDebugFallback,
    InitializeDisplayTransfer,
}

#[repr(u8)]
pub enum Service {
    ProcessType,
    ClearDeviceBinding,
    ClearTextureSlot,
    FlushDevice,
    ReleaseReference,
    FreeTaggedResource,
    RegisterTitleNotification,
    ShutdownEngines,
    ReadClock,
    InitializeLock,
    InitializeEngines,
    SetInterruptCallback,
    ReadVideoConfig,
    SetRingParameters,
    InitializeDeviceResources,
    InitializeDeviceQueues,
    InitializeDeviceState,
    ResetDeviceState,
    InitializeDisplayParameters,
    CommitDisplayParameters,
    UpdateDisplayCache,
    SynchronizeDevice,
    ReadClockFrequency,
    SetDisplayState,
    IsTrainingSuccessful,
    QuiesceDevice,
    SetCommandIdentifier,
    SignalDisplayEvent,
    WaitDisplayWorker,
    CloseDisplayWorker,
    ReadVideoFlags,
    ReadVideoMode,
    FillCommandWords,
    InitializeScalerCommands,
    NotifyVideoRectangle,
    ReserveVideoCommands,
    ClearScalerCoefficients,
    SetScalerFormat,
    RestoreScalerRegisters,
    CopyAligned,
    FormatDisplayDiagnostic,
    PrintDisplayDiagnostic,
    ParseDisplayDecimal,
    FormatDisplayCommand,
    FreeDisplayPhysicalMemory,
    EnterDisplayCriticalRegion,
    AcquireDisplayMemoryLock,
    PrepareDisplayMemoryTraining,
    TrainDisplayMemory,
    ReleaseDisplayMemoryLock,
    LeaveDisplayCriticalRegion,
    AllocateDisplayPacket,
    FlushDisplayPacketMemory,
    ReadDisplayCapabilities,
    PublishDisplayMeasurement,
    ReadFramePacketFence,
    WaitFramePacketFence,
    WriteDisplayFrameMode,
    EnableDisplayClockGate,
    QueueDisplayPacketSetup,
    QueueDisplayPacketRecord,
    PublishDisplayPacketMetrics,
    NormalizeDisplayCoefficients,
    SubmitDisplayTransfer,
    DrainDisplayTransfer,
    FinishDisplayTransfer,
    ReadCurrentDisplayInformation,
    ReadDisplayPerformanceFrequency,
    ConvertDisplayCoefficients,
    DeleteDisplayLink,
    InitializeDisplayPath,
    CreateDisplayLink,
    OpenDisplayTransferFile,
    CheckDisplayTransferPath,
    CreateDisplayTransferEvent,
    PrepareFrameModeSurface,
    SetFrameModeCommandState,
    BindFrameModeSurface,
    RestoreFrameModeSurface,
    BuildDisplaySurfaceDescriptor,
    RetainReference,
    UpdateDisplaySurfaceState,
    WriteDisplaySurfaceState,
    DrawDisplayScalerSurface,
    QueryDisplayTransferSpace,
    AllocateDisplayPhysicalMemory,
    ReleaseResourceChain,
    NotifyDisplayStart,
    NotifyDisplayStop,
    ReleaseDeviceBindings,
    CopyMemory,
    FillMemory,
    ResolveVideoRectangle,
    BuildScalerFilters,
    BuildScalerCommands,
    GenerateFilterCoefficients,
    PackFilterCoefficients,
    EvaluateFilterExponential,
    EvaluateFilterShape,
    BuildFilterKernel,
    EvaluateWindowedFilter,
    EvaluateFilterBessel,
    EvaluateFilterSine,
    CopyDisplayMessage,
    ReportDisplayDiagnostic,
    RetrainDisplayMemory,
    ReadDisplayTimingLimits,
    ReadFrameOwner,
    WaitDisplayRegister,
    ReadIndexedRegister,
    WriteIndexedRegister,
    DumpDisplayRegisterTables,
    RunDeviceDiagnostics,
    ReportDiagnosticRegisters,
    ReadDisplayCommandMessage,
    CompareDisplayCommandPrefix,
    InitializeDisplayPacketBuffers,
    PublishDisplayPacketStatus,
    RefreshDisplayPacketStatus,
    AdvanceDisplayFramePacket,
    ComputeDisplayFixedFraction,
    ReadDisplayMeasurement,
    ScaleDisplayTiming,
    ConvertDisplayTicks,
    WaitForDisplay,
    AdvanceDisplayRing,
    ReleaseDisplayPacketBuffers,
    QueryDisplayDebugStatus,
    SetDisplayFrameMode,
    RoundFrameModeCoverage,
    FinishFrameModePacket,
    AppendAlignedVideoData,
    AppendVideoDescriptor,
    AppendDefaultVideoCommands,
    SubmitDisplayScalerSurface,
    ReadDisplayDebugFallback,
    InitializeDisplayTransfer,
    Indirect,
    StoreRegister,
    Trap,
    DisableFloatFlush,
    EnableVectorFlush,
    DisableVectorFlush,
    StoreRegisterArgument,
    ForwardDisplayFlush,
    QueryDisplayTimebase,
    ExchangeDisplayTransferCursor,
}

#[repr(C)]
pub struct DisplayAbi {
    r0: u64,
    r3: u64,
    r4: u64,
    r5: u64,
    r6: u64,
    r7: u64,
    r8: u64,
    r9: u64,
    r10: u64,
    r11: u64,
    r12: u64,
    r13: u64,
    r14: u64,
    r15: u64,
    r16: u64,
    r17: u64,
    r18: u64,
    r19: u64,
    r20: u64,
    r21: u64,
    r22: u64,
    r23: u64,
    r24: u64,
    r25: u64,
    r26: u64,
    r27: u64,
    r28: u64,
    r29: u64,
    r30: u64,
    r31: u64,
    ctr: u64,
    f0: u64,
    f1: u64,
    f2: u64,
    f3: u64,
    f4: u64,
    f5: u64,
    f6: u64,
    f7: u64,
    f8: u64,
    f9: u64,
    f10: u64,
    f11: u64,
    f12: u64,
    f13: u64,
    f19: u64,
    f20: u64,
    f21: u64,
    f22: u64,
    f23: u64,
    f24: u64,
    f25: u64,
    f26: u64,
    f27: u64,
    f28: u64,
    f29: u64,
    f30: u64,
    f31: u64,
    vectors: [[u32; 4]; 14],
    vectors_high: [[u32; 4]; 10],
    window_vector: [u32; 4],
    cr0: u8,
    cr6: u8,
    carry: bool,
    summary_overflow: bool,
}

impl DisplayAbi {
    fn flags(&self, order: Ordering) -> u8 {
        (match order {
            Ordering::Less => 1,
            Ordering::Greater => 2,
            Ordering::Equal => 4,
        }) | (u8::from(self.summary_overflow) << 3)
    }

    fn compare(&mut self, value: u64, expected: u64) -> Ordering {
        let order = (value as u32).cmp(&(expected as u32));
        self.cr6 = self.flags(order);
        order
    }

    fn compare_signed(&mut self, value: u64, expected: i32) -> Ordering {
        let order = (value as i32).cmp(&expected);
        self.cr6 = self.flags(order);
        order
    }

    fn condition(&mut self, value: u64) -> Ordering {
        let order = (value as i32).cmp(&0);
        self.cr0 = self.flags(order);
        order
    }
}

type Invoke = unsafe extern "C" fn(*mut c_void, *mut DisplayAbi, Service, u32, u32) -> bool;

#[repr(C, packed)]
#[derive(Clone, Copy)]
struct BigEndianHalf(u16);

struct DisplayDevice {
    memory: RecordStorage,
    stack: u64,
    context: *mut c_void,
    invoke: Invoke,
}

impl DisplayDevice {
    unsafe fn call(&self, abi: &mut DisplayAbi, service: Service, resume: u32) -> Option<()> {
        (self.invoke)(self.context, abi, service, resume, 0).then_some(())
    }

    unsafe fn indirect(&self, abi: &mut DisplayAbi, address: u64, resume: u32) -> Option<()> {
        abi.ctr = address;
        self.call(abi, Service::Indirect, resume)
    }

    unsafe fn word(&self, address: u64, offset: u32) -> u64 {
        u64::from(self.memory.word(address as u32, offset))
    }

    unsafe fn put(&self, address: u64, offset: u32, value: u64) {
        self.memory.store(address as u32, offset, value as u32);
    }

    unsafe fn put_byte(&self, address: u64, offset: u32, value: u64) {
        self.memory
            .field(address as u32, offset)
            .write_volatile(value as u8);
    }

    unsafe fn half(&self, address: u64, offset: u32) -> u64 {
        u64::from(u16::from_be(
            self.memory
                .field(address as u32, offset)
                .cast::<BigEndianHalf>()
                .read_volatile()
                .0,
        ))
    }

    unsafe fn put_half(&self, address: u64, offset: u32, value: u16) {
        self.memory
            .field(address as u32, offset)
            .cast::<BigEndianHalf>()
            .write_volatile(BigEndianHalf(value.to_be()));
    }

    unsafe fn system_process(&self, abi: &mut DisplayAbi, resume: u32) -> Option<bool> {
        self.call(abi, Service::ProcessType, resume)?;
        Some(abi.compare_signed(abi.r3, 2).is_eq())
    }

    unsafe fn process_device_slot(&self, system: bool) -> u64 {
        self.word(
            DEVICE_GLOBALS,
            if system { SYSTEM_DEVICE } else { TITLE_DEVICE },
        )
    }

    unsafe fn release_bindings(&self, abi: &mut DisplayAbi) -> Option<()> {
        let device = abi.r3;
        abi.r31 = device;
        if !self.system_process(abi, 0x82BA006C)? {
            abi.r3 = device;
            self.call(abi, Service::WaitForDisplay, 0x82BA007C)?;
        }
        abi.r11 = self.word(device, ACTIVE_BINDINGS);
        abi.r29 = 0;
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r4 = 0;
            abi.r3 = device;
            self.call(abi, Service::ClearDeviceBinding, 0x82BA0098)?;
            abi.r30 = abi.r29;
            for slot in 0..4 {
                abi.r5 = 0;
                abi.r4 = slot;
                abi.r3 = device;
                self.call(abi, Service::ClearTextureSlot, 0x82BA00AC)?;
                abi.r30 = slot + 1;
                abi.compare(abi.r30, 4);
            }
            abi.r3 = device;
            self.call(abi, Service::FlushDevice, 0x82BA00C0)?;
        }
        for (offset, resume) in [
            (14828, 0x82BA00D0),
            (14832, 0x82BA00E4),
            (14824, 0x82BA00F8),
        ] {
            abi.r3 = self.word(device, offset);
            if !abi.compare(abi.r3, 0).is_eq() {
                self.call(abi, Service::ReleaseReference, resume)?;
                self.put(device, offset, abi.r29);
            }
        }
        Some(())
    }

    unsafe fn release_resource_chain(&self, abi: &mut DisplayAbi) -> Option<()> {
        let record = abi.r3;
        abi.r31 = record;
        if abi.compare(record, 0).is_eq() {
            return Some(());
        }
        abi.r3 = self.word(record, 12);
        self.call(abi, Service::ReleaseResourceChain, 0x82BA012C)?;
        abi.r11 = 0;
        abi.r3 = self.word(record, 8);
        abi.r4 = POOL_TAG;
        self.put(record, 12, 0);
        self.call(abi, Service::FreeTaggedResource, 0x82BA0140)?;
        abi.r4 = RECORD_TAG;
        abi.r3 = record;
        self.call(abi, Service::FreeTaggedResource, 0x82BA014C)
    }

    unsafe fn program_interrupt_registers(&self, abi: &mut DisplayAbi) -> Option<()> {
        const INTERRUPT_REGISTERS: u32 = 2143813632;
        abi.r11 = u64::from(INTERRUPT_REGISTERS);
        for (offset, value) in [(12820, 7), (13320, 2048)] {
            abi.r10 = value;
            (self.invoke)(
                self.context,
                abi,
                Service::StoreRegister,
                0,
                INTERRUPT_REGISTERS + offset,
            )
            .then_some(())?;
        }
        Some(())
    }

    unsafe fn clear_terminated_title_slots(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r4 = 0;
        self.call(abi, Service::RegisterTitleNotification, 0x82BA0194)?;
        abi.r11 = self.word(self.process_device_slot(false), 0);
        let device = abi.r11;
        if abi.compare(device, 0).is_eq() {
            return Some(());
        }
        abi.r10 = self.word(device, WORKER_RECORDS);
        if abi.compare(abi.r10, 0).is_eq() {
            return Some(());
        }
        abi.r9 = self.word(device, WORKER_COUNT);
        abi.r10 = 0;
        if !abi.compare(abi.r9, 0).is_gt() {
            return Some(());
        }
        abi.r9 = 544;
        loop {
            abi.r8 = self.word(device, WORKER_RECORDS);
            abi.r7 = 0;
            abi.r10 += 1;
            self.put(abi.r8, abi.r9 as u32, 0);
            abi.r9 += 4;
            abi.r8 = self.word(device, WORKER_COUNT);
            if !abi.compare(abi.r10, abi.r8).is_lt() {
                return Some(());
            }
        }
    }

    unsafe fn shutdown_terminated_title(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r4 = 0;
        self.call(abi, Service::RegisterTitleNotification, 0x82BA020C)?;
        self.call(abi, Service::ShutdownEngines, 0x82BA0210)
    }

    unsafe fn advance_display_ring(&self, abi: &mut DisplayAbi) -> Option<()> {
        let ring = abi.r3;
        let margin = self.half(ring, 14) + 172;
        let status = self.word(ring, 596);
        let start = self.word(ring, 380).wrapping_add(abi.r4);
        abi.r9 = ((status >> 14) & 63).wrapping_sub(1);
        abi.r8 = (status >> 20) & 63;
        abi.r11 = start;
        self.put(ring, 380, start);
        abi.r10 = (margin << 9).wrapping_add(start);
        abi.r9 = if abi.compare(abi.r8, abi.r9).is_eq() {
            self.word(ring, 384)
        } else {
            -1048576_i64 as u64
        };
        if !abi.compare(abi.r10, start).is_lt()
            && (!abi.compare(abi.r10, abi.r9).is_gt() || abi.compare(abi.r9, 0).is_eq())
        {
            return Some(());
        }
        abi.r10 = (abi.r8 + 46) * 4;
        self.put(ring, abi.r10 as u32, abi.r11);
        abi.r10 = self.word(ring, 596);
        abi.r11 = ((abi.r10 >> 20) & 63) + 1;
        abi.r9 = (abi.r10 >> 14) & 63;
        if abi.r9 == 0 {
            self.call(abi, Service::Trap, 0)?;
        }
        abi.r8 = (abi.r11 as u32)
            .checked_div(abi.r9 as u32)
            .map_or(0, u64::from);
        abi.r9 *= abi.r8;
        abi.r11 = abi.r11.wrapping_sub(abi.r9);
        abi.r10 = abi.r10 & !0x03f0_0000 | ((abi.r11 & 63) << 20);
        abi.r11 = abi.r10 & 0x03f0_0000;
        let wrapped = abi.condition(abi.r11).is_eq();
        self.put(ring, 596, abi.r10);
        if wrapped {
            abi.r11 = u64::from(self.memory.byte(ring as u32, 608)) | 32;
            abi.r10 = 2048;
            self.put(ring, 380, 2048);
            self.put_byte(ring, 608, abi.r11);
        } else {
            abi.r11 = 0;
            self.put(ring, 380, 0);
        }
        Some(())
    }

    fn scale_timebase(&self, abi: &mut DisplayAbi, raw: u64) -> u64 {
        abi.carry = (raw as i64) < 0 && raw & 1023 != 0;
        ((raw as i64) >> 10) as u64
    }

    unsafe fn read_display_elapsed(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = abi.r3;
        abi.r3 = self.stack + 80;
        self.call(abi, Service::ReadClock, 0x82BA52C4)?;
        let raw = self.memory.wide(self.stack as u32, 80);
        abi.r10 = self.word(abi.r31, DISPLAY_TIMEBASE);
        abi.r11 = u64::from(self.scale_timebase(abi, raw) as u32);
        abi.r3 = abi.r11.wrapping_sub(abi.r10);
        Some(())
    }

    unsafe fn publish_display_timestamp(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r30 = abi.r3;
        let system = self.system_process(abi, 0x82BA679C)?;
        abi.r11 = self.process_device_slot(system);
        abi.r31 = self.word(abi.r11, 0);
        abi.r3 = self.stack + 80;
        self.put(self.stack, 88, abi.r30);
        self.call(abi, Service::ReadClock, 0x82BA67C8)?;
        let raw = self.memory.wide(self.stack as u32, 80);
        abi.r10 = self.scale_timebase(abi, raw);
        self.put(self.stack, 92, abi.r10);
        abi.r11 = self.word(DEVICE_GLOBALS, EVENT_HANDLER);
        abi.r10 = self.word(abi.r31, DISPLAY_TIMEBASE);
        self.put(self.stack, 96, abi.r10);
        abi.r11 = self.word(abi.r11, 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 88;
            abi.r3 = 93;
            self.indirect(abi, abi.r11, 0x82BA6804)?;
        }
        Some(())
    }

    unsafe fn notify_display_start(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r30 = abi.r3;
        abi.r31 = DEVICE_GLOBALS;
        abi.r11 = self.word(self.word(DEVICE_GLOBALS, PRIMARY_HANDLER), 0);
        if abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(self.word(DEVICE_GLOBALS, EVENT_HANDLER), 0);
            if !abi.compare(abi.r11, 0).is_eq() {
                abi.r11 = self.word(abi.r11, 24);
                self.send_start_notice(abi)?;
            }
        } else {
            abi.r11 = self.word(abi.r11, 0);
            if !abi.compare(abi.r11, 0).is_eq() {
                self.send_start_notice(abi)?;
            }
        }
        abi.r10 = self.word(abi.r31, EVENT_HANDLER);
        self.put(self.stack, 84, abi.r30);
        abi.r11 = DRIVER_DATA + 28728;
        self.put(self.stack, 80, abi.r11);
        abi.r11 = self.word(abi.r10, 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            abi.r11 = self.word(abi.r11, 24);
            abi.r4 = self.stack + 80;
            abi.r3 = 66;
            self.indirect(abi, abi.r11, 0x82BA8064)?;
        }
        abi.r11 = self.word(self.word(abi.r31, EVENT_HANDLER), 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            self.send_state_notice(abi, 89, 0x82BA808C)?;
        }
        abi.r11 = 0;
        abi.r10 = 1;
        self.put(abi.r30, 21624, 0);
        self.put(abi.r30, 21628, 0);
        self.put(abi.r30, 21632, 1);
        Some(())
    }

    unsafe fn send_start_notice(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r10 = DRIVER_DATA;
        abi.r3 = 28;
        abi.r4 = DRIVER_DATA + 32072;
        self.indirect(abi, abi.r11, 0x82BA8030)
    }

    unsafe fn send_state_notice(
        &self,
        abi: &mut DisplayAbi,
        notice: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r10 = DRIVER_DATA;
        abi.r11 = self.word(abi.r11, 24);
        abi.r3 = notice;
        abi.r4 = DRIVER_DATA + 32240;
        self.indirect(abi, abi.r11, resume)
    }

    unsafe fn notify_display_stop(&self, abi: &mut DisplayAbi) -> Option<()> {
        abi.r31 = DEVICE_GLOBALS;
        abi.r30 = abi.r3;
        abi.r11 = self.word(DEVICE_GLOBALS, EVENT_HANDLER);
        abi.r10 = self.word(abi.r11, 0);
        if !abi.compare(abi.r10, 0).is_eq() {
            abi.r11 = self.word(abi.r10, 24);
            abi.r4 = 0;
            abi.r3 = 28;
            self.indirect(abi, abi.r11, 0x82BA80F8)?;
            abi.r11 = self.word(abi.r31, EVENT_HANDLER);
        }
        self.put(self.stack, 84, abi.r30);
        abi.r10 = DRIVER_DATA + 28728;
        self.put(self.stack, 80, abi.r10);
        abi.r10 = self.word(abi.r11, 0);
        if !abi.compare(abi.r10, 0).is_eq() {
            abi.r11 = self.word(abi.r10, 24);
            abi.r4 = self.stack + 80;
            abi.r3 = 65;
            self.indirect(abi, abi.r11, 0x82BA812C)?;
            abi.r11 = self.word(abi.r31, EVENT_HANDLER);
        }
        abi.r11 = self.word(abi.r11, 0);
        if !abi.compare(abi.r11, 0).is_eq() {
            self.send_state_notice(abi, 90, 0x82BA8154)?;
        }
        Some(())
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_display_device(
    base: *mut u8,
    work: DisplayWork,
    stack: u64,
    abi: &mut DisplayAbi,
    context: *mut c_void,
    invoke: Invoke,
) {
    let display = DisplayDevice {
        memory: RecordStorage(base),
        stack,
        context,
        invoke,
    };
    match work {
        DisplayWork::ReleaseDeviceBindings => display.release_bindings(abi),
        DisplayWork::ReleaseResourceChain => display.release_resource_chain(abi),
        DisplayWork::ProgramInterruptRegisters => display.program_interrupt_registers(abi),
        DisplayWork::ClearTerminatedTitleSlots => display.clear_terminated_title_slots(abi),
        DisplayWork::ShutdownTerminatedTitle => display.shutdown_terminated_title(abi),
        DisplayWork::StartDisplayDevice => display.start_display_device(abi),
        DisplayWork::StopDisplayDevice => display.stop_display_device(abi),
        DisplayWork::AdvanceDisplayRing => display.advance_display_ring(abi),
        DisplayWork::ReadDisplayElapsed => display.read_display_elapsed(abi),
        DisplayWork::PublishDisplayTimestamp => display.publish_display_timestamp(abi),
        DisplayWork::NotifyDisplayStart => display.notify_display_start(abi),
        DisplayWork::NotifyDisplayStop => display.notify_display_stop(abi),
        DisplayWork::BuildScalerFilters => display.build_scaler_filters(abi),
        DisplayWork::ResolveVideoRectangle => display.resolve_video_rectangle(abi),
        DisplayWork::BuildScalerCommands => display.build_scaler_commands(abi),
        DisplayWork::PublishVideoRectangle => display.publish_video_rectangle(abi),
        DisplayWork::AppendAlignedVideoData => display.append_aligned_video_data(abi),
        DisplayWork::AppendVideoDescriptor => display.append_video_descriptor(abi),
        DisplayWork::ResetScalerState => display.reset_scaler_state(abi),
        DisplayWork::RestoreScalerState => display.restore_scaler_state(abi),
        DisplayWork::AppendDefaultVideoCommands => display.append_default_video_commands(abi),
        DisplayWork::EvaluateFilterSine => display.evaluate_filter_sine(abi),
        DisplayWork::PackFilterCoefficients => display.pack_filter_coefficients(abi),
        DisplayWork::EvaluateWindowedFilter => display.evaluate_windowed_filter(abi),
        DisplayWork::GenerateFilterCoefficients => display.generate_filter_coefficients(abi),
        DisplayWork::EvaluateFilterExponential => display.evaluate_filter_exponential(abi),
        DisplayWork::EvaluateFilterBessel => display.evaluate_filter_bessel(abi),
        DisplayWork::EvaluateFilterShape => display.evaluate_filter_shape(abi),
        DisplayWork::BuildFilterKernel => display.build_filter_kernel(abi),
        DisplayWork::WriteIndexedRegister => display.write_indexed_register(abi),
        DisplayWork::ReportDisplayDiagnostic => display.report_display_diagnostic(abi),
        DisplayWork::IsDisplayVersionReady => display.is_display_version_ready(abi),
        DisplayWork::SetDisplayVersion => display.set_display_version(abi),
        DisplayWork::SetDisplayDebugMessage => display.set_display_debug_message(abi),
        DisplayWork::ForwardDisplayFlush => display.forward_display_flush(abi),
        DisplayWork::DescribeDisplayCommand => display.describe_display_command(abi),
        DisplayWork::ScaleDisplayTiming => display.scale_display_timing(abi),
        DisplayWork::ReportDiagnosticRegisters => display.report_diagnostic_registers(abi),
        DisplayWork::CaptureDisplayDiagnostic => display.capture_display_diagnostic(abi),
        DisplayWork::ReleaseDisplayPacketBuffers => display.release_display_packet_buffers(abi),
        DisplayWork::RetrainDisplayMemory => display.retrain_display_memory(abi),
        DisplayWork::AppendDisplayFence => display.append_display_fence(abi),
        DisplayWork::InitializeDisplayPacketBuffers => {
            display.initialize_display_packet_buffers(abi)
        }
        DisplayWork::PublishDisplayPacketStatus => display.publish_display_packet_status(abi),
        DisplayWork::ReadDisplayTimingLimits => display.read_display_timing_limits(abi),
        DisplayWork::DispatchDisplayFrameCommand => display.dispatch_display_frame_command(abi),
        DisplayWork::ServiceDisplayDebugMessage => display.service_display_debug_message(abi),
        DisplayWork::AdvanceDisplayFramePacket => display.advance_display_frame_packet(abi),
        DisplayWork::ConfigureDisplayFrameMode => display.configure_display_frame_mode(abi),
        DisplayWork::DumpDisplayRegisterTables => display.dump_display_register_tables(abi),
        DisplayWork::ReadDisplayCommandMessage => display.read_display_command_message(abi),
        DisplayWork::ServiceDisplayPacket => display.service_display_packet(abi),
        DisplayWork::RefreshDisplayPacketStatus => display.refresh_display_packet_status(abi),
        DisplayWork::ReadDisplayMeasurement => display.read_display_measurement(abi),
        DisplayWork::ApplyDisplayScalerPacket => display.apply_display_scaler_packet(abi),
        DisplayWork::WaitForDisplay => display.wait_for_display_info(abi),
        DisplayWork::QueryDisplayDebugStatus => display.open_display_debug_transfer(abi),
        DisplayWork::SetDisplayFrameMode => display.set_display_frame_mode(abi),
        DisplayWork::FinishFrameModePacket => display.finish_frame_mode_commands(abi),
        DisplayWork::SubmitDisplayScalerSurface => display.submit_display_scaler_surface(abi),
        DisplayWork::ReadDisplayDebugFallback => display.read_display_debug_fallback(abi),
        DisplayWork::InitializeDisplayTransfer => display.initialize_display_transfer(abi),
        DisplayWork::RunDeviceDiagnostics => display.run_device_diagnostics(abi),
    };
}
