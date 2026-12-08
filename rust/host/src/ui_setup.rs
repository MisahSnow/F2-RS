//! UI value construction and runtime configuration normalization.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;

const STARTUP_DIAGNOSTIC: u32 = 0x833349ec;
const MISSING_CONFIG_MESSAGE: u32 = 0x8200a0b4;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_index_value(base: *mut u8, value: u32) -> u32 {
    let memory = RecordStorage(base);
    let flags = (memory.word(value, 0) & !7) | 2;
    memory.store(value, 0, flags);
    flags
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_index_value(base: *mut u8, value: u32, index: u32) {
    let memory = RecordStorage(base);
    memory.store(value, 8, index);
    memory.store(value, 12, 0);
    memory.store(value, 16, 0);
}

#[repr(u8)]
pub enum NamedValueStep {
    InitializeReference,
    InitializeValue,
    CreateName,
    SetName,
    ReleaseName,
}

type NamedValueCallback = unsafe extern "C" fn(*mut c_void, NamedValueStep) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_named_value(
    context: *mut c_void,
    apply: NamedValueCallback,
) {
    for step in [
        NamedValueStep::InitializeReference,
        NamedValueStep::InitializeValue,
        NamedValueStep::CreateName,
        NamedValueStep::SetName,
        NamedValueStep::ReleaseName,
    ] {
        if !apply(context, step) {
            return;
        }
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_startup_diagnostic() -> u32 {
    STARTUP_DIAGNOSTIC
}

#[repr(C)]
pub struct SetupValidation {
    first_field: u32,
    detail: u32,
    comparison: u8,
    valid: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_validate_setup(
    base: *mut u8,
    configuration: u32,
) -> SetupValidation {
    let memory = RecordStorage(base);
    let first_field = memory.word(configuration, 0);
    if first_field == 0 {
        return SetupValidation {
            first_field,
            detail: MISSING_CONFIG_MESSAGE,
            comparison: 0,
            valid: false,
        };
    }

    if memory.word(configuration, 4) == 0 {
        memory.store(configuration, 4, 1);
    }
    if memory.word(configuration, 8) >= 6 {
        memory.store(configuration, 8, 5);
    }
    let comparison = memory.byte(configuration, 56);
    let detail = if comparison != 0 {
        memory.store(configuration, 28, 65536);
        65536
    } else {
        0
    };
    SetupValidation {
        first_field,
        detail,
        comparison,
        valid: true,
    }
}

#[repr(C)]
pub struct CopiedSetup {
    tail: [u32; 8],
    final_byte: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_setup(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> CopiedSetup {
    let memory = RecordStorage(base);
    let mut tail = [0; 8];
    // Copy fields in order so overlapping source and destination retain their guest behavior.
    for offset in (4..24).step_by(4) {
        let value = memory.word(source, offset);
        memory.store(destination, offset, value);
    }
    for (index, value) in tail.iter_mut().enumerate() {
        let offset = 24 + index as u32 * 4;
        *value = memory.word(source, offset);
        memory.store(destination, offset, *value);
    }
    let final_byte = memory.byte(source, 56);
    memory.field(destination, 56).write_volatile(final_byte);
    CopiedSetup { tail, final_byte }
}

const UI_STATE: u32 = 0x83330000;
const RUNTIME_READY: u32 = 18916;
const RENDERER_READY: u32 = 18960;
pub(crate) const ACTIVE_CONFIGURATION: u32 = 0x832d5fe4;
pub(crate) const RUNTIME_REGISTRY: u32 = UI_STATE + RUNTIME_READY + 4;
const RENDER_REQUEST: u32 = 0x832d6028;
const RENDER_REQUEST_CALLBACK: u32 = 0x82bfd7f0;
const RENDER_QUEUE: u32 = UI_STATE + 18968;

pub(crate) unsafe fn runtime_ready(memory: RecordStorage) -> u8 {
    memory.byte(UI_STATE, RUNTIME_READY)
}

#[repr(u8)]
pub enum StartupStep {
    CheckReady,
    ValidateConfiguration,
    CopyConfiguration,
    StartRenderer,
    AllocateRegistry,
    ConstructRegistry,
    RegisterModules,
    RegisterTextHandlers,
    RefreshText,
    ReleaseTextHandlers,
    StartWorkers,
    StartCommandQueue,
    StartFonts,
    StartTextManager,
    StartTextPools,
    AllocateRenderRequest,
    ConstructRenderRequest,
    ReserveDescriptors,
    RegisterRenderRequest,
    ObserveRenderMode,
    DrainRenderQueue,
    LoadActiveConfiguration,
    RenderQueueFrame,
}

type StartCallback = unsafe extern "C" fn(*mut c_void, StartupStep, u64, u64, *mut u64) -> bool;

struct Startup {
    memory: RecordStorage,
    context: *mut c_void,
    guest: StartCallback,
}

impl Startup {
    unsafe fn call(&self, step: StartupStep, first: u64, second: u64) -> Option<u64> {
        let mut result = 0;
        (self.guest)(self.context, step, first, second, &mut result).then_some(result)
    }

    unsafe fn runtime(&self, configuration: u64) -> Option<()> {
        use StartupStep::*;
        let ready = runtime_ready(self.memory);
        self.call(CheckReady, u64::from(ready), 0)?;
        if ready != 0 || self.call(ValidateConfiguration, configuration, 0)? as u8 == 0 {
            return None;
        }
        self.call(
            CopyConfiguration,
            configuration,
            u64::from(ACTIVE_CONFIGURATION),
        )?;
        if self.call(StartRenderer, configuration, 0)? as u8 == 0 {
            return None;
        }

        let allocation = self.call(AllocateRegistry, 4, 0)?;
        let registry = if allocation as u32 != 0 {
            self.call(ConstructRegistry, allocation, 0)?
        } else {
            0
        };
        self.memory.store(RUNTIME_REGISTRY, 0, registry as u32);
        self.call(RegisterModules, registry, 0)?;
        let registry = self.memory.word(RUNTIME_REGISTRY, 0);
        self.call(RegisterTextHandlers, u64::from(registry), 0)?;
        self.call(RefreshText, 0, 0)?;
        self.call(ReleaseTextHandlers, 0, 0)?;
        self.memory.field(UI_STATE, RUNTIME_READY).write_volatile(1);
        Some(())
    }

    unsafe fn renderer(&self, configuration: u32) -> Option<()> {
        use StartupStep::*;
        let ready = self.memory.byte(UI_STATE, RENDERER_READY);
        self.call(CheckReady, u64::from(ready), 0)?;
        if ready != 0 {
            return None;
        }
        let period = self.memory.word(configuration, 4);
        let priority = self.memory.word(configuration, 8);
        if self.call(StartWorkers, u64::from(priority), u64::from(period))? as u8 == 0
            || self.call(StartCommandQueue, 0, 0)? as u8 == 0
            || self.call(StartFonts, 0, 0)? as u8 == 0
        {
            return None;
        }
        self.call(StartTextManager, 0, 0)?;
        if self.call(StartTextPools, 0, 0)? as u8 == 0 {
            return None;
        }

        let allocation = self.call(AllocateRenderRequest, 16, 0)?;
        let request = if allocation as u32 != 0 {
            self.call(ConstructRenderRequest, allocation, 0)?
        } else {
            0
        };
        self.memory.store(UI_STATE, 18952, request as u32);
        if self.call(ReserveDescriptors, u64::from(allocation as u32 != 0), 4096)? as u8 == 0 {
            return None;
        }

        self.memory
            .store(RENDER_REQUEST, 4, RENDER_REQUEST_CALLBACK);
        self.call(
            RegisterRenderRequest,
            u64::from(RENDER_REQUEST),
            u64::from(RENDER_REQUEST_CALLBACK),
        )?;
        self.memory
            .field(UI_STATE, RENDERER_READY)
            .write_volatile(1);
        Some(())
    }

    unsafe fn render_request(&self) -> Option<u64> {
        use StartupStep::*;
        let mode = self.memory.word(UI_STATE, 18956);
        self.call(ObserveRenderMode, u64::from(mode), 0)?;
        if mode == 2 {
            return self.call(DrainRenderQueue, u64::from(RENDER_QUEUE), 0);
        }
        let settings = self.call(LoadActiveConfiguration, 0, 0)?;
        let budget = self.memory.word(settings as u32, 4);
        self.call(RenderQueueFrame, settings, u64::from(budget))
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_runtime(
    base: *mut u8,
    configuration: u64,
    context: *mut c_void,
    guest: StartCallback,
) -> bool {
    Startup {
        memory: RecordStorage(base),
        context,
        guest,
    }
    .runtime(configuration)
    .is_some()
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_start_renderer(
    base: *mut u8,
    configuration: u32,
    context: *mut c_void,
    guest: StartCallback,
) -> bool {
    Startup {
        memory: RecordStorage(base),
        context,
        guest,
    }
    .renderer(configuration)
    .is_some()
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_render_request(
    base: *mut u8,
    context: *mut c_void,
    guest: StartCallback,
) {
    Startup {
        memory: RecordStorage(base),
        context,
        guest,
    }
    .render_request();
}
