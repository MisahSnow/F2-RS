//! Indexed UI command routing and copying of command records.

use crate::ui_records::RecordStorage;

const TAG_PAGE: u32 = 0x834c_0000;
const WARNING_METHOD: u32 = 0x8331_0000 + 19068;

#[repr(u8)]
#[derive(Clone, Copy)]
enum RouteKind {
    Masked,
    Root,
    Empty,
    Enabled,
    Payload,
    PayloadEnabled,
    Keep,
    Forward,
    Warn,
}

#[repr(C)]
pub struct CommandRoute {
    tag: u32,
    compared: u32,
    route: u8,
    receiver_slot: u8,
    command_slot: u8,
    kind: RouteKind,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_command_route(base: *mut u8, event: u32) -> CommandRoute {
    use RouteKind::*;
    let storage = RecordStorage(base);
    let tag = storage.word(event, 4);
    let routes = [
        (7332, 32, 72, Masked),
        (7328, 0, 24, Root),
        (7320, 36, 60, Empty),
        (7316, 36, 60, Enabled),
        (7312, 36, 44, Payload),
        (7304, 36, 8, PayloadEnabled),
        (7300, 36, 12, Payload),
        (7296, 36, 20, Enabled),
        (7292, 36, 24, Enabled),
        (7288, 36, 16, Keep),
        (7284, 0, 24, Forward),
    ];
    let mut compared = 0;
    for (route, (offset, receiver_slot, command_slot, kind)) in routes.into_iter().enumerate() {
        compared = storage.word(TAG_PAGE, 0u32.wrapping_sub(offset));
        if tag == compared {
            return CommandRoute {
                tag,
                compared,
                route: route as u8,
                receiver_slot,
                command_slot,
                kind,
            };
        }
    }
    CommandRoute {
        tag,
        compared,
        route: 11,
        receiver_slot: 0,
        command_slot: 0,
        kind: Warn,
    }
}

#[repr(C)]
pub struct CommandMethod {
    receiver: u32,
    vtable: u32,
    method: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_command_method(
    base: *mut u8,
    mut receiver: u32,
    slot: u32,
    inner: bool,
) -> CommandMethod {
    let storage = RecordStorage(base);
    if inner {
        receiver = storage.word(receiver, 28);
    }
    let vtable = storage.word(receiver, 0);
    let method = storage.word(vtable, slot);
    CommandMethod {
        receiver,
        vtable,
        method,
    }
}

#[repr(C)]
pub struct CommandArguments {
    command: u32,
    payload: u32,
    extra: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_command_arguments(
    base: *mut u8,
    event: u32,
) -> CommandArguments {
    let storage = RecordStorage(base);
    CommandArguments {
        command: storage.word(event, 0),
        payload: storage.word(event, 8),
        extra: storage.word(event, 12),
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_command_warning_method(base: *mut u8) -> u32 {
    RecordStorage(base).word(WARNING_METHOD, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_indexed_command(
    base: *mut u8,
    source: u32,
    destination: u32,
) {
    let storage = RecordStorage(base);
    for offset in [0, 4, 8, 12, 16] {
        storage.store(destination, offset, storage.word(source, offset));
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_command_type(
    base: *mut u8,
    source: u32,
    index: u32,
) -> u8 {
    RecordStorage(base).byte(source, 16 + index)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_set_indexed_command_value(
    base: *mut u8,
    destination: u32,
    index: u32,
    value: u32,
) {
    RecordStorage(base).store(destination, 8 + index * 4, value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_mark_indexed_command(base: *mut u8, command: u32) -> u8 {
    let storage = RecordStorage(base);
    let flags = storage.byte(command, 18);
    storage.field(command, 18).write_volatile(flags | 0x80);
    flags
}

#[repr(C)]
pub struct CommandAlias {
    tag: u32,
    expected: u32,
    previous: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_command_alias(
    base: *mut u8,
    command: u32,
    index: u32,
) -> CommandAlias {
    let storage = RecordStorage(base);
    let tag = storage.word(command, 4);
    let expected = storage.word(TAG_PAGE, 0u32.wrapping_sub(7268 + 4 * index));
    let previous = if tag == expected {
        storage.word(command, 12 - index * 4)
    } else {
        0
    };
    CommandAlias {
        tag,
        expected,
        previous,
    }
}

#[repr(C)]
pub struct CommandCopy {
    fallback: u32,
    flags: u8,
    updated: u8,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_copy_command_alias(
    base: *mut u8,
    command: u32,
    destination: u32,
    index: u32,
) -> CommandCopy {
    fable2_ui_copy_indexed_command(base, command, destination);
    let storage = RecordStorage(base);
    let flags = storage.byte(destination, 18);
    let updated = flags & !0x60;
    let fallback = storage.word(TAG_PAGE, 0u32.wrapping_sub(7260 + 4 * index));
    storage.field(destination, 18).write_volatile(updated);
    storage.store(destination, 4, fallback);
    CommandCopy {
        fallback,
        flags,
        updated,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_command_name(base: *mut u8, command: u32) -> u32 {
    RecordStorage(base).word(command, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_command_flags(base: *mut u8, command: u32) -> u8 {
    RecordStorage(base).byte(command, 18)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_indexed_command_rename(base: *mut u8, command: u32, name: u32) {
    RecordStorage(base).store(command, 0, name);
}
