//! Geometry for the native HUD and menu compatibility layer.

use std::cell::RefCell;

const WIDE: f32 = 16.0 / 9.0;
const NATIVE_STRIDE: usize = 64;
const PANEL_STRIDE: usize = 72;
const GLYPH_STRIDE: usize = 20;
const VERTICES: usize = 4;

fn load(vertices: &[u8], offset: usize) -> f32 {
    f32::from_be_bytes(vertices[offset..][..4].try_into().unwrap())
}

fn store(vertices: &mut [u8], offset: usize, value: f32) {
    vertices[offset..][..4].copy_from_slice(&value.to_be_bytes());
}

fn update(vertices: &mut [u8], offset: usize, transform: impl FnOnce(f32) -> f32) {
    let previous = load(vertices, offset);
    store(vertices, offset, transform(previous));
}

fn fit_native_quad(quad: &mut [u8], aspect: f32, enabled: bool, power: f64) -> bool {
    let (offset, scale) = if enabled && aspect > WIDE + 0.01 {
        (0, f64::from(WIDE / aspect).powf(power) as f32)
    } else if enabled && aspect > 0.0 && aspect < WIDE {
        (8, aspect / WIDE)
    } else {
        return false;
    };
    for vertex in quad.as_chunks_mut::<NATIVE_STRIDE>().0 {
        update(vertex, offset, |value| value * scale);
    }
    offset == 0
}

fn project_loading_widget(quad: &mut [u8], bounds: [f32; 4], aspect: f32) {
    // The overlay is one unit from the front menu camera. Its vertical
    // half-angle is 5.1 degrees, so tan(5.1 degrees) gives the visible extent.
    let vertical = 0.089_247_62;
    let horizontal = vertical * if aspect > 0.0 { aspect } else { WIDE };
    let [left, top, right, bottom] = bounds;
    let corners = [(left, bottom), (right, bottom), (left, top), (right, top)];
    for (vertex, (x, y)) in quad
        .as_chunks_mut::<NATIVE_STRIDE>()
        .0
        .iter_mut()
        .zip(corners)
    {
        let w = load(vertex, 12);
        store(vertex, 0, (x / 640.0 - 1.0) * horizontal * w);
        store(vertex, 8, (1.0 - y / 360.0) * vertical * w);
    }
}

#[derive(Default)]
struct PanelEdges {
    material: u32,
    remaining: u8,
    depth: f32,
    x: [f32; 2],
    y: [f32; 2],
}

impl PanelEdges {
    fn matches(&mut self, quad: &[u8], material: u32) -> bool {
        let u = load(quad, 48);
        let v = load(quad, 52);
        let depth = load(quad, 4);
        // The center piece supplies common coordinates for the eight edge pieces
        // submitted after it. Consume those slots even if a draw uses another material.
        if u == 0.117
            && v == 0.758
            && load(quad, 3 * PANEL_STRIDE + 48) == 0.133
            && load(quad, 3 * PANEL_STRIDE + 52) == 0.742
        {
            *self = Self {
                material,
                remaining: 8,
                depth,
                x: [load(quad, 0), load(quad, PANEL_STRIDE)],
                y: [load(quad, 8), load(quad, 2 * PANEL_STRIDE + 8)],
            };
            return false;
        }
        if self.remaining == 0 {
            return false;
        }
        self.remaining -= 1;
        if material != self.material || depth != self.depth {
            return false;
        }
        (v == 0.75 && (u == 0.016 || u == 0.014 || u == 0.125))
            || (u == 0.121 && (v == 0.748 || (v - 0.859).abs() < 0.00001))
    }

    fn correct(&self, quad: &mut [u8], scale: f32, offset: f32, join: bool) {
        for vertex in quad.as_chunks_mut::<PANEL_STRIDE>().0 {
            let x = load(vertex, 0);
            if join {
                store(vertex, 0, join_edge(x, self.x));
                update(vertex, 8, |y| join_edge(y, self.y));
            } else {
                let scaled = x * scale;
                store(
                    vertex,
                    0,
                    if offset == 0.0 {
                        scaled
                    } else {
                        scaled + offset
                    },
                );
            }
        }
    }
}

fn join_edge(value: f32, edges: [f32; 2]) -> f32 {
    // One unit spans 100 authored pixels. Join within a quarter of a pixel.
    edges
        .into_iter()
        .find(|edge| (value - edge).abs() <= 0.0025)
        .unwrap_or(value)
}

fn clip_glyph_gutters(vertices: &mut [u8]) {
    for quad in vertices.as_chunks_mut::<{ GLYPH_STRIDE * VERTICES }>().0 {
        let u0 = load(quad, 12);
        let v0 = load(quad, 16);
        let u1 = load(quad, 2 * GLYPH_STRIDE + 12);
        let v1 = load(quad, 2 * GLYPH_STRIDE + 16);
        // The first two atlas rows and the start of row three have blank
        // gutters around their glyphs. Restrict the crop to those cells.
        let ascii =
            v0 == 1.0 / 256.0 || v0 == 29.0 / 256.0 || (v0 == 57.0 / 256.0 && u1 <= 63.0 / 512.0);
        if !ascii || ((v1 - v0) * 256.0 - 27.0).abs() > 0.01 || u1 - u0 < 2.0 / 512.0 {
            continue;
        }
        let dx = (load(quad, 2 * GLYPH_STRIDE) - load(quad, 0)) * (0.65 / 512.0) / (u1 - u0);
        let dy = (load(quad, 2 * GLYPH_STRIDE + 4) - load(quad, 4)) * (1.0 / 256.0) / (v1 - v0);
        for (index, vertex) in quad
            .as_chunks_mut::<GLYPH_STRIDE>()
            .0
            .iter_mut()
            .enumerate()
        {
            let x_sign = if index < 2 { 1.0 } else { -1.0 };
            let y_inset = if index == 0 || index == 3 { 0.65 } else { -1.5 };
            update(vertex, 0, |x| x + x_sign * dx);
            update(vertex, 4, |y| y + y_inset * dy);
            update(vertex, 12, |u| u + x_sign * (0.65 / 512.0));
            update(vertex, 16, |v| v + y_inset / 256.0);
        }
    }
}

thread_local! {
    static PANEL: RefCell<PanelEdges> = RefCell::new(PanelEdges::default());
}

// The adapter supplies whole vertex records, after resolving guest addresses
// and identifying the relevant draw call. No guest context crosses the ABI.
#[no_mangle]
pub unsafe extern "C" fn fable2_ui_fit_quad(
    vertices: *mut u8,
    aspect: f32,
    enabled: bool,
    power: f64,
) -> bool {
    fit_native_quad(
        std::slice::from_raw_parts_mut(vertices, NATIVE_STRIDE * VERTICES),
        aspect,
        enabled,
        power,
    )
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_project_loading_widget(
    vertices: *mut u8,
    left: f32,
    top: f32,
    right: f32,
    bottom: f32,
    aspect: f32,
) {
    project_loading_widget(
        std::slice::from_raw_parts_mut(vertices, NATIVE_STRIDE * VERTICES),
        [left, top, right, bottom],
        aspect,
    );
}

#[no_mangle]
pub extern "C" fn fable2_ui_fit_text(x: f64, aspect: f32, enabled: bool, power: f64) -> f64 {
    if enabled && aspect > WIDE + 0.01 {
        640.0 + (x - 640.0) * f64::from(WIDE / aspect).powf(power)
    } else {
        x
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_panel_matches(vertices: *const u8, material: u32) -> bool {
    let quad = std::slice::from_raw_parts(vertices, PANEL_STRIDE * VERTICES);
    PANEL.with(|state| state.borrow_mut().matches(quad, material))
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_correct_modal(
    vertices: *mut u8,
    scale: f32,
    offset: f32,
    join: bool,
) {
    let quad = std::slice::from_raw_parts_mut(vertices, PANEL_STRIDE * VERTICES);
    PANEL.with(|state| state.borrow().correct(quad, scale, offset, join));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_clip_glyph_gutters(vertices: *mut u8, count: u32) {
    if count == 0 || count > 256 || !count.is_multiple_of(VERTICES as u32) {
        return;
    }
    clip_glyph_gutters(std::slice::from_raw_parts_mut(
        vertices,
        count as usize * GLYPH_STRIDE,
    ));
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn loading_widget_preserves_depth_and_texture_and_fits_the_canvas() {
        let mut quad = [0x34; NATIVE_STRIDE * VERTICES];
        for (index, vertex) in quad
            .as_chunks_mut::<NATIVE_STRIDE>()
            .0
            .iter_mut()
            .enumerate()
        {
            store(vertex, 12, (index + 1) as f32);
        }
        let before = quad;
        project_loading_widget(&mut quad, [0.0, 360.0, 640.0, 720.0], 32.0 / 9.0);
        assert!(fit_native_quad(&mut quad, 32.0 / 9.0, true, 1.0));
        for (index, (x, y)) in [
            (-0.089_247_62 * WIDE, -0.089_247_62),
            (0.0, -0.089_247_62),
            (-0.089_247_62 * WIDE, 0.0),
            (0.0, 0.0),
        ]
        .into_iter()
        .enumerate()
        {
            let offset = index * NATIVE_STRIDE;
            let w = (index + 1) as f32;
            assert!((load(&quad, offset) - x * w).abs() < 0.000_001);
            assert!((load(&quad, offset + 8) - y * w).abs() < 0.000_001);
            assert_eq!(
                &quad[offset + 4..offset + 8],
                &before[offset + 4..offset + 8]
            );
            assert_eq!(
                &quad[offset + 12..offset + NATIVE_STRIDE],
                &before[offset + 12..offset + NATIVE_STRIDE]
            );
        }
    }
}
