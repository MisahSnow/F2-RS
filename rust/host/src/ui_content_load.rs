//! UI resource format dispatch and ownership of temporary readers.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;

#[repr(u8)]
pub enum TreeStep {
    Open,
    Read,
    Finish,
}

type TreeCallback = unsafe extern "C" fn(*mut c_void, TreeStep) -> u8;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_tree(context: *mut c_void, apply: TreeCallback) -> bool {
    use TreeStep::*;
    apply(context, Open) == 1 && apply(context, Read) == 1 && apply(context, Finish) == 1
}

#[repr(u8)]
pub enum LoadStep {
    CheckOutput,
    ResetOutput,
    ProbeFormat,
    OpenSource,
    CheckSource,
    CheckFormat,
    OpenTextReader,
    OpenBinaryReader,
    ReadTextTree,
    ReadBinaryTree,
    CloseTextReader,
    CloseBinaryReader,
    CreateBuffer,
    KeepBuffer,
    CheckTemporary,
    ReleaseTemporary,
    CheckBuffer,
    DecodeBuffer,
    ReleaseFailedBuffer,
    LoadDecoded,
    ReleaseDecoded,
    CheckSourceForRelease,
    ReleaseSourceAfterRead,
    ReleaseSourceAfterFailure,
    ReleaseSourceAfterDecode,
    ReleaseUnsupportedSource,
}

type LoadCallback = unsafe extern "C" fn(*mut c_void, LoadStep, u64, *mut u64) -> bool;

struct Loader {
    memory: RecordStorage,
    frame: u32,
    context: *mut c_void,
    guest: LoadCallback,
}

impl Loader {
    unsafe fn call(&self, step: LoadStep, input: u64) -> Option<u64> {
        let mut result = 0;
        (self.guest)(self.context, step, input, &mut result).then_some(result)
    }

    unsafe fn release_source(&self, step: LoadStep) -> Option<()> {
        let source = self.memory.word(self.frame, 80);
        self.call(LoadStep::CheckSourceForRelease, source.into())?;
        if source != 0 {
            self.call(step, source.into())?;
        }
        Some(())
    }

    unsafe fn read(&self, binary: bool) -> Option<u64> {
        use LoadStep::*;
        let (open, read, close) = if binary {
            (OpenBinaryReader, ReadBinaryTree, CloseBinaryReader)
        } else {
            (OpenTextReader, ReadTextTree, CloseTextReader)
        };
        self.call(open, 0)?;
        let result = self.call(read, 0)?;
        self.call(close, result)?;
        self.release_source(ReleaseSourceAfterRead)?;
        Some(result)
    }

    unsafe fn expand(&self) -> Option<u64> {
        use LoadStep::*;
        let wrapper = self.call(CreateBuffer, 0)?;
        let owned = self.memory.word(wrapper as u32, 0);
        self.call(KeepBuffer, owned.into())?;
        let temporary = self.memory.word(self.frame, 84);
        self.call(CheckTemporary, temporary.into())?;
        if temporary != 0 {
            self.call(ReleaseTemporary, temporary.into())?;
        }
        let buffer = self.memory.word(self.frame, 88);
        self.call(CheckBuffer, buffer.into())?;
        if buffer != 0 {
            if self.call(DecodeBuffer, buffer.into())? as u8 != 0 {
                let result = self.call(LoadDecoded, buffer.into())?;
                self.call(ReleaseDecoded, result)?;
                self.release_source(ReleaseSourceAfterDecode)?;
                return Some(result);
            }
            self.call(ReleaseFailedBuffer, buffer.into())?;
        }
        self.release_source(ReleaseSourceAfterFailure)?;
        Some(0)
    }

    unsafe fn load(&self, output: u32) -> Option<u64> {
        use LoadStep::*;
        self.call(CheckOutput, output.into())?;
        if output != 0 {
            self.memory.store(output, 8, 0);
            self.call(ResetOutput, 0)?;
        }
        let format = self.call(ProbeFormat, 0)? as u32;
        self.call(OpenSource, 0)?;
        let source = self.memory.word(self.frame, 80);
        self.call(CheckSource, source.into())?;
        if source == 0 {
            return Some(0);
        }
        self.call(CheckFormat, format.into())?;
        match format {
            0 => self.read(false),
            1 => self.read(true),
            2 => self.expand(),
            _ => {
                self.call(ReleaseUnsupportedSource, source.into())?;
                Some(0)
            }
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_load_content(
    base: *mut u8,
    frame: u32,
    output: u32,
    context: *mut c_void,
    guest: LoadCallback,
) -> u64 {
    Loader {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .load(output)
    .unwrap_or(0)
}
