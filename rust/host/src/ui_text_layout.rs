//! Glyph measurements, text placement, and retained layout records.

use crate::ui_flow::{fable2_ui_glyph_interpolate, GlyphInterpolation};
use crate::ui_records::{
    fable2_ui_append_link, fable2_ui_expand_float, fable2_ui_float_bits, RecordStorage,
};
use crate::ui_text_resources::{
    fable2_ui_text_resources_next, fable2_ui_text_resources_read_vector,
    fable2_ui_text_resources_write_vector,
};

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_set_flag(
    base: *mut u8,
    object: u32,
    offset: u32,
    value: u8,
) {
    RecordStorage(base)
        .field(object, offset)
        .write_volatile(value);
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_flag(base: *mut u8, object: u32, field: u32) -> u8 {
    RecordStorage(base).byte(object, field)
}

#[repr(C)]
pub struct Position {
    x: f64,
    y: f64,
    z: f64,
    flags: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_position(
    base: *mut u8,
    object: u32,
    stack: u32,
    vector: *const u8,
) -> Position {
    let memory = RecordStorage(base);
    let flags = memory.word(object, 0);
    let scratch = stack.wrapping_sub(16);
    fable2_ui_text_resources_write_vector(base, scratch, vector);
    memory.store(object, 0, flags | 2048);
    let x = fable2_ui_expand_float(memory.word(scratch, 0));
    fable2_ui_text_resources_write_vector(base, scratch, vector);
    let y = fable2_ui_expand_float(memory.word(scratch, 4));
    let scratch = stack.wrapping_sub(32);
    fable2_ui_text_resources_write_vector(base, scratch, vector);
    let z = fable2_ui_expand_float(memory.word(scratch, 8));
    memory.store(object, 20, fable2_ui_float_bits(x));
    memory.store(object, 28, fable2_ui_float_bits(z));
    memory.store(object, 24, fable2_ui_float_bits(y));
    Position { x, y, z, flags }
}

#[repr(C)]
pub struct GlyphRange {
    first: f64,
    last: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_glyph_range(
    base: *mut u8,
    node: u32,
    first: u32,
    last: u32,
) -> GlyphRange {
    let memory = RecordStorage(base);
    let a = fable2_ui_expand_float(memory.word(node, 16));
    memory.store(first, 0, fable2_ui_float_bits(a));
    let b = fable2_ui_expand_float(memory.word(node, 20));
    memory.store(last, 0, fable2_ui_float_bits(b));
    GlyphRange { first: a, last: b }
}

#[repr(C)]
pub struct GlyphSpan {
    start: u32,
    span: u32,
    elapsed: u64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_glyph_span(
    base: *mut u8,
    font: u32,
    node: u32,
) -> GlyphSpan {
    let memory = RecordStorage(base);
    let position = memory.word(font, 648);
    let start = memory.word(node, 24);
    let span = memory.word(node, 28);
    let elapsed = u64::from(position).wrapping_sub(u64::from(start));
    GlyphSpan {
        start,
        span,
        elapsed,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_glyph_value(
    base: *mut u8,
    node: u32,
    destination: u32,
) -> f64 {
    let memory = RecordStorage(base);
    let value = fable2_ui_expand_float(memory.word(node, 36));
    memory.store(destination, 0, fable2_ui_float_bits(value));
    value
}

#[repr(C)]
pub struct GlyphMeasurement {
    metrics: GlyphInterpolation,
    end: f64,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_measure_glyph(
    base: *mut u8,
    node: u32,
    destination: u32,
    scratch: u32,
    span: u32,
    elapsed: u32,
) -> GlyphMeasurement {
    let memory = RecordStorage(base);
    let from = f32::from_bits(memory.word(node, 32));
    let to = f32::from_bits(memory.word(node, 36));
    let end = fable2_ui_expand_float(to.to_bits());
    memory.store_wide(scratch, 0, u64::from(span));
    memory.store_wide(scratch, 0, u64::from(elapsed));
    let metrics = fable2_ui_glyph_interpolate(from, to, span, elapsed);
    memory.store(destination, 0, metrics.position.to_bits());
    GlyphMeasurement { metrics, end }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_redirect(
    base: *mut u8,
    list: u32,
    original: u32,
    replacement: u32,
) -> u32 {
    let memory = RecordStorage(base);
    let mut item = memory.word(list, 0);
    let mut tested = 0;
    while item != 0 {
        let next = fable2_ui_text_resources_next(base, item, list, 96);
        tested = memory.word(item, 128);
        if tested == original {
            memory.store(item, 128, replacement);
        }
        item = if next.next_owner == list {
            next.next
        } else {
            0
        };
    }
    tested
}

#[repr(C)]
pub struct AppendState {
    tested: u32,
    tail: u32,
    existing: bool,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_append(
    base: *mut u8,
    list: u32,
    item: u32,
    link: u32,
) -> AppendState {
    let state = fable2_ui_append_link(base, list, item, link, false);
    AppendState {
        tested: if state.used_existing_tail {
            state.previous_tail
        } else {
            state.tested
        },
        tail: state.tail_after_link,
        existing: state.used_existing_tail,
    }
}

#[repr(C)]
pub struct Pair {
    first: u32,
    second: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_assign_pair(
    base: *mut u8,
    out: u32,
    input: u32,
) -> Pair {
    let memory = RecordStorage(base);
    let reference = memory.word(input, 4);
    memory.store(out, 4, reference);
    let data = memory.word(input, 0);
    memory.store(out, 0, data);
    Pair {
        first: data,
        second: reference,
    }
}

#[repr(C)]
pub struct Binding {
    dirty: u8,
    primary: u32,
    secondary: u32,
    first_owner: u32,
    second_owner: u32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_mirror_binding(
    base: *mut u8,
    view: u32,
    object: u32,
) -> Binding {
    let memory = RecordStorage(base);
    let dirty = memory.byte(object, 168);
    memory.field(view, 16).write_volatile(dirty);
    let first_owner = memory.word(object, 132);
    let primary = memory.word(object, 160);
    memory.store(first_owner, 8, primary);
    let second_owner = memory.word(object, 132);
    let secondary = memory.word(object, 164);
    memory.store(second_owner, 12, secondary);
    Binding {
        dirty,
        primary,
        secondary,
        first_owner,
        second_owner,
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_advance_frame(
    base: *mut u8,
    layout: u32,
    increment: u32,
) -> u64 {
    let memory = RecordStorage(base);
    let width = u64::from(memory.word(layout, 648)).wrapping_add(u64::from(increment));
    memory.store(layout, 648, width as u32);
    width
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_text_layout_vectors(
    base: *mut u8,
    layout: u32,
    first: *mut u8,
    second: *mut u8,
    third: *mut u8,
) -> f64 {
    let scalar = fable2_ui_expand_float(RecordStorage(base).word(layout, 640));
    fable2_ui_text_resources_read_vector(base, layout.wrapping_add(624), third);
    fable2_ui_text_resources_read_vector(base, layout.wrapping_add(608), second);
    fable2_ui_text_resources_read_vector(base, layout.wrapping_add(592), first);
    scalar
}
