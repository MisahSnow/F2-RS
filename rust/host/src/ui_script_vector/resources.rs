//! Script attachment lifecycle, resource labels, and event routing.

use super::{word_bytes, ScriptVector, Service, VectorAbi};

pub(super) const STATE_PAGE: u64 = -2093809664_i64 as u64;
pub(super) const CURRENT_STATE: u32 = 18892;
pub(super) const SCRIPT_NAMES: u64 = -2113863680_i64 as u64;
const CALLBACK_TABLE: u64 = SCRIPT_NAMES - 27228;
const DEFAULT_ATTACHMENT_TABLE: u64 = SCRIPT_NAMES - 27336;
const ATTACHMENT: u32 = 8;
const RESOURCE_LABEL: u32 = 68;
const LABEL_LIMIT: u32 = 255;

impl ScriptVector {
    pub(super) unsafe fn load_byte(&self, pointer: u64, offset: u32) -> u64 {
        u64::from(self.storage.byte(pointer as u32, offset))
    }

    pub(super) unsafe fn set_byte(&self, pointer: u64, offset: u32, value: u8) {
        self.storage
            .field(pointer as u32, offset)
            .write_volatile(value);
    }

    pub(super) unsafe fn script_string_end(&self, abi: &mut VectorAbi, start: u64) -> u64 {
        let mut next = start;
        loop {
            abi.r10 = self.load_byte(next, 0);
            next = next.wrapping_add(1);
            abi.compare(abi.r10, 0);
            if abi.r10 == 0 {
                return next;
            }
        }
    }

    pub(super) unsafe fn invoke_vtable(
        &self,
        abi: &mut VectorAbi,
        method: u64,
        resume: u32,
    ) -> Option<()> {
        abi.ctr = method;
        self.call(abi, Service::Indirect, resume)
    }

    unsafe fn release_attachment(
        &self,
        abi: &mut VectorAbi,
        state: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = self.get(state, ATTACHMENT);
        abi.compare(abi.r3, 0);
        if abi.r3 != 0 {
            abi.r11 = self.get(abi.r3, 0);
            abi.r4 = 1;
            abi.r10 = self.get(abi.r11, 0);
            self.invoke_vtable(abi, abi.r10, resume)?;
        }
        Some(())
    }

    pub(super) unsafe fn send_attached_resource(
        &self,
        abi: &mut VectorAbi,
        handle: bool,
    ) -> Option<()> {
        let object = abi.r3;
        let payload = abi.r5;
        abi.r31 = object;
        abi.r30 = payload;
        abi.r11 = self.get(object, 0);
        abi.r10 = self.get(abi.r11, 4);
        self.invoke_vtable(abi, abi.r10, if handle { 0x82BF8D54 } else { 0x82BF8CCC })?;
        abi.r9 = abi.r3 & 0xff;
        abi.compare(abi.r9, 0);
        if abi.r9 == 0 {
            abi.r3 = 0;
            return Some(());
        }
        abi.r11 = self.get(object, 0);
        abi.r3 = object;
        abi.r4 = if handle {
            self.get(payload, 0)
        } else {
            payload
        };
        abi.r10 = self.get(abi.r11, if handle { 68 } else { 80 });
        self.invoke_vtable(abi, abi.r10, if handle { 0x82BF8D78 } else { 0x82BF8CF0 })?;
        abi.r9 = self.get(object, 0);
        abi.r3 = object;
        abi.r8 = self.get(abi.r9, 12);
        self.invoke_vtable(abi, abi.r8, if handle { 0x82BF8D8C } else { 0x82BF8D04 })?;
        abi.r3 = 1;
        Some(())
    }

    pub(super) unsafe fn run_script_buffer(&self, abi: &mut VectorAbi) -> Option<()> {
        let state = abi.r3;
        let source = abi.r4;
        abi.r31 = state;
        abi.r11 = self.script_string_end(abi, source).wrapping_sub(source);
        abi.r10 = SCRIPT_NAMES;
        abi.r9 = abi.r11.wrapping_sub(1);
        abi.r6 = SCRIPT_NAMES - 27480;
        abi.r5 = u64::from(abi.r9 as u32);
        abi.r3 = state;
        self.call(abi, Service::LoadScriptBuffer, 0x82BF8F7C)?;
        abi.r6 = 0;
        abi.r5 = 0;
        abi.r4 = 0;
        abi.r3 = state;
        self.call(abi, Service::RunLoadedBuffer, 0x82BF8F90)
    }

    pub(super) unsafe fn update_attachment_context(&self, abi: &mut VectorAbi) -> Option<()> {
        let state = abi.r3;
        abi.r11 = self.get(state, 4);
        self.set(state, 4, abi.r4);
        abi.compare(abi.r4, abi.r11);
        if abi.r4 as u32 != abi.r11 as u32 {
            abi.r3 = self.get(state, ATTACHMENT);
            abi.compare(abi.r3, 0);
            if abi.r3 != 0 {
                abi.r11 = self.get(abi.r3, 0);
                abi.r10 = self.get(abi.r11, 24);
                abi.ctr = abi.r10;
                return self.call(abi, Service::TailIndirect, 0);
            }
        }
        abi.r3 = 1;
        Some(())
    }

    pub(super) unsafe fn set_resource_label(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        abi.r31 = owner;
        abi.compare(abi.r4, 0);
        if abi.r4 as u32 == 0 {
            abi.r11 = 0;
            self.set_byte(owner, RESOURCE_LABEL, 0);
            return Some(());
        }

        self.copy_bounded_label(abi, owner.wrapping_add(u64::from(RESOURCE_LABEL)));
        abi.r11 = 0;
        self.set_byte(owner, RESOURCE_LABEL + LABEL_LIMIT, 0);
        Some(())
    }

    pub(super) unsafe fn copy_bounded_label(&self, abi: &mut VectorAbi, destination: u64) {
        // Match the fixed-width label storage, including padding after a
        // terminator and an explicit terminator for a truncated label.
        abi.r5 = u64::from(LABEL_LIMIT);
        abi.r3 = destination;
        abi.r11 = abi.r3;
        abi.compare(abi.r5, 0);
        while abi.r5 != 0 {
            abi.r10 = self.load_byte(abi.r4, 0);
            abi.r4 = abi.r4.wrapping_add(1);
            abi.cr0 = super::flags((abi.r10 as u32).cmp(&0), abi.summary_overflow);
            self.set_byte(abi.r11, 0, abi.r10 as u8);
            abi.r11 = abi.r11.wrapping_add(1);
            if abi.r10 == 0 {
                break;
            }
            abi.carry = true;
            abi.r5 -= 1;
            abi.condition(abi.r5);
        }
        abi.compare(abi.r5, 0);
        if abi.r5 != 0 {
            abi.carry = true;
            abi.r10 = abi.r5 - 1;
            abi.condition(abi.r10);
            if abi.r10 != 0 {
                abi.r9 = 0;
                abi.cr0 = super::flags((abi.r10 as u32).cmp(&0), abi.summary_overflow);
                abi.ctr = abi.r10;
                for _ in 0..abi.r10 {
                    self.set_byte(abi.r11, 0, 0);
                    abi.r11 = abi.r11.wrapping_add(1);
                    abi.ctr -= 1;
                }
            }
        }
    }

    pub(super) unsafe fn replace_owned_text(&self, abi: &mut VectorAbi) -> Option<()> {
        let slot = abi.r4;
        let source = abi.r5;
        abi.r30 = slot;
        abi.r31 = source;
        abi.r3 = self.get(slot, 0);
        abi.compare(abi.r3, 0);
        if abi.r3 != 0 {
            self.call(abi, Service::FreeStorage, 0x82BF90CC)?;
            abi.r11 = 0;
            self.set(slot, 0, 0);
        }
        abi.compare(source, 0);
        if source as u32 == 0 {
            return Some(());
        }
        let end = self.script_string_end(abi, source);
        abi.r11 = u64::from(end.wrapping_sub(source).wrapping_sub(1) as u32);
        abi.r3 = abi.r11 + 1;
        self.call(abi, Service::AllocateStorage, 0x82BF9104)?;
        abi.r11 = source;
        self.set(slot, 0, abi.r3);
        loop {
            abi.r10 = self.load_byte(abi.r11, 0);
            abi.r11 = abi.r11.wrapping_add(1);
            abi.compare(abi.r10, 0);
            self.set_byte(abi.r3, 0, abi.r10 as u8);
            abi.r3 = abi.r3.wrapping_add(1);
            if abi.r10 == 0 {
                return Some(());
            }
        }
    }

    pub(super) unsafe fn initialize_default_attachment(&self, abi: &mut VectorAbi, context: u64) {
        abi.r10 = SCRIPT_NAMES;
        abi.r9 = DEFAULT_ATTACHMENT_TABLE;
        self.set(abi.r3, 0, abi.r9);
        self.set(abi.r3, 4, context);
    }

    pub(super) unsafe fn install_default_attachment(&self, abi: &mut VectorAbi) -> Option<()> {
        abi.r31 = STATE_PAGE;
        abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            abi.r3 = 8;
            self.call(abi, Service::AllocateStorage, 0x82BF91C4)?;
            abi.compare(abi.r3, 0);
            abi.r30 = 0;
            if abi.r3 as u32 != 0 {
                abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
                abi.r30 = abi.r3;
                abi.r8 = self.get(abi.r11, 4);
                self.initialize_default_attachment(abi, abi.r8);
            }
            let state = self.get(STATE_PAGE, CURRENT_STATE);
            abi.r31 = state;
            self.release_attachment(abi, state, 0x82BF9214)?;
            self.set(state, ATTACHMENT, abi.r30);
        }
        abi.r3 = 0;
        Some(())
    }

    pub(super) unsafe fn dispatch_attachment_event(&self, abi: &mut VectorAbi) -> Option<()> {
        let event = abi.r5;
        abi.r3 = self.get(abi.r3, ATTACHMENT);
        abi.compare(abi.r3, 0);
        if abi.r3 == 0 {
            abi.r3 = 1;
            return Some(());
        }
        abi.r11 = self.get(event, 0);
        abi.compare_signed(abi.r11, 4);
        if abi.r11 != 4 {
            abi.r10 = self.get(event, 12);
            abi.r9 = self.load_byte(abi.r10, 0);
            abi.compare(abi.r9, u64::from(b'L'));
            if abi.r9 != u64::from(b'L') {
                abi.r3 = 1;
                return Some(());
            }
            abi.r10 = self.get(event, 16);
            abi.r9 = self.load_byte(abi.r10, 0);
            abi.compare(abi.r9, u64::from(b'@'));
            if abi.r9 != u64::from(b'@') {
                abi.r3 = 1;
                return Some(());
            }
        }
        abi.r10 = SCRIPT_NAMES;
        abi.r9 = word_bytes(abi.r11);
        abi.r8 = SCRIPT_NAMES - 27304;
        abi.r7 = self.get(abi.r8, abi.r9 as u32);
        abi.ctr = abi.r7;
        self.call(abi, Service::TailIndirect, 0)
    }

    pub(super) unsafe fn select_attachment(&self, abi: &mut VectorAbi) -> Option<()> {
        let state = abi.r3;
        let mode = abi.r4 as u32;
        abi.r31 = state;
        abi.compare(u64::from(mode), 4);
        if mode > 4 {
            return Some(());
        }
        abi.r12 = -2101346304_i64 as u64 - 27964;
        abi.r0 = self.get(abi.r12, mode * 4);
        abi.ctr = abi.r0;
        let attachment = if mode == 4 {
            0
        } else {
            let (size, resume) = match mode {
                2 => (16, 0x82BF930C),
                3 => (12, 0x82BF932C),
                _ => (8, 0x82BF92E0),
            };
            abi.r3 = size;
            self.call(abi, Service::AllocateStorage, resume)?;
            abi.compare(abi.r3, 0);
            if abi.r3 as u32 == 0 {
                0
            } else if mode < 2 {
                abi.r11 = self.get(state, 4);
                self.initialize_default_attachment(abi, abi.r11);
                abi.r3
            } else {
                abi.r4 = self.get(state, 4);
                match mode {
                    2 => self.call(abi, Service::CreateTraceAttachment, 0x82BF931C)?,
                    _ => self.call(abi, Service::CreateScopeAttachment, 0x82BF933C)?,
                }
                abi.r3
            }
        };
        abi.r4 = attachment;
        abi.r3 = state;
        self.call(abi, Service::AttachResource, 0x82BF9350)
    }

    pub(super) unsafe fn capture_event_location(&self, abi: &mut VectorAbi) -> Option<()> {
        let state = abi.r3;
        let event = abi.r4;
        abi.r30 = event;
        abi.r31 = state;
        abi.compare(event, 0);
        if event as u32 == 0 {
            abi.r11 = 0;
            self.set(state, 324, 0);
            return Some(());
        }
        abi.r4 = state.wrapping_add(336);
        abi.r5 = self.get(event, 12);
        self.call(abi, Service::ReplaceOwnedText, 0x82BF9398)?;
        abi.r4 = state.wrapping_add(340);
        abi.r3 = state;
        abi.r5 = self.get(event, 16);
        self.call(abi, Service::ReplaceOwnedText, 0x82BF93A8)?;
        abi.r11 = u64::MAX;
        self.set(state, 324, abi.r11);
        abi.r10 = self.get(event, 20);
        self.set(state, 344, abi.r10);
        abi.r9 = self.get(event, 32);
        self.set(state, 356, abi.r9);
        abi.r8 = self.get(event, 24);
        self.set(state, 348, abi.r8);
        abi.r7 = self.get(event, 28);
        self.set(state, 352, abi.r7);
        Some(())
    }

    pub(super) unsafe fn read_script_attachment(&self, abi: &mut VectorAbi) -> Option<()> {
        let lua = abi.r3;
        abi.r31 = STATE_PAGE;
        abi.r30 = lua;
        abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            self.read_script_attachment_from_stack(abi, lua)?;
        }
        abi.r3 = 0;
        Some(())
    }

    unsafe fn read_script_attachment_from_stack(
        &self,
        abi: &mut VectorAbi,
        lua: u64,
    ) -> Option<()> {
        self.call(abi, Service::ScriptStackTop, 0x82BF9424)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 == 0 {
            return Some(());
        }
        abi.r4 = 1;
        abi.r3 = lua;
        self.call(abi, Service::ScriptValueType, 0x82BF9438)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 == 0 {
            return Some(());
        }
        abi.r4 = u64::MAX;
        abi.r3 = lua;
        self.call(abi, Service::ScriptIsString, 0x82BF944C)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 == 0 {
            abi.r11 = SCRIPT_NAMES;
            abi.r3 = self.get(STATE_PAGE, CURRENT_STATE);
            abi.r4 = SCRIPT_NAMES - 27284;
        } else {
            abi.r5 = 0;
            abi.r4 = u64::MAX;
            abi.r3 = lua;
            self.call(abi, Service::ScriptTopString, 0x82BF9464)?;
            abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
            abi.r4 = abi.r3;
            abi.r3 = abi.r11;
        }
        self.call(abi, Service::SetResourceLabel, 0x82BF9484)?;
        abi.r3 = 8;
        let state = self.get(STATE_PAGE, CURRENT_STATE);
        abi.r31 = state;
        self.call(abi, Service::AllocateStorage, 0x82BF9490)?;
        abi.compare(abi.r3, 0);
        let attachment = if abi.r3 as u32 != 0 {
            abi.r11 = self.get(state, 4);
            self.initialize_default_attachment(abi, abi.r11);
            abi.r3
        } else {
            0
        };
        abi.r4 = attachment;
        abi.r3 = state;
        self.call(abi, Service::AttachResource, 0x82BF94C0)
    }

    pub(super) unsafe fn dispatch_script_event(&self, abi: &mut VectorAbi) -> Option<()> {
        let state = abi.r3;
        let lua = abi.r4;
        let event = abi.r5;
        abi.r31 = state;
        abi.r29 = lua;
        abi.r28 = event;
        abi.r11 = self.load_byte(state, 424);
        abi.compare(abi.r11, 0);
        if abi.r11 == 0 {
            return Some(());
        }
        abi.r11 = SCRIPT_NAMES;
        abi.r3 = lua;
        abi.r4 = SCRIPT_NAMES - 27216;
        abi.r30 = 1;
        self.call(abi, Service::PrepareEventDispatch, 0x82BF9D68)?;
        abi.r10 = SCRIPT_NAMES;
        abi.r22 = CALLBACK_TABLE;
        abi.r11 = -2112946176_i64 as u64;
        abi.r27 = CALLBACK_TABLE;
        abi.r26 = 0;
        abi.r25 = STATE_PAGE;
        abi.r24 = SCRIPT_NAMES - 27268;
        abi.r23 = abi.r11 + 15644;
        loop {
            abi.r11 = abi.r30 & 0xff;
            abi.compare(abi.r11, 0);
            if abi.r11 == 0 {
                break;
            }
            abi.r3 = self.get(STATE_PAGE, CURRENT_STATE);
            abi.r5 = event;
            abi.r11 = self.get(abi.r27, 0);
            abi.r4 = lua;
            self.invoke_vtable(abi, abi.r11, 0x82BF9DB0)?;
            abi.compare_signed(abi.r3, 0);
            match abi.r3 as u32 {
                0 => {
                    self.release_attachment(abi, state, 0x82BF9E14)?;
                    abi.r11 = self.get(state, 16);
                    self.set(state, ATTACHMENT, 0);
                    abi.compare(abi.r11, 0);
                    if abi.r11 != 0 {
                        abi.r4 = abi.r23;
                        abi.r5 = event;
                        abi.r3 = lua;
                        self.call(abi, Service::PrepareEventDispatch, 0x82BF9E34)?;
                        abi.r11 = self.get(state, 16);
                        abi.r4 = event;
                        abi.r3 = lua;
                        self.invoke_vtable(abi, abi.r11, 0x82BF9E48)?;
                    }
                    self.set(state, 324, 0);
                    abi.r30 = 0;
                }
                2 => {
                    abi.compare_signed(abi.r3, 2);
                    self.release_attachment(abi, state, 0x82BF9DE0)?;
                    self.set(state, ATTACHMENT, 0);
                    abi.r4 = abi.r24;
                    abi.r3 = state;
                    self.call(abi, Service::SetResourceLabel, 0x82BF9DF0)?;
                    abi.r30 = 0;
                }
                _ => abi.compare_signed(abi.r3, 2),
            }
            abi.r27 = abi.r27.wrapping_add(4);
            abi.r11 = CALLBACK_TABLE + 12;
            abi.compare_signed(abi.r27, abi.r11 as i32);
            if abi.r27 as i32 >= abi.r11 as i32 {
                break;
            }
        }
        Some(())
    }

    pub(super) unsafe fn dispatch_current_script_event(&self, abi: &mut VectorAbi) -> Option<()> {
        abi.r5 = abi.r4;
        abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            abi.r4 = abi.r3;
            abi.r3 = abi.r11;
            self.call(abi, Service::TailDispatchScriptEvent, 0)?;
        }
        Some(())
    }
}
