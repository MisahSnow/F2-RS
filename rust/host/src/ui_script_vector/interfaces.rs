//! Script service registration and synchronized updates to interface holders.

use super::{ScriptVector, Service, VectorAbi};

const SCRIPT_DATA: u64 = -2113863680_i64 as u64;
const SERVICE_NAME: u64 = SCRIPT_DATA - 25472;
const SERVICE_KEY: u64 = SCRIPT_DATA - 25456;
const HOLDER_TABLE: u64 = SCRIPT_DATA - 25380;
const BASE_HOLDER_TABLE: u64 = SCRIPT_DATA - 25404;
const UNKNOWN_INTERFACE: u64 = -2113273856_i64 as u64 + 32256;
const SCRIPT_INTERFACE: u64 = SCRIPT_DATA - 25356;
const NO_INTERFACE: u64 = -2147467262_i64 as u64;
const REPLACEMENT_FAILED: u64 = -2147467259_i64 as u64;
const INTERFACE: u32 = 8;
const SERVICE: u32 = 12;
const HOLDER_LOCK: u64 = 16;
const TEXT_TEMP: u64 = 80;

impl ScriptVector {
    unsafe fn enter_holder(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        guard: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r5 = 0;
        abi.r4 = owner.wrapping_add(HOLDER_LOCK);
        abi.r3 = self.stack + guard;
        self.call(abi, Service::EnterLock, resume)
    }

    unsafe fn has_interface(&self, abi: &mut VectorAbi, owner: u64) -> bool {
        abi.r11 = self.get(owner, INTERFACE);
        abi.compare(abi.r11, 0);
        abi.r11 != 0
    }

    unsafe fn check_and_drop_interface(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        check_resume: u32,
        drop_resume: u32,
    ) -> Option<()> {
        abi.r3 = owner;
        self.call(abi, Service::IsInterfaceReady, check_resume)?;
        abi.r11 = abi.r3 & 0xff;
        abi.compare(abi.r11, 0);
        if abi.r11 == 0 {
            abi.r3 = owner;
            self.call(abi, Service::DropInterface, drop_resume)?;
        }
        Some(())
    }

    pub(super) unsafe fn forward_interface(&self, abi: &mut VectorAbi, slot: u32) -> Option<()> {
        abi.r12 = self.get(abi.r3, 0);
        abi.r11 = self.get(abi.r12, slot);
        abi.ctr = abi.r11;
        self.call(abi, Service::TailIndirect, 0)
    }

    pub(super) unsafe fn open_script_service(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        abi.r31 = owner;
        self.call(abi, Service::FetchScriptService, 0x82BFAFA0)?;

        abi.r10 = self.get(abi.r3, 0);
        abi.r11 = SCRIPT_DATA;
        abi.r5 = owner.wrapping_add(u64::from(SERVICE));
        abi.r4 = SERVICE_NAME;
        abi.r9 = self.get(abi.r10, 0);
        self.invoke_vtable(abi, abi.r9, 0x82BFAFBC)?;

        abi.r3 = self.get(owner, SERVICE);
        abi.r8 = self.get(abi.r3, 0);
        abi.r7 = self.get(abi.r8, 12);
        self.invoke_vtable(abi, abi.r7, 0x82BFAFD0)?;

        abi.r3 = self.get(owner, SERVICE);
        abi.r4 = owner;
        abi.r6 = self.get(abi.r3, 0);
        abi.r5 = self.get(abi.r6, 20);
        self.invoke_vtable(abi, abi.r5, 0x82BFAFE8)
    }

    pub(super) unsafe fn close_script_service(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        abi.r31 = owner;
        abi.r11 = self.get(owner, SERVICE);
        abi.compare(abi.r11, 0);
        if abi.r11 == 0 {
            return Some(());
        }
        abi.r3 = abi.r11;
        abi.r4 = owner;
        abi.r11 = self.get(abi.r3, 0);
        abi.r10 = self.get(abi.r11, 24);
        self.invoke_vtable(abi, abi.r10, 0x82BFB038)?;

        abi.r3 = self.get(owner, SERVICE);
        abi.r9 = self.get(abi.r3, 0);
        abi.r8 = self.get(abi.r9, 16);
        self.invoke_vtable(abi, abi.r8, 0x82BFB04C)?;

        abi.r3 = self.get(owner, SERVICE);
        abi.r7 = self.get(abi.r3, 0);
        abi.r6 = self.get(abi.r7, 8);
        self.invoke_vtable(abi, abi.r6, 0x82BFB060)
    }

    pub(super) unsafe fn get_script_service_key(&self, abi: &mut VectorAbi) -> Option<()> {
        let output = abi.r4;
        abi.r11 = SCRIPT_DATA;
        abi.r31 = output;
        abi.r3 = SERVICE_KEY;
        self.call(abi, Service::ResolveScriptKey, 0x82BFB098)?;
        self.set(output, 0, abi.r3);
        abi.r3 = 0;
        Some(())
    }

    pub(super) unsafe fn is_interface_ready(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        abi.r31 = holder;
        self.enter_holder(abi, holder, 88, 0x82BFB0DC)?;
        if self.has_interface(abi, holder) {
            abi.r3 = self.get(holder, INTERFACE);
            abi.r4 = self.stack + 80;
            abi.r11 = self.get(abi.r3, 0);
            abi.r10 = self.get(abi.r11, 20);
            self.invoke_vtable(abi, abi.r10, 0x82BFB100)?;
            abi.compare_signed(abi.r3, 0);
            if (abi.r3 as i32) >= 0 {
                abi.r3 = self.stack + 88;
                abi.r11 = self.get(self.stack, 80);
                abi.r10 = abi.r11.wrapping_sub(1);
                abi.r9 = u64::from((abi.r10 as u32).leading_zeros());
                abi.r31 = u64::from(abi.r11 == 1);
                self.leave_lock(abi, 88, 0x82BFB120)?;
                abi.r3 = abi.r31;
                return Some(());
            }
        }
        self.leave_lock(abi, 88, 0x82BFB140)?;
        abi.r3 = 0;
        Some(())
    }

    pub(super) unsafe fn drop_interface(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        abi.r31 = holder;
        self.enter_holder(abi, holder, 80, 0x82BFB17C)?;
        if self.has_interface(abi, holder) {
            abi.r3 = self.get(holder, INTERFACE);
            abi.r11 = self.get(abi.r3, 0);
            abi.r10 = self.get(abi.r11, 8);
            self.invoke_vtable(abi, abi.r10, 0x82BFB19C)?;
            abi.r9 = 0;
            self.set(holder, INTERFACE, 0);
        }
        self.leave_lock(abi, 80, 0x82BFB1AC)
    }

    pub(super) unsafe fn destroy_interface_holder(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        abi.r31 = holder;
        abi.r11 = SCRIPT_DATA;
        abi.r3 = holder.wrapping_add(HOLDER_LOCK);
        abi.r10 = HOLDER_TABLE;
        self.set(holder, 0, HOLDER_TABLE);
        self.call(abi, Service::DestroyLock, 0x82BFB1E8)?;
        abi.r9 = SCRIPT_DATA;
        abi.r8 = BASE_HOLDER_TABLE;
        self.set(holder, 0, BASE_HOLDER_TABLE);
        Some(())
    }

    pub(super) unsafe fn replace_interface(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        let replacement = abi.r4;
        abi.r31 = holder;
        abi.r30 = replacement;
        self.check_and_drop_interface(abi, holder, 0x82BFB228, 0x82BFB23C)?;
        if self.has_interface(abi, holder) {
            abi.r3 = holder;
            self.call(abi, Service::DropInterface, 0x82BFB250)?;
        }

        self.enter_holder(abi, holder, 80, 0x82BFB260)?;
        if self.has_interface(abi, holder) {
            self.leave_lock(abi, 80, 0x82BFB29C)?;
            abi.r3 = REPLACEMENT_FAILED;
        } else {
            self.set(holder, INTERFACE, replacement);
            abi.r3 = self.get(holder, INTERFACE);
            abi.r11 = self.get(abi.r3, 0);
            abi.r10 = self.get(abi.r11, 4);
            self.invoke_vtable(abi, abi.r10, 0x82BFB284)?;
            self.leave_lock(abi, 80, 0x82BFB28C)?;
            abi.r3 = 0;
        }
        Some(())
    }

    pub(super) unsafe fn send_interface_value(
        &self,
        abi: &mut VectorAbi,
        as_text: bool,
    ) -> Option<()> {
        let holder = abi.r3;
        let value = abi.r4;
        abi.r31 = holder;
        abi.r30 = value;
        if as_text {
            self.enter_holder(abi, holder, 88, 0x82BFB37C)?;
            self.check_and_drop_interface(abi, holder, 0x82BFB384, 0x82BFB398)?;
        } else {
            self.enter_holder(abi, holder, 80, 0x82BFB2EC)?;
            self.check_and_drop_interface(abi, holder, 0x82BFB2F4, 0x82BFB308)?;
        }
        if self.has_interface(abi, holder) {
            if as_text {
                self.send_converted_text(abi, holder, value)?;
            } else {
                abi.r3 = self.get(holder, INTERFACE);
                abi.r4 = value;
                abi.r11 = self.get(abi.r3, 0);
                abi.r10 = self.get(abi.r11, 48);
                self.invoke_vtable(abi, abi.r10, 0x82BFB32C)?;
            }
        }
        if as_text {
            self.leave_lock(abi, 88, 0x82BFB3EC)
        } else {
            self.leave_lock(abi, 80, 0x82BFB334)
        }
    }

    unsafe fn send_converted_text(
        &self,
        abi: &mut VectorAbi,
        holder: u64,
        value: u64,
    ) -> Option<()> {
        let temporary = self.stack + TEXT_TEMP;
        abi.r3 = temporary;
        self.call(abi, Service::ConstructText, 0x82BFB3AC)?;
        abi.r4 = temporary;
        abi.r3 = value;
        self.call(abi, Service::AssignText, 0x82BFB3B8)?;
        abi.r3 = temporary;
        self.call(abi, Service::GetText, 0x82BFB3C0)?;
        abi.r11 = self.get(holder, INTERFACE);
        abi.r4 = abi.r3;
        abi.r3 = abi.r11;
        abi.r10 = self.get(abi.r11, 0);
        abi.r9 = self.get(abi.r10, 48);
        self.invoke_vtable(abi, abi.r9, 0x82BFB3DC)?;
        abi.r3 = temporary;
        self.call(abi, Service::DestroyText, 0x82BFB3E4)
    }

    pub(super) unsafe fn read_interface_property(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        abi.r31 = holder;
        self.enter_holder(abi, holder, 88, 0x82BFB42C)?;
        self.check_and_drop_interface(abi, holder, 0x82BFB434, 0x82BFB448)?;
        let output = if self.has_interface(abi, holder) {
            abi.r3 = self.get(holder, INTERFACE);
            abi.r4 = self.stack + 80;
            abi.r11 = self.get(abi.r3, 0);
            abi.r10 = self.get(abi.r11, 12);
            self.invoke_vtable(abi, abi.r10, 0x82BFB46C)?;
            abi.r31 = self.get(self.stack, 80);
            self.leave_lock(abi, 88, 0x82BFB478)?;
            abi.r31
        } else {
            self.leave_lock(abi, 88, 0x82BFB498)?;
            0
        };
        abi.r3 = output;
        Some(())
    }

    pub(super) unsafe fn create_interface_holder(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        abi.r31 = holder;
        abi.r10 = SCRIPT_DATA;
        abi.r11 = 0;
        abi.r9 = HOLDER_TABLE;
        abi.r3 = holder.wrapping_add(HOLDER_LOCK);
        self.set(holder, 4, 0);
        self.set(holder, 0, HOLDER_TABLE);
        self.set(holder, INTERFACE, 0);
        self.set(holder, SERVICE, 0);
        self.call(abi, Service::InitializeInterfaceLock, 0x82BFB4E8)?;
        abi.r3 = holder;
        Some(())
    }

    pub(super) unsafe fn copy_interface_text(&self, abi: &mut VectorAbi) -> Option<()> {
        let holder = abi.r3;
        let output = abi.r4;
        abi.r31 = holder;
        abi.r30 = output;
        self.enter_holder(abi, holder, 88, 0x82BFB52C)?;
        if self.has_interface(abi, holder) {
            abi.r3 = self.get(holder, INTERFACE);
            abi.r11 = 0;
            abi.r4 = self.stack + 80;
            self.set(self.stack, 80, 0);
            abi.r10 = self.get(abi.r3, 0);
            abi.r9 = self.get(abi.r10, 52);
            self.invoke_vtable(abi, abi.r9, 0x82BFB558)?;
            abi.compare_signed(abi.r3, 0);
            if (abi.r3 as i32) >= 0 {
                abi.r3 = self.stack + 96;
                abi.r4 = self.get(self.stack, 80);
                self.call(abi, Service::InitOutputString, 0x82BFB56C)?;
                abi.r4 = abi.r3;
                abi.r6 = u64::MAX;
                abi.r5 = 0;
                abi.r3 = output;
                self.call(abi, Service::CopyOutputString, 0x82BFB580)?;
                abi.r3 = self.stack + 96;
                self.call(abi, Service::DestroyOutputString, 0x82BFB588)?;
                abi.r3 = self.get(self.stack, 80);
                self.call(abi, Service::FreeStorage, 0x82BFB590)?;
            }
        }
        self.leave_lock(abi, 88, 0x82BFB598)
    }

    unsafe fn compare_interface_id(&self, abi: &mut VectorAbi, id: u64, reference: u64) -> bool {
        const IDENTIFIER_SIZE: u64 = 16;
        abi.r11 = id;
        abi.r10 = reference;
        abi.r8 = id.wrapping_add(IDENTIFIER_SIZE);
        for offset in 0..IDENTIFIER_SIZE as u32 {
            abi.r7 = self.load_byte(reference, offset);
            abi.r9 = self.load_byte(id, offset).wrapping_sub(abi.r7);
            abi.condition(abi.r9);
            if abi.r9 != 0 {
                break;
            }
            abi.r11 = abi.r11.wrapping_add(1);
            abi.r10 = abi.r10.wrapping_add(1);
            abi.compare_signed(abi.r11, abi.r8 as i32);
        }
        abi.compare_signed(abi.r9, 0);
        abi.r9 == 0
    }

    pub(super) unsafe fn query_script_interface(&self, abi: &mut VectorAbi) -> Option<()> {
        let interface = abi.r3;
        let id = abi.r4;
        let output = abi.r5;
        if !self.compare_interface_id(abi, id, UNKNOWN_INTERFACE)
            && !self.compare_interface_id(abi, id, SCRIPT_INTERFACE)
        {
            abi.r11 = 0;
            self.set(output, 0, 0);
            abi.r3 = NO_INTERFACE;
            return Some(());
        }
        self.set(output, 0, interface);
        abi.r11 = self.get(interface, 0);
        abi.r10 = self.get(abi.r11, 4);
        self.invoke_vtable(abi, abi.r10, 0x82BFB6F8)?;
        abi.r3 = 0;
        Some(())
    }
}
