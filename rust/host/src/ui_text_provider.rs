//! Text resource provider records, lookup decisions, and callback targets.

use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};

const REGISTRY: u32 = 0x8333_4d30;
const TABLE_BASE: i64 = -2_113_863_680;
const OWNER_TABLE: i64 = TABLE_BASE - 21_796;
const TREE_TABLE: i64 = TABLE_BASE - 21_836;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_registry(base: *mut u8) -> u32 {
    RecordStorage(base).word(REGISTRY, 0)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_set_registry(base: *mut u8, registry: u32) {
    RecordStorage(base).store(REGISTRY, 0, registry);
}

#[repr(C)]
pub struct RegistryTables {
    base: i64,
    owner: i64,
    tree: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_tables(
    base: *mut u8,
    registry: u32,
    owner_only: bool,
) -> RegistryTables {
    let memory = RecordStorage(base);
    memory.store(registry, 0, OWNER_TABLE as u32);
    if !owner_only {
        memory.store(registry, 8, TREE_TABLE as u32);
    }
    RegistryTables {
        base: TABLE_BASE,
        owner: OWNER_TABLE,
        tree: TREE_TABLE,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_node_payload(
    base: *mut u8,
    node: u32,
    payload: u32,
    write: bool,
) -> u32 {
    let memory = RecordStorage(base);
    if write {
        memory.store(node, 20, payload);
        payload
    } else {
        memory.word(node, 20)
    }
}

#[repr(u32)]
pub enum NameMatch {
    SameRecord,
    MissingRecord,
    DifferentLengths,
    CompareData,
}

#[repr(C)]
pub struct NamePair {
    provided: u32,
    sought: u32,
    provided_length: u32,
    sought_length: u32,
    provided_bytes: u32,
    sought_bytes: u32,
    action: NameMatch,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_names(
    base: *mut u8,
    provided_ref: u32,
    sought_ref: u32,
) -> NamePair {
    let memory = RecordStorage(base);
    let mut names = NamePair {
        provided: memory.word(provided_ref, 0),
        sought: memory.word(sought_ref, 0),
        provided_length: 0,
        sought_length: 0,
        provided_bytes: 0,
        sought_bytes: 0,
        action: NameMatch::SameRecord,
    };
    if names.provided == names.sought {
        return names;
    }
    if names.provided == 0 || names.sought == 0 {
        names.action = NameMatch::MissingRecord;
        return names;
    }
    names.provided_length = memory.word(names.provided, 4);
    names.sought_length = memory.word(names.sought, 4);
    names.action = NameMatch::DifferentLengths;
    if names.provided_length == names.sought_length {
        names.sought_bytes = memory.word(names.sought, 0);
        names.provided_bytes = memory.word(names.provided, 0);
        names.action = NameMatch::CompareData;
    }
    names
}

#[repr(u32)]
#[allow(dead_code, reason = "The guest ABI adapter provides the route.")]
pub enum Route {
    Direct,
    Unlocked,
    Embedded,
    Nested,
    NestedOffset,
}

#[repr(C)]
pub struct Dispatch {
    interface: u32,
    flags: u32,
    table: u32,
    method: u32,
    receiver: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_dispatch(
    base: *mut u8,
    object: u32,
    route: Route,
    slot: u32,
) -> Dispatch {
    let memory = RecordStorage(base);
    let (interface, offset, flags) = match route {
        Route::Direct => (memory.word(object, 4), 0, 0),
        Route::Unlocked => {
            let interface = memory.word(object, 4);
            let flags = if interface == 0 {
                0
            } else {
                memory.word(object, 16)
            };
            (interface, 0, flags)
        }
        Route::Embedded => (memory.word(object, 4), 12, 0),
        Route::Nested => (memory.word(memory.word(object, 4), 4), 12, 0),
        Route::NestedOffset => (memory.word(memory.word(object, 12), 4), 32, 0),
    };
    let mut result = Dispatch {
        interface,
        flags,
        table: 0,
        method: 0,
        receiver: u64::from(interface) + u64::from(offset),
    };
    if (interface != 0 || matches!(route, Route::NestedOffset)) && flags & 1 == 0 {
        result.table = memory.word(interface, offset);
        result.method = memory.word(result.table, slot);
    }
    result
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_provider_member(address: u64, offset: u32) -> u64 {
    address.wrapping_add(u64::from(offset))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_copy_header(
    base: *mut u8,
    destination: u32,
    source: u32,
    retained: bool,
) -> u32 {
    let memory = RecordStorage(base);
    let first = memory.word(source, 0);
    memory.store(destination, 0, first);
    if retained {
        let reference = memory.word(source, 4);
        memory.store(destination, 4, reference);
        reference
    } else {
        first
    }
}

#[repr(C)]
pub struct StyleFields {
    words: [u32; 4],
    last: [u32; 2],
    bytes: [u8; 2],
    floats: [f64; 4],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_provider_copy_style(
    base: *mut u8,
    destination: u32,
    source: u32,
) -> StyleFields {
    let memory = RecordStorage(base);
    let copy_word = |offset| {
        let value = memory.word(source, offset);
        memory.store(destination, offset, value);
        value
    };
    let copy_float = |offset| {
        let value = fable2_ui_expand_float(memory.word(source, offset));
        memory.store(destination, offset, fable2_ui_float_bits(value));
        value
    };
    for offset in [8, 12, 16] {
        copy_word(offset);
    }
    let words = std::array::from_fn(|index| copy_word(20 + index as u32 * 4));
    let first = copy_float(36);
    let second = copy_float(40);
    copy_word(44);
    let third = copy_float(48);
    let fourth = copy_float(52);
    let last = [copy_word(56), copy_word(60)];
    let bytes = std::array::from_fn(|index| {
        let offset = 64 + index as u32;
        let value = memory.byte(source, offset);
        memory.field(destination, offset).write_volatile(value);
        value
    });
    StyleFields {
        words,
        last,
        bytes,
        floats: [first, second, third, fourth],
    }
}
