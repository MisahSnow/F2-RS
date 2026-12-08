//! Gameface Lua pattern matching over the original subject and capture records.

use std::ffi::c_void;

use crate::ui_patterns::fable2_ui_pattern_class_flags;
use crate::ui_records::RecordStorage;

const ERROR_BASE: u64 = -2112946176_i64 as u64;
const JUMP_BASE: u64 = -2101542912_i64 as u64;
const UNFINISHED: u32 = u32::MAX;

// Keep the live guest registers at the boundary so recursive and script-error
// calls can still use the original ABI. The pattern cursors live in saved registers.
#[repr(C)]
pub struct MatchRegisters {
    r0: u64,
    r3: u64,
    r4: u64,
    r5: u64,
    r6: u64,
    r7: u64,
    r8: u64,
    r9: u64,
    r10: u64,
    r11: u64,
    r12: u64,
    frontier_error: u64,
    balance_error: u64,
    captures: u64,
    atom_end: u64,
    pattern: u64,
    auxiliary: u64,
    subject: u64,
    ctr: u64,
    cr0: [u8; 4],
    cr6: [u8; 4],
    carry: u8,
    overflow: u8,
}

#[repr(u32)]
pub(crate) enum Service {
    Locale,
    CaptureReference,
    ParseAtom,
    SetMembership,
    ClassMembership,
    OpenCapture,
    RepeatGreedy,
    Recurse,
    Error,
}

enum Escape {
    Ordinary,
    Consumed,
    Failed,
}

struct GuestError;
type MatchResult<T> = Result<T, GuestError>;
type CallGuest = unsafe extern "C" fn(*mut c_void, &mut MatchRegisters, Service, u32) -> bool;

struct Matcher<'a> {
    memory: RecordStorage,
    registers: &'a mut MatchRegisters,
    bridge: *mut c_void,
    call_guest: CallGuest,
}

fn compare<T: Ord>(left: T, right: T, overflow: u8) -> [u8; 4] {
    [
        u8::from(left < right),
        u8::from(left > right),
        u8::from(left == right),
        overflow,
    ]
}

impl Matcher<'_> {
    fn unsigned(&mut self, left: u64, right: u64) {
        self.registers.cr6 = compare(left as u32, right as u32, self.registers.overflow);
    }

    fn signed(&mut self, left: u64, right: i32) {
        self.registers.cr6 = compare(left as i32, right, self.registers.overflow);
    }

    fn byte(&self, address: u64, offset: u32) -> u64 {
        u64::from(unsafe { self.memory.byte(address as u32, offset) })
    }

    fn read_signed_byte(&self, address: u64, offset: u32) -> u64 {
        self.byte(address, offset) as i8 as i64 as u64
    }

    fn word(&self, address: u64, offset: u32) -> u64 {
        u64::from(unsafe { self.memory.word(address as u32, offset) })
    }

    fn capture_word(&self, offset: u32) -> u64 {
        self.word(self.registers.captures, offset)
    }

    fn record_jump(&mut self, index: u64, maximum: u32, offset: u64) {
        self.unsigned(index, u64::from(maximum));
        if index as u32 <= maximum {
            let table = JUMP_BASE.wrapping_add(offset);
            let branch = self.word(table, (index as u32) << 2);
            self.registers.r12 = table;
            self.registers.r0 = branch;
            self.registers.ctr = branch;
        }
    }

    fn call(&mut self, service: Service, resume: u32) -> MatchResult<()> {
        // The bridge retains any guest exception and raises it after the Rust
        // matcher has returned through the C ABI.
        if unsafe { (self.call_guest)(self.bridge, self.registers, service, resume) } {
            Ok(())
        } else {
            Err(GuestError)
        }
    }

    fn fail(&mut self) {
        self.registers.r3 = 0;
    }

    fn error(&mut self, message: u64, resume: u32) -> MatchResult<()> {
        self.registers.r3 = self.capture_word(8);
        self.registers.r4 = message;
        self.call(Service::Error, resume)
    }

    fn recurse(&mut self, source: u64, pattern: u64, resume: u32) -> MatchResult<bool> {
        self.registers.r3 = self.registers.captures;
        self.registers.r4 = source;
        self.registers.r5 = pattern;
        self.call(Service::Recurse, resume)?;
        self.unsigned(self.registers.r3, 0);
        Ok(self.registers.r3 as u32 != 0)
    }

    fn parse_atom(&mut self, resume: u32) -> MatchResult<()> {
        self.registers.r3 = self.registers.captures;
        self.registers.r4 = self.registers.pattern;
        self.call(Service::ParseAtom, resume)?;
        self.registers.atom_end = self.registers.r3;
        Ok(())
    }

    fn bracket_matches(&mut self, byte: u64, last: u64, resume: u32) -> MatchResult<bool> {
        self.registers.r3 = byte;
        self.registers.r4 = self.registers.pattern;
        self.registers.r5 = last;
        self.call(Service::SetMembership, resume)?;
        self.signed(self.registers.r3, 0);
        Ok(self.registers.r3 as i32 != 0)
    }

    fn frontier(&mut self) -> MatchResult<bool> {
        self.registers.pattern = self.registers.pattern.wrapping_add(2);
        let opening = self.byte(self.registers.pattern, 0);
        self.registers.r11 = opening;
        self.unsigned(opening, u64::from(b'['));
        if opening != u64::from(b'[') {
            self.error(self.registers.frontier_error, 0x82bd3164)?;
        }
        self.parse_atom(0x82bd3170)?;
        let origin = self.capture_word(0);
        let cursor = self.registers.subject;
        self.unsigned(cursor, origin);
        let previous = if cursor as u32 == origin as u32 {
            0
        } else {
            self.read_signed_byte(cursor.wrapping_sub(1), 0)
        };
        self.registers.r11 = previous;
        let last = self.registers.atom_end.wrapping_sub(1);
        self.registers.auxiliary = last;
        Ok(!self.bracket_matches(previous & 255, last, 0x82bd31a4)?
            && self.bracket_matches(self.byte(cursor, 0), last, 0x82bd31bc)?)
    }

    fn balanced(&mut self) -> MatchResult<bool> {
        let pattern = self.registers.pattern;
        let opening = self.byte(pattern, 2);
        self.registers.r11 = opening;
        self.unsigned(opening, 0);
        if opening != 0 {
            let closing = self.byte(pattern, 3);
            self.registers.r11 = closing;
            self.unsigned(closing, 0);
        }
        if self.registers.r11 == 0 {
            self.error(self.registers.balance_error, 0x82bd31f0)?;
        }
        let opening = self.read_signed_byte(pattern, 2);
        let start = self.registers.subject;
        self.registers.r11 = opening & 255;
        self.registers.r10 = self.byte(start, 0);
        self.registers.r6 = opening;
        self.registers.r9 = self.read_signed_byte(start, 0);
        self.signed(self.registers.r9, opening as i32);
        if self.registers.r9 != opening {
            return Ok(false);
        }
        let closing = self.read_signed_byte(pattern, 3);
        let limit = self.capture_word(4);
        self.registers.r10 = closing & 255;
        self.registers.r7 = closing;
        self.registers.r9 = limit;
        self.registers.r8 = 1;
        let mut cursor = start.wrapping_add(1);
        let mut depth = 1_u64;
        self.registers.r11 = cursor;
        self.unsigned(cursor, limit);
        while (cursor as u32) < limit as u32 {
            let byte = self.read_signed_byte(cursor, 0);
            self.registers.r10 = byte;
            self.signed(byte, closing as i32);
            if byte == closing {
                self.registers.carry = u8::from(depth as u32 > 0);
                depth = depth.wrapping_sub(1);
                self.registers.r8 = depth;
                self.registers.cr0 = compare(depth as i32, 0, self.registers.overflow);
                if depth as u32 == 0 {
                    let end = cursor.wrapping_add(1);
                    self.registers.carry = u8::from(cursor as u32 == u32::MAX);
                    self.registers.cr0 = compare(end as i32, 0, self.registers.overflow);
                    self.registers.subject = end;
                    return Ok(end as u32 != 0);
                }
            } else {
                self.signed(byte, opening as i32);
                if byte == opening {
                    depth = depth.wrapping_add(1);
                    self.registers.r8 = depth;
                }
            }
            cursor = cursor.wrapping_add(1);
            self.registers.r11 = cursor;
            self.unsigned(cursor, limit);
        }
        Ok(false)
    }

    fn escaped(&mut self) -> MatchResult<Escape> {
        let code = self.byte(self.registers.pattern, 1);
        self.registers.r11 = code as i8 as i64 as u64;
        self.signed(self.registers.r11, i32::from(b'b'));
        if code == u64::from(b'b') {
            if self.balanced()? {
                self.registers.pattern = self.registers.pattern.wrapping_add(4);
                return Ok(Escape::Consumed);
            }
            return Ok(Escape::Failed);
        }
        self.signed(self.registers.r11, i32::from(b'f'));
        if code == u64::from(b'f') {
            if self.frontier()? {
                self.registers.pattern = self.registers.atom_end;
                return Ok(Escape::Consumed);
            }
            return Ok(Escape::Failed);
        }
        self.registers.auxiliary = code;
        self.call(Service::Locale, 0x82bd3110)?;
        self.registers.r11 = code << 1;
        self.registers.r10 = u64::from(unsafe {
            fable2_ui_pattern_class_flags(self.memory.0, self.registers.r3 as u32, code as u32)
        });
        self.registers.r9 = self.registers.r10 & 4;
        self.unsigned(self.registers.r9, 0);
        if self.registers.r9 == 0 {
            return Ok(Escape::Ordinary);
        }
        self.registers.r3 = self.registers.captures;
        self.registers.r4 = self.registers.subject;
        self.registers.r5 = code;
        self.call(Service::CaptureReference, 0x82bd3134)?;
        self.registers.subject = self.registers.r3;
        self.unsigned(self.registers.subject, 0);
        if self.registers.subject as u32 != 0 {
            self.registers.pattern = self.registers.pattern.wrapping_add(2);
            Ok(Escape::Consumed)
        } else {
            Ok(Escape::Failed)
        }
    }

    fn atom_matches(&mut self, retry: bool) -> MatchResult<bool> {
        let subject = self.registers.subject;
        let limit = self.capture_word(4);
        self.registers.r11 = limit;
        self.unsigned(subject, limit);
        if subject as u32 >= limit as u32 {
            return Ok(false);
        }
        let token = self.byte(self.registers.pattern, 0);
        let byte = self.byte(subject, 0);
        self.registers.r3 = byte;
        self.registers.r10 = token;
        self.registers.r11 = token as i8 as i64 as u64;
        self.signed(self.registers.r11, i32::from(b'%'));
        if token == u64::from(b'%') {
            self.registers.r4 = self.byte(self.registers.pattern, 1);
            self.call(
                Service::ClassMembership,
                if retry { 0x82bd3560 } else { 0x82bd32e8 },
            )?;
        } else {
            self.signed(self.registers.r11, i32::from(b'.'));
            if token == u64::from(b'.') {
                return Ok(true);
            }
            self.signed(self.registers.r11, i32::from(b'['));
            if token == u64::from(b'[') {
                let last = self.registers.atom_end.wrapping_sub(1);
                return self.bracket_matches(
                    byte,
                    last,
                    if retry { 0x82bd3554 } else { 0x82bd32dc },
                );
            }
            self.registers.r11 = token;
            self.registers.r10 = byte.wrapping_sub(token);
            self.registers.r9 = u64::from((self.registers.r10 as u32).leading_zeros());
            self.registers.r3 = u64::from(byte == token);
        }
        self.signed(self.registers.r3, 0);
        Ok(self.registers.r3 as i32 != 0)
    }

    fn open_capture(&mut self) -> MatchResult<()> {
        let next = self.registers.pattern.wrapping_add(1);
        let token = self.byte(next, 0);
        self.registers.r11 = token;
        self.unsigned(token, u64::from(b')'));
        let position = token == u64::from(b')');
        self.registers.r3 = self.registers.captures;
        self.registers.r4 = self.registers.subject;
        self.registers.r5 = next.wrapping_add(u64::from(position));
        self.registers.r6 = if position { u64::MAX - 1 } else { u64::MAX };
        self.call(
            Service::OpenCapture,
            if position { 0x82bd33e0 } else { 0x82bd33f0 },
        )
    }

    fn close_capture(&mut self) -> MatchResult<()> {
        let level = self.capture_word(12);
        let mut count = level;
        let mut index;
        loop {
            self.registers.carry = u8::from(count as u32 > 0);
            index = count.wrapping_sub(1);
            self.registers.r11 = index;
            self.registers.cr0 = compare(index as i32, 0, self.registers.overflow);
            if (index as i32) < 0 {
                self.registers.r11 = ERROR_BASE;
                self.error(ERROR_BASE.wrapping_add(9628), 0x82bd3438)?;
                index = self.registers.r3;
                break;
            }
            let length_address = self
                .registers
                .captures
                .wrapping_add(u64::from((index as u32) << 3))
                .wrapping_add(20);
            self.registers.r10 = length_address;
            let length = self.word(length_address, 0);
            self.registers.r9 = length;
            self.signed(length, -1);
            if length as u32 == UNFINISHED {
                break;
            }
            count = index;
            self.registers.r10 = length_address.wrapping_sub(8);
        }
        self.registers.r10 = index.wrapping_add(2);
        self.registers.r11 = u64::from((index as u32) << 3);
        self.registers.r9 = u64::from((self.registers.r10 as u32) << 3);
        self.registers.auxiliary = self.registers.captures.wrapping_add(self.registers.r11);
        self.registers.r8 = self.capture_word(self.registers.r9 as u32);
        self.registers.r7 = self.registers.subject.wrapping_sub(self.registers.r8);
        let length_address = self.registers.auxiliary as u32;
        unsafe {
            self.memory
                .store(length_address, 20, self.registers.r7 as u32)
        };
        if !self.recurse(
            self.registers.subject,
            self.registers.pattern.wrapping_add(1),
            0x82bd3468,
        )? {
            self.registers.r11 = u64::MAX;
            unsafe { self.memory.store(length_address, 20, UNFINISHED) };
        }
        Ok(())
    }

    fn greedy(&mut self, at_least_one: bool) -> MatchResult<()> {
        self.registers.r3 = self.registers.captures;
        self.registers.r4 = self.registers.subject.wrapping_add(u64::from(at_least_one));
        self.registers.r5 = self.registers.pattern;
        self.registers.r6 = self.registers.atom_end;
        self.call(
            Service::RepeatGreedy,
            if at_least_one { 0x82bd34e0 } else { 0x82bd34bc },
        )
    }

    fn minimal(&mut self, suffix: u64) -> MatchResult<()> {
        self.registers.auxiliary = suffix;
        if self.recurse(self.registers.subject, suffix, 0x82bd34fc)? {
            return Ok(());
        }
        while self.atom_matches(true)? {
            self.registers.subject = self.registers.subject.wrapping_add(1);
            if self.recurse(self.registers.subject, suffix, 0x82bd357c)? {
                return Ok(());
            }
        }
        self.fail();
        Ok(())
    }

    fn run(&mut self) -> MatchResult<()> {
        self.registers.r11 = ERROR_BASE;
        self.registers.r10 = ERROR_BASE;
        self.registers.captures = self.registers.r3;
        self.registers.subject = self.registers.r4;
        self.registers.pattern = self.registers.r5;
        self.registers.balance_error = ERROR_BASE.wrapping_add(9720);
        self.registers.frontier_error = ERROR_BASE.wrapping_add(9760);
        loop {
            let token = self.read_signed_byte(self.registers.pattern, 0);
            self.registers.r11 = token;
            self.record_jump(token, 41, 12360);
            match token as u8 {
                0 => {
                    self.registers.r3 = self.registers.subject;
                    return Ok(());
                }
                b'$' => {
                    let after = self.byte(self.registers.pattern, 1);
                    self.registers.r11 = after;
                    self.unsigned(after, 0);
                    if after == 0 {
                        let limit = self.capture_word(4);
                        self.registers.r11 = limit;
                        self.registers.r3 = self.registers.subject;
                        self.unsigned(self.registers.subject, limit);
                        if self.registers.subject as u32 != limit as u32 {
                            self.fail();
                        }
                        return Ok(());
                    }
                }
                b'(' => {
                    return self.open_capture();
                }
                b')' => {
                    return self.close_capture();
                }
                b'%' => match self.escaped()? {
                    Escape::Ordinary => {}
                    Escape::Consumed => continue,
                    Escape::Failed => {
                        self.fail();
                        return Ok(());
                    }
                },
                _ => {}
            }
            self.parse_atom(0x82bd3288)?;
            let matched = self.atom_matches(false)?;
            self.registers.r10 = u64::from(matched);
            let suffix = self.read_signed_byte(self.registers.atom_end, 0);
            let jump_index = suffix.wrapping_sub(u64::from(b'*'));
            self.registers.r11 = jump_index;
            self.record_jump(jump_index, 21, 13096);
            let rest = self.registers.atom_end.wrapping_add(1);
            match suffix as u8 {
                b'*' => {
                    return self.greedy(false);
                }
                b'-' => {
                    return self.minimal(rest);
                }
                b'+' => {
                    self.signed(u64::from(matched), 0);
                    if matched {
                        return self.greedy(true);
                    } else {
                        self.fail();
                    }
                    return Ok(());
                }
                b'?' => {
                    self.signed(u64::from(matched), 0);
                    if matched
                        && self.recurse(self.registers.subject.wrapping_add(1), rest, 0x82bd3398)?
                    {
                        return Ok(());
                    }
                    self.registers.pattern = rest;
                }
                _ => {
                    self.signed(u64::from(matched), 0);
                    if !matched {
                        self.fail();
                        return Ok(());
                    }
                    self.registers.subject = self.registers.subject.wrapping_add(1);
                    self.registers.pattern = self.registers.atom_end;
                }
            }
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_run_pattern(
    base: *mut u8,
    registers: &mut MatchRegisters,
    bridge: *mut c_void,
    call_guest: CallGuest,
) -> bool {
    Matcher {
        memory: RecordStorage(base),
        registers,
        bridge,
        call_guest,
    }
    .run()
    .is_ok()
}
