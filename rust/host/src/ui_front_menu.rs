//! Front-menu element descriptors, style variants, and button population.

use crate::ui_records::RecordStorage;

#[repr(C)]
pub struct ElementDescriptor {
    words: [u32; 5],
    traits: [u8; 2],
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_prepare_descriptor(
    base: *mut u8,
    definition: u32,
    descriptor: u32,
) -> ElementDescriptor {
    let storage = RecordStorage(base);
    let mut words = [0; 5];
    for (index, source) in [12, 8, 0, 4, 16].into_iter().enumerate() {
        words[index] = storage.word(definition, source);
        storage.store(descriptor, index as u32 * 4, words[index]);
    }
    let first = storage.byte(definition, 21);
    storage.field(descriptor, 20).write_volatile(first);
    let second = storage.byte(definition, 20);
    storage.field(descriptor, 21).write_volatile(second);
    ElementDescriptor {
        words,
        traits: [first, second],
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_initialize_element(
    base: *mut u8,
    element: u32,
    descriptor: u32,
) {
    let storage = RecordStorage(base);
    storage.store(element, 0, descriptor);
    storage.store(element, 4, 0);
    storage.store(element, 8, 0);
}

#[repr(C)]
pub struct ElementVariant {
    option: u32,
    toggle: u32,
    style: u32,
    fallback: u32,
    toggle_raw: u32,
    style_raw: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_read_variant(
    base: *mut u8,
    entry: u32,
    fallback: u32,
) -> ElementVariant {
    let storage = RecordStorage(base);
    let toggle_raw = storage.word(entry, 12);
    let style_raw = storage.word(entry, 16);
    ElementVariant {
        option: storage.word(entry, 8),
        toggle: if toggle_raw == u32::MAX {
            storage.word(fallback, 60)
        } else {
            toggle_raw
        },
        style: if style_raw == 0 {
            storage.word(fallback, 32)
        } else {
            style_raw
        },
        fallback: storage.word(fallback, 12),
        toggle_raw,
        style_raw,
    }
}

type CompareVariant = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32, u32, bool) -> bool;
type VisitVariant = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u32) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_visit_variants(
    base: *mut u8,
    list: u32,
    key: u32,
    context: *mut std::ffi::c_void,
    compare: CompareVariant,
    advance: VisitVariant,
) -> u32 {
    let storage = RecordStorage(base);
    let mut count = storage.word(list, 12);
    let mut index = 0u32;
    while index < count {
        let records = storage.word(list, 4);
        let record = storage.word(records, index.wrapping_mul(4));
        let candidate = storage.word(record, 4);
        if !compare(context, records, record, candidate, candidate == key) {
            break;
        }
        count = storage.word(list, 12);
        index += 1;
        if !advance(context, index, count) {
            break;
        }
    }
    count
}

const MENU_STATE: u32 = -2092367872i32 as u32;

#[repr(C)]
pub struct MenuAccess {
    frontend: u32,
    index: u32,
    enabled: u32,
    flag: u32,
    account: u32,
    receiver: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_access(base: *mut u8) -> MenuAccess {
    let memory = RecordStorage(base);
    let frontend = memory.word(MENU_STATE, 26920);
    let index = memory.word(MENU_STATE, 26932);
    let enabled = memory.word(MENU_STATE, 26840);
    let shift = index & 63;
    let flag = if shift < 32 { 1 << shift } else { 0 };
    let account = memory.word(frontend, 12);
    let receiver = memory.word(account, 40);
    MenuAccess {
        frontend,
        index,
        enabled,
        flag,
        account,
        receiver,
    }
}

#[repr(C)]
pub struct MenuProgress {
    ready: u32,
    current: i32,
    saved: u32,
    differed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_progress(base: *mut u8) -> MenuProgress {
    let memory = RecordStorage(base);
    let ready = u32::from(memory.byte(-2093875200i32 as u32, (-27425i32) as u32));
    let current = if ready != 0 {
        memory.word(MENU_STATE, 26952) as i32
    } else {
        0
    };
    let saved = if current > 0 {
        memory.word(MENU_STATE, 26956)
    } else {
        0
    };
    MenuProgress {
        ready,
        current,
        saved,
        differed: current > 0 && current as u32 != saved,
    }
}

const COMMON_TEXT: i64 = -2113273856;
const MENU_TEXT: i64 = -2113077248;
const LABEL_TEXT: i64 = -2113142784;
const HELP_TEXT: i64 = -2113208320;

#[repr(C)]
pub struct ButtonText {
    address: i64,
    address_base: i64,
    resume: u32,
    slot: u8,
    base_register: u8,
    saved_register: u8,
}

const fn text(
    address_base: i64,
    offset: i64,
    resume: u32,
    slot: u8,
    base_register: u8,
    saved_register: u8,
) -> ButtonText {
    ButtonText {
        address: address_base + offset,
        address_base,
        resume,
        slot,
        base_register,
        saved_register,
    }
}

const EMPTY_LABEL: ButtonText = text(0, 0, 0, 0, 0, 0);

#[repr(C)]
pub struct MenuButtonSpec {
    labels: [ButtonText; 4],
    spawn: u32,
    localize: u32,
    temporary: u8,
    last_label_register: u8,
    detail_register: u8,
    menu_id_register: u8,
}

const BUTTONS: [MenuButtonSpec; 7] = [
    MenuButtonSpec {
        labels: [
            text(COMMON_TEXT, 22936, 0x826CA754, 104, 11, 28),
            text(MENU_TEXT, -11288, 0x826CA768, 100, 11, 0),
            text(MENU_TEXT, -11400, 0x826CA77C, 96, 10, 0),
            text(HELP_TEXT, -32652, 0x826CA79C, 112, 9, 0),
        ],
        spawn: 0x826CA7D0,
        localize: 0x826CA7A8,
        temporary: 108,
        last_label_register: 27,
        detail_register: 26,
        menu_id_register: 25,
    },
    MenuButtonSpec {
        labels: [
            text(COMMON_TEXT, 22936, 0x826CA80C, 96, 0, 0),
            text(MENU_TEXT, -11244, 0x826CA820, 100, 11, 0),
            text(MENU_TEXT, -11388, 0x826CA834, 104, 10, 0),
            text(MENU_TEXT, -11200, 0x826CA854, 112, 9, 0),
        ],
        spawn: 0x826CA888,
        localize: 0x826CA860,
        temporary: 108,
        last_label_register: 30,
        detail_register: 27,
        menu_id_register: 26,
    },
    MenuButtonSpec {
        labels: [
            text(COMMON_TEXT, 22936, 0x826CA930, 108, 0, 0),
            text(MENU_TEXT, -11140, 0x826CA944, 100, 11, 0),
            text(MENU_TEXT, -11376, 0x826CA958, 104, 10, 0),
            EMPTY_LABEL,
        ],
        spawn: 0x826CA980,
        localize: 0,
        temporary: 96,
        last_label_register: 0,
        detail_register: 0,
        menu_id_register: 0,
    },
    MenuButtonSpec {
        labels: [
            text(COMMON_TEXT, 22936, 0x826CA9C4, 100, 0, 0),
            text(MENU_TEXT, -11100, 0x826CA9D4, 104, 0, 0),
            text(MENU_TEXT, -11300, 0x826CA9E8, 108, 11, 0),
            text(MENU_TEXT, -11072, 0x826CAA08, 116, 10, 0),
        ],
        spawn: 0x826CAA3C,
        localize: 0x826CAA14,
        temporary: 112,
        last_label_register: 27,
        detail_register: 26,
        menu_id_register: 25,
    },
    MenuButtonSpec {
        labels: [
            text(COMMON_TEXT, 22936, 0x826CAA6C, 100, 0, 0),
            text(MENU_TEXT, -11100, 0x826CAA7C, 104, 0, 0),
            text(LABEL_TEXT, -26388, 0x826CAA94, 108, 11, 27),
            text(MENU_TEXT, -11040, 0x826CAAB4, 116, 10, 0),
        ],
        spawn: 0x826CAAE8,
        localize: 0x826CAAC0,
        temporary: 112,
        last_label_register: 28,
        detail_register: 26,
        menu_id_register: 25,
    },
    MenuButtonSpec {
        labels: [
            text(LABEL_TEXT, -26388, 0x826CAB18, 100, 0, 0),
            text(MENU_TEXT, -11100, 0x826CAB28, 104, 0, 0),
            text(MENU_TEXT, -11352, 0x826CAB40, 108, 11, 28),
            text(MENU_TEXT, -11008, 0x826CAB60, 116, 9, 0),
        ],
        spawn: 0x826CAB94,
        localize: 0x826CAB6C,
        temporary: 112,
        last_label_register: 26,
        detail_register: 25,
        menu_id_register: 24,
    },
    MenuButtonSpec {
        labels: [
            text(LABEL_TEXT, -26388, 0x826CABC4, 100, 0, 0),
            text(MENU_TEXT, -11100, 0x826CABD4, 104, 0, 0),
            text(MENU_TEXT, -11340, 0x826CABEC, 108, 11, 30),
            text(MENU_TEXT, -10992, 0x826CAC0C, 116, 8, 0),
        ],
        spawn: 0x826CAC40,
        localize: 0x826CAC18,
        temporary: 112,
        last_label_register: 27,
        detail_register: 26,
        menu_id_register: 25,
    },
];

#[repr(u8)]
pub enum MenuPopulationStep {
    CheckAccess,
    CheckExtraButton,
    AddButton,
    PrepareFormattedTitle,
    CheckProfiles,
    Finalize,
}

type PopulateMenu =
    unsafe extern "C" fn(*mut std::ffi::c_void, MenuPopulationStep, *const MenuButtonSpec) -> u8;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_populate(
    menu: *mut std::ffi::c_void,
    callback: PopulateMenu,
) {
    use MenuPopulationStep::*;
    let command = |phase| match callback(menu, phase, std::ptr::null()) {
        0 => Ok(false),
        1 => Ok(true),
        _ => Err(()),
    };
    let add = |index: usize| match callback(menu, AddButton, &BUTTONS[index]) {
        2 => Err(()),
        _ => Ok(()),
    };
    let populate = || -> Result<(), ()> {
        command(CheckAccess)?;
        add(0)?;
        if command(CheckExtraButton)? {
            add(1)?;
        }
        command(PrepareFormattedTitle)?;
        add(2)?;
        if command(CheckProfiles)? {
            add(3)?;
        }
        for index in 4..BUTTONS.len() {
            add(index)?;
        }
        command(Finalize)?;
        Ok(())
    };
    let _ = populate();
}

#[repr(u8)]
pub enum FrontMenuEventStep {
    LocaleChanged,
    OpenOverlay,
    CloseOverlay,
    BeginButton,
    MatchButton,
    ActivateButton,
}

#[repr(C)]
pub struct MenuAction {
    label: i64,
    compare_return: u32,
    action: u8,
}

const STOCK_MENU_ACTIONS: [MenuAction; 5] = [
    MenuAction {
        label: MENU_TEXT - 11400,
        compare_return: 0x826C848C,
        action: 0,
    },
    MenuAction {
        label: MENU_TEXT - 11388,
        compare_return: 0x826C8774,
        action: 1,
    },
    MenuAction {
        label: MENU_TEXT - 11376,
        compare_return: 0x826C8CF0,
        action: 2,
    },
    MenuAction {
        label: MENU_TEXT - 11352,
        compare_return: 0x826C8E40,
        action: 3,
    },
    MenuAction {
        label: MENU_TEXT - 11340,
        compare_return: 0x826C8F50,
        action: 4,
    },
];

type FrontMenuEventCallback =
    unsafe extern "C" fn(*mut std::ffi::c_void, FrontMenuEventStep, *const MenuAction) -> u8;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_event(
    event: u32,
    call: *mut std::ffi::c_void,
    dispatch: FrontMenuEventCallback,
) {
    use FrontMenuEventStep::*;
    let phase = |step| dispatch(call, step, std::ptr::null());
    match event {
        302 => {
            phase(LocaleChanged);
        }
        141 => {
            phase(OpenOverlay);
        }
        140 => {
            phase(CloseOverlay);
        }
        _ => {
            if phase(BeginButton) == 2 {
                return;
            }
            for action in &STOCK_MENU_ACTIONS {
                match dispatch(call, MatchButton, action) {
                    0 => {}
                    1 => {
                        dispatch(call, ActivateButton, action);
                        return;
                    }
                    _ => return,
                }
            }
        }
    }
}

#[repr(C)]
pub struct EmptyMenuLabelComparison {
    cursor: u64,
    difference: u64,
    right_byte: u32,
    equal: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_compare_label(
    base: *mut u8,
    mut name: u64,
    mut empty: u64,
) -> EmptyMenuLabelComparison {
    let storage = RecordStorage(base);
    loop {
        let a = storage.byte(name as u32, 0);
        let b = storage.byte(empty as u32, 0);
        let difference = u64::from(a).wrapping_sub(u64::from(b));
        if a != 0 {
            name = name.wrapping_add(1);
            empty = empty.wrapping_add(1);
        }
        if a == 0 || difference != 0 {
            return EmptyMenuLabelComparison {
                cursor: empty,
                difference,
                right_byte: u32::from(b),
                equal: difference == 0,
            };
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_reset_confirmation(base: *mut u8, menu: u32) {
    let storage = RecordStorage(base);
    storage.store(menu, 104, 0);
    storage.store(menu, 108, 0);
    storage.field(menu, 100).write_volatile(0);
}

#[repr(C)]
pub struct LocaleSelection {
    requested: u32,
    previous: u32,
    difference: u64,
    difference_clz: u32,
    changed: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_locale(base: *mut u8, event: u32) -> LocaleSelection {
    let storage = RecordStorage(base);
    let requested = storage.word(event, 8);
    let previous = storage.word(0x833197bc, 8);
    let difference = u64::from(previous).wrapping_sub(u64::from(requested));
    LocaleSelection {
        requested,
        previous,
        difference,
        difference_clz: (difference as u32).leading_zeros(),
        changed: previous != requested,
    }
}

type LocaleElementCallback =
    unsafe extern "C" fn(*mut std::ffi::c_void, u64, u32, u32, bool) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_refresh_locale_elements(
    base: *mut u8,
    list: u32,
    refresh: *mut std::ffi::c_void,
    callback: LocaleElementCallback,
) {
    let storage = RecordStorage(base);
    let mut cursor = u64::from(storage.word(list, 4));
    let mut end = storage.word(list, 8);
    let mut first = true;
    loop {
        let element = if cursor as u32 == end {
            0
        } else {
            storage.word(cursor as u32, 4)
        };
        if !callback(refresh, cursor, end, element, first) || cursor as u32 == end {
            break;
        }
        end = storage.word(list, 8);
        cursor = cursor.wrapping_add(12);
        first = false;
    }
}

#[repr(C)]
pub struct MenuSaveSpan {
    first: u32,
    end: u32,
    bytes: u64,
    count: i32,
    carry: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_save_span(base: *mut u8, list: u32) -> MenuSaveSpan {
    let memory = RecordStorage(base);
    let first = memory.word(list, 4);
    let end = memory.word(list, 8);
    let bytes = u64::from(end).wrapping_sub(u64::from(first));
    let delta = bytes as i32;
    MenuSaveSpan {
        first,
        end,
        bytes,
        count: delta >> 2,
        carry: delta < 0 && delta & 3 != 0,
    }
}

#[repr(C)]
pub struct MenuSaveLimit {
    difference: u64,
    signed_mask: i32,
    count: u64,
    carry: bool,
}

#[no_mangle]
pub extern "C" fn fable2_ui_front_menu_save_limit(count: i32) -> MenuSaveLimit {
    let difference = 6u64.wrapping_sub(count as u64);
    let delta = difference as i32;
    let signed_mask = delta >> 31;
    let count = (difference & signed_mask as u64).wrapping_add(count as u64);
    MenuSaveLimit {
        difference,
        signed_mask,
        count,
        carry: delta < 0 && delta & 0x7fff_ffff != 0,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_front_menu_save_layout(count: u32) -> u32 {
    match count {
        2 => 3,
        3..=4 => 2,
        _ => 1,
    }
}

#[repr(C)]
pub struct MenuSaveTemplate {
    descriptor: u32,
    widget: u32,
    old_value: u32,
    value: u32,
    depth: u32,
    dirty: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_save_template(
    base: *mut u8,
    object: u32,
) -> MenuSaveTemplate {
    let memory = RecordStorage(base);
    let mut state = MenuSaveTemplate {
        descriptor: 0,
        widget: 0,
        old_value: 0,
        value: 0,
        depth: 0,
        dirty: false,
    };
    if object != 0 {
        state.depth = 1;
        state.descriptor = memory.word(object, 4);
        if state.descriptor != 0 {
            state.depth = 2;
            state.widget = memory.word(state.descriptor, 0);
            if state.widget != 0 {
                state.depth = 3;
                state.value = memory.word(-2092302336i32 as u32, (-20352i32) as u32);
                state.old_value = memory.word(state.widget, 512);
                state.dirty = state.value != state.old_value;
                if state.dirty {
                    memory.field(state.widget, 548).write_volatile(1);
                    state.value = memory.word(-2092302336i32 as u32, (-20352i32) as u32);
                    memory.store(state.widget, 512, state.value);
                }
            }
        }
    }
    state
}

type SaveRowCallback = unsafe extern "C" fn(*mut std::ffi::c_void, u32, u64) -> bool;

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_visit_save_rows(
    base: *mut u8,
    menu: u32,
    count: u32,
    callback_context: *mut std::ffi::c_void,
    row: SaveRowCallback,
) {
    let memory = RecordStorage(base);
    for index in 0..count {
        let slot = u64::from(memory.word(menu, 64)) + u64::from(index);
        if !row(callback_context, index, slot) {
            return;
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_set_confirmation(
    base: *mut u8,
    menu: u32,
    clear_slot: bool,
) {
    let memory = RecordStorage(base);
    memory.field(menu, 100).write_volatile(1);
    memory.store(menu, 104, 0);
    memory.store(menu, 108, 2);
    if clear_slot {
        memory.store(menu, 112, 0);
    }
}

#[repr(C)]
pub struct MenuUserMask {
    index: u32,
    enabled: u32,
    flag: u32,
    matches: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_front_menu_user_mask(base: *mut u8) -> MenuUserMask {
    let memory = RecordStorage(base);
    let index = memory.word(MENU_STATE, 26932);
    let enabled = memory.word(MENU_STATE, 26840);
    let shift = index & 63;
    let flag = if shift < 32 { 1 << shift } else { 0 };
    MenuUserMask {
        index,
        enabled,
        flag,
        matches: enabled & flag != 0,
    }
}
