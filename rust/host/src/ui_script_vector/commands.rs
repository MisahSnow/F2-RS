//! Script command queues, Lua loading, and source-location messages.

use super::resources::{CURRENT_STATE, SCRIPT_NAMES, STATE_PAGE};
use super::{ScriptVector, Service, VectorAbi};

const COMMAND_STATE: u32 = 18856;
const LAST_SOURCE: u32 = 18600;
const LUA_STATE: u32 = 8;
const REGISTRY: u32 = 4;
const HOLDER: u32 = 0;
const LUA_FIELDS: u64 = -2101346304_i64 as u64;
const LUA_LOCATION_DATA: u64 = -2112946176_i64 as u64;
const LOCATION_EXTRA_DATA: u64 = -2113077248_i64 as u64;
const LOCATION_FALLBACK: u64 = SCRIPT_NAMES - 27728;
const UNNAMED_LOCATION: u64 = SCRIPT_NAMES - 27284;
const COMMAND_MESSAGE: u64 = 80;
const LOCATION_MESSAGE: u64 = 96;
const FRAME: u64 = 96;
const LOCATION_FIELD: u32 = 80;
const COMMAND_TEXT: u64 = 112;
const COMMAND_DATA: u32 = 116;
const COMMAND_LEN: u32 = 132;
const COMMAND_CAPACITY: u32 = 136;

#[derive(Clone, Copy)]
enum CommandMode {
    Wait,
    Drain,
}

impl ScriptVector {
    pub(super) unsafe fn prepare_and_wait_for_commands(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let source = abi.r4;
        let context = abi.r5;
        abi.r31 = owner;
        abi.r30 = source;
        abi.r29 = context;
        if self.command_holders(abi, owner, true) && self.peer_ready(abi, owner, 0x82BF8694)? {
            abi.r3 = owner;
            abi.r4 = source;
            abi.r5 = context;
            self.call(abi, Service::SetupCurrentCommandWait, 0x82BF86B0)?;
            abi.r3 = owner;
            abi.r4 = source;
            abi.r5 = context;
            self.call(abi, Service::WaitForScriptCommands, 0x82BF86C0)?;
        }
        Some(())
    }

    pub(super) unsafe fn format_script_diagnostic(&self, abi: &mut VectorAbi) -> Option<()> {
        for (index, value) in [abi.r5, abi.r6, abi.r7, abi.r8, abi.r9, abi.r10]
            .into_iter()
            .enumerate()
        {
            self.storage
                .store_wide(self.stack as u32, 128 + index as u32 * 8, value);
        }
        abi.r11 = self.stack + 80;
        abi.r10 = self.stack + 128;
        abi.r5 = abi.r4;
        abi.r4 = 128;
        self.set(self.stack, 80, abi.r10);
        abi.r6 = self.get(self.stack, 80);
        self.call(abi, Service::FormatDiagnosticText, 0x82BF8C90)
    }

    pub(super) unsafe fn report_script_capacity(&self, abi: &mut VectorAbi) -> Option<()> {
        const DIAGNOSTIC_DATA: u64 = -2113273856_i64 as u64;
        const CAPACITY_CALLBACK: u32 = 28456;
        abi.r11 = 0;
        abi.r10 = 15;
        self.set(self.stack, 100, 0);
        abi.r9 = DIAGNOSTIC_DATA;
        self.set(self.stack, 104, 15);
        abi.r5 = 18;
        self.set_byte(self.stack, 84, 0);
        abi.r4 = DIAGNOSTIC_DATA + 5628;
        abi.r3 = self.stack + 80;
        self.call(abi, Service::WriteString, 0x82BF8EB0)?;

        abi.r4 = self.stack + 80;
        abi.r3 = self.stack + 112;
        self.call(abi, Service::CreateCapacityReport, 0x82BF8EBC)?;
        abi.r11 = STATE_PAGE;
        let report = abi.r3;
        abi.r31 = report;
        abi.r10 = self.get(STATE_PAGE, CAPACITY_CALLBACK);
        abi.compare(abi.r10, 0);
        if abi.r10 != 0 {
            abi.r11 = abi.r10;
            self.invoke_vtable(abi, abi.r11, 0x82BF8EDC)?;
        }
        abi.r11 = self.get(report, 0);
        abi.r3 = report;
        abi.r10 = self.get(abi.r11, 8);
        self.invoke_vtable(abi, abi.r10, 0x82BF8EF0)?;
        abi.r3 = report;
        self.call(abi, Service::PublishCapacityReport, 0x82BF8EF8)?;

        abi.r9 = DIAGNOSTIC_DATA;
        abi.r3 = self.stack + 112;
        abi.r8 = DIAGNOSTIC_DATA + 5696;
        self.set(self.stack, 112, abi.r8);
        self.call(abi, Service::CloseCapacityReport, 0x82BF8F0C)?;
        abi.r7 = self.get(self.stack, 104);
        abi.compare(abi.r7, 16);
        if abi.r7 >= 16 {
            abi.r3 = self.get(self.stack, 84);
            self.call(abi, Service::FreeStorage, 0x82BF8F20)?;
        }
        Some(())
    }

    unsafe fn peer_ready(&self, abi: &mut VectorAbi, owner: u64, resume: u32) -> Option<bool> {
        abi.r3 = self.get(owner, HOLDER);
        self.call(abi, Service::IsInterfaceReady, resume)?;
        abi.r11 = abi.r3 & 0xff;
        abi.compare(abi.r11, 0);
        Some(abi.r11 != 0)
    }

    unsafe fn command_holders(&self, abi: &mut VectorAbi, owner: u64, input_in_r3: bool) -> bool {
        abi.r11 = self.get(owner, REGISTRY);
        abi.compare(abi.r11, 0);
        if abi.r11 == 0 {
            return false;
        }
        let holder = self.get(owner, HOLDER);
        if input_in_r3 {
            abi.r3 = holder;
        } else {
            abi.r11 = holder;
        }
        abi.compare(holder, 0);
        holder != 0
    }

    unsafe fn initialize_command_text(&self, abi: &mut VectorAbi) {
        abi.r11 = 0;
        abi.r10 = 15;
        self.set(self.stack, COMMAND_LEN, 0);
        self.set(self.stack, COMMAND_CAPACITY, 15);
        self.set_byte(self.stack, COMMAND_DATA, 0);
    }

    unsafe fn command_property(&self, abi: &mut VectorAbi, owner: u64, resume: u32) -> Option<()> {
        abi.r3 = self.get(owner, HOLDER);
        self.call(abi, Service::ReadInterfaceProperty, resume)?;
        abi.compare_signed(abi.r3, 0);
        Some(())
    }

    unsafe fn read_command(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        mode: CommandMode,
    ) -> Option<()> {
        let (copy, create, decode, parse) = match mode {
            CommandMode::Wait => (0x82BF84F8, 0x82BF8500, 0x82BF8520, 0x82BF852C),
            CommandMode::Drain => (0x82BF85F4, 0x82BF85FC, 0x82BF861C, 0x82BF8628),
        };
        abi.r4 = self.stack + COMMAND_TEXT;
        abi.r3 = self.get(owner, HOLDER);
        self.call(abi, Service::CopyInterfaceText, copy)?;
        abi.r3 = self.stack + COMMAND_MESSAGE;
        self.call(abi, Service::ConstructCommandBuffer, create)?;
        abi.r11 = self.get(self.stack, COMMAND_CAPACITY);
        abi.r4 = self.get(self.stack, COMMAND_DATA);
        abi.compare(abi.r11, 16);
        if abi.r11 < 16 {
            abi.r4 = self.stack + u64::from(COMMAND_DATA);
        }
        abi.r3 = self.stack + COMMAND_MESSAGE;
        abi.r5 = self.get(self.stack, COMMAND_LEN);
        self.call(abi, Service::DecodeCommandBuffer, decode)?;
        abi.r4 = self.stack + COMMAND_MESSAGE;
        abi.r3 = owner;
        self.call(abi, Service::ParseScriptCommand, parse)
    }

    pub(super) unsafe fn wait_for_script_commands(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let source = abi.r4;
        let context = abi.r5;
        abi.r31 = owner;
        abi.r30 = source;
        abi.r29 = context;
        self.call(abi, Service::PrepareCommandSource, 0x82BF8484)?;
        abi.r6 = 0;
        abi.r5 = context;
        abi.r4 = source;
        abi.r3 = owner;
        self.call(abi, Service::EnterCommandWait, 0x82BF8498)?;
        self.initialize_command_text(abi);
        loop {
            loop {
                self.command_property(abi, owner, 0x82BF84B4)?;
                if abi.r3 as u32 != 0 || !self.peer_ready(abi, owner, 0x82BF84C4)? {
                    break;
                }
            }
            abi.r3 = 0;
            self.call(abi, Service::DelayCommandWait, 0x82BF84D8)?;
            if !self.peer_ready(abi, owner, 0x82BF84E0)? {
                abi.r3 = self.get(owner, REGISTRY);
                self.call(abi, Service::ResetScriptRegistry, 0x82BF854C)?;
                abi.r4 = 4;
                abi.r3 = self.get(owner, REGISTRY);
                self.call(abi, Service::SelectScriptAttachment, 0x82BF8558)?;
                break;
            }
            self.read_command(abi, owner, CommandMode::Wait)?;
            abi.r11 = abi.r3 & 0xff;
            abi.r3 = self.stack + COMMAND_MESSAGE;
            abi.compare(abi.r11, 0);
            if abi.r11 == 0 {
                self.call(abi, Service::DestroyCommandBuffer, 0x82BF8560)?;
                break;
            }
            self.call(abi, Service::DestroyCommandBuffer, 0x82BF8540)?;
        }
        abi.r11 = self.get(self.stack, COMMAND_CAPACITY);
        abi.compare(abi.r11, 16);
        if abi.r11 >= 16 {
            abi.r3 = self.get(self.stack, COMMAND_DATA);
            self.call(abi, Service::FreeStorage, 0x82BF8574)?;
        }
        Some(())
    }

    pub(super) unsafe fn drain_script_commands(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        abi.r31 = owner;
        if !self.command_holders(abi, owner, false) {
            return Some(());
        }
        self.call(abi, Service::PrepareCommandSource, 0x82BF85B0)?;
        self.initialize_command_text(abi);
        self.command_property(abi, owner, 0x82BF85CC)?;
        while abi.r3 as i32 > 0 && self.peer_ready(abi, owner, 0x82BF85DC)? {
            self.read_command(abi, owner, CommandMode::Drain)?;
            abi.r3 = self.stack + COMMAND_MESSAGE;
            self.call(abi, Service::DestroyCommandBuffer, 0x82BF8630)?;
            self.command_property(abi, owner, 0x82BF8638)?;
        }
        abi.r3 = self.stack + COMMAND_TEXT;
        self.call(abi, Service::DestroyOutputString, 0x82BF8648)
    }

    unsafe fn send_location_field(
        &self,
        abi: &mut VectorAbi,
        key: u64,
        data: u64,
        service: Service,
        resume: u32,
    ) -> Option<()> {
        abi.r5 = data;
        abi.r4 = key;
        abi.r3 = self.stack + LOCATION_MESSAGE;
        self.call(abi, service, resume)
    }

    unsafe fn location_word(&self, abi: &mut VectorAbi, word: u64) {
        abi.compare(word, 0);
        self.set(self.stack, LOCATION_FIELD, word);
        if word as u32 == 0 {
            self.set(self.stack, LOCATION_FIELD, LOCATION_FALLBACK);
        }
    }

    pub(super) unsafe fn send_script_location(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let source = abi.r4;
        let location = abi.r5;
        let supplemental = abi.r6;
        abi.r30 = owner;
        abi.r28 = source;
        abi.r31 = location;
        abi.r27 = supplemental;
        if !self.command_holders(abi, owner, true) || !self.peer_ready(abi, owner, 0x82BF8700)? {
            return Some(());
        }
        abi.r4 = 0;
        abi.r3 = self.get(owner, REGISTRY);
        self.call(abi, Service::SelectScriptAttachment, 0x82BF8718)?;
        let message = self.stack + LOCATION_MESSAGE;
        let field = self.stack + u64::from(LOCATION_FIELD);
        abi.r3 = message;
        self.call(abi, Service::InitLocationMessage, 0x82BF8720)?;
        abi.r11 = LUA_LOCATION_DATA;
        abi.r3 = message;
        abi.r4 = LUA_LOCATION_DATA + 8412;
        self.call(abi, Service::SetLocationMessageType, 0x82BF8730)?;
        self.set(self.stack, LOCATION_FIELD, source);
        abi.r10 = LUA_LOCATION_DATA;
        self.send_location_field(
            abi,
            LUA_LOCATION_DATA + 12576,
            field,
            Service::WriteLocationField,
            0x82BF8748,
        )?;
        abi.r9 = LUA_LOCATION_DATA;
        self.send_location_field(
            abi,
            LUA_LOCATION_DATA + 11228,
            location.wrapping_add(12),
            Service::WriteLocationHandle,
            0x82BF875C,
        )?;

        abi.r29 = LOCATION_FALLBACK;
        abi.r11 = self.get(location, 16);
        self.location_word(abi, abi.r11);
        abi.r11 = LUA_LOCATION_DATA;
        self.send_location_field(
            abi,
            LUA_LOCATION_DATA + 11180,
            field,
            Service::WriteLocationHandle,
            0x82BF878C,
        )?;

        abi.r9 = self.get(location, 20);
        abi.r10 = LOCATION_EXTRA_DATA;
        self.set(self.stack, LOCATION_FIELD, abi.r9);
        self.send_location_field(
            abi,
            LOCATION_EXTRA_DATA + 12908,
            field,
            Service::WriteLocationField,
            0x82BF87A8,
        )?;

        abi.r11 = self.get(location, 4);
        self.location_word(abi, abi.r11);
        abi.r11 = LUA_LOCATION_DATA;
        self.send_location_field(
            abi,
            LUA_LOCATION_DATA + 12584,
            field,
            Service::WriteLocationHandle,
            0x82BF87D0,
        )?;
        self.location_word(abi, supplemental);
        abi.r11 = SCRIPT_NAMES;
        self.send_location_field(
            abi,
            SCRIPT_NAMES - 27496,
            field,
            Service::WriteLocationHandle,
            0x82BF87F4,
        )?;

        abi.r4 = message;
        abi.r3 = self.get(owner, HOLDER);
        self.call(abi, Service::SubmitLocation, 0x82BF8800)?;
        abi.r5 = location;
        abi.r4 = source;
        abi.r3 = owner;
        self.call(abi, Service::WaitForScriptCommands, 0x82BF8810)?;
        abi.r3 = message;
        self.call(abi, Service::DropLocationMessage, 0x82BF8818)
    }

    pub(super) unsafe fn request_lua_location(&self, abi: &mut VectorAbi) -> Option<()> {
        let lua = abi.r3;
        abi.r30 = STATE_PAGE;
        abi.r31 = lua;
        abi.r11 = self.get(STATE_PAGE, COMMAND_STATE);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            let record = self.stack + 80;
            abi.r5 = record;
            abi.r4 = 1;
            self.call(abi, Service::ReadLuaFrame, 0x82BF8854)?;
            abi.r11 = SCRIPT_NAMES;
            abi.r5 = record;
            abi.r4 = SCRIPT_NAMES - 27488;
            abi.r3 = lua;
            self.call(abi, Service::PrepareEventDispatch, 0x82BF8868)?;
            abi.r5 = 0;
            abi.r4 = u64::MAX;
            abi.r3 = lua;
            self.call(abi, Service::ReadLuaStackField, 0x82BF8878)?;

            let name = abi.r3;
            abi.r11 = self.get(STATE_PAGE, COMMAND_STATE);
            abi.r30 = name;
            abi.r5 = record;
            abi.r6 = name;
            abi.r4 = lua;
            abi.r3 = abi.r11;
            self.call(abi, Service::SendScriptLocation, 0x82BF8894)?;
            abi.compare(name, 0);
            if name as u32 != 0 {
                abi.r11 = STATE_PAGE;
                abi.r31 = STATE_PAGE + u64::from(LAST_SOURCE);
                abi.r4 = name;
                self.copy_bounded_label(abi, abi.r31);
                abi.r11 = 0;
                self.set_byte(STATE_PAGE, LAST_SOURCE + 255, 0);
            } else {
                abi.r10 = STATE_PAGE;
                abi.r11 = 0;
                self.set_byte(STATE_PAGE, LAST_SOURCE, 0);
            }
        }
        abi.r3 = 0;
        Some(())
    }

    unsafe fn prepare_lua_command(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        mode: CommandMode,
    ) -> Option<u64> {
        let (drain, resolve, top) = match mode {
            CommandMode::Wait => (0x82BF8908, 0x82BF891C, 0x82BF8924),
            CommandMode::Drain => (0x82BF8988, 0x82BF899C, 0x82BF89A4),
        };
        self.call(abi, Service::DrainScriptCommands, drain)?;
        abi.r11 = LUA_FIELDS;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r5 = 0;
        abi.r4 = LUA_FIELDS - 30688;
        self.call(abi, Service::ResolveLuaField, resolve)?;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::ScriptStackTop, top)?;
        Some(abi.r3)
    }

    unsafe fn run_prepared_lua(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        top: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r6 = top;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r5 = 0;
        abi.r4 = 0;
        self.call(abi, Service::RunLoadedBuffer, resume)
    }

    pub(super) unsafe fn execute_lua_value(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let argument = abi.r4;
        abi.r31 = owner;
        abi.r30 = argument;
        let top = self.prepare_lua_command(abi, owner, CommandMode::Wait)?;
        abi.r4 = argument;
        abi.r30 = top;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::ParseLuaValue, 0x82BF8934)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 != 0 {
            abi.r3 = u64::MAX;
            return Some(());
        }
        self.run_prepared_lua(abi, owner, top, 0x82BF8950)
    }

    pub(super) unsafe fn execute_lua_text(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let text = abi.r4;
        abi.r31 = owner;
        abi.r30 = text;
        let top = self.prepare_lua_command(abi, owner, CommandMode::Drain)?;
        abi.r29 = top;
        abi.r11 = self.script_string_end(abi, text).wrapping_sub(text);
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r10 = SCRIPT_NAMES;
        abi.r9 = abi.r11.wrapping_sub(1);
        abi.r6 = SCRIPT_NAMES - 27480;
        abi.r5 = u64::from(abi.r9 as u32);
        abi.r4 = text;
        self.call(abi, Service::LoadScriptBuffer, 0x82BF89DC)?;
        self.run_prepared_lua(abi, owner, top, 0x82BF89F0)?;
        abi.r4 = -2_i64 as u64;
        abi.r30 = abi.r3;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::SetLuaTop, 0x82BF8A00)?;
        abi.r3 = abi.r30;
        Some(())
    }

    pub(super) unsafe fn wait_for_current_script_commands(
        &self,
        abi: &mut VectorAbi,
    ) -> Option<()> {
        let source = abi.r3;
        let context = abi.r4;
        let owner = self.get(STATE_PAGE, COMMAND_STATE);
        abi.r11 = STATE_PAGE;
        abi.r30 = source;
        abi.r29 = context;
        abi.r31 = owner;
        abi.r10 = self.get(owner, REGISTRY);
        abi.compare(abi.r10, 0);
        if abi.r10 == 0 {
            return Some(());
        }
        abi.r3 = self.get(owner, HOLDER);
        abi.compare(abi.r3, 0);
        if abi.r3 == 0 || !self.peer_ready(abi, owner, 0x82BF8A48)? {
            return Some(());
        }
        abi.r5 = context;
        abi.r4 = source;
        abi.r3 = owner;
        self.call(abi, Service::SetupCurrentCommandWait, 0x82BF8A64)?;
        abi.r5 = context;
        abi.r4 = source;
        abi.r3 = owner;
        self.call(abi, Service::WaitForScriptCommands, 0x82BF8A74)
    }

    pub(super) unsafe fn send_current_script_location(&self, abi: &mut VectorAbi) -> Option<()> {
        abi.r11 = STATE_PAGE;
        abi.r6 = abi.r5;
        abi.r5 = abi.r4;
        abi.r4 = abi.r3;
        abi.r3 = self.get(STATE_PAGE, COMMAND_STATE);
        self.call(abi, Service::TailSendScriptLocation, 0)
    }

    unsafe fn publish_lua_pair(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        first: u32,
        second: u32,
    ) -> Option<()> {
        for resume in [first, second] {
            abi.r5 = 0;
            abi.r3 = self.get(owner, LUA_STATE);
            abi.r4 = 0;
            self.call(abi, Service::PublishLuaBinding, resume)?;
        }
        Some(())
    }

    unsafe fn bind_lua_key(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        first: u32,
        second: u32,
        third: u32,
    ) -> Option<()> {
        abi.r5 = abi.r29;
        abi.r4 = -2_i64 as u64;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::RegisterLuaKey, first)?;
        abi.r4 = -2_i64 as u64;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::CloseLuaBinding, second)?;
        abi.r4 = -10000_i64 as u64;
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::CommitLuaBinding, third)
    }

    pub(super) unsafe fn create_command_state(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let lua = abi.r4;
        abi.r31 = owner;
        abi.r11 = lua;
        abi.r30 = 0;
        abi.r10 = LUA_FIELDS - 65536;
        abi.r5 = 0;
        self.set(owner, LUA_STATE, lua);
        abi.r4 = abi.r10 + 30848;
        self.set(owner, HOLDER, 0);
        abi.r3 = lua;
        self.set(owner, REGISTRY, 0);
        self.set(owner, 12, 0);
        self.call(abi, Service::ResolveLuaField, 0x82BF8AD4)?;
        abi.r9 = SCRIPT_NAMES;
        abi.r4 = -10002_i64 as u64;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r5 = SCRIPT_NAMES - 27388;
        self.call(abi, Service::RegisterLuaKey, 0x82BF8AE8)?;
        abi.r8 = SCRIPT_NAMES;
        abi.r3 = owner;
        abi.r4 = SCRIPT_NAMES - 27464;
        self.call(abi, Service::RunLuaText, 0x82BF8AF8)?;

        abi.r3 = 428;
        self.call(abi, Service::AllocateStorage, 0x82BF8B00)?;
        abi.compare(abi.r3, 0);
        if abi.r3 as u32 != 0 {
            abi.r11 = LUA_FIELDS;
            abi.r4 = self.get(owner, LUA_STATE);
            abi.r10 = LUA_FIELDS;
            abi.r6 = LUA_FIELDS - 30080;
            abi.r5 = LUA_FIELDS - 30192;
            self.call(abi, Service::InitializeScriptOwner, 0x82BF8B20)?;
        } else {
            abi.r3 = abi.r30;
        }
        self.set(owner, REGISTRY, abi.r3);
        abi.r3 = 44;
        self.call(abi, Service::AllocateStorage, 0x82BF8B34)?;
        abi.compare(abi.r3, 0);
        if abi.r3 as u32 != 0 {
            self.call(abi, Service::CreateInterfaceHolder, 0x82BF8B40)?;
        } else {
            abi.r3 = abi.r30;
        }
        self.set(owner, HOLDER, abi.r3);
        abi.r11 = self.get(abi.r3, 0);
        abi.r10 = self.get(abi.r11, 4);
        self.invoke_vtable(abi, abi.r10, 0x82BF8B5C)?;
        abi.r3 = self.get(owner, HOLDER);
        self.call(abi, Service::OpenScriptService, 0x82BF8B64)?;

        const DESCRIPTORS: u64 = -2094202880_i64 as u64;
        abi.r30 = DESCRIPTORS;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r9 = DESCRIPTORS + 24504;
        abi.r4 = self.get(DESCRIPTORS, 24500);
        self.call(abi, Service::PushLuaBinding, 0x82BF8B78)?;
        self.publish_lua_pair(abi, owner, 0x82BF8B88, 0x82BF8B98)?;

        abi.r8 = SCRIPT_NAMES;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r4 = SCRIPT_NAMES - 27472;
        self.call(abi, Service::PushLuaBinding, 0x82BF8BA8)?;
        abi.r7 = LUA_LOCATION_DATA;
        abi.r29 = LUA_LOCATION_DATA + 9200;
        self.bind_lua_key(abi, owner, 0x82BF8BC0, 0x82BF8BCC, 0x82BF8BD8)?;

        abi.r4 = self.get(DESCRIPTORS, 24504);
        abi.r3 = self.get(owner, LUA_STATE);
        self.call(abi, Service::PushLuaBinding, 0x82BF8BE4)?;
        self.publish_lua_pair(abi, owner, 0x82BF8BF4, 0x82BF8C04)?;

        abi.r6 = SCRIPT_NAMES;
        abi.r3 = self.get(owner, LUA_STATE);
        abi.r4 = SCRIPT_NAMES - 27476;
        self.call(abi, Service::PushLuaBinding, 0x82BF8C14)?;
        self.bind_lua_key(abi, owner, 0x82BF8C24, 0x82BF8C30, 0x82BF8C3C)?;

        abi.r5 = STATE_PAGE;
        abi.r3 = owner;
        self.set(STATE_PAGE, COMMAND_STATE, owner);
        Some(())
    }

    unsafe fn source_frame(&self, abi: &mut VectorAbi, lua: u64) -> Option<Option<u64>> {
        self.call(abi, Service::ScriptStackTop, 0x82BF9504)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 == 0 {
            return Some(None);
        }
        abi.r4 = 1;
        abi.r3 = lua;
        self.call(abi, Service::ScriptValueType, 0x82BF9518)?;
        abi.compare_signed(abi.r3, 0);
        if abi.r3 as u32 == 0 {
            return Some(Some(lua));
        }
        abi.r4 = 1;
        abi.r3 = lua;
        self.call(abi, Service::ScriptValueType, 0x82BF9534)?;
        abi.compare_signed(abi.r3, 8);
        if abi.r3 as u32 != 8 {
            return Some(None);
        }
        abi.r4 = 1;
        abi.r3 = lua;
        self.call(abi, Service::ReadLuaThread, 0x82BF9548)?;
        Some(Some(abi.r3))
    }

    unsafe fn find_available_frame(
        &self,
        abi: &mut VectorAbi,
        thread: u64,
        mut depth: u64,
    ) -> Option<bool> {
        let mut resume = 0x82BF9574;
        loop {
            abi.r31 = depth;
            abi.r5 = self.stack + FRAME;
            abi.r4 = depth;
            abi.r3 = thread;
            self.call(abi, Service::ReadLuaFrame, resume)?;
            abi.compare_signed(abi.r3, 0);
            let found = abi.r3 as u32 != 0;
            abi.compare_signed(depth, 0);
            if found || depth as i32 <= 0 {
                return Some(depth as i32 >= 0);
            }
            depth = depth.wrapping_sub(1);
            resume = 0x82BF9598;
        }
    }

    unsafe fn frame_name(&self, abi: &mut VectorAbi, lua: u64) -> Option<u64> {
        abi.r3 = lua;
        self.call(abi, Service::ScriptStackTop, 0x82BF95C4)?;
        abi.compare_signed(abi.r3, 3);
        if abi.r3 as i32 >= 3 {
            abi.r4 = 3;
            abi.r3 = lua;
            self.call(abi, Service::ScriptIsString, 0x82BF95D8)?;
            abi.compare_signed(abi.r3, 0);
            if abi.r3 as u32 != 0 {
                abi.r5 = 0;
                abi.r4 = 3;
                abi.r3 = lua;
                self.call(abi, Service::ReadLuaStackField, 0x82BF95F0)?;
                return Some(abi.r3);
            }
        }
        abi.r11 = SCRIPT_NAMES;
        Some(UNNAMED_LOCATION)
    }

    pub(super) unsafe fn request_script_frame(&self, abi: &mut VectorAbi) -> Option<()> {
        let lua = abi.r3;
        abi.r28 = STATE_PAGE;
        abi.r30 = lua;
        abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            self.request_current_frame(abi, lua)?;
        }
        abi.r3 = 0;
        Some(())
    }

    unsafe fn request_current_frame(&self, abi: &mut VectorAbi, lua: u64) -> Option<()> {
        let Some(thread) = self.source_frame(abi, lua)? else {
            return Some(());
        };
        abi.r29 = thread;
        abi.r4 = 2;
        abi.r3 = lua;
        self.call(abi, Service::ReadLuaNumber, 0x82BF9558)?;
        self.call(abi, Service::DisableFloatFlush, 0)?;
        let argument = f64::from_bits(abi.f1);
        abi.f0 = if argument.is_nan() {
            0x8000_0000
        } else {
            i64::from(argument as i32) as u64
        };
        self.storage.store_wide(self.stack as u32, 80, abi.f0);
        let depth = self.get(self.stack, 84);
        if !self.find_available_frame(abi, thread, depth)? {
            return Some(());
        }

        abi.r11 = SCRIPT_NAMES;
        abi.r5 = self.stack + FRAME;
        abi.r4 = SCRIPT_NAMES - 27488;
        abi.r3 = thread;
        self.call(abi, Service::PrepareEventDispatch, 0x82BF95BC)?;
        let label = self.frame_name(abi, lua)?;
        abi.r30 = label;
        abi.r3 = 8;
        let state = self.get(STATE_PAGE, CURRENT_STATE);
        abi.r31 = state;
        self.call(abi, Service::AllocateStorage, 0x82BF960C)?;
        abi.compare(abi.r3, 0);
        abi.r4 = if abi.r3 as u32 != 0 {
            abi.r11 = self.get(state, 4);
            self.initialize_default_attachment(abi, abi.r11);
            abi.r3
        } else {
            0
        };
        abi.r3 = state;
        self.call(abi, Service::AttachResource, 0x82BF963C)?;
        abi.r11 = self.get(STATE_PAGE, CURRENT_STATE);
        abi.r5 = label;
        abi.r4 = self.stack + FRAME;
        abi.r3 = thread;
        abi.r11 = self.get(abi.r11, 20);
        self.invoke_vtable(abi, abi.r11, 0x82BF9658)
    }
}
