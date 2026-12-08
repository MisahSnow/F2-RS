//! Open UI resources by stream or path and manage their temporary references.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;
use crate::ui_setup::{runtime_ready, ACTIVE_CONFIGURATION, RUNTIME_REGISTRY};

const RESOURCE_ID: u32 = 0x832d5fd8;
pub(crate) const RESOURCE_NAMES: u32 = 0x833349f0;
const INLINE_CAPACITY: u32 = 7;
pub(crate) const EMPTY_NAME: u64 = (-2113339392_i64 + 63) as u64;

#[repr(u8)]
pub enum RequestStep {
    CheckStreamReady,
    CheckPathReady,
    ReportStreamUnavailable,
    ReportPathUnavailable,
    ClearStreamDiagnostic,
    ClearPathDiagnostic,
    CheckStream,
    ReportMissingStream,
    CreateContainer,
    BindContainer,
    LoadContainer,
    DestroyFailedContainer,
    InternName,
    CreateNameReference,
    LookupNameSlot,
    AssignNameSlot,
    ReleaseNameReference,
    ReleaseInternedName,
    PublishContainer,
    DestroyPublishedContainer,
    BuildPath,
    ResolvePath,
    OpenFile,
    CheckFile,
    RetainFile,
    CheckTemporary,
    ReleaseFileWrapper,
    ReleasePathWrapper,
    CheckWideStorage,
    FreePath,
    BuildDisplayName,
    LoadNamedStream,
    CheckDisplayNameStorage,
    FreeDisplayName,
    CheckRetainedFile,
    ReleaseRetainedFile,
    BuildReferenceName,
    ResolveReferenceName,
    CheckReferenceNameStorage,
    FreeReferenceName,
}

type RequestCallback = unsafe extern "C" fn(*mut c_void, RequestStep, u64, u64, *mut u64) -> bool;

struct Requests {
    memory: RecordStorage,
    frame: u32,
    context: *mut c_void,
    guest: RequestCallback,
}

impl Requests {
    unsafe fn call(&self, step: RequestStep, first: u64, second: u64) -> Option<u64> {
        let mut result = 0;
        (self.guest)(self.context, step, first, second, &mut result).then_some(result)
    }

    unsafe fn stream(&self, stream: u32, name: u64) -> Option<u64> {
        use RequestStep::*;
        let ready = runtime_ready(self.memory);
        self.call(CheckStreamReady, ready.into(), 0)?;
        if ready == 0 {
            self.call(ReportStreamUnavailable, 0, 0)?;
            return Some(0);
        }
        self.call(ClearStreamDiagnostic, 0, 0)?;
        self.call(CheckStream, stream.into(), 0)?;
        if stream == 0 {
            self.call(ReportMissingStream, 0, 0)?;
            return Some(0);
        }

        self.call(CreateContainer, 0, 0)?;
        let registry = self.memory.word(RUNTIME_REGISTRY, 0);
        self.call(BindContainer, registry.into(), 0)?;
        if self.call(LoadContainer, 0, 0)? as u8 == 0 {
            self.call(DestroyFailedContainer, 0, 0)?;
            return Some(0);
        }

        let capacity = self.memory.word(name as u32, 24);
        let text = if capacity > INLINE_CAPACITY {
            self.memory.word(name as u32, 4).into()
        } else {
            name.wrapping_add(4)
        };
        let key = self.call(InternName, capacity.into(), text)?;
        let reference = self.call(CreateNameReference, key, 0)?;
        let slot = self.call(LookupNameSlot, RESOURCE_NAMES.into(), RESOURCE_ID.into())?;
        self.call(AssignNameSlot, slot, reference)?;
        self.call(ReleaseNameReference, 0, 0)?;
        self.call(ReleaseInternedName, 0, 0)?;

        let id = self.memory.word(RESOURCE_ID, 0);
        self.call(PublishContainer, id.into(), 0)?;
        let id = self.memory.word(RESOURCE_ID, 0);
        let next = u64::from(id) + 1;
        self.memory.store(RESOURCE_ID, 0, next as u32);
        self.call(DestroyPublishedContainer, id.into(), next)?;
        Some(id.into())
    }

    unsafe fn release_local(&self, offset: u32, release: RequestStep) -> Option<()> {
        let reference = self.memory.word(self.frame, offset);
        self.call(RequestStep::CheckTemporary, reference.into(), 0)?;
        if reference != 0 {
            self.call(release, reference.into(), 0)?;
        }
        Some(())
    }

    unsafe fn release_wide(
        &self,
        offset: u32,
        result: u64,
        check: RequestStep,
        release: RequestStep,
    ) -> Option<()> {
        let capacity = self.memory.word(self.frame, offset + 24);
        self.call(check, capacity.into(), result)?;
        if capacity > INLINE_CAPACITY {
            let buffer = self.memory.word(self.frame, offset + 4);
            self.call(release, buffer.into(), 0)?;
        }
        Some(())
    }

    unsafe fn clear_wide_tail(&self, offset: u32) {
        self.memory.store(self.frame, offset + 20, 0);
        self.memory
            .field(self.frame, offset + 4)
            .cast::<[u8; 2]>()
            .write_volatile([0; 2]);
    }

    unsafe fn path(&self) -> Option<u64> {
        use RequestStep::*;
        let ready = runtime_ready(self.memory);
        self.call(CheckPathReady, ready.into(), 0)?;
        if ready == 0 {
            self.call(ReportPathUnavailable, 0, 0)?;
            return Some(0);
        }
        self.call(ClearPathDiagnostic, 0, 0)?;
        self.call(BuildPath, 0, 0)?;
        let provider = self.memory.word(ACTIVE_CONFIGURATION, 0);
        let resolution = self.call(ResolvePath, provider.into(), 0)?;
        let path = self.memory.word(resolution as u32, 0);
        let wrapper = self.call(OpenFile, resolution, path.into())?;
        let file = self.memory.word(wrapper as u32, 0);
        self.call(CheckFile, file.into(), 0)?;
        if file != 0 {
            self.call(RetainFile, file.into(), 0)?;
        }

        self.release_local(80, ReleaseFileWrapper)?;
        self.release_local(84, ReleasePathWrapper)?;
        self.release_wide(96, 0, CheckWideStorage, FreePath)?;
        self.memory.store(self.frame, 116, 0);
        self.memory.store(self.frame, 120, INLINE_CAPACITY);
        self.memory
            .field(self.frame, 100)
            .cast::<[u8; 2]>()
            .write_volatile([0; 2]);

        self.call(BuildDisplayName, 0, 0)?;
        let result = self.call(LoadNamedStream, file.into(), 0)?;
        self.release_wide(144, result, CheckDisplayNameStorage, FreeDisplayName)?;
        self.memory.store(self.frame, 168, INLINE_CAPACITY);
        self.call(CheckRetainedFile, file.into(), 0)?;
        self.clear_wide_tail(144);
        if file != 0 {
            self.call(ReleaseRetainedFile, file.into(), 0)?;
        }
        Some(result)
    }

    unsafe fn reference(&self, argument: u32) -> Option<u64> {
        use RequestStep::*;
        let reference = self.memory.word(argument, 0);
        let text = if reference == 0 {
            EMPTY_NAME
        } else {
            self.memory.word(reference, 0).into()
        };
        self.call(BuildReferenceName, reference.into(), text)?;
        let result = self.call(ResolveReferenceName, 0, 0)?;
        self.release_wide(80, result, CheckReferenceNameStorage, FreeReferenceName)?;
        Some(result)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_resource_stream(
    base: *mut u8,
    frame: u32,
    stream: u32,
    name: u64,
    context: *mut c_void,
    guest: RequestCallback,
) -> u64 {
    Requests {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .stream(stream, name)
    .unwrap_or(0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_resource_path(
    base: *mut u8,
    frame: u32,
    context: *mut c_void,
    guest: RequestCallback,
) -> u64 {
    Requests {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .path()
    .unwrap_or(0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_request_resource_reference(
    base: *mut u8,
    frame: u32,
    argument: u32,
    context: *mut c_void,
    guest: RequestCallback,
) -> u64 {
    Requests {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .reference(argument)
    .unwrap_or(0)
}
