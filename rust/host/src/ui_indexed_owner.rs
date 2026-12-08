//! Operations on the six indexed regions and the owner's entry dispatcher.

use std::ffi::c_void;

use crate::ui_records::RecordStorage;

const REGION_COUNT: u64 = 6;
const REGION_STRIDE: u64 = 48;
const ENTRIES: u64 = 380;
const LISTENER: u64 = 492;
const NOTIFY_SLOT: u32 = 80;

#[repr(u8)]
pub enum OwnerStep {
    ReleaseRegion,
    AddEntry,
    RemoveEntry,
    ObserveRemoval,
    NotifyAdded,
    NotifyRemoved,
}

type OwnerCallback = unsafe extern "C" fn(*mut c_void, OwnerStep, u64, u64, u64) -> bool;

struct OwnerCall {
    context: *mut c_void,
    callback: OwnerCallback,
}

impl OwnerCall {
    unsafe fn step(&self, step: OwnerStep, a: u64, b: u64, c: u64) -> Option<()> {
        (self.callback)(self.context, step, a, b, c).then_some(())
    }

    unsafe fn notify(&self, storage: RecordStorage, owner: u64, step: OwnerStep) {
        let listener = owner.wrapping_add(LISTENER);
        let vtable = storage.word(listener as u32, 0);
        let method = storage.word(vtable, NOTIFY_SLOT);
        self.step(step, listener, u64::from(vtable), u64::from(method));
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_release_indexed_regions(
    owner: u64,
    context: *mut c_void,
    callback: OwnerCallback,
) {
    let call = OwnerCall { context, callback };
    for index in (0..REGION_COUNT).rev() {
        let region = owner.wrapping_add(index * REGION_STRIDE);
        if call
            .step(
                OwnerStep::ReleaseRegion,
                region,
                REGION_COUNT - 1 - index,
                0,
            )
            .is_none()
        {
            return;
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_add_indexed_entry(
    base: *mut u8,
    owner: u64,
    context: *mut c_void,
    callback: OwnerCallback,
) {
    let call = OwnerCall { context, callback };
    if call
        .step(OwnerStep::AddEntry, owner.wrapping_add(ENTRIES), 0, 0)
        .is_some()
    {
        call.notify(RecordStorage(base), owner, OwnerStep::NotifyAdded);
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_remove_indexed_entry(
    base: *mut u8,
    owner: u64,
    flag: u64,
    context: *mut c_void,
    callback: OwnerCallback,
) {
    let call = OwnerCall { context, callback };
    let storage = RecordStorage(base);
    storage.field(flag as u32, 0).write_volatile(0);
    if call
        .step(OwnerStep::RemoveEntry, owner.wrapping_add(ENTRIES), flag, 0)
        .is_none()
    {
        return;
    }
    let removed = storage.byte(flag as u32, 0);
    if call
        .step(OwnerStep::ObserveRemoval, u64::from(removed), 0, 0)
        .is_some()
        && removed != 0
    {
        call.notify(storage, owner, OwnerStep::NotifyRemoved);
    }
}

const OWNER_VTABLE: u32 = 0x8200_0000 + 28008;
const RECORDS_VTABLE: u32 = 0x8210_0000 - 13172;
const RECORDS_BASE_VTABLE: u32 = 0x8210_0000 - 13180;
const OWNER_BASE_VTABLE: u32 = 0x8210_0000 - 15008;

#[repr(u8)]
pub enum CleanupStep {
    CheckChild,
    DestroyChild,
    ReleaseChild,
    ReleaseRecords,
    DestroyComponent,
    CheckString,
    ReleaseString,
    Finish,
}

type CleanupCallback = unsafe extern "C" fn(*mut c_void, CleanupStep, u64, u64, u64) -> bool;

struct OwnerCleanup {
    storage: RecordStorage,
    owner: u64,
    context: *mut c_void,
    callback: CleanupCallback,
}

impl OwnerCleanup {
    unsafe fn step(&self, step: CleanupStep, a: u64, b: u64, c: u64) -> Option<()> {
        (self.callback)(self.context, step, a, b, c).then_some(())
    }

    unsafe fn destroy(&self) -> Option<()> {
        use CleanupStep::*;
        let owner = self.owner as u32;
        for (index, offset) in [28, 32].into_iter().enumerate() {
            let child = self.storage.word(owner, offset);
            if index == 0 {
                self.storage.store(owner, 0, OWNER_VTABLE);
            }
            self.step(
                CheckChild,
                u64::from(child),
                index as u64,
                u64::from(OWNER_VTABLE),
            )?;
            if child != 0 {
                let table = self.storage.word(child, 0);
                let method = self.storage.word(table, 0);
                self.step(
                    DestroyChild,
                    u64::from(table),
                    u64::from(method),
                    index as u64,
                )?;
                let child = self.storage.word(owner, offset);
                self.step(ReleaseChild, u64::from(child), index as u64, 0)?;
            }
        }

        let count = self.storage.word(owner, 844);
        let records = self.storage.word(owner, 836);
        self.storage.store(owner, 832, RECORDS_VTABLE);
        self.step(
            ReleaseRecords,
            u64::from(records),
            u64::from(count),
            u64::from(count.wrapping_mul(8)),
        )?;
        self.storage.store(owner, 832, RECORDS_BASE_VTABLE);
        for (index, offset) in [768, 732, 684, 620, 592, 492, 380, 324, 36]
            .into_iter()
            .enumerate()
        {
            self.step(
                DestroyComponent,
                self.owner.wrapping_add(offset),
                index as u64,
                u64::from(RECORDS_BASE_VTABLE),
            )?;
        }

        for (index, offset) in [12, 4].into_iter().enumerate() {
            let data = self.storage.word(owner, offset);
            self.step(CheckString, u64::from(data), index as u64, 0)?;
            if data != 0 {
                let capacity = self.storage.half(owner, offset + 6);
                self.step(ReleaseString, u64::from(capacity), index as u64, 0)?;
                self.storage.store_half(owner, offset + 6, 0);
                self.storage.store_half(owner, offset + 4, 0);
                self.storage.store(owner, offset, 0);
            }
        }
        self.storage.store(owner, 0, OWNER_BASE_VTABLE);
        self.step(Finish, u64::from(OWNER_BASE_VTABLE), 0, 0)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_destroy_indexed_owner(
    base: *mut u8,
    owner: u64,
    context: *mut c_void,
    callback: CleanupCallback,
) {
    OwnerCleanup {
        storage: RecordStorage(base),
        owner,
        context,
        callback,
    }
    .destroy();
}
