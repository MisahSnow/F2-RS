//! Dispatch the UI script service's command messages and manage their temporary data.

use super::resources::{SCRIPT_NAMES, STATE_PAGE};
use super::{ScriptVector, Service, VectorAbi};

const FLAGS: u32 = 18888;
const MODE_HASH: u32 = 18884;
const LOCATION_HASH: u32 = 18880;
const SOURCE_HASH: u32 = 18876;
const LOCATION_CONTROL_HASH: u32 = 18872;
const REGISTRY_HASH: u32 = 18868;
const CURRENT_OWNER: u32 = 18856;
const COMMAND_DATA: u64 = -2112946176_i64 as u64;
const SOURCE_DATA: u64 = -2112880640_i64 as u64;
const SOURCE_FIELD: u64 = SOURCE_DATA - 4556;
const FIELD_DATA: u64 = -2113929216_i64 as u64;
const OWNER_FIELD: u64 = SCRIPT_NAMES - 27628;
const EMPTY_KEY: u64 = FIELD_DATA + 3224;

#[derive(Clone, Copy)]
enum HashField {
    Mode,
    Location,
    Source,
    LocationControl,
    Registry,
}

impl ScriptVector {
    unsafe fn cache_command_hash(&self, abi: &mut VectorAbi, field: HashField) -> Option<()> {
        use HashField::*;
        let (bit, offset, key, resume) = match field {
            Mode => (1, MODE_HASH, COMMAND_DATA + 8460, 0x82BF7E3C),
            Location => (2, LOCATION_HASH, SCRIPT_NAMES - 27620, 0x82BF7E68),
            Source => (4, SOURCE_HASH, SOURCE_FIELD, 0x82BF7E98),
            LocationControl => (8, LOCATION_CONTROL_HASH, SCRIPT_NAMES - 27504, 0x82BF7EC4),
            Registry => (16, REGISTRY_HASH, SCRIPT_NAMES - 27516, 0x82BF7EF0),
        };
        let present = abi.r31 & bit;
        match field {
            Mode => abi.r10 = present,
            Location => {
                abi.r11 = present;
                abi.r22 = STATE_PAGE;
            }
            Source => {
                abi.r10 = present;
                abi.r11 = SOURCE_DATA;
                abi.r25 = STATE_PAGE;
                abi.r20 = SOURCE_FIELD;
            }
            LocationControl => {
                abi.r11 = present;
                abi.r26 = STATE_PAGE;
            }
            Registry => {
                abi.r11 = present;
                abi.r27 = STATE_PAGE;
            }
        }
        abi.compare(present, 0);
        if present != 0 {
            return Some(());
        }

        let flags = abi.r31 | bit;
        match field {
            Mode => abi.r11 = COMMAND_DATA,
            Location | LocationControl => abi.r11 = SCRIPT_NAMES,
            Source => {}
            Registry => {
                abi.r10 = SCRIPT_NAMES;
                abi.r11 = flags;
            }
        }
        if !matches!(field, Registry) {
            abi.r31 = flags;
        }
        abi.r3 = key;
        abi.r4 = abi.r28;
        self.set(STATE_PAGE, FLAGS, flags);
        self.call(abi, Service::HashCommand, resume)?;
        self.set(STATE_PAGE, offset, abi.r3);
        Some(())
    }

    unsafe fn matches_command(&self, abi: &mut VectorAbi, field: u32) -> bool {
        abi.r11 = self.get(STATE_PAGE, field);
        abi.compare(abi.r3, abi.r11);
        abi.r3 as u32 == abi.r11 as u32
    }

    unsafe fn create_command_key(
        &self,
        abi: &mut VectorAbi,
        output: u64,
        key: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = self.stack + output;
        abi.r4 = key;
        self.call(abi, Service::CreateCommandKey, resume)
    }

    unsafe fn read_command_key(
        &self,
        abi: &mut VectorAbi,
        output: u64,
        field_page: u64,
        field: u64,
        resumes: (u32, u32),
    ) -> Option<()> {
        abi.r11 = FIELD_DATA;
        self.create_command_key(abi, output, EMPTY_KEY, resumes.0)?;
        abi.r9 = self.get(abi.r30, 0);
        abi.r10 = field_page;
        abi.r5 = self.stack + output;
        abi.r4 = field;
        abi.r3 = abi.r30;
        abi.r8 = self.get(abi.r9, 40);
        self.invoke_vtable(abi, abi.r8, resumes.1)
    }

    unsafe fn mode_command(&self, abi: &mut VectorAbi) -> Option<bool> {
        self.read_command_key(
            abi,
            80,
            SCRIPT_NAMES,
            SCRIPT_NAMES - 27524,
            (0x82BF7F6C, 0x82BF7F8C),
        )?;
        let modes = [
            (COMMAND_DATA + 12820, 0, 0x82BF7F9C, 0x82BF7FB8),
            (SCRIPT_NAMES - 27536, 1, 0x82BF7FD4, 0x82BF7FF0),
            (SCRIPT_NAMES - 27544, 3, 0x82BF800C, 0x82BF8028),
            (SCRIPT_NAMES - 27556, 2, 0x82BF8044, 0x82BF8060),
            (SCRIPT_NAMES - 27568, 4, 0x82BF807C, 0x82BF8098),
        ];
        for (index, (key, mode, create, select)) in modes.into_iter().enumerate() {
            let output = 108 + index as u64 * 4;
            if index == 0 {
                abi.r7 = COMMAND_DATA;
                self.create_command_key(abi, output, key, create)?;
                abi.r6 = self.get(self.stack, 80);
                abi.r5 = self.get(self.stack, output as u32);
                abi.compare(abi.r6, abi.r5);
                if abi.r6 != abi.r5 {
                    continue;
                }
            } else {
                abi.r11 = SCRIPT_NAMES;
                self.create_command_key(abi, output, key, create)?;
                abi.r10 = self.get(self.stack, 80);
                abi.r9 = self.get(self.stack, output as u32);
                abi.compare(abi.r10, abi.r9);
                if abi.r10 != abi.r9 {
                    continue;
                }
            }
            abi.r4 = mode;
            abi.r3 = self.get(abi.r19, 4);
            self.call(abi, Service::SelectScriptAttachment, select)?;
            break;
        }
        Some(false)
    }

    unsafe fn validate_command_location(&self, abi: &mut VectorAbi, resume: u32) -> Option<bool> {
        abi.r3 = abi.r19;
        self.call(abi, Service::ValidateCommandLocation, resume)?;
        abi.r11 = abi.r3 & 0xff;
        abi.compare(abi.r11, 0);
        Some(abi.r11 != 0)
    }

    unsafe fn location_command(&self, abi: &mut VectorAbi) -> Option<bool> {
        abi.r4 = abi.r29;
        if !self.validate_command_location(abi, 0x82BF80BC)? {
            return Some(false);
        }
        abi.r5 = abi.r30;
        abi.r4 = abi.r29;
        abi.r3 = abi.r19;
        self.call(abi, Service::DispatchCommandLocation, 0x82BF80D8)?;
        Some(true)
    }

    unsafe fn location_control_command(&self, abi: &mut VectorAbi) -> Option<bool> {
        const LOCATION_CONTROL_DATA: u64 = -2113142784_i64 as u64;
        self.read_command_key(
            abi,
            84,
            LOCATION_CONTROL_DATA,
            LOCATION_CONTROL_DATA - 9784,
            (0x82BF8100, 0x82BF8120),
        )?;
        abi.r7 = SCRIPT_NAMES;
        self.create_command_key(abi, 128, SCRIPT_NAMES - 27740, 0x82BF8130)?;
        abi.r6 = self.get(self.stack, 84);
        abi.r5 = self.get(self.stack, 128);
        abi.compare(abi.r6, abi.r5);
        if abi.r6 == abi.r5 {
            abi.r4 = abi.r29;
            if !self.validate_command_location(abi, 0x82BF814C)? {
                return Some(false);
            }
            abi.r11 = STATE_PAGE;
            abi.r4 = abi.r29;
            abi.r3 = self.get(STATE_PAGE, CURRENT_OWNER);
            self.call(abi, Service::EnableCommandLocation, 0x82BF8168)?;
        } else {
            abi.r11 = SCRIPT_NAMES;
            self.create_command_key(abi, 132, SCRIPT_NAMES - 27588, 0x82BF8184)?;
            abi.r10 = self.get(self.stack, 84);
            abi.r9 = self.get(self.stack, 132);
            abi.compare(abi.r10, abi.r9);
            if abi.r10 == abi.r9 {
                abi.r11 = STATE_PAGE;
                abi.r3 = self.get(STATE_PAGE, CURRENT_OWNER);
                self.call(abi, Service::DisableCommandLocation, 0x82BF81A0)?;
            }
        }
        Some(true)
    }

    unsafe fn source_command(&self, abi: &mut VectorAbi) -> Option<bool> {
        self.read_command_key(
            abi,
            88,
            SCRIPT_NAMES,
            SCRIPT_NAMES - 27580,
            (0x82BF81C8, 0x82BF81E8),
        )?;
        abi.r4 = abi.r30;
        abi.r3 = self.stack + 104;
        self.call(abi, Service::ReadCommandSource, 0x82BF81F4)?;
        abi.r3 = self.stack + 144;
        self.call(abi, Service::CreateScriptSource, 0x82BF81FC)?;
        abi.r3 = self.stack + 104;
        self.call(abi, Service::ResolveCommandKey, 0x82BF8204)?;
        let source = abi.r3;
        loop {
            abi.r10 = u64::from(self.storage.byte(abi.r3 as u32, 0));
            abi.r3 = abi.r3.wrapping_add(1);
            abi.compare(abi.r10, 0);
            if abi.r10 == 0 {
                break;
            }
        }
        abi.r11 = abi.r3.wrapping_sub(source).wrapping_sub(1);
        abi.r31 = u64::from(abi.r11 as u32);
        abi.r3 = self.stack + 104;
        self.call(abi, Service::ResolveCommandKey, 0x82BF822C)?;
        abi.r4 = abi.r3;
        abi.r3 = self.stack + 144;
        abi.r5 = abi.r31;
        self.call(abi, Service::WriteScriptSource, 0x82BF823C)?;

        abi.r3 = self.stack + 88;
        self.call(abi, Service::ResolveCommandKey, 0x82BF8244)?;
        abi.r4 = abi.r3;
        abi.r3 = self.stack + 96;
        abi.r5 = u64::MAX;
        self.call(abi, Service::CreateScriptName, 0x82BF8254)?;
        abi.r6 = 2;
        abi.r5 = 4;
        abi.r4 = self.stack + 96;
        abi.r3 = self.stack + 160;
        self.call(abi, Service::CreateSourceRequest, 0x82BF8268)?;
        abi.r3 = self.stack + 96;
        self.call(abi, Service::DropScriptName, 0x82BF8270)?;
        abi.r3 = self.stack + 144;
        self.call(abi, Service::GetSourceBuffer, 0x82BF8278)?;
        abi.r31 = abi.r3;
        abi.r3 = self.stack + 144;
        self.call(abi, Service::GetSourceLength, 0x82BF8284)?;
        abi.r4 = abi.r3;
        abi.r3 = self.stack + 160;
        abi.r5 = abi.r31;
        abi.r6 = 0;
        self.call(abi, Service::DeliverSourceRequest, 0x82BF8298)?;
        abi.r3 = self.stack + 160;
        self.call(abi, Service::CompleteSourceRequest, 0x82BF82A0)?;
        abi.r10 = self.get(abi.r19, 12);
        abi.compare(abi.r10, 0);
        if abi.r10 != 0 {
            abi.r3 = self.stack + 88;
            self.call(abi, Service::ResolveCommandKey, 0x82BF82B4)?;
            abi.r11 = self.get(abi.r19, 12);
            self.invoke_vtable(abi, abi.r11, 0x82BF82C0)?;
        }
        abi.r3 = self.stack + 160;
        self.call(abi, Service::DropSourceRequest, 0x82BF82C8)?;
        Some(true)
    }

    unsafe fn read_registry_command_fields(&self, abi: &mut VectorAbi) -> Option<()> {
        self.set(self.stack, 96, abi.r21);
        self.create_command_key(abi, 92, abi.r29, 0x82BF8330)?;
        abi.r11 = self.get(abi.r30, 0);
        abi.r4 = abi.r20;
        abi.r5 = self.stack + 92;
        abi.r3 = abi.r30;
        abi.r10 = self.get(abi.r11, 40);
        self.invoke_vtable(abi, abi.r10, 0x82BF834C)?;
        abi.r9 = self.get(abi.r30, 0);
        abi.r4 = abi.r28;
        abi.r5 = self.stack + 96;
        abi.r3 = abi.r30;
        abi.r8 = self.get(abi.r9, 48);
        self.invoke_vtable(abi, abi.r8, 0x82BF8368)?;
        abi.r7 = self.get(abi.r30, 0);
        abi.r4 = abi.r24;
        abi.r5 = self.stack + 136;
        abi.r3 = abi.r30;
        abi.r6 = self.get(abi.r7, 48);
        self.invoke_vtable(abi, abi.r6, 0x82BF8384)
    }

    unsafe fn compare_registry_operation(
        &self,
        abi: &mut VectorAbi,
        prefix: u64,
        size: u64,
        resume: u32,
    ) -> Option<bool> {
        abi.r4 = prefix;
        abi.r5 = size;
        abi.r3 = abi.r27;
        self.call(abi, Service::CompareCommandPrefix, resume)?;
        abi.compare_signed(abi.r3, 0);
        Some(abi.r3 as u32 == 0)
    }

    unsafe fn registry_command(&self, abi: &mut VectorAbi) -> Option<bool> {
        abi.r11 = self.get(abi.r30, 0);
        abi.r3 = abi.r30;
        abi.r10 = self.get(abi.r11, 72);
        self.invoke_vtable(abi, abi.r10, 0x82BF82F4)?;
        abi.r27 = abi.r3;
        abi.compare(abi.r27, 0);
        if abi.r27 as u32 == 0 {
            return Some(true);
        }
        abi.r11 = COMMAND_DATA;
        abi.r10 = FIELD_DATA;
        abi.r9 = SOURCE_DATA;
        abi.r8 = -2113077248_i64 as u64;
        abi.r26 = COMMAND_DATA + 9240;
        abi.r29 = EMPTY_KEY;
        abi.r25 = SOURCE_DATA - 10116;
        abi.r28 = abi.r8 + 12908;

        loop {
            self.read_registry_command_fields(abi)?;
            abi.r4 = self.get(self.stack, 136);
            abi.compare(abi.r4, 0);
            abi.r31 = abi.r4;
            if abi.r4 != 0 && !self.validate_command_location(abi, 0x82BF839C)? {
                return Some(false);
            }
            let insert = self.compare_registry_operation(abi, abi.r25, 3, 0x82BF83B8)?;
            let remove = !insert && self.compare_registry_operation(abi, abi.r26, 5, 0x82BF8400)?;
            if insert || remove {
                abi.r3 = self.stack + 92;
                abi.r27 = self.get(self.stack, 96);
                self.call(
                    abi,
                    Service::ResolveCommandKey,
                    if insert { 0x82BF83CC } else { 0x82BF8414 },
                )?;
                abi.r4 = abi.r3;
                abi.r5 = abi.r27;
                abi.r3 = self.get(abi.r19, 4);
                abi.r6 = abi.r31;
                if insert {
                    abi.r7 = abi.r29;
                    abi.r8 = 0;
                    abi.r9 = 0;
                    self.call(abi, Service::SetCommandRegistryEntry, 0x82BF83EC)?;
                } else {
                    self.call(abi, Service::RemoveCommandRegistryEntry, 0x82BF8428)?;
                }
            }
            abi.r11 = self.get(abi.r30, 0);
            abi.r3 = abi.r30;
            abi.r10 = self.get(abi.r11, 12);
            self.invoke_vtable(abi, abi.r10, 0x82BF843C)?;
            abi.r9 = self.get(abi.r30, 0);
            abi.r3 = abi.r30;
            abi.r8 = self.get(abi.r9, 72);
            self.invoke_vtable(abi, abi.r8, 0x82BF8450)?;
            abi.r27 = abi.r3;
            abi.compare(abi.r27, 0);
            if abi.r27 as u32 == 0 {
                return Some(true);
            }
        }
    }

    pub(super) unsafe fn parse_script_command(&self, abi: &mut VectorAbi) -> Option<()> {
        abi.r29 = STATE_PAGE;
        abi.r11 = -2128871424_i64 as u64;
        abi.r19 = abi.r3;
        abi.r30 = abi.r4;
        abi.r23 = STATE_PAGE;
        abi.r31 = self.get(STATE_PAGE, FLAGS);
        abi.r28 = abi.r11 | 40389;
        for field in [
            HashField::Mode,
            HashField::Location,
            HashField::Source,
            HashField::LocationControl,
            HashField::Registry,
        ] {
            self.cache_command_hash(abi, field)?;
        }

        abi.r11 = self.get(abi.r30, 0);
        abi.r3 = abi.r30;
        abi.r10 = self.get(abi.r11, 68);
        self.invoke_vtable(abi, abi.r10, 0x82BF7F08)?;
        abi.r9 = self.get(abi.r30, 0);
        abi.r11 = SCRIPT_NAMES;
        abi.r21 = 0;
        abi.r24 = OWNER_FIELD;
        abi.r31 = abi.r3;
        self.set(self.stack, 100, 0);
        abi.r8 = self.get(abi.r9, 48);
        abi.r4 = abi.r24;
        abi.r5 = self.stack + 100;
        abi.r3 = abi.r30;
        self.invoke_vtable(abi, abi.r8, 0x82BF7F38)?;
        abi.compare(abi.r31, 0);
        abi.r29 = self.get(self.stack, 100);
        if abi.r31 as u32 == 0 {
            abi.r3 = 0;
            return Some(());
        }
        abi.r4 = abi.r28;
        abi.r3 = abi.r31;
        self.call(abi, Service::HashCommand, 0x82BF7F50)?;
        let keep_waiting = if self.matches_command(abi, MODE_HASH) {
            self.mode_command(abi)?
        } else if self.matches_command(abi, LOCATION_HASH) {
            self.location_command(abi)?
        } else if self.matches_command(abi, LOCATION_CONTROL_HASH) {
            self.location_control_command(abi)?
        } else if self.matches_command(abi, SOURCE_HASH) {
            self.source_command(abi)?
        } else if self.matches_command(abi, REGISTRY_HASH) {
            self.registry_command(abi)?
        } else {
            true
        };
        abi.r3 = u64::from(keep_waiting);
        Some(())
    }
}
