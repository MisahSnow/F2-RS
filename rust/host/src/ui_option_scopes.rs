//! Selection, lifetime, and diagnostics for nested text option scopes.

use crate::ui_records::RecordStorage;

const TABLES: i64 = -2113863680;
const WIDGET_STATE: u32 = (-2093809664_i64) as u32;
const EMPTY_STRING: u64 = (-2113339392_i64 + 63) as u64;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_member(base: *mut u8, entry: u64, slot: u32) -> u64 {
    if entry as u32 == 0 {
        entry
    } else {
        u64::from(RecordStorage(base).word(entry as u32, slot))
    }
}

#[repr(C)]
pub struct ScopeLinks {
    scope: u32,
    current: u32,
    tree: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_links(
    base: *mut u8,
    widget: u32,
    after_callback: bool,
) -> ScopeLinks {
    let memory = RecordStorage(base);
    let scope = memory.word(widget, 36);
    let current = if after_callback || scope != 0 {
        memory.word(scope, 8)
    } else {
        0
    };
    let tree = if after_callback || current != 0 {
        memory.word(current, 32)
    } else {
        0
    };
    ScopeLinks {
        scope,
        current,
        tree,
    }
}

#[repr(C)]
pub struct ScopeSelection {
    scope: u32,
    cached: u32,
    handle: u32,
    text: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_cached(
    base: *mut u8,
    widget: u32,
    read_text: bool,
) -> ScopeSelection {
    let memory = RecordStorage(base);
    let scope = memory.word(widget, 36);
    let cached = memory.word(scope, 4);
    let handle = if read_text && cached != 0 {
        memory.word(cached, 0)
    } else {
        0
    };
    let text = if handle != 0 {
        u64::from(memory.word(handle, 0))
    } else {
        EMPTY_STRING
    };
    ScopeSelection {
        scope,
        cached,
        handle,
        text,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_select(base: *mut u8, widget: u32, entry: u32) -> u32 {
    let memory = RecordStorage(base);
    let scope = memory.word(widget, 36);
    memory.store(scope, 8, entry);
    scope
}

#[repr(C)]
pub struct ScopePop {
    scope: u32,
    current: u32,
    parent: u32,
    updated_scope: u32,
    head: u32,
    clear_head: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_pop(
    base: *mut u8,
    widget: u32,
    selected: u32,
) -> ScopePop {
    let memory = RecordStorage(base);
    let scope = memory.word(widget, 36);
    let current = memory.word(scope, 8);
    let parent = memory.word(current, 12);
    memory.store(scope, 8, parent);
    let updated_scope = memory.word(widget, 36);
    let head = memory.word(updated_scope, 4);
    let clear_head = head == selected;
    if clear_head {
        memory.store(updated_scope, 4, 0);
    }
    ScopePop {
        scope,
        current,
        parent,
        updated_scope,
        head,
        clear_head,
    }
}

#[repr(C)]
pub struct EntryMember {
    parent: u32,
    tree: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_parent(base: *mut u8, entry: u32) -> EntryMember {
    let memory = RecordStorage(base);
    let parent = memory.word(entry, 12);
    let tree = if parent == 0 {
        0
    } else {
        memory.word(parent, 32)
    };
    EntryMember { parent, tree }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_table(base: *mut u8, record: u32, mode: u32) -> i64 {
    let memory = RecordStorage(base);
    let descriptor = match mode {
        0 => TABLES - 22672,
        1 => TABLES - 22480,
        2 => TABLES - 23552,
        _ => TABLES - 23424,
    };
    memory.store(record, 0, descriptor as u32);
    descriptor
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_reset_record(base: *mut u8, record: u32) -> u32 {
    let memory = RecordStorage(base);
    let head = memory.word(record, 4);
    memory.store(record, 8, 0);
    memory.store(record, 0, (TABLES - 23424) as u32);
    head
}

#[repr(C)]
pub struct ScopeTail {
    current: u32,
    parent: u32,
    tree: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_append(
    base: *mut u8,
    scope: u32,
    node: u32,
    flags: u32,
    first: bool,
) -> ScopeTail {
    let memory = RecordStorage(base);
    if first {
        let current = memory.word(scope, 4);
        memory.store(current, 16, flags);
        let parent = memory.word(scope, 4);
        memory.store(scope, 8, parent);
        return ScopeTail {
            current,
            parent,
            tree: 0,
        };
    }
    memory.store(node, 16, flags);
    let current = memory.word(scope, 8);
    memory.store(node, 12, current);
    let parent = memory.word(scope, 8);
    ScopeTail {
        current,
        parent,
        tree: memory.word(parent, 32),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_allow_nonempty(base: *mut u8, widget: u32) -> u8 {
    RecordStorage(base).byte(widget, 16)
}

#[repr(C)]
pub struct TextOwner {
    descriptor: i64,
    tree: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_initialize_widget(
    base: *mut u8,
    widget: u32,
    sink: u32,
) -> TextOwner {
    let memory = RecordStorage(base);
    let tree = TABLES - 21272;
    let descriptor = TABLES - 22672;
    memory.store(widget, 4, tree as u32);
    memory.store(widget, 0, descriptor as u32);
    memory.field(widget, 16).write_volatile(0);
    memory.store(widget, 20, sink);
    TextOwner { descriptor, tree }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_initialize_scratch(base: *mut u8) -> u32 {
    let memory = RecordStorage(base);
    let flags = memory.word(WIDGET_STATE, 19060);
    if flags & 1 == 0 {
        memory.store(WIDGET_STATE, 19060, flags | 1);
        memory.store(WIDGET_STATE, 19052, 0);
        memory.store(WIDGET_STATE, 19056, 0);
    }
    flags
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_terminate_scratch(base: *mut u8, length: u32) -> u32 {
    let memory = RecordStorage(base);
    let buffer = memory.word(WIDGET_STATE, 19052);
    memory.field(buffer, length).write_volatile(0);
    buffer
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_initialize_record(base: *mut u8, record: u32) -> i64 {
    let memory = RecordStorage(base);
    memory.store(record, 4, 0);
    memory.store(record, 8, 0);
    fable2_ui_scope_table(base, record, 3)
}

#[repr(C)]
pub struct ParseReport {
    sink: u32,
    text: u32,
    length: u32,
    line: u32,
    column: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_parse_report(
    base: *mut u8,
    widget: u32,
    report: u32,
) -> ParseReport {
    let memory = RecordStorage(base);
    let mut result = ParseReport {
        sink: memory.word(widget, 20),
        text: 0,
        length: 0,
        line: 0,
        column: 0,
    };
    if result.sink != 0 {
        result.length = memory.word(report, 4);
        memory.store(result.sink, 8, result.length);
        result.text = memory.word(report, 0);
        result.line = memory.word(report, 8);
        result.column = memory.word(report, 12);
    }
    result
}

#[repr(C)]
pub struct ScratchRead {
    buffer: u32,
    table: u32,
    method: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_scope_read_scratch(
    base: *mut u8,
    reader: u32,
    arguments: u32,
) -> ScratchRead {
    let memory = RecordStorage(base);
    let buffer = memory.word(WIDGET_STATE, 19052);
    let table = memory.word(reader, 0);
    memory.store(arguments, 4, 0);
    memory.store(arguments, 0, buffer);
    ScratchRead {
        buffer,
        table,
        method: memory.word(table, 12),
    }
}

#[repr(u8)]
pub enum ContentProbeStep {
    Size,
    ReadHeader,
    CompareName,
    ConstructReader,
    DiscoverType,
    MatchPrimaryFormat,
    MatchSecondaryFormat,
    ReleasePrimary,
    ReleaseSecondary,
    ReleaseUnknown,
}

type ContentProbeCallback = unsafe extern "C" fn(*mut std::ffi::c_void, ContentProbeStep) -> u8;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_probe(
    probe: *mut std::ffi::c_void,
    dispatch: ContentProbeCallback,
) -> u32 {
    use ContentProbeStep::*;
    let step = |phase| match dispatch(probe, phase) {
        0 => Ok(false),
        1 => Ok(true),
        _ => Err(()), // The guest callback aborted.
    };
    let inspect = || -> Result<u32, ()> {
        if !step(Size)? || !step(ReadHeader)? {
            return Ok(3);
        }
        if step(CompareName)? {
            return Ok(0);
        }
        if !step(ConstructReader)? {
            return Ok(3);
        }
        if step(DiscoverType)? {
            if step(MatchPrimaryFormat)? {
                step(ReleasePrimary)?;
                return Ok(1);
            }
            if step(MatchSecondaryFormat)? {
                step(ReleaseSecondary)?;
                return Ok(2);
            }
        }
        step(ReleaseUnknown)?;
        Ok(3)
    };
    inspect().unwrap_or(3)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_probe_header(base: *mut u8, stack: u32) {
    let storage = RecordStorage(base);
    storage.store_wide(stack, 128, 0);
    storage.store_wide(stack, 136, 0);
    storage.field(stack, 144).write_volatile(0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_probe_read_view(base: *mut u8, stack: u32) {
    let storage = RecordStorage(base);
    storage.store(stack, 100, 0);
    storage.store(stack, 96, stack.wrapping_add(128));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_probe_type(base: *mut u8, type_address: u32) {
    let storage = RecordStorage(base);
    storage.store(type_address, 12, 0);
    for offset in [0, 4, 8] {
        // The parser replaces this default marker with the section's type.
        storage.store(type_address, offset, 589496320 | 8995);
    }
}

type RegisterModule = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32, u32) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_register_modules(
    registry: *mut std::ffi::c_void,
    register: RegisterModule,
) {
    for slot in 0..15 {
        if !register(
            registry,
            slot,
            0x82C00B28 + slot * 16,
            0x82C00B34 + slot * 16,
        ) {
            return;
        }
    }
}

#[repr(u8)]
pub enum ContentOutputStep {
    Probe,
    ReadOriginal,
    WriteOriginal,
    ReleaseOriginal,
    ReleaseOriginalFailed,
    OpenReader,
    DiscoverType,
    ValidateType,
    QueryEncodedSize,
    QueryDecodedSize,
    ReadEncoded,
    Decode,
    WriteDecoded,
    CloseWithoutReader,
    CloseUnexpectedType,
    CloseMissingSize,
    CloseReadFailed,
    CloseDecodeFailed,
    CloseWriteFailed,
    CloseSucceeded,
}

type ContentOutputCallback = unsafe extern "C" fn(*mut std::ffi::c_void, ContentOutputStep) -> u8;

fn output_content(mut step: impl FnMut(ContentOutputStep) -> Result<u8, ()>) -> Result<bool, ()> {
    use ContentOutputStep::*;
    match step(Probe)? {
        0 | 1 => {
            let succeeded = step(ReadOriginal)? != 0 && step(WriteOriginal)? != 0;
            step(if succeeded {
                ReleaseOriginal
            } else {
                ReleaseOriginalFailed
            })?;
            Ok(succeeded)
        }
        2 => {
            let cleanup = if step(OpenReader)? == 0 {
                CloseWithoutReader
            } else if step(DiscoverType)? == 0 || step(ValidateType)? == 0 {
                CloseUnexpectedType
            } else if step(QueryDecodedSize)? == 0 || step(QueryEncodedSize)? == 0 {
                CloseMissingSize
            } else if step(ReadEncoded)? == 0 {
                CloseReadFailed
            } else if step(Decode)? == 0 {
                CloseDecodeFailed
            } else if step(WriteDecoded)? == 0 {
                CloseWriteFailed
            } else {
                CloseSucceeded
            };
            let succeeded = matches!(cleanup, CloseSucceeded);
            step(cleanup)?;
            Ok(succeeded)
        }
        _ => Ok(false),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_output(
    output: *mut std::ffi::c_void,
    dispatch: ContentOutputCallback,
) -> bool {
    output_content(|phase| match dispatch(output, phase) {
        255 => Err(()),
        value => Ok(value),
    })
    .unwrap_or(false)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_content_buffer_view(base: *mut u8, address: u32, buffer: u32) {
    let storage = RecordStorage(base);
    storage.store(address, 0, buffer);
    storage.store(address, 4, 0);
}
