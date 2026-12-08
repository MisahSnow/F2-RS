//! Text container links, glyph lookup bounds, and renderer argument storage.

use crate::ui_records::{fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage};

const TYPES: i64 = -2_113_863_680;
const TEXT_TREE: i64 = TYPES - 21_216;

#[repr(C)]
pub struct TreeDescriptors {
    base: i64,
    object: i64,
    inner: i64,
    tree: i64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_route_open_tree(
    base: *mut u8,
    object: u32,
) -> TreeDescriptors {
    let memory = RecordStorage(base);
    let table = TYPES - 21_148;
    let inner = TYPES - 23_564;
    memory.store(object, 0, table as u32);
    memory.store(object, 8, 0);
    memory.store(object, 4, inner as u32);
    for offset in (12..=36).step_by(4) {
        memory.store(object, offset, 0);
    }
    memory.store(object, 40, TEXT_TREE as u32);
    TreeDescriptors {
        base: TYPES,
        object: table,
        inner,
        tree: TEXT_TREE,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_route_init_tree(base: *mut u8, object: u32) {
    let memory = RecordStorage(base);
    memory.store(object, 40, TEXT_TREE as u32);
    memory.store(object, 52, 0);
    memory.store(object, 56, 0);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_route_glyph_query(
    base: *mut u8,
    stack: u32,
    key: u32,
    scale: f64,
) {
    let memory = RecordStorage(base);
    memory.store(stack, 156, key);
    memory.store(stack, 164, fable2_ui_float_bits(scale));
}

#[repr(C)]
pub struct GlyphBound {
    tested: f64,
    source: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_font_route_glyph_bound(
    base: *mut u8,
    node: u32,
    query_scale: u64,
    scale: f64,
) -> GlyphBound {
    let memory = RecordStorage(base);
    let low = fable2_ui_expand_float(memory.word(node, 16));
    if scale > low {
        let high = fable2_ui_expand_float(memory.word(node, 20));
        return GlyphBound {
            tested: high,
            source: if scale < high {
                query_scale
            } else {
                u64::from(node) + 20
            },
        };
    }
    GlyphBound {
        tested: low,
        source: u64::from(node) + 16,
    }
}
