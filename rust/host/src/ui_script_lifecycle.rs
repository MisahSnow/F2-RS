//! UI script state setup and dispatch of registered callback keys.

use std::ffi::c_void;

use crate::ui_properties::fable2_ui_change_counter;
use crate::ui_records::RecordStorage;

const OWNER: u32 = 0x8333_49cc;
const DEPTH: u32 = 0x8333_49d0;
const CALLBACKS: u32 = 0x8333_49d4;
const DISPATCHING: u32 = 0x8333_49e0;
const NEXT_THREAD_KEY: u32 = 0x832d_5fc0;
const LOADED_CALLBACK: u64 = (-2101346304_i64 - 24984) as u64;
const SCRIPTS_ENABLED: u32 = 424;
const ATTACHMENT: u32 = 8;

#[repr(u8)]
#[allow(dead_code)] // The C ABI adapter supplies these discriminants.
pub enum ScriptWork {
    Dispatch,
    Reload,
    Install,
    Capture,
    InstallLoaded,
    RemoveLoaded,
    RegisterThread,
    Construct,
    Attach,
    ReplaceAttachment,
}

#[repr(u8)]
pub enum ScriptStep {
    CheckDepth,
    CheckDispatching,
    BeginDispatch,
    CheckCursor,
    InvokeRegistered,
    AdvanceCursor,
    EndDispatch,
    UpdateDepth,
    EnterScript,
    LeaveScript,
    StackTop,
    CurrentThread,
    StartInstall,
    InstallBindings,
    PopValue,
    LookupInitializer,
    EvaluateInitializer,
    FinishInstall,
    AppendInitial,
    OpenContextTable,
    ReadValueType,
    PushIterator,
    ContinueIteration,
    AppendThread,
    CaptureThreads,
    BeginLoadedRange,
    CheckLoadedCursor,
    InstallLoadedThread,
    AdvanceLoadedCursor,
    ReleaseLoadedRange,
    AddCallback,
    RemoveCallback,
    SetThreadKey,
    MoveThreadValue,
    BindThread,
    ObserveThreadKey,
    InitializeThread,
    InitializeLock,
    ClearScratch,
    ClearAttachment,
    InstallOwnerTable,
    LoadOwnerBootstrap,
    RunOwnerBootstrap,
    RestoreStack,
    PrepareAttachedThread,
    MoveParentValue,
    RegisterAttachedThread,
    CheckAttachment,
    DestroyAttachment,
}

type ScriptCallback =
    unsafe extern "C" fn(*mut c_void, ScriptStep, u64, u64, u64, *mut u64) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_script_owner(
    base: *mut u8,
    owner: u32,
    state: u32,
    first: u32,
    second: u32,
) {
    let memory = RecordStorage(base);
    for (offset, value) in [state, state, 0, 0, first, second].into_iter().enumerate() {
        memory.store(owner, offset as u32 * 4, value);
    }
    for offset in [28, 32, 36] {
        memory.store(owner, offset, 0);
    }
}

struct ScriptCall {
    storage: RecordStorage,
    object: u32,
    stack: u32,
    argument: u64,
    context: *mut c_void,
    callback: ScriptCallback,
}

impl ScriptCall {
    unsafe fn step(&self, step: ScriptStep, a: u64, b: u64, c: u64) -> Option<u64> {
        let mut result = 0;
        (self.callback)(self.context, step, a, b, c, &mut result).then_some(result)
    }

    unsafe fn next(&self, step: ScriptStep) -> Option<u64> {
        self.step(step, 0, 0, 0)
    }

    unsafe fn with(&self, step: ScriptStep, value: u32) -> Option<u64> {
        self.step(step, u64::from(value), 0, 0)
    }

    unsafe fn owner_state(&self) -> u32 {
        self.storage.word(self.object, 0)
    }

    unsafe fn update_depth(&self, delta: i32) -> Option<()> {
        let count = fable2_ui_change_counter(self.storage.field(DEPTH, 0), delta);
        self.step(ScriptStep::UpdateDepth, count.current, 0, 0)?;
        Some(())
    }

    unsafe fn dispatch(&self) -> Option<()> {
        use ScriptStep::*;
        let depth = self.storage.word(DEPTH, 0);
        self.with(CheckDepth, depth)?;
        if depth as i32 > 0 {
            return Some(());
        }
        let active = self.storage.byte(DISPATCHING, 0);
        self.with(CheckDispatching, u32::from(active))?;
        if active != 0 {
            return Some(());
        }
        self.storage.field(DISPATCHING, 0).write_volatile(1);
        self.storage.store(self.stack, 80, CALLBACKS);
        let head = self.storage.word(CALLBACKS, 4);
        let first = self.storage.word(head, 0);
        self.storage.store(self.stack, 84, first);
        self.step(BeginDispatch, u64::from(head), u64::from(first), 0)?;

        let mut owner = CALLBACKS;
        let mut node = first;
        loop {
            self.step(
                CheckCursor,
                u64::from(owner),
                u64::from(node),
                u64::from(head),
            )?;
            if node == head {
                break;
            }
            let sentinel = self.storage.word(owner, 4);
            let address = self.storage.word(node, 12);
            self.step(
                InvokeRegistered,
                u64::from(sentinel),
                u64::from(address),
                u64::from(node),
            )?;
            self.next(AdvanceCursor)?;
            node = self.storage.word(self.stack, 84);
            owner = self.storage.word(self.stack, 80);
        }
        self.storage.field(DISPATCHING, 0).write_volatile(0);
        self.next(EndDispatch)?;
        Some(())
    }

    unsafe fn reload(&self) -> Option<()> {
        use ScriptStep::*;
        self.update_depth(1)?;
        if self.next(StackTop)? as i32 >= 1 && self.next(CurrentThread)? as u32 != 0 {
            self.next(FinishInstall)?;
        }
        self.update_depth(-1)
    }

    unsafe fn install(&self) -> Option<()> {
        use ScriptStep::*;
        self.update_depth(1)?;
        self.next(StartInstall)?;
        self.next(InstallBindings)?;
        self.next(PopValue)?;
        if self.next(LookupInitializer)? as i32 == 0 {
            self.next(EvaluateInitializer)?;
        }
        self.next(FinishInstall)?;
        self.update_depth(-1)
    }

    unsafe fn capture(&self) -> Option<()> {
        use ScriptStep::*;
        let initial = self.owner_state();
        self.storage.store(self.stack, 80, initial);
        self.with(AppendInitial, initial)?;
        self.with(OpenContextTable, self.storage.word(self.object, 4))?;
        let value_type = self.with(ReadValueType, self.storage.word(self.object, 4))?;
        if value_type as i32 == 5 {
            let top = self.with(StackTop, self.storage.word(self.object, 4))?;
            self.with(PushIterator, self.storage.word(self.object, 4))?;
            let mut continued = false;
            while self.step(
                ContinueIteration,
                u64::from(self.storage.word(self.object, 4)),
                top,
                u64::from(continued),
            )? as i32
                != 0
            {
                let state = self.with(CurrentThread, self.storage.word(self.object, 4))?;
                self.storage.store(self.stack, 80, state as u32);
                self.next(AppendThread)?;
                self.step(PopValue, u64::from(self.storage.word(self.object, 4)), 1, 0)?;
                continued = true;
            }
        }
        self.with(PopValue, self.storage.word(self.object, 4))?;
        Some(())
    }

    unsafe fn install_loaded(&self) -> Option<()> {
        use ScriptStep::*;
        self.next(EnterScript)?;
        self.with(InitializeThread, self.owner_state())?;
        for offset in [84, 88, 92] {
            self.storage.store(self.stack, offset, 0);
        }
        self.next(CaptureThreads)?;
        let mut cursor = u64::from(self.storage.word(self.stack, 84));
        let end = self.storage.word(self.stack, 88);
        let mut limit = end;
        self.step(BeginLoadedRange, cursor, u64::from(end), 0)?;
        loop {
            self.step(CheckLoadedCursor, cursor, u64::from(end), u64::from(limit))?;
            if cursor as u32 == end {
                break;
            }
            self.with(InstallLoadedThread, self.storage.word(cursor as u32, 0))?;
            limit = self.storage.word(self.stack, 88);
            self.step(AdvanceLoadedCursor, cursor, u64::from(limit), 0)?;
            cursor = cursor.wrapping_add(104);
        }
        self.step(AddCallback, LOADED_CALLBACK, 0, 0)?;
        self.storage
            .field(self.object, SCRIPTS_ENABLED)
            .write_volatile(1);
        self.next(LeaveScript)?;
        self.with(ReleaseLoadedRange, self.storage.word(self.stack, 84))?;
        Some(())
    }

    unsafe fn remove_loaded(&self) -> Option<()> {
        self.step(ScriptStep::RemoveCallback, LOADED_CALLBACK, 0, 0)?;
        self.storage
            .field(self.object, SCRIPTS_ENABLED)
            .write_volatile(0);
        Some(())
    }

    unsafe fn register_thread(&self) -> Option<()> {
        use ScriptStep::*;
        self.next(CurrentThread)?;
        self.with(OpenContextTable, self.object)?;
        self.with(SetThreadKey, self.storage.word(NEXT_THREAD_KEY, 0))?;
        self.next(MoveThreadValue)?;
        self.next(BindThread)?;
        self.next(PopValue)?;

        let key = u64::from(self.storage.word(NEXT_THREAD_KEY, 0)) + 1;
        let owner = self.storage.word(OWNER, 0);
        self.storage.store(NEXT_THREAD_KEY, 0, key as u32);
        let enabled = self.storage.byte(owner, SCRIPTS_ENABLED);
        self.step(ObserveThreadKey, key, u64::from(owner), u64::from(enabled))?;
        if enabled == 1 {
            self.next(InitializeThread)?;
            self.step(AddCallback, LOADED_CALLBACK, 0, 0)?;
        }
        Some(())
    }

    unsafe fn construct(&self) -> Option<()> {
        use ScriptStep::*;
        self.next(InitializeLock)?;
        self.storage
            .field(self.object, SCRIPTS_ENABLED)
            .write_volatile(0);
        self.next(EnterScript)?;
        let top = self.next(StackTop)?;
        self.storage.store(OWNER, 0, self.object);
        self.storage.field(self.object, 68).write_volatile(0);
        self.next(ClearScratch)?;
        self.next(ClearAttachment)?;
        self.next(InstallOwnerTable)?;
        self.next(PopValue)?;
        self.next(LoadOwnerBootstrap)?;
        self.next(RunOwnerBootstrap)?;
        self.step(RestoreStack, top, 0, 0)?;
        self.step(AddCallback, LOADED_CALLBACK, 0, 0)?;
        self.next(LeaveScript)?;
        Some(())
    }

    unsafe fn attach(&self) -> Option<()> {
        use ScriptStep::*;
        self.next(EnterScript)?;
        self.next(PrepareAttachedThread)?;
        self.with(MoveParentValue, self.owner_state())?;
        self.with(RegisterAttachedThread, self.owner_state())?;
        self.with(PopValue, self.owner_state())?;
        self.storage
            .field(self.object, SCRIPTS_ENABLED)
            .write_volatile(1);
        self.next(LeaveScript)?;
        Some(())
    }

    unsafe fn replace_attachment(&self) -> Option<()> {
        use ScriptStep::*;
        let attachment = self.storage.word(self.object, ATTACHMENT);
        self.with(CheckAttachment, attachment)?;
        if attachment != 0 {
            self.with(DestroyAttachment, attachment)?;
        }
        self.storage
            .store(self.object, ATTACHMENT, self.argument as u32);
        Some(())
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_run_script_work(
    base: *mut u8,
    work: ScriptWork,
    object: u32,
    stack: u32,
    argument: u64,
    context: *mut c_void,
    callback: ScriptCallback,
) {
    let call = ScriptCall {
        storage: RecordStorage(base),
        object,
        stack,
        argument,
        context,
        callback,
    };
    match work {
        ScriptWork::Dispatch => call.dispatch(),
        ScriptWork::Reload => call.reload(),
        ScriptWork::Install => call.install(),
        ScriptWork::Capture => call.capture(),
        ScriptWork::InstallLoaded => call.install_loaded(),
        ScriptWork::RemoveLoaded => call.remove_loaded(),
        ScriptWork::RegisterThread => call.register_thread(),
        ScriptWork::Construct => call.construct(),
        ScriptWork::Attach => call.attach(),
        ScriptWork::ReplaceAttachment => call.replace_attachment(),
    };
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_allocated_script_state(
    base: *mut u8,
    state: u32,
    allocator: u32,
    allocation_size: u32,
) {
    let storage = RecordStorage(base);
    for offset in [
        0, 20, 24, 32, 40, 44, 48, 64, 72, 84, 92, 96, 100, 104, 108, 116, 124, 136, 140, 144, 148,
        152, 160, 164, 176, 188,
    ] {
        storage.store(state, offset, 0);
    }
    for (offset, value) in [
        (4, 8),
        (5, 97),
        (6, 0),
        (54, 0),
        (55, 1),
        (121, 0),
        (120, 33),
    ] {
        storage.field(state, offset).write_volatile(value);
    }
    storage.store_half(state, 52, 0);
    storage.store(state, 56, 0);
    storage.store(state, 60, 0);
    let globals = state.wrapping_add(100);
    storage.store(state, 16, globals);
    for offset in [128, 200] {
        storage.store(state, offset, state);
    }
    for offset in [216, 220] {
        storage.store(state, offset, state.wrapping_add(204));
    }
    storage.store(state, 112, allocator);
    storage.store(state, 132, state.wrapping_add(128));
    storage.store(state, 168, allocation_size);
    storage.store(state, 180, 200);
    storage.store(state, 184, 200);
    storage.store(globals, 96, 0);
    for offset in (224..260).step_by(4) {
        storage.store(state, offset, 0);
    }
}
