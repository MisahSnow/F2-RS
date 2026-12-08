//! Validation and symbol lookup for Gameface script prototypes.

use core::cmp::Ordering;

use crate::ui_records::RecordStorage;

const OPCODE_MODES: u32 = 0x8209_00dc;
const VALIDATION_JUMP_TABLE: u32 = 0x82bc_901c;
const REGISTER_CONDITION_UNCHANGED: i8 = 2;

#[repr(C)]
pub struct PrototypeValidation {
    r0: u64,
    r3: u64,
    r6: u64,
    r7: u64,
    r8: u64,
    r9: u64,
    r10: u64,
    r11: u64,
    ctr: u64,
    cr0: i8,
    cr6: i8,
    carry: u8,
}

fn condition(order: Ordering) -> i8 {
    match order {
        Ordering::Less => -1,
        Ordering::Equal => 0,
        Ordering::Greater => 1,
    }
}

impl PrototypeValidation {
    fn compare(&mut self, left: u64, right: u64) -> Ordering {
        let order = (left as i32).cmp(&(right as i32));
        self.cr6 = condition(order);
        order
    }

    fn compare_unsigned(&mut self, left: u64, right: u64) -> Ordering {
        let order = (left as u32).cmp(&(right as u32));
        self.cr6 = condition(order);
        order
    }

    fn add_recorded(&mut self, value: u64, addend: i32) -> Ordering {
        self.carry = u8::from((value as u32).overflowing_add(addend as u32).1);
        self.r11 = value.wrapping_add_signed(i64::from(addend));
        let order = (self.r11 as i32).cmp(&0);
        self.cr0 = condition(order);
        order
    }
}

struct Prototype<'a> {
    storage: RecordStorage,
    registers: &'a mut PrototypeValidation,
    address: u32,
    code: u32,
    length: u64,
    stack_size: u64,
    parameters: u64,
    pc: u64,
    stop: u64,
    queried_register: u64,
    assignment: u64,
}

impl Prototype<'_> {
    unsafe fn check_register_operand(&mut self, mode: u64, value: u64) -> bool {
        let r = &mut *self.registers;
        if r.compare(mode, 0).is_eq() {
            return r.compare(value, 0).is_eq();
        }
        if !r.compare(mode, 2).is_eq() {
            if !r.compare(mode, 3).is_eq() {
                return true;
            }
            r.r11 = value & 0x100;
            if !r.compare(r.r11, 0).is_eq() {
                r.r11 = u64::from(self.storage.word(self.address, 40));
                r.r9 = (value | (value << 32)) & !0x100;
                return r.compare(r.r9, r.r11).is_lt();
            }
        }
        r.compare(value, self.stack_size).is_lt()
    }

    unsafe fn check_operands(&mut self) -> bool {
        let r = &mut *self.registers;
        r.r9 = r.r8 & 3;
        let form = r.r9;
        match r.compare_unsigned(form, 1) {
            Ordering::Less => {
                r.r9 = (r.r8 >> 4) & 3;
                r.r10 = (r.r11 >> 23) & 0x1ff;
                r.r7 = (r.r11 >> 14) & 0x1ff;
                let left_mode = r.r9;
                let left = r.r10;
                if !self.check_register_operand(left_mode, left) {
                    return false;
                }
                let r = &mut *self.registers;
                r.r11 = (r.r8 >> 2) & 3;
                let right_mode = r.r11;
                let right = r.r7;
                self.check_register_operand(right_mode, right)
            }
            Ordering::Equal => {
                r.r9 = r.r8 & 0x30;
                r.r10 = r.r11 >> 14;
                if r.compare_unsigned(r.r9, 0x30).is_eq() {
                    r.r11 = u64::from(self.storage.word(self.address, 40));
                    return r.compare(r.r10, r.r11).is_lt();
                }
                true
            }
            Ordering::Greater => {
                if !r.compare_unsigned(form, 3).is_lt() {
                    return true;
                }
                r.r11 >>= 14;
                r.r9 = r.r8 & 0x30;
                r.r10 = r.r11.wrapping_sub(0x1ffff);
                if !r.compare_unsigned(r.r9, 0x20).is_eq() {
                    return true;
                }
                r.r11 = r.r10.wrapping_add(self.pc);
                if r.add_recorded(r.r11, 1).is_lt() || !r.compare(r.r11, self.length).is_lt() {
                    return false;
                }
                if r.compare(r.r11, 0).is_gt() {
                    r.r11 = ((r.r11 as u32).wrapping_mul(4) as u64) + u64::from(self.code);
                    r.r11 = u64::from(self.storage.word(r.r11 as u32, u32::MAX - 3));
                    r.r9 = r.r11 & 0x3f;
                    if r.compare(r.r9, 34).is_eq() {
                        r.r11 &= 0x7fc000;
                        return !r.compare_unsigned(r.r11, 0).is_eq();
                    }
                }
                true
            }
        }
    }

    unsafe fn check_instruction(&mut self, location: u32, target: u64) -> bool {
        let r = &mut *self.registers;
        r.r11 = r.r8 & 0x40;
        if !r.compare_unsigned(r.r11, 0).is_eq() && r.compare(target, self.queried_register).is_eq()
        {
            self.assignment = self.pc;
        }
        r.r11 = r.r8 & 0x80;
        if !r.compare_unsigned(r.r11, 0).is_eq() {
            r.r11 = self.pc.wrapping_add(2);
            if !r.compare(r.r11, self.length).is_lt() {
                return false;
            }
            r.r11 = u64::from(self.storage.word(location, 4));
            r.r9 = r.r11 & 0x3f;
            if !r.compare(r.r9, 22).is_eq() {
                return false;
            }
        }
        let opcode = r.r6;
        r.r11 = opcode.wrapping_sub(2);
        if r.compare_unsigned(r.r11, 35).is_gt() {
            return true;
        }
        r.r0 = u64::from(self.storage.word(VALIDATION_JUMP_TABLE, (r.r11 as u32) * 4));
        r.ctr = r.r0;

        match opcode {
            2 => {
                if !r.compare(r.r7, 0).is_eq() {
                    r.r11 = self.pc.wrapping_add(2);
                    return r.compare(r.r11, self.length).is_lt();
                }
            }
            3 => {
                if !r.compare(target, self.queried_register).is_gt()
                    && !r.compare(self.queried_register, r.r10).is_gt()
                {
                    self.assignment = self.pc;
                }
            }
            4 | 8 => return r.compare(r.r10, self.parameters).is_lt(),
            5 | 7 => {
                r.r9 = u64::from(self.storage.word(self.address, 8));
                r.r11 = u64::from((r.r10 as u32).wrapping_mul(8)) + r.r9;
                r.r10 = u64::from(self.storage.word(r.r11 as u32, 4));
                return r.compare(r.r10, 4).is_eq();
            }
            11 => {
                r.r11 = target + 1;
                if !r.compare(r.r11, self.stack_size).is_lt() {
                    return false;
                }
                if r.compare(self.queried_register, r.r11).is_eq() {
                    self.assignment = self.pc;
                }
            }
            21 => return r.compare(r.r10, r.r7).is_lt(),
            31 | 32 => {
                r.r11 = target + 3;
                if !r.compare(r.r11, self.stack_size).is_lt() {
                    return false;
                }
                self.follow_forward_jump();
            }
            22 => self.follow_forward_jump(),
            28 | 29 => return self.check_call(location, target),
            30 => {
                if r.add_recorded(r.r10, -1).is_gt() {
                    r.r11 = r.r11.wrapping_add(target).wrapping_sub(1);
                    return r.compare(r.r11, self.stack_size).is_lt();
                }
            }
            33 => {
                if r.compare(r.r7, 1).is_lt() {
                    return false;
                }
                r.r11 = r.r7.wrapping_add(target).wrapping_add(2);
                if !r.compare(r.r11, self.stack_size).is_lt() {
                    return false;
                }
                r.r11 = target + 2;
                if !r.compare(self.queried_register, r.r11).is_lt() {
                    self.assignment = self.pc;
                }
            }
            34 => {
                if r.compare(r.r10, 0).is_gt() {
                    r.r11 = r.r10.wrapping_add(target);
                    if !r.compare(r.r11, self.stack_size).is_lt() {
                        return false;
                    }
                }
                if r.compare(r.r7, 0).is_eq() {
                    self.pc = self.pc.wrapping_add(1);
                }
            }
            36 => return self.check_closure(location),
            37 => return self.check_vararg(location, target),
            _ => {}
        }
        true
    }

    fn follow_forward_jump(&mut self) {
        let r = &mut *self.registers;
        r.r10 = r.r10.wrapping_add(self.pc);
        let find_one_register = !r.compare(self.queried_register, 255).is_eq();
        r.r11 = r.r10.wrapping_add(1);
        if find_one_register
            && r.compare(self.pc, r.r11).is_lt()
            && !r.compare(r.r11, self.stop).is_gt()
        {
            self.pc = r.r10;
        }
    }

    unsafe fn check_call(&mut self, location: u32, target: u64) -> bool {
        let r = &mut *self.registers;
        if !r.compare(r.r10, 0).is_eq() {
            r.r11 = r.r10.wrapping_add(target).wrapping_sub(1);
            if !r.compare(r.r11, self.stack_size).is_lt() {
                return false;
            }
        }
        r.r11 = r.r7.wrapping_sub(1);
        if r.compare(r.r11, u64::MAX).is_eq() {
            r.r10 = u64::from(self.storage.word(location, 4));
            r.r11 = r.r10 & 0x3f;
            if r.compare(r.r11, 28).is_lt() {
                return false;
            }
            if r.compare(r.r11, 30).is_gt() && !r.compare(r.r11, 34).is_eq() {
                return false;
            }
            r.r11 = r.r10 & 0xff80_0000;
            if !r.compare_unsigned(r.r11, 0).is_eq() {
                return false;
            }
        } else if !r.compare(r.r11, 0).is_eq() {
            r.r11 = r.r11.wrapping_add(target).wrapping_sub(1);
            if !r.compare(r.r11, self.stack_size).is_lt() {
                return false;
            }
        }
        if !r.compare(self.queried_register, target).is_lt() {
            self.assignment = self.pc;
        }
        true
    }

    unsafe fn check_closure(&mut self, location: u32) -> bool {
        let r = &mut *self.registers;
        r.r11 = u64::from(self.storage.word(self.address, 52));
        if !r.compare(r.r10, r.r11).is_lt() {
            return false;
        }
        r.r11 = u64::from(self.storage.word(self.address, 16));
        r.r10 = u64::from((r.r10 as u32).wrapping_mul(4));
        r.r9 = u64::from(self.storage.word(r.r11 as u32, r.r10 as u32));
        r.r9 = u64::from(self.storage.byte(r.r9 as u32, 72));
        r.r7 = r.r9.wrapping_add(self.pc);
        if !r.compare(r.r7, self.length).is_lt() {
            return false;
        }
        r.r10 = 1;
        if !r.compare(r.r9, 1).is_lt() {
            r.r11 = u64::from(location) + 4;
            loop {
                r.r8 = u64::from(self.storage.word(r.r11 as u32, 0)) & 0x3f;
                if !r.compare(r.r8, 4).is_eq() && !r.compare(r.r8, 0).is_eq() {
                    return false;
                }
                r.r10 += 1;
                r.r11 += 4;
                if r.compare(r.r10, r.r9).is_gt() {
                    break;
                }
            }
        }
        if !r.compare(self.queried_register, 255).is_eq() {
            self.pc = r.r7;
        }
        true
    }

    unsafe fn check_vararg(&mut self, location: u32, target: u64) -> bool {
        let r = &mut *self.registers;
        r.r11 = u64::from(self.storage.byte(self.address, 74));
        r.r9 = r.r11 & 2;
        if r.compare_unsigned(r.r9, 0).is_eq() {
            return false;
        }
        r.r11 &= 4;
        if !r.compare_unsigned(r.r11, 0).is_eq() {
            return false;
        }
        r.r9 = r.r10.wrapping_sub(1);
        if r.compare(r.r9, u64::MAX).is_eq() {
            r.r10 = u64::from(self.storage.word(location, 4));
            r.r11 = r.r10 & 0x3f;
            if r.compare(r.r11, 28).is_lt() {
                return false;
            }
            if r.compare(r.r11, 30).is_gt() && !r.compare(r.r11, 34).is_eq() {
                return false;
            }
            r.r11 = r.r10 & 0xff80_0000;
            if !r.compare_unsigned(r.r11, 0).is_eq() {
                return false;
            }
        }
        r.r11 = r.r9.wrapping_add(target).wrapping_sub(1);
        r.compare(r.r11, self.stack_size).is_lt()
    }

    unsafe fn validate(&mut self) -> u64 {
        let r = &mut *self.registers;
        if r.compare_unsigned(self.stack_size, 250).is_gt() {
            return 0;
        }
        self.parameters = u64::from(self.storage.byte(self.address, 72));
        r.r11 = u64::from(self.storage.word(self.address, 36));
        if r.compare(r.r11, self.parameters).is_gt() {
            return 0;
        }
        r.r11 = u64::from(self.storage.word(self.address, 48));
        if !r.compare(r.r11, self.length).is_eq() && !r.compare(r.r11, 0).is_eq() {
            return 0;
        }
        self.code = self.storage.word(self.address, 12);
        r.r11 = u64::from((self.length as u32).wrapping_mul(4)) + u64::from(self.code);
        r.r10 = u64::from(self.storage.word(r.r11 as u32, u32::MAX - 3));
        r.r9 = r.r10 & 0x3f;
        if !r.compare(r.r9, 30).is_eq() {
            return 0;
        }
        if r.compare(self.stop, 0).is_gt() {
            loop {
                let r = &mut *self.registers;
                r.r11 = u64::from((self.pc as u32).wrapping_mul(4));
                r.r10 = 0;
                let location = self.code.wrapping_add(r.r11 as u32);
                r.r7 = 0;
                r.r11 = u64::from(self.storage.word(location, 0));
                r.r6 = r.r11 & 0x3f;
                let target = (r.r11 >> 6) & 0xff;
                if !r.compare(r.r6, 38).is_lt() || !r.compare(target, self.stack_size).is_lt() {
                    return 0;
                }
                r.r8 = u64::from(self.storage.byte(OPCODE_MODES, r.r6 as u32));
                if !self.check_operands() || !self.check_instruction(location, target) {
                    return 0;
                }
                self.pc = self.pc.wrapping_add(1);
                if !self.registers.compare(self.pc, self.stop).is_lt() {
                    break;
                }
            }
        }
        self.registers.r11 = u64::from((self.assignment as u32).wrapping_mul(4));
        u64::from(self.storage.word(self.code, self.registers.r11 as u32))
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_validate_script_prototype(
    base: *mut u8,
    stop: u64,
    queried_register: u64,
    registers: *mut PrototypeValidation,
) {
    let registers = &mut *registers;
    registers.cr0 = REGISTER_CONDITION_UNCHANGED;
    registers.carry = 2;
    let storage = RecordStorage(base);
    let address = registers.r3 as u32;
    let length = u64::from(storage.word(address, 44));
    let stack_size = u64::from(storage.byte(address, 75));
    let mut prototype = Prototype {
        storage,
        registers,
        address,
        code: 0,
        length,
        stack_size,
        parameters: 0,
        pc: 0,
        stop,
        queried_register,
        assignment: length.wrapping_sub(1),
    };
    prototype.registers.r3 = prototype.validate();
}

#[repr(C)]
pub struct ScriptNameInstruction {
    opcode: u32,
    destination: u32,
    source: u32,
    key: u32,
    constant_offset: u32,
    wide_constant_offset: u32,
}

#[no_mangle]
pub extern "C" fn fable2_ui_decode_script_name_instruction(
    instruction: u32,
) -> ScriptNameInstruction {
    let key = (instruction >> 14) & 0x1ff;
    ScriptNameInstruction {
        opcode: instruction & 0x3f,
        destination: (instruction >> 6) & 0xff,
        source: instruction >> 23,
        key,
        constant_offset: (key & 0xff) * 8,
        wide_constant_offset: (instruction >> 14) * 8,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_script_name_hint(base: *mut u8, output: u32, string: u32) {
    RecordStorage(base).store(output, 0, string);
}

#[repr(u8)]
pub enum ScriptDebugOption {
    LeaveStack,
    Source,
    CurrentLine,
    Upvalues,
    CallingName,
    Invalid,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_debug_option(option: u8) -> ScriptDebugOption {
    match option {
        b'L' | b'f' => ScriptDebugOption::LeaveStack,
        b'S' => ScriptDebugOption::Source,
        b'l' => ScriptDebugOption::CurrentLine,
        b'u' => ScriptDebugOption::Upvalues,
        b'n' => ScriptDebugOption::CallingName,
        _ => ScriptDebugOption::Invalid,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_initialize_script_debug_info(
    base: *mut u8,
    output: u32,
    empty: u32,
    kind: u32,
    source: u32,
) {
    let storage = RecordStorage(base);
    storage.store(output, 20, u32::MAX);
    storage.store(output, 8, empty);
    storage.store(output, 4, empty);
    storage.store(output, 12, kind);
    storage.store(output, 28, u32::MAX);
    storage.store(output, 32, u32::MAX);
    storage.store(output, 16, source);
}

#[repr(C)]
pub struct ScriptSourceInfo {
    source: u64,
    prototype: u32,
    first_line: u32,
    last_line: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_script_source_info(
    base: *mut u8,
    closure: u32,
    output: u32,
) -> ScriptSourceInfo {
    let storage = RecordStorage(base);
    let prototype = storage.word(closure, 16);
    let source = u64::from(storage.word(prototype, 32)) + 16;
    storage.store(output, 16, source as u32);
    let first_line = storage.word(prototype, 60);
    storage.store(output, 28, first_line);
    let last_line = storage.word(prototype, 64);
    storage.store(output, 32, last_line);
    ScriptSourceInfo {
        source,
        prototype,
        first_line,
        last_line,
    }
}

#[repr(C)]
pub struct DebugStackClosure {
    top: u64,
    closure: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_pop_script_debug_closure(
    base: *mut u8,
    state: u32,
) -> DebugStackClosure {
    let storage = RecordStorage(base);
    let top = u64::from(storage.word(state, 8)).wrapping_sub(8);
    let closure = storage.word(top as u32, 0);
    storage.store(state, 8, top as u32);
    DebugStackClosure { top, closure }
}

#[repr(C)]
pub struct DebugFrameClosure {
    address: u64,
    doubled: u32,
    displacement: u32,
    function_slot: u32,
    closure: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_script_debug_closure(
    base: *mut u8,
    state: u32,
    index: u32,
) -> DebugFrameClosure {
    let storage = RecordStorage(base);
    let doubled = index.wrapping_mul(2);
    let displacement = index.wrapping_add(doubled).wrapping_mul(8);
    let address = u64::from(storage.word(state, 40)) + u64::from(displacement);
    let function_slot = storage.word(address as u32, 4);
    let closure = storage.word(function_slot, 0);
    DebugFrameClosure {
        address,
        doubled,
        displacement,
        function_slot,
        closure,
    }
}

#[repr(u8)]
pub enum ScriptFormatAction {
    String,
    Character,
    Integer,
    Number,
    Pointer,
    Percent,
    Literal,
}

#[no_mangle]
pub extern "C" fn fable2_ui_script_format_action(character: u8) -> ScriptFormatAction {
    match character {
        b's' => ScriptFormatAction::String,
        b'c' => ScriptFormatAction::Character,
        b'd' => ScriptFormatAction::Integer,
        b'f' => ScriptFormatAction::Number,
        b'p' => ScriptFormatAction::Pointer,
        b'%' => ScriptFormatAction::Percent,
        _ => ScriptFormatAction::Literal,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_write_script_format_character(
    base: *mut u8,
    destination: u32,
    argument: u32,
) -> u32 {
    let storage = RecordStorage(base);
    storage.field(destination, 1).write_volatile(0);
    let argument = storage.word(argument, 4);
    storage.field(destination, 0).write_volatile(argument as u8);
    argument
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_script_format_argument(
    base: *mut u8,
    cursor: u64,
    full_slot: bool,
) -> u64 {
    let storage = RecordStorage(base);
    if full_slot {
        storage.wide(cursor as u32, 0)
    } else {
        u64::from(storage.word(cursor as u32, 4))
    }
}

#[repr(C)]
pub struct ScriptFormatResult {
    top: u32,
    consumed: u32,
    cursor: u64,
    payload: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_finish_script_format(
    base: *mut u8,
    state: u32,
    fragments: u32,
) -> ScriptFormatResult {
    let storage = RecordStorage(base);
    let top = storage.word(state, 8);
    let consumed = fragments.wrapping_mul(8);
    let cursor = u64::from(top).wrapping_sub(u64::from(consumed));
    storage.store(state, 8, cursor as u32);
    let payload = storage.word(cursor as u32, u32::MAX - 7);
    ScriptFormatResult {
        top,
        consumed,
        cursor,
        payload,
    }
}

#[repr(C)]
pub struct ScriptErrorStack {
    top: u32,
    previous: u32,
    previous_tag: u32,
    handler: u32,
    handler_tag: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_prepare_script_error_handler(
    base: *mut u8,
    state: u32,
    handler: u32,
) -> ScriptErrorStack {
    let storage = RecordStorage(base);
    let mut top = storage.word(state, 8);
    let previous = storage.word(top, u32::MAX - 7);
    storage.store(top, 0, previous);
    let previous_tag = storage.word(top, u32::MAX - 3);
    storage.store(top, 4, previous_tag);
    top = storage.word(state, 8);
    let handler_value = storage.word(handler, 0);
    storage.store(top, u32::MAX - 7, handler_value);
    let handler_tag = storage.word(handler, 4);
    storage.store(top, u32::MAX - 3, handler_tag);
    ScriptErrorStack {
        top,
        previous,
        previous_tag,
        handler: handler_value,
        handler_tag,
    }
}

#[repr(C)]
pub struct ScriptTypedSlot {
    frame: u32,
    tag_offset: u32,
    type_name: u32,
    end: u32,
    cursor: u64,
    comparison: i8,
    matched: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_find_script_typed_slot(
    base: *mut u8,
    state: u32,
    slot: u32,
) -> ScriptTypedSlot {
    let storage = RecordStorage(base);
    let frame = storage.word(state, 20);
    let tag = storage.word(slot, 4);
    let tag_offset = tag.wrapping_mul(4);
    let type_name = storage.word(0x8209_06d0, tag_offset);
    let end = storage.word(frame, 8);
    let mut cursor = u64::from(storage.word(frame, 0));
    let mut match_slot = false;
    let mut comparison = (cursor as u32).cmp(&end);
    while comparison.is_lt() {
        if cursor as u32 == slot {
            match_slot = true;
            comparison = Ordering::Equal;
            break;
        }
        cursor += 8;
        comparison = (cursor as u32).cmp(&end);
    }
    ScriptTypedSlot {
        frame,
        tag_offset,
        type_name,
        end,
        cursor,
        comparison: condition(comparison),
        matched: match_slot,
    }
}

#[repr(C)]
pub struct ScriptTypePair {
    left_tag: u32,
    left_offset: u32,
    left: u32,
    right: u32,
    left_class: u8,
    right_class: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_type_pair(
    base: *mut u8,
    left: u32,
    right: u32,
) -> ScriptTypePair {
    let storage = RecordStorage(base);
    let right_tag = storage.word(right, 4);
    let left_tag = storage.word(left, 4);
    let left_offset = left_tag.wrapping_mul(4);
    let left = storage.word(0x8209_06d0, left_offset);
    let right = storage.word(0x8209_06d0, right_tag.wrapping_mul(4));
    ScriptTypePair {
        left_tag,
        left_offset,
        left,
        right,
        left_class: storage.byte(left, 2),
        right_class: storage.byte(right, 2),
    }
}

#[repr(C)]
pub struct DebugWriterMetadata {
    value: u32,
    stripped: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_prototype_debug_metadata(
    base: *mut u8,
    prototype: u32,
    writer: u32,
    field: u32,
) -> DebugWriterMetadata {
    let storage = RecordStorage(base);
    let stripped = storage.word(writer, 12);
    let value = if stripped == 0 {
        storage.word(prototype, field)
    } else {
        0
    };
    DebugWriterMetadata { value, stripped }
}

#[repr(C)]
pub struct DebugWriterElement {
    array: u32,
    location: u64,
    value: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_read_prototype_debug_element(
    base: *mut u8,
    prototype: u32,
    array_field: u32,
    offset: u64,
    field: u32,
) -> DebugWriterElement {
    let storage = RecordStorage(base);
    let array = storage.word(prototype, array_field);
    let location = u64::from(array).wrapping_add(offset);
    let value = storage.word(location as u32, field);
    DebugWriterElement {
        array,
        location,
        value,
    }
}
