//! Script context and word vectors used by the UI runtime.

mod command_parser;
mod commands;
mod interfaces;
mod registry;
mod resources;

use std::ffi::c_void;

use crate::ui_records::RecordStorage;

const FIRST: u32 = 4;
const END: u32 = 8;
const LIMIT: u32 = 12;
const SCRIPT_BYTES: u64 = 104;
const MAX_WORD_COUNT: u64 = u32::MAX as u64 / 4;
const MAX_SCRIPT_COUNT: u64 = u32::MAX as u64 / SCRIPT_BYTES;

// Volatile inputs and the cursor temporaries live here only while servicing an
// old caller. The adapter saves and restores the callee-saved registers.
#[repr(C)]
pub struct VectorAbi {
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
    r19: u64,
    r20: u64,
    r21: u64,
    r22: u64,
    r23: u64,
    r24: u64,
    r25: u64,
    r26: u64,
    r27: u64,
    r28: u64,
    r29: u64,
    r30: u64,
    r31: u64,
    ctr: u64,
    f0: u64,
    f1: u64,
    cr0: u8,
    cr6: u8,
    carry: bool,
    summary_overflow: bool,
}

impl VectorAbi {
    fn compare(&mut self, left: u64, right: u64) {
        self.cr6 = flags((left as u32).cmp(&(right as u32)), self.summary_overflow);
    }

    fn compare_signed(&mut self, left: u64, right: i32) {
        self.cr6 = flags((left as i32).cmp(&right), self.summary_overflow);
    }

    fn condition(&mut self, value: u64) {
        self.cr0 = flags((value as i32).cmp(&0), self.summary_overflow);
    }
}

fn flags(order: std::cmp::Ordering, summary_overflow: bool) -> u8 {
    use std::cmp::Ordering::*;
    (match order {
        Less => 1,
        Greater => 2,
        Equal => 4,
    }) | (u8::from(summary_overflow) << 3)
}

#[repr(u8)]
#[allow(dead_code)] // Constructed by the C ABI adapter.
pub enum VectorWork {
    AllocateWords,
    AllocateContexts,
    CopyForward,
    CopyBackward,
    FillContexts,
    MoveWords,
    InsertContexts,
    InsertContextAtCursor,
    AppendContext,
    InsertWords,
    InsertWordAtCursor,
    AppendWord,
    DestroyStringPair,
    DestroyRegistry,
    ResetRegistry,
    FindRegistryEntry,
    RemoveRegistryEntry,
    TestRegistryEntry,
    SetRegistryEntry,
    SendAttachedResource,
    SendAttachedResourceHandle,
    RunScriptBuffer,
    ReturnTrue,
    UpdateAttachmentContext,
    SetResourceLabel,
    ReplaceOwnedText,
    ReturnFalse,
    InstallDefaultAttachment,
    DispatchAttachmentEvent,
    SelectAttachment,
    CaptureEventLocation,
    ReadScriptAttachment,
    DispatchScriptEvent,
    DispatchCurrentScriptEvent,
    EmptyEvent,
    ForwardInterfaceSlot3,
    ForwardInterfaceSlot1,
    OpenScriptService,
    CloseScriptService,
    GetScriptServiceKey,
    IsInterfaceReady,
    DropInterface,
    DestroyInterfaceHolder,
    ReplaceInterface,
    SendInterfaceValue,
    SendInterfaceText,
    ReadInterfaceProperty,
    CreateInterfaceHolder,
    CopyInterfaceText,
    QueryScriptInterface,
    WaitForScriptCommands,
    DrainScriptCommands,
    SendScriptLocation,
    RequestLuaLocation,
    ExecuteLuaValue,
    ExecuteLuaText,
    WaitForCurrentScriptCommands,
    SendCurrentScriptLocation,
    CreateCommandState,
    RequestScriptFrame,
    PrepareAndWaitForCommands,
    FormatScriptDiagnostic,
    ReportScriptCapacity,
    ParseScriptCommand,
}

#[repr(u8)]
pub enum Service {
    AllocateStorage,
    ReportOverflow,
    CopyMemory,
    MoveMemory,
    RejectCapacity,
    AllocateContexts,
    CopyForward,
    CopyBackward,
    FillContexts,
    FreeStorage,
    InsertContexts,
    InsertContextAtCursor,
    AllocateWords,
    InsertWords,
    InsertWordAtCursor,
    EnterLock,
    LeaveLock,
    DestroyLock,
    MoveWordRange,
    FindRegistryEntry,
    DestroyStringPair,
    WriteString,
    PrepareStringRange,
    CompareString,
    AppendWord,
    LoadScriptBuffer,
    RunLoadedBuffer,
    ReplaceOwnedText,
    SetResourceLabel,
    PrepareEventDispatch,
    AttachResource,
    CreateTraceAttachment,
    CreateScopeAttachment,
    ScriptStackTop,
    ScriptValueType,
    ScriptIsString,
    ScriptTopString,
    FetchScriptService,
    ResolveScriptKey,
    IsInterfaceReady,
    DropInterface,
    ConstructText,
    AssignText,
    GetText,
    DestroyText,
    InitializeInterfaceLock,
    InitOutputString,
    CopyOutputString,
    DestroyOutputString,
    PrepareCommandSource,
    EnterCommandWait,
    DelayCommandWait,
    ReadInterfaceProperty,
    CopyInterfaceText,
    ConstructCommandBuffer,
    DecodeCommandBuffer,
    ParseScriptCommand,
    DestroyCommandBuffer,
    ResetScriptRegistry,
    SelectScriptAttachment,
    InitLocationMessage,
    SetLocationMessageType,
    WriteLocationField,
    WriteLocationHandle,
    SubmitLocation,
    WaitForScriptCommands,
    DropLocationMessage,
    ReadLuaFrame,
    ReadLuaStackField,
    DrainScriptCommands,
    ResolveLuaField,
    ParseLuaValue,
    SetLuaTop,
    SetupCurrentCommandWait,
    RegisterLuaKey,
    RunLuaText,
    InitializeScriptOwner,
    CreateInterfaceHolder,
    OpenScriptService,
    PushLuaBinding,
    PublishLuaBinding,
    CloseLuaBinding,
    CommitLuaBinding,
    ReadLuaThread,
    ReadLuaNumber,
    SendScriptLocation,
    FormatDiagnosticText,
    CreateCapacityReport,
    PublishCapacityReport,
    CloseCapacityReport,
    HashCommand,
    CreateCommandKey,
    ValidateCommandLocation,
    DispatchCommandLocation,
    EnableCommandLocation,
    DisableCommandLocation,
    ReadCommandSource,
    CreateScriptSource,
    ResolveCommandKey,
    WriteScriptSource,
    CreateScriptName,
    CreateSourceRequest,
    DropScriptName,
    GetSourceBuffer,
    GetSourceLength,
    DeliverSourceRequest,
    CompleteSourceRequest,
    DropSourceRequest,
    CompareCommandPrefix,
    SetCommandRegistryEntry,
    RemoveCommandRegistryEntry,
    Trap,
    Indirect,
    TailIndirect,
    TailDispatchScriptEvent,
    TailSendScriptLocation,
    DisableFloatFlush,
}

type Invoke = unsafe extern "C" fn(*mut c_void, *mut VectorAbi, Service, u32) -> bool;

fn contexts(bytes: u64) -> u64 {
    u64::from(((bytes as i32) / SCRIPT_BYTES as i32) as u32)
}

fn word_count(bytes: u64, abi: &mut VectorAbi) -> u64 {
    let bytes = bytes as i32;
    abi.carry = bytes < 0 && bytes & 3 != 0;
    i64::from(bytes >> 2) as u64
}

fn word_bytes(count: u64) -> u64 {
    u64::from(((count as u32) << 2) & 0xffff_fffc)
}

struct ScriptVector {
    storage: RecordStorage,
    stack: u64,
    context: *mut c_void,
    invoke: Invoke,
}

impl ScriptVector {
    unsafe fn call(&self, abi: &mut VectorAbi, service: Service, resume: u32) -> Option<()> {
        (self.invoke)(self.context, abi, service, resume).then_some(())
    }

    unsafe fn get(&self, address: u64, offset: u32) -> u64 {
        u64::from(self.storage.word(address as u32, offset))
    }

    unsafe fn set(&self, address: u64, offset: u32, value: u64) {
        self.storage.store(address as u32, offset, value as u32);
    }

    unsafe fn allocate(&self, abi: &mut VectorAbi, word: bool) -> Option<()> {
        let count = abi.r3;
        abi.r31 = count;
        abi.compare(count, 0);
        let width = if word { 4 } else { SCRIPT_BYTES };
        if count as u32 != 0 {
            abi.r11 = u64::MAX;
            abi.r10 = u64::from(u32::MAX / count as u32);
            abi.compare(abi.r10, width);
            if abi.r10 < width {
                let messages = -2113273856_i64 as u64;
                abi.r11 = messages;
                abi.r10 = 0;
                abi.r9 = messages + 5684;
                self.set(self.stack, 84, 0);
                abi.r3 = self.stack + 80;
                self.set(self.stack, 80, abi.r9);
                self.call(
                    abi,
                    Service::ReportOverflow,
                    if word { 0x82BFA46C } else { 0x82BF8DFC },
                )?;
                abi.r8 = messages;
                abi.r7 = messages + 5672;
                self.set(self.stack, 80, abi.r7);
            }
        }
        abi.r3 = if word {
            word_bytes(count)
        } else {
            count.wrapping_mul(width)
        };
        self.call(
            abi,
            Service::AllocateStorage,
            if word { 0x82BFA480 } else { 0x82BF8E10 },
        )
    }

    unsafe fn copy_record(
        &self,
        to: u64,
        from: u64,
        resume: u32,
        abi: &mut VectorAbi,
    ) -> Option<()> {
        abi.r3 = to;
        abi.r4 = from;
        abi.r5 = SCRIPT_BYTES;
        self.call(abi, Service::CopyMemory, resume)
    }

    unsafe fn copy_forward(&self, abi: &mut VectorAbi) -> Option<()> {
        let first = abi.r3;
        let end = abi.r4;
        let destination = abi.r5;
        abi.r29 = end;
        abi.r31 = destination;
        abi.compare(first, end);
        if first as u32 != end as u32 {
            let distance = first.wrapping_sub(destination);
            abi.r30 = distance;
            loop {
                abi.compare(abi.r31, 0);
                if abi.r31 as u32 != 0 {
                    self.copy_record(abi.r31, distance.wrapping_add(abi.r31), 0x82BFA4F0, abi)?;
                }
                abi.r31 = abi.r31.wrapping_add(SCRIPT_BYTES);
                abi.r11 = distance.wrapping_add(abi.r31);
                abi.compare(abi.r11, end);
                if abi.r11 as u32 == end as u32 {
                    break;
                }
            }
        }
        abi.r3 = abi.r31;
        Some(())
    }

    unsafe fn copy_backward(&self, abi: &mut VectorAbi) -> Option<()> {
        let first = abi.r3;
        let end = abi.r4;
        let destination_end = abi.r5;
        abi.r30 = first;
        abi.r31 = end;
        abi.r10 = SCRIPT_BYTES;
        abi.r11 = end.wrapping_sub(first);
        abi.r9 = contexts(abi.r11);
        abi.compare(first, end);
        abi.r8 = abi.r9 * SCRIPT_BYTES;
        abi.r28 = destination_end.wrapping_sub(abi.r8);
        if first as u32 != end as u32 {
            let distance = destination_end.wrapping_sub(end);
            abi.r29 = distance;
            loop {
                abi.r31 = abi.r31.wrapping_sub(SCRIPT_BYTES);
                self.copy_record(distance.wrapping_add(abi.r31), abi.r31, 0x82BFA5D8, abi)?;
                abi.compare(abi.r31, first);
                if abi.r31 as u32 == first as u32 {
                    break;
                }
            }
        }
        abi.r3 = abi.r28;
        Some(())
    }

    unsafe fn fill(&self, abi: &mut VectorAbi) -> Option<()> {
        let destination = abi.r4;
        let count = abi.r5;
        let value = abi.r6;
        abi.r29 = count;
        abi.r28 = destination;
        abi.r27 = value;
        abi.r30 = count;
        abi.r31 = destination;
        abi.compare(count, 0);
        for _ in 0..count as u32 {
            abi.compare(abi.r31, 0);
            if abi.r31 as u32 != 0 {
                self.copy_record(abi.r31, value, 0x82BFA630, abi)?;
            }
            abi.carry = abi.r30 as u32 != 0;
            abi.r30 = abi.r30.wrapping_sub(1);
            abi.condition(abi.r30);
            abi.r31 = abi.r31.wrapping_add(SCRIPT_BYTES);
        }
        abi.r11 = count.wrapping_mul(SCRIPT_BYTES);
        abi.r3 = abi.r11.wrapping_add(destination);
        Some(())
    }

    unsafe fn move_words(&self, abi: &mut VectorAbi) -> Option<()> {
        let output = abi.r3;
        let words = abi.r4;
        let destination = abi.r5;
        let source = abi.r6;
        abi.r28 = destination;
        abi.r29 = output;
        abi.r31 = words;
        self.storage.store_wide(self.stack as u32, 160, destination);
        abi.r11 = self.get(self.stack, 160);
        abi.compare(abi.r11, 0);
        self.storage.store_wide(self.stack as u32, 168, source);
        if abi.r11 != 0 {
            abi.r10 = self.get(self.stack, 168);
            abi.compare(abi.r11, abi.r10);
        }
        if destination >> 32 == 0 || destination >> 32 != source >> 32 {
            self.call(abi, Service::Trap, 22)?;
        }
        abi.r3 = self.get(self.stack, 164);
        abi.r5 = self.get(self.stack, 172);
        abi.compare(abi.r3, abi.r5);
        if abi.r3 != abi.r5 {
            abi.r10 = self.get(words, END).wrapping_sub(abi.r5);
            abi.r11 = word_count(abi.r10, abi);
            abi.condition(abi.r11);
            abi.r6 = word_bytes(abi.r11);
            abi.r30 = abi.r3.wrapping_add(abi.r6);
            if abi.r11 as i32 > 0 {
                abi.r4 = abi.r6;
                self.call(abi, Service::MoveMemory, 0x82BFA57C)?;
            }
            self.set(words, END, abi.r30);
        }
        self.storage.store_wide(output as u32, 0, destination);
        abi.r3 = output;
        Some(())
    }

    unsafe fn word_distance(&self, owner: u64, offset: u32, first: u64) -> u64 {
        self.get(owner, offset).wrapping_sub(first)
    }

    unsafe fn copy_words(
        &self,
        abi: &mut VectorAbi,
        destination: u64,
        source: u64,
        bytes: u64,
        resume: u32,
    ) -> Option<()> {
        abi.r3 = destination;
        abi.r5 = source;
        abi.r4 = bytes;
        abi.r6 = bytes;
        self.call(abi, Service::MoveMemory, resume)
    }

    unsafe fn fill_words(&self, abi: &mut VectorAbi, destination: u64, count: u64) {
        abi.r11 = destination;
        abi.ctr = count;
        for _ in 0..count as u32 {
            self.set(abi.r11, 0, abi.r25);
            abi.r11 = abi.r11.wrapping_add(4);
            abi.ctr -= 1;
        }
    }

    unsafe fn replace_words(&self, abi: &mut VectorAbi, end: u64) {
        abi.compare(abi.r11, end);
        while abi.r11 as u32 != end as u32 {
            self.set(abi.r11, 0, abi.r25);
            abi.r11 = abi.r11.wrapping_add(4);
            abi.compare(abi.r11, end);
        }
    }

    unsafe fn grow_words(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r29;
        let count = abi.r27;
        let first = abi.r10;
        let capacity = abi.r8;

        let half = u64::from((capacity as u32) >> 1);
        abi.r11 = half;
        abi.r26 = 0;
        abi.r9 = MAX_WORD_COUNT - half;
        abi.compare(abi.r9, capacity);
        if abi.r9 as u32 >= capacity as u32 {
            abi.r26 = capacity.wrapping_add(half);
        }
        abi.compare(first, 0);
        abi.r11 = 0;
        if first != 0 {
            abi.r9 = self.word_distance(owner, END, first);
            abi.r11 = word_count(abi.r9, abi);
        }
        abi.r11 = abi.r11.wrapping_add(count);
        abi.compare(abi.r26, abi.r11);
        if (abi.r26 as u32) < abi.r11 as u32 {
            abi.compare(first, 0);
            abi.r11 = 0;
            if first != 0 {
                abi.r10 = self.word_distance(owner, END, first);
                abi.r11 = word_count(abi.r10, abi);
            }
            abi.r26 = abi.r11.wrapping_add(count);
        }

        abi.r4 = 0;
        abi.r3 = abi.r26;
        self.call(abi, Service::AllocateWords, 0x82BFA7E4)?;
        let new_first = abi.r3;
        let insertion = self.get(self.stack, 172);
        abi.r5 = self.get(owner, FIRST);
        abi.r31 = insertion;
        abi.r30 = new_first;
        abi.r11 = word_count(insertion.wrapping_sub(abi.r5), abi);
        abi.condition(abi.r11);
        let prefix_bytes = word_bytes(abi.r11);
        abi.r6 = prefix_bytes;
        let gap = new_first.wrapping_add(prefix_bytes);
        abi.r28 = gap;
        if abi.r11 as u32 != 0 {
            self.copy_words(abi, new_first, abi.r5, prefix_bytes, 0x82BFA80C)?;
        }
        abi.compare(count, 0);
        if count as u32 != 0 {
            self.fill_words(abi, gap, count);
        }
        abi.r11 = self.get(owner, END);
        abi.r10 = abi.r11.wrapping_sub(insertion);
        abi.r11 = word_count(abi.r10, abi);
        abi.condition(abi.r11);
        if abi.r11 as u32 != 0 {
            let suffix_bytes = word_bytes(abi.r11);
            abi.r11 = word_bytes(count);
            self.copy_words(
                abi,
                gap.wrapping_add(abi.r11),
                insertion,
                suffix_bytes,
                0x82BFA850,
            )?;
        }

        let old_first = self.get(owner, FIRST);
        abi.r3 = old_first;
        abi.compare(old_first, 0);
        abi.r11 = 0;
        if old_first != 0 {
            abi.r10 = self.word_distance(owner, END, old_first);
            abi.r11 = word_count(abi.r10, abi);
        }
        abi.r31 = abi.r11.wrapping_add(count);
        abi.compare(old_first, 0);
        if old_first != 0 {
            self.call(abi, Service::FreeStorage, 0x82BFA880)?;
        }
        abi.r11 = new_first.wrapping_add(word_bytes(abi.r26));
        abi.r10 = new_first.wrapping_add(word_bytes(abi.r31));
        self.set(owner, FIRST, new_first);
        self.set(owner, LIMIT, abi.r11);
        self.set(owner, END, abi.r10);
        Some(())
    }

    unsafe fn insert_words_in_place(&self, abi: &mut VectorAbi, count: u64) -> Option<()> {
        let owner = abi.r29;
        let insertion = self.get(self.stack, 172);
        let end = self.get(owner, END);
        let bytes = word_bytes(count);
        abi.r31 = insertion;
        abi.r28 = end;
        let suffix = word_count(end.wrapping_sub(insertion), abi);
        abi.r11 = suffix;
        abi.compare(suffix, count);
        if (suffix as u32) < count as u32 {
            abi.compare(suffix, 0);
            if suffix as u32 != 0 {
                abi.r11 = bytes;
                self.copy_words(
                    abi,
                    insertion.wrapping_add(bytes),
                    insertion,
                    word_bytes(suffix),
                    0x82BFA8DC,
                )?;
            }
            abi.r11 = self.get(owner, END);
            abi.r10 = abi.r11.wrapping_sub(insertion);
            abi.r9 = word_count(abi.r10, abi);
            abi.r10 = count.wrapping_sub(abi.r9);
            abi.condition(abi.r10);
            if abi.r10 as u32 != 0 {
                abi.compare(abi.r10, 0);
                self.fill_words(abi, abi.r11, abi.r10);
            }
            let old_end = self.get(owner, END);
            abi.r10 = old_end.wrapping_add(bytes);
            abi.r9 = old_end;
            abi.r11 = insertion;
            self.set(owner, END, abi.r10);
            self.replace_words(abi, old_end);
        } else {
            abi.r27 = bytes;
            abi.r3 = self.get(owner, END);
            let split = end.wrapping_sub(bytes);
            abi.r30 = split;
            abi.r11 = word_count(end.wrapping_sub(split), abi);
            abi.condition(abi.r11);
            abi.r6 = word_bytes(abi.r11);
            abi.r26 = abi.r3.wrapping_add(abi.r6);
            if abi.r11 as u32 != 0 {
                self.copy_words(abi, abi.r3, split, abi.r6, 0x82BFA96C)?;
            }
            self.set(owner, END, abi.r26);
            abi.r11 = word_count(split.wrapping_sub(insertion), abi);
            abi.condition(abi.r11);
            if abi.r11 as i32 > 0 {
                let shift = word_bytes(abi.r11);
                abi.r11 = shift;
                self.copy_words(abi, end.wrapping_sub(shift), insertion, shift, 0x82BFA994)?;
            }
            abi.r10 = insertion.wrapping_add(bytes);
            abi.r11 = insertion;
            self.replace_words(abi, abi.r10);
        }
        Some(())
    }

    unsafe fn insert_words(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let count = abi.r5;
        abi.r29 = owner;
        abi.r25 = self.get(abi.r6, 0);
        self.storage.store_wide(self.stack as u32, 168, abi.r4);
        abi.r27 = count;
        let first = self.get(owner, FIRST);
        abi.r10 = first;
        abi.compare(first, 0);
        abi.r8 = if first == 0 {
            0
        } else {
            abi.r11 = self.get(owner, LIMIT);
            abi.r9 = abi.r11.wrapping_sub(first);
            word_count(abi.r9, abi)
        };
        abi.compare(count, 0);
        if count as u32 == 0 {
            return Some(());
        }
        abi.compare(first, 0);
        let used = if first == 0 {
            0
        } else {
            abi.r9 = self.word_distance(owner, END, first);
            word_count(abi.r9, abi)
        };
        abi.r11 = used;
        abi.r9 = MAX_WORD_COUNT;
        abi.r7 = MAX_WORD_COUNT.wrapping_sub(used);
        abi.compare(abi.r7, count);
        if (abi.r7 as u32) < count as u32 {
            return self.call(abi, Service::RejectCapacity, 0x82BFA748);
        }
        abi.compare(first, 0);
        if first != 0 {
            abi.r7 = self.word_distance(owner, END, first);
            abi.r11 = word_count(abi.r7, abi);
        }
        abi.r11 = abi.r11.wrapping_add(count);
        abi.compare(abi.r8, abi.r11);
        if (abi.r8 as u32) < abi.r11 as u32 {
            self.grow_words(abi)
        } else {
            self.insert_words_in_place(abi, count)
        }
    }

    unsafe fn insert_at_word_cursor(&self, abi: &mut VectorAbi) -> Option<()> {
        let output = abi.r3;
        let owner = abi.r4;
        let cursor = abi.r5;
        abi.r31 = owner;
        abi.r4 = cursor;
        abi.r29 = output;
        self.storage.store_wide(self.stack as u32, 160, cursor);
        let first = self.get(owner, FIRST);
        abi.r11 = first;
        abi.compare(first, 0);
        let mut offset = 0;
        if first != 0 {
            let end = self.get(owner, END);
            abi.r10 = end;
            abi.r9 = word_count(end.wrapping_sub(first), abi);
            abi.condition(abi.r9);
            if abi.r9 as u32 != 0 {
                abi.compare(first, end);
                if first > end {
                    self.call(abi, Service::Trap, 22)?;
                }
                abi.r10 = self.get(self.stack, 160);
                abi.compare(abi.r10, 0);
                if abi.r10 != 0 {
                    abi.compare(abi.r10, owner);
                }
                if abi.r10 == 0 || abi.r10 != u64::from(owner as u32) {
                    self.call(abi, Service::Trap, 22)?;
                }
                abi.r10 = self.get(self.stack, 164);
                abi.r9 = abi.r10.wrapping_sub(first);
                offset = word_count(abi.r9, abi);
            }
        }

        abi.r30 = offset;
        abi.r5 = 1;
        abi.r3 = owner;
        self.call(abi, Service::InsertWords, 0x82BFACDC)?;

        let first = self.get(owner, FIRST);
        let end = self.get(owner, END);
        abi.r11 = first;
        abi.r10 = end;
        abi.compare(first, end);
        if first > end {
            self.call(abi, Service::Trap, 22)?;
        }
        let inserted = first.wrapping_add(word_bytes(offset));
        abi.r10 = inserted;
        abi.r9 = self.get(owner, END);
        self.set(self.stack, 80, owner);
        self.set(self.stack, 84, first);
        abi.r8 = self.storage.wide(self.stack as u32, 80);
        abi.compare(inserted, abi.r9);
        self.storage.store_wide(self.stack as u32, 80, abi.r8);
        let exceeds_end = inserted as u32 > abi.r9 as u32;
        if !exceeds_end {
            abi.r11 = self.get(owner, FIRST);
            abi.compare(inserted, abi.r11);
        }
        if exceeds_end || (inserted as u32) < abi.r11 as u32 {
            self.call(abi, Service::Trap, 22)?;
        }
        self.set(self.stack, 84, abi.r10);
        abi.r3 = output;
        abi.r11 = self.storage.wide(self.stack as u32, 80);
        self.storage.store_wide(output as u32, 0, abi.r11);
        Some(())
    }

    unsafe fn append_word(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let first = self.get(owner, FIRST);
        abi.r11 = first;
        abi.r6 = abi.r4;
        abi.compare(first, 0);
        abi.r9 = if first == 0 {
            0
        } else {
            abi.r10 = self.get(owner, END);
            word_count(abi.r10.wrapping_sub(first), abi)
        };
        abi.compare(first, 0);
        if first != 0 {
            abi.r10 = self.get(owner, LIMIT);
            abi.r8 = abi.r10.wrapping_sub(first);
            abi.r10 = word_count(abi.r8, abi);
            abi.compare(abi.r9, abi.r10);
            if (abi.r9 as u32) < abi.r10 as u32 {
                abi.r11 = self.get(owner, END);
                abi.r10 = self.get(abi.r6, 0);
                abi.r9 = abi.r11.wrapping_add(4);
                self.set(abi.r11, 0, abi.r10);
                self.set(owner, END, abi.r9);
                return Some(());
            }
        }
        abi.r10 = self.get(owner, END);
        abi.compare(first, abi.r10);
        if first > abi.r10 {
            self.call(abi, Service::Trap, 22)?;
        }
        self.set(self.stack, 80, owner);
        abi.r4 = owner;
        abi.r3 = self.stack + 88;
        self.set(self.stack, 84, abi.r10);
        abi.r5 = self.storage.wide(self.stack as u32, 80);
        self.call(abi, Service::InsertWordAtCursor, 0x82BFAEB8)
    }

    unsafe fn destroy_string_pair(&self, abi: &mut VectorAbi) -> Option<()> {
        let pair = abi.r3;
        let flags = abi.r4;
        let second = pair.wrapping_add(32);
        abi.r31 = pair;
        abi.r27 = flags;
        abi.r30 = second;
        abi.r11 = self.get(second, 24);
        abi.compare(abi.r11, 16);
        if abi.r11 >= 16 {
            abi.r3 = self.get(second, 4);
            self.call(abi, Service::FreeStorage, 0x82BFA67C)?;
        }
        abi.r29 = 0;
        abi.r28 = 15;
        self.set(second, 20, 0);
        self.set(second, 24, 15);
        self.storage.field(second as u32, 4).write_volatile(0);
        abi.r11 = self.get(pair, 24);
        abi.compare(abi.r11, 16);
        if abi.r11 >= 16 {
            abi.r3 = self.get(pair, 4);
            self.call(abi, Service::FreeStorage, 0x82BFA6A4)?;
        }
        abi.r11 = flags & 1;
        self.set(pair, 24, 15);
        self.set(pair, 20, 0);
        abi.r3 = pair;
        self.storage.field(pair as u32, 4).write_volatile(0);
        abi.compare(abi.r11, 0);
        if abi.r11 != 0 {
            self.call(abi, Service::FreeStorage, 0x82BFA6C4)?;
            abi.r3 = pair;
        }
        Some(())
    }

    unsafe fn grow_contexts(
        &self,
        abi: &mut VectorAbi,
        owner: u64,
        count: u64,
        capacity: u64,
    ) -> Option<()> {
        let half = capacity / 2;
        abi.r11 = half;
        abi.r9 = MAX_SCRIPT_COUNT.wrapping_sub(half);
        abi.compare(abi.r9, capacity);
        abi.r28 = if abi.r9 as u32 >= capacity as u32 {
            capacity + half
        } else {
            0
        };
        let first = abi.r10;
        abi.compare(first, 0);
        let used = if first == 0 {
            0
        } else {
            abi.r9 = self.get(owner, END).wrapping_sub(first);
            contexts(abi.r9)
        };
        abi.r11 = used.wrapping_add(count);
        abi.compare(abi.r28, abi.r11);
        if (abi.r28 as u32) < abi.r11 as u32 {
            abi.compare(first, 0);
            let used = if first == 0 {
                0
            } else {
                abi.r10 = self.get(owner, END).wrapping_sub(first);
                contexts(abi.r10)
            };
            abi.r11 = used;
            abi.r28 = used.wrapping_add(count);
        }
        let new_capacity = abi.r28;
        abi.r3 = new_capacity;
        abi.r4 = 0;
        self.call(abi, Service::AllocateContexts, 0x82BFAAE4)?;
        let insertion = self.get(self.stack, 268);
        let new_first = abi.r3;
        abi.r29 = insertion;
        abi.r30 = new_first;
        abi.r11 = self.get(owner, FIRST);

        abi.r6 = owner;
        abi.r5 = new_first;
        abi.r4 = insertion;
        abi.r3 = abi.r11;
        self.call(abi, Service::CopyForward, 0x82BFAB04)?;

        abi.r4 = abi.r3;
        abi.r6 = self.stack + 80;
        abi.r5 = count;
        abi.r3 = owner;
        self.call(abi, Service::FillContexts, 0x82BFAB18)?;

        abi.r5 = abi.r3;
        abi.r6 = owner;
        abi.r4 = self.get(owner, END);
        abi.r3 = insertion;
        self.call(abi, Service::CopyForward, 0x82BFAB2C)?;

        let old_first = self.get(owner, FIRST);
        abi.r3 = old_first;
        abi.compare(old_first, 0);
        abi.r11 = if old_first == 0 {
            0
        } else {
            abi.r10 = self.get(owner, END).wrapping_sub(old_first);
            contexts(abi.r10)
        };
        abi.r29 = abi.r11.wrapping_add(count);
        let length = abi.r29;
        abi.compare(old_first, 0);
        if old_first != 0 {
            self.call(abi, Service::FreeStorage, 0x82BFAB5C)?;
        }
        abi.r11 = new_first.wrapping_add(new_capacity.wrapping_mul(SCRIPT_BYTES));
        self.set(owner, FIRST, new_first);
        abi.r10 = new_first.wrapping_add(length.wrapping_mul(SCRIPT_BYTES));
        self.set(owner, LIMIT, abi.r11);
        self.set(owner, END, abi.r10);
        Some(())
    }

    unsafe fn insert_in_place(&self, abi: &mut VectorAbi, owner: u64, count: u64) -> Option<()> {
        let end = self.get(owner, END);
        let bytes = count.wrapping_mul(SCRIPT_BYTES);
        let insertion = self.get(self.stack, 268);
        abi.r29 = end;
        abi.r28 = bytes;
        abi.r30 = insertion;
        abi.r11 = end.wrapping_sub(insertion);
        abi.r4 = end;
        abi.r10 = contexts(abi.r11);
        abi.r6 = owner;
        abi.compare(abi.r10, count);
        if (abi.r10 as u32) < count as u32 {
            abi.r5 = insertion.wrapping_add(bytes);
            abi.r3 = insertion;
            self.call(abi, Service::CopyForward, 0x82BFABB0)?;
            abi.r4 = self.get(owner, END);
            abi.r6 = self.stack + 80;
            abi.r11 = abi.r4.wrapping_sub(insertion);
            abi.r3 = owner;
            abi.r10 = contexts(abi.r11);
            abi.r5 = count.wrapping_sub(abi.r10);
            self.call(abi, Service::FillContexts, 0x82BFABCC)?;
            abi.r11 = self.get(owner, END).wrapping_add(bytes);
            abi.r29 = abi.r11.wrapping_sub(bytes);
            self.set(owner, END, abi.r11);
            self.overwrite(insertion, abi.r29, false, abi)?;
        } else {
            let split = end.wrapping_sub(bytes);
            abi.r27 = split;
            abi.r5 = end;
            abi.r3 = split;
            self.call(abi, Service::CopyForward, 0x82BFAC18)?;
            self.set(owner, END, abi.r3);
            abi.r5 = end;
            abi.r4 = split;
            abi.r3 = insertion;
            self.call(abi, Service::CopyBackward, 0x82BFAC2C)?;
            abi.r29 = insertion.wrapping_add(bytes);
            abi.r31 = insertion;
            self.overwrite(insertion, abi.r29, true, abi)?;
        }
        Some(())
    }

    unsafe fn overwrite(
        &self,
        mut current: u64,
        end: u64,
        second: bool,
        abi: &mut VectorAbi,
    ) -> Option<()> {
        abi.compare(current, end);
        while current as u32 != end as u32 {
            self.copy_record(
                current,
                self.stack + 80,
                if second { 0x82BFAC4C } else { 0x82BFABF4 },
                abi,
            )?;
            current = current.wrapping_add(SCRIPT_BYTES);
            if second {
                abi.r31 = current;
            } else {
                abi.r30 = current;
            }
            abi.compare(current, end);
        }
        Some(())
    }

    unsafe fn insert_contexts(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let source = abi.r6;
        let count = abi.r5;
        abi.r31 = owner;
        self.storage.store_wide(self.stack as u32, 264, abi.r4);
        abi.r27 = count;
        self.copy_record(self.stack + 80, source, 0x82BFA9E8, abi)?;
        let first = self.get(owner, FIRST);
        abi.r10 = first;
        abi.r26 = SCRIPT_BYTES;
        abi.compare(first, 0);
        abi.r8 = if first == 0 {
            0
        } else {
            abi.r11 = self.get(owner, LIMIT);
            abi.r9 = abi.r11.wrapping_sub(first);
            contexts(abi.r9)
        };
        let capacity = abi.r8;
        abi.compare(count, 0);
        if count as u32 == 0 {
            return Some(());
        }
        abi.compare(first, 0);
        let used = if first == 0 {
            0
        } else {
            abi.r9 = self.get(owner, END).wrapping_sub(first);
            contexts(abi.r9)
        };
        abi.r11 = used;
        abi.r9 = MAX_SCRIPT_COUNT;
        abi.r7 = MAX_SCRIPT_COUNT.wrapping_sub(used);
        abi.compare(abi.r7, count);
        if (abi.r7 as u32) < count as u32 {
            return self.call(abi, Service::RejectCapacity, 0x82BFAA48);
        }
        abi.compare(first, 0);
        if first != 0 {
            abi.r7 = self.get(owner, END).wrapping_sub(first);
        }
        abi.r11 = used.wrapping_add(count);
        abi.compare(capacity, abi.r11);
        if (capacity as u32) < abi.r11 as u32 {
            self.grow_contexts(abi, owner, count, capacity)
        } else {
            self.insert_in_place(abi, owner, count)
        }
    }

    unsafe fn insert_at_cursor(&self, abi: &mut VectorAbi) -> Option<()> {
        let output = abi.r3;
        let owner = abi.r4;
        let cursor = abi.r5;
        abi.r31 = owner;
        abi.r4 = cursor;
        abi.r29 = output;
        self.storage.store_wide(self.stack as u32, 160, cursor);
        let first = self.get(owner, FIRST);
        abi.r11 = first;
        abi.compare(first, 0);
        let mut offset = 0;
        if first != 0 {
            let end = self.get(owner, END);
            abi.r10 = end;
            abi.r9 = SCRIPT_BYTES;
            abi.r8 = end.wrapping_sub(first);
            abi.r7 = contexts(abi.r8);
            abi.condition(abi.r7);
            if abi.r7 != 0 {
                abi.compare(first, end);
                if first > end {
                    self.call(abi, Service::Trap, 22)?;
                }
                abi.r10 = self.get(self.stack, 160);
                abi.compare(abi.r10, 0);
                if abi.r10 != 0 {
                    abi.compare(abi.r10, owner);
                }
                if abi.r10 == 0 || abi.r10 != u64::from(owner as u32) {
                    self.call(abi, Service::Trap, 22)?;
                }
                abi.r10 = self.get(self.stack, 164);
                abi.r8 = abi.r10.wrapping_sub(first);
                offset = contexts(abi.r8);
            }
        }
        abi.r30 = offset;
        abi.r5 = 1;
        abi.r3 = owner;
        self.call(abi, Service::InsertContexts, 0x82BFADC0)?;

        let first = self.get(owner, FIRST);
        let end = self.get(owner, END);
        abi.r11 = first;
        abi.r10 = end;
        abi.compare(first, end);
        if first > end {
            self.call(abi, Service::Trap, 22)?;
        }
        abi.r10 = offset.wrapping_mul(SCRIPT_BYTES);
        self.set(self.stack, 84, first);
        abi.r9 = self.get(owner, END);
        self.set(self.stack, 80, owner);
        abi.r8 = self.storage.wide(self.stack as u32, 80);
        self.storage.store_wide(self.stack as u32, 80, abi.r8);
        let inserted = abi.r10.wrapping_add(first);
        abi.r11 = inserted;
        abi.compare(inserted, abi.r9);
        let outside = inserted as u32 > abi.r9 as u32;
        if !outside {
            abi.r10 = self.get(owner, FIRST);
            abi.compare(inserted, abi.r10);
        }
        if outside || (inserted as u32) < abi.r10 as u32 {
            self.call(abi, Service::Trap, 22)?;
        }
        self.set(self.stack, 84, inserted);
        abi.r3 = output;
        abi.r11 = self.storage.wide(self.stack as u32, 80);
        self.storage.store_wide(output as u32, 0, abi.r11);
        Some(())
    }

    unsafe fn append(&self, abi: &mut VectorAbi) -> Option<()> {
        let owner = abi.r3;
        let value = abi.r4;
        abi.r31 = owner;
        abi.r9 = SCRIPT_BYTES;
        let first = self.get(owner, FIRST);
        abi.r11 = first;
        abi.compare(first, 0);
        abi.r10 = 0;
        if first != 0 {
            abi.r8 = self.get(owner, END).wrapping_sub(first);
            abi.r10 = contexts(abi.r8);
        }
        abi.compare(first, 0);
        if first != 0 {
            abi.r8 = self.get(owner, LIMIT);
            abi.r7 = abi.r8.wrapping_sub(first);
            abi.r6 = contexts(abi.r7);
            abi.compare(abi.r10, abi.r6);
            if (abi.r10 as u32) < abi.r6 as u32 {
                abi.r30 = self.get(owner, END);
                abi.compare(abi.r30, 0);
                if abi.r30 != 0 {
                    self.copy_record(abi.r30, value, 0x82BFAF38, abi)?;
                }
                abi.r11 = abi.r30.wrapping_add(SCRIPT_BYTES);
                self.set(owner, END, abi.r11);
                return Some(());
            }
        }
        let end = self.get(owner, END);
        abi.r10 = end;
        abi.compare(first, end);
        if first > end {
            self.call(abi, Service::Trap, 22)?;
        }
        abi.r6 = value;
        self.set(self.stack, 84, end);
        abi.r4 = owner;
        self.set(self.stack, 80, owner);
        abi.r3 = self.stack + 88;
        abi.r5 = self.storage.wide(self.stack as u32, 80);
        self.call(abi, Service::InsertContextAtCursor, 0x82BFAF70)
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_script_vector(
    base: *mut u8,
    work: VectorWork,
    stack: u64,
    abi: *mut VectorAbi,
    context: *mut c_void,
    invoke: Invoke,
) {
    let vector = ScriptVector {
        storage: RecordStorage(base),
        stack,
        context,
        invoke,
    };
    let abi = &mut *abi;
    match work {
        VectorWork::AllocateWords => vector.allocate(abi, true),
        VectorWork::AllocateContexts => vector.allocate(abi, false),
        VectorWork::CopyForward => vector.copy_forward(abi),
        VectorWork::CopyBackward => vector.copy_backward(abi),
        VectorWork::FillContexts => vector.fill(abi),
        VectorWork::MoveWords => vector.move_words(abi),
        VectorWork::InsertContexts => vector.insert_contexts(abi),
        VectorWork::InsertContextAtCursor => vector.insert_at_cursor(abi),
        VectorWork::AppendContext => vector.append(abi),
        VectorWork::InsertWords => vector.insert_words(abi),
        VectorWork::InsertWordAtCursor => vector.insert_at_word_cursor(abi),
        VectorWork::AppendWord => vector.append_word(abi),
        VectorWork::DestroyStringPair => vector.destroy_string_pair(abi),
        VectorWork::DestroyRegistry => vector.destroy_registry(abi),
        VectorWork::ResetRegistry => vector.reset_registry(abi),
        VectorWork::FindRegistryEntry => vector.find_registry_entry(abi),
        VectorWork::RemoveRegistryEntry => vector.remove_registry_entry(abi),
        VectorWork::TestRegistryEntry => vector.test_registry_entry(abi),
        VectorWork::SetRegistryEntry => vector.set_registry_entry(abi),
        VectorWork::SendAttachedResource => vector.send_attached_resource(abi, false),
        VectorWork::SendAttachedResourceHandle => vector.send_attached_resource(abi, true),
        VectorWork::RunScriptBuffer => vector.run_script_buffer(abi),
        VectorWork::ReturnTrue => {
            abi.r3 = 1;
            Some(())
        }
        VectorWork::UpdateAttachmentContext => vector.update_attachment_context(abi),
        VectorWork::SetResourceLabel => vector.set_resource_label(abi),
        VectorWork::ReplaceOwnedText => vector.replace_owned_text(abi),
        VectorWork::ReturnFalse => {
            abi.r3 = 0;
            Some(())
        }
        VectorWork::InstallDefaultAttachment => vector.install_default_attachment(abi),
        VectorWork::DispatchAttachmentEvent => vector.dispatch_attachment_event(abi),
        VectorWork::SelectAttachment => vector.select_attachment(abi),
        VectorWork::CaptureEventLocation => vector.capture_event_location(abi),
        VectorWork::ReadScriptAttachment => vector.read_script_attachment(abi),
        VectorWork::DispatchScriptEvent => vector.dispatch_script_event(abi),
        VectorWork::DispatchCurrentScriptEvent => vector.dispatch_current_script_event(abi),
        VectorWork::EmptyEvent => Some(()),
        VectorWork::ForwardInterfaceSlot3 => vector.forward_interface(abi, 12),
        VectorWork::ForwardInterfaceSlot1 => vector.forward_interface(abi, 4),
        VectorWork::OpenScriptService => vector.open_script_service(abi),
        VectorWork::CloseScriptService => vector.close_script_service(abi),
        VectorWork::GetScriptServiceKey => vector.get_script_service_key(abi),
        VectorWork::IsInterfaceReady => vector.is_interface_ready(abi),
        VectorWork::DropInterface => vector.drop_interface(abi),
        VectorWork::DestroyInterfaceHolder => vector.destroy_interface_holder(abi),
        VectorWork::ReplaceInterface => vector.replace_interface(abi),
        VectorWork::SendInterfaceValue => vector.send_interface_value(abi, false),
        VectorWork::SendInterfaceText => vector.send_interface_value(abi, true),
        VectorWork::ReadInterfaceProperty => vector.read_interface_property(abi),
        VectorWork::CreateInterfaceHolder => vector.create_interface_holder(abi),
        VectorWork::CopyInterfaceText => vector.copy_interface_text(abi),
        VectorWork::QueryScriptInterface => vector.query_script_interface(abi),
        VectorWork::WaitForScriptCommands => vector.wait_for_script_commands(abi),
        VectorWork::DrainScriptCommands => vector.drain_script_commands(abi),
        VectorWork::SendScriptLocation => vector.send_script_location(abi),
        VectorWork::RequestLuaLocation => vector.request_lua_location(abi),
        VectorWork::ExecuteLuaValue => vector.execute_lua_value(abi),
        VectorWork::ExecuteLuaText => vector.execute_lua_text(abi),
        VectorWork::WaitForCurrentScriptCommands => vector.wait_for_current_script_commands(abi),
        VectorWork::SendCurrentScriptLocation => vector.send_current_script_location(abi),
        VectorWork::CreateCommandState => vector.create_command_state(abi),
        VectorWork::RequestScriptFrame => vector.request_script_frame(abi),
        VectorWork::PrepareAndWaitForCommands => vector.prepare_and_wait_for_commands(abi),
        VectorWork::FormatScriptDiagnostic => vector.format_script_diagnostic(abi),
        VectorWork::ReportScriptCapacity => vector.report_script_capacity(abi),
        VectorWork::ParseScriptCommand => vector.parse_script_command(abi),
    };
}
