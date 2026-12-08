//! Text widget report grammar and formatting arguments.

use std::ffi::c_void;

use crate::ui_records::{fable2_ui_expand_float, RecordStorage};

const TEXT_DESCRIPTORS: i64 = -2_113_863_680;
const UI_FLOAT_CONSTANTS: u32 = 0x8200_0000;

#[repr(C)]
pub struct IntegerTemplate {
    base: i64,
    format: i64,
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_markup_integer_template(index: u32) -> IntegerTemplate {
    let (base, displacement) = match index {
        0 => (-2_113_273_856, 30_568),
        1 => (-2_113_273_856, 19_556),
        _ => (-2_113_929_216, 2_864),
    };
    IntegerTemplate {
        base,
        format: base + displacement,
    }
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_markup_string_member(address: u64) -> u64 {
    address.wrapping_add(4)
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_markup_default_value(base: *mut u8) -> f64 {
    fable2_ui_expand_float(RecordStorage(base).word(UI_FLOAT_CONSTANTS, 3080))
}

#[repr(C)]
pub struct ReportLine {
    kind: u32,
    stack: u32,
    prefix: i32,
    suffix: i32,
    open: u32,
    append_prefix: u32,
    append_value: u32,
    append_suffix: u32,
    append_newline: u32,
    borrow_buffer: u32,
    emit: u32,
    close: u32,
}

// Resume addresses keep each guest call site observable during the migration.
// The report builder itself decides which fragments and widget fields to emit.
const fn address(offset: u32) -> u32 {
    0x82c0_0000 + offset
}

const fn line(kind: u32, stack: u32, prefix: i32, suffix: i32, location: [u32; 8]) -> ReportLine {
    ReportLine {
        kind,
        stack,
        prefix,
        suffix,
        open: address(location[0]),
        append_prefix: address(location[1]),
        append_value: address(location[2]),
        append_suffix: address(location[3]),
        append_newline: address(location[4]),
        borrow_buffer: address(location[5]),
        emit: address(location[6]),
        close: address(location[7]),
    }
}

const HEADER: [ReportLine; 4] = [
    line(
        0,
        80,
        -21508,
        -21524,
        [
            0xbf08, 0xbf24, 0xbf2c, 0xbf34, 0xbf48, 0xbf54, 0xbf68, 0xbf70,
        ],
    ),
    line(
        1,
        80,
        -21540,
        -21556,
        [
            0xbf78, 0xbf94, 0xbf9c, 0xbfa4, 0xbfb0, 0xbfbc, 0xbfd0, 0xbfd8,
        ],
    ),
    line(
        2,
        80,
        -21572,
        -21592,
        [
            0xbfe0, 0xbffc, 0xc004, 0xc00c, 0xc018, 0xc024, 0xc038, 0xc040,
        ],
    ),
    line(
        3,
        80,
        -21600,
        -21612,
        [
            0xc048, 0xc064, 0xc06c, 0xc074, 0xc080, 0xc08c, 0xc0a0, 0xc0a8,
        ],
    ),
];
const DEFAULT_OPACITY: ReportLine = line(
    4,
    80,
    -21628,
    -21648,
    [
        0xc0bc, 0xc0d4, 0xc0e0, 0xc0e8, 0xc0f4, 0xc100, 0xc184, 0xc18c,
    ],
);
const WIDGET_OPACITY: ReportLine = line(
    5,
    80,
    -21628,
    -21648,
    [
        0xc118, 0xc148, 0xc150, 0xc158, 0xc164, 0xc170, 0xc184, 0xc18c,
    ],
);
const OPEN_WIDGET: ReportLine = line(
    6,
    80,
    -21664,
    0,
    [0xc194, 0xc1a8, 0, 0, 0xc1b4, 0xc1c0, 0xc1d4, 0xc1dc],
);
const CLOSE_WIDGET: ReportLine = line(
    7,
    80,
    -21680,
    0,
    [0xc208, 0xc21c, 0, 0, 0xc228, 0xc234, 0xc248, 0xc250],
);
const OPEN_MEMBERS: ReportLine = line(
    8,
    80,
    -21692,
    0,
    [0xc258, 0xc268, 0, 0, 0xc274, 0xc280, 0xc294, 0xc29c],
);
const MEMBER_HEADER: [ReportLine; 4] = [
    line(
        9,
        80,
        -21756,
        0,
        [0xc2e4, 0xc2f0, 0, 0, 0xc2fc, 0xc308, 0xc31c, 0xc324],
    ),
    line(
        10,
        88,
        -21744,
        -21736,
        [
            0xc32c, 0xc350, 0xc358, 0xc360, 0xc36c, 0xc378, 0xc38c, 0xc394,
        ],
    ),
    line(
        11,
        96,
        -21728,
        -21716,
        [
            0xc39c, 0xc3ac, 0xc3b4, 0xc3bc, 0xc3c8, 0xc3d4, 0xc3e8, 0xc3f0,
        ],
    ),
    line(
        12,
        104,
        -21664,
        0,
        [0xc3f8, 0xc404, 0, 0, 0xc410, 0xc41c, 0xc430, 0xc438],
    ),
];
const MEMBER_TRAILER: [ReportLine; 2] = [
    line(
        13,
        112,
        -21680,
        0,
        [0xc458, 0xc464, 0, 0, 0xc470, 0xc47c, 0xc490, 0xc498],
    ),
    line(
        14,
        120,
        -21704,
        0,
        [0xc4a0, 0xc4ac, 0, 0, 0xc4b8, 0xc4c4, 0xc4d8, 0xc4e0],
    ),
];
const CLOSE_MEMBERS: ReportLine = line(
    15,
    120,
    -21768,
    0,
    [0xc514, 0xc524, 0, 0, 0xc530, 0xc53c, 0xc550, 0xc558],
);

#[repr(C)]
pub struct ReportCallbacks {
    line: unsafe extern "C" fn(*mut c_void, *const ReportLine) -> bool,
    opacity: unsafe extern "C" fn(*mut c_void, *mut u32) -> bool,
    render_child: unsafe extern "C" fn(*mut c_void, u32, bool) -> bool,
    begin_members: unsafe extern "C" fn(*mut c_void, u32) -> bool,
    advance_member: unsafe extern "C" fn(*mut c_void, u32, u32, u32) -> bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_markup_report(
    base: *mut u8,
    widget: u32,
    context: *mut c_void,
    actions: &ReportCallbacks,
) {
    let memory = RecordStorage(base);
    let emit = |line| (actions.line)(context, line);
    if !HEADER.iter().all(|line| emit(line)) {
        return;
    }
    let mut opacity = 0;
    if !(actions.opacity)(context, &mut opacity) {
        return;
    }
    if !emit(if opacity == 0 {
        &DEFAULT_OPACITY
    } else {
        &WIDGET_OPACITY
    }) || !emit(&OPEN_WIDGET)
        || !(actions.render_child)(context, memory.word(widget, 4), false)
        || !emit(&CLOSE_WIDGET)
        || !emit(&OPEN_MEMBERS)
    {
        return;
    }

    let list = widget.wrapping_add(36);
    let mut member = memory.word(list, 0);
    if !(actions.begin_members)(context, member) {
        return;
    }
    while member != 0 {
        if !MEMBER_HEADER.iter().all(|line| emit(line))
            || !(actions.render_child)(context, memory.word(member, 0), true)
            || !MEMBER_TRAILER.iter().all(|line| emit(line))
        {
            return;
        }
        let owner = memory.word(member, 12);
        let next = if owner == list {
            memory.word(member, 4)
        } else {
            0
        };
        let next_owner = if next == 0 { 0 } else { memory.word(next, 12) };
        if !(actions.advance_member)(context, owner, next, next_owner) {
            return;
        }
        member = if next_owner == list { next } else { 0 };
    }
    emit(&CLOSE_MEMBERS);
}

#[no_mangle]
pub extern "C" fn fable2_ui_text_markup_descriptor(offset: i32) -> i64 {
    TEXT_DESCRIPTORS + i64::from(offset)
}
