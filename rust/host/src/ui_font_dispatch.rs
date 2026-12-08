//! Text renderer state, resource binding, and render-object ownership.

use crate::ui_records::{fable2_ui_expand_float, RecordStorage};
use crate::ui_text_resources::fable2_ui_text_resources_write_vector;

const UI_GLOBALS: i64 = -2_093_809_664;
const FONT_RENDERER: u32 = 19_764;
const TYPES: i64 = -2_113_863_680;
const FLOATS: u32 = 0x8200_0000;

#[repr(C)]
pub struct Renderer {
    globals: i64,
    renderer: u32,
    zeros: u32,
    present: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_renderer(base: *mut u8) -> Renderer {
    let renderer = RecordStorage(base).word(UI_GLOBALS as u32, FONT_RENDERER);
    Renderer {
        globals: UI_GLOBALS,
        renderer,
        zeros: renderer.leading_zeros(),
        present: renderer != 0,
    }
}

#[repr(C)]
pub struct ObjectTables {
    base: i64,
    table: i64,
    inner: i64,
    owned: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_initialize(
    base: *mut u8,
    object: u32,
    lanes: *const u8,
) -> ObjectTables {
    let memory = RecordStorage(base);
    let table = TYPES - 21_408;
    let inner = TYPES - 21_476;
    memory.store(object, 0, table as u32);
    memory.store(object, 8, 0);
    memory.store(object, 4, inner as u32);
    for offset in (12..=40).step_by(4) {
        memory.store(object, offset, 0);
    }
    fable2_ui_text_resources_write_vector(base, object.wrapping_add(48), lanes);
    memory.store(object, 8, object);
    ObjectTables {
        base: TYPES,
        table,
        inner,
        owned: 0,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_destroy(
    base: *mut u8,
    object: u32,
    outer: bool,
) -> ObjectTables {
    let memory = RecordStorage(base);
    let (offset, table, owned) = if outer {
        (0, TYPES - 21_400, memory.word(object, 4))
    } else {
        (44, TYPES - 23_676, 0)
    };
    memory.store(object, offset, table as u32);
    ObjectTables {
        base: TYPES,
        table,
        inner: 0,
        owned,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_bind(
    base: *mut u8,
    object: u32,
    owner: u32,
    primary: u32,
    secondary: u32,
) -> bool {
    let memory = RecordStorage(base);
    memory.store(object, 12, secondary);
    memory.store(object, 4, owner);
    memory.store(object, 8, primary);
    primary != 0
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_limit(base: *mut u8, maximum: bool) -> f64 {
    let offset = if maximum { 3080 } else { 3084 };
    fable2_ui_expand_float(RecordStorage(base).word(FLOATS, offset))
}

#[repr(C)]
pub struct ScalarBinding {
    source: u32,
    flags: u32,
    resource: u32,
    enabled: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_dispatch_scalar(
    base: *mut u8,
    object: u32,
) -> ScalarBinding {
    let memory = RecordStorage(base);
    let source = memory.word(object, 4);
    let flags = if source == 0 {
        0
    } else {
        memory.word(object, 16)
    };
    let enabled = source != 0 && flags & 1 == 0;
    let resource = if enabled { memory.word(object, 20) } else { 0 };
    ScalarBinding {
        source,
        flags,
        resource,
        enabled,
    }
}
