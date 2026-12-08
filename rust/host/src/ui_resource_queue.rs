//! Walk registered UI resources and reload their containers in queue order.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;
use crate::ui_resource_requests::{EMPTY_NAME, RESOURCE_NAMES};
use crate::ui_setup::{ACTIVE_CONFIGURATION, RUNTIME_REGISTRY};

#[repr(u8)]
pub enum QueueStep {
    Begin,
    CheckOwner,
    CheckEnd,
    CheckIterationOwner,
    CheckNode,
    FormatName,
    ResolvePath,
    CheckCapacity,
    FreeName,
    CheckStream,
    CreateContainer,
    BindContainer,
    LoadContainer,
    CheckPublishNode,
    PublishContainer,
    DestroyContainer,
    CheckStreamForRelease,
    ReleaseStream,
    Advance,
    RefreshEnd,
    Finish,
    CheckPending,
    CheckPendingCount,
    SendPendingReference,
    SendPendingText,
    FindRange,
    CountRange,
    EraseRange,
    NotifyErase,
}

type QueueCallback = unsafe extern "C" fn(*mut c_void, QueueStep, u64, u64, u64, *mut u64) -> bool;

struct ResourceQueue {
    memory: RecordStorage,
    frame: u32,
    context: *mut c_void,
    guest: QueueCallback,
}

impl ResourceQueue {
    unsafe fn call(&self, step: QueueStep, first: u64, second: u64, third: u64) -> Option<u64> {
        let mut result = 0;
        (self.guest)(self.context, step, first, second, third, &mut result).then_some(result)
    }

    unsafe fn clear_wide_name(&self) {
        self.memory.store(self.frame, 136, 7);
        self.memory.store(self.frame, 132, 0);
        self.memory
            .field(self.frame, 116)
            .cast::<[u8; 2]>()
            .write_volatile([0; 2]);
    }

    unsafe fn reload_entry(&self, owner: u32, node: u32) -> Option<()> {
        use QueueStep::*;
        let reference = self.memory.word(node, 16);
        let name = if reference == 0 {
            EMPTY_NAME
        } else {
            self.memory.word(reference, 0).into()
        };
        self.clear_wide_name();
        self.memory.store(self.frame, 140, 0);
        self.memory.store(self.frame, 144, 0);
        self.call(FormatName, reference.into(), name, 0)?;
        self.call(
            ResolvePath,
            self.memory.word(ACTIVE_CONFIGURATION, 0).into(),
            0,
            0,
        )?;
        let capacity = self.memory.word(self.frame, 136);
        self.call(CheckCapacity, capacity.into(), 0, 0)?;
        if capacity >= 8 {
            self.call(FreeName, self.memory.word(self.frame, 116).into(), 0, 0)?;
        }

        let opened = self.memory.word(self.frame, 80);
        self.clear_wide_name();
        self.call(CheckStream, opened.into(), 0, 0)?;
        if opened != 0 {
            self.call(CreateContainer, 0, 0, 0)?;
            self.call(
                BindContainer,
                self.memory.word(RUNTIME_REGISTRY, 0).into(),
                0,
                0,
            )?;
            let stream = self.memory.word(self.frame, 80);
            if self.call(LoadContainer, stream.into(), 0, 0)? as u8 != 0 {
                let end = self.memory.word(owner, 4);
                self.call(CheckPublishNode, node.into(), end.into(), 0)?;
                let id = self.memory.word(node, 12);
                self.call(PublishContainer, id.into(), 0, 0)?;
            }
            self.call(DestroyContainer, 0, 0, 0)?;
            let stream = self.memory.word(self.frame, 80);
            self.call(CheckStreamForRelease, stream.into(), 0, 0)?;
            if stream != 0 {
                self.call(ReleaseStream, stream.into(), 0, 0)?;
            }
        }
        Some(())
    }

    unsafe fn reload(&self) -> Option<()> {
        use QueueStep::*;
        self.memory.store(self.frame, 88, RESOURCE_NAMES);
        let mut end = self.memory.word(RESOURCE_NAMES, 4);
        let first = self.memory.word(end, 0);
        self.memory.store(self.frame, 92, first);
        let cursor = self.memory.wide(self.frame, 88);
        self.memory.store_wide(self.frame, 88, cursor);
        self.call(Begin, end.into(), cursor, 0)?;
        loop {
            let owner = self.memory.word(self.frame, 88);
            self.call(CheckOwner, owner.into(), 0, 0)?;
            let node = self.memory.word(self.frame, 92);
            self.call(CheckEnd, node.into(), end.into(), 0)?;
            if node == end {
                break;
            }
            self.call(CheckIterationOwner, owner.into(), 0, 0)?;
            let head = self.memory.word(owner, 4);
            self.call(CheckNode, node.into(), head.into(), 0)?;
            self.reload_entry(owner, node)?;
            self.call(Advance, 0, 0, 0)?;
            end = self.memory.word(RESOURCE_NAMES, 4);
            self.call(RefreshEnd, end.into(), 0, 0)?;
        }

        self.call(Finish, 0, 0, 0)?;
        for (offset, send) in [(18940, SendPendingReference), (18944, SendPendingText)] {
            let pending = self.memory.word(0x83330000, offset);
            self.call(CheckPending, pending.into(), 0, 0)?;
            if pending != 0 {
                let count = self.memory.word(pending, 4) as i32;
                self.call(CheckPendingCount, u64::from(count as u32), 0, 0)?;
                if count > 0 {
                    self.call(send, self.memory.word(pending, 0).into(), 0, 0)?;
                }
            }
        }
        Some(())
    }

    unsafe fn erase(&self, key: u32) -> Option<u64> {
        use QueueStep::*;
        self.memory.store(self.frame, 188, key);
        self.call(FindRange, 0, 0, 0)?;
        let flags = self.memory.byte(self.frame, 80);
        self.memory.store(self.frame, 88, 0);
        let last = self.memory.wide(self.frame, 104);
        let first = self.memory.wide(self.frame, 96);
        self.call(CountRange, first, last, flags.into())?;
        self.call(EraseRange, first, last, 0)?;
        self.call(NotifyErase, 0, 0, 0)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_reload_resource_queue(
    base: *mut u8,
    frame: u32,
    context: *mut c_void,
    guest: QueueCallback,
) {
    ResourceQueue {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .reload();
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_remove_resource_requests(
    base: *mut u8,
    frame: u32,
    key: u32,
    context: *mut c_void,
    guest: QueueCallback,
) -> u64 {
    ResourceQueue {
        memory: RecordStorage(base),
        frame,
        context,
        guest,
    }
    .erase(key)
    .unwrap_or(0)
}
