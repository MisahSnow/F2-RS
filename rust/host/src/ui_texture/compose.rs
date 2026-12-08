//! Resample and composite the port's own keyboard prompts.

use super::byte_offset;

const CAP: usize = 64;
const CAP_BYTES: usize = 4 + CAP * CAP * 4;

fn resample(cap: &[u8], width: usize, height: usize) -> Vec<u8> {
    let mut pixels = vec![0; width * height * 4];
    let scale_x = CAP as f32 / width as f32;
    let scale_y = CAP as f32 / height as f32;
    for (index, pixel) in pixels.as_chunks_mut::<4>().0.iter_mut().enumerate() {
        let x = (index % width) as f32;
        let y = (index / width) as f32;
        let sample_x = (x + 0.5) * scale_x - 0.5;
        let sample_y = (y + 0.5) * scale_y - 0.5;
        let (x0, y0) = (sample_x as i32, sample_y as i32);
        let (fx, fy) = (sample_x - x0 as f32, sample_y - y0 as f32);
        let mut alpha = 0.0;
        let mut channels = [0.0; 3];
        for dy in 0..2 {
            for dx in 0..2 {
                let sx = (x0 + dx) as usize;
                let sy = (y0 + dy) as usize;
                if sx >= CAP || sy >= CAP {
                    continue;
                }
                let offset = 4 + byte_offset(sx, sy, CAP, 2);
                let weight =
                    (if dx == 0 { 1.0 - fx } else { fx }) * (if dy == 0 { 1.0 - fy } else { fy });
                let a = f32::from(cap[offset]);
                alpha += a * weight;
                for (channel, value) in channels.iter_mut().zip(&cap[offset + 1..offset + 4]) {
                    *channel += f32::from(*value) * (a / 255.0) * weight;
                }
            }
        }
        let a = (alpha + 0.5) as i32;
        pixel[0] = a.min(255) as u8;
        if a > 0 {
            for (channel, value) in pixel[1..].iter_mut().zip(channels) {
                *channel = (value * 255.0 / a as f32 + 0.5).min(255.0) as u8;
            }
        }
    }
    pixels
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_linear_keycap(
    cap: *const u8,
    width: usize,
    height: usize,
    output: *mut u8,
) {
    let cap = std::slice::from_raw_parts(cap, CAP_BYTES);
    let output = std::slice::from_raw_parts_mut(output, width * height * 4);
    output.copy_from_slice(&resample(cap, width, height));
    let (cx, cy) = ((width - 1) as f32 / 2.0, (height - 1) as f32 / 2.0);
    let radius = width.min(height) as f32 / 2.0 - 0.5;
    for (index, pixel) in output.as_chunks_mut::<4>().0.iter_mut().enumerate() {
        let x = (index % width) as f32 - cx;
        let y = (index / width) as f32 - cy;
        let distance = (x * x + y * y).sqrt();
        if distance > radius + 0.5 {
            *pixel = [0; 4];
        } else if distance > radius - 1.0 {
            *pixel = [255, 220, 231, 242];
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_inset_keycap(
    cap: *const u8,
    h_inset: i32,
    v_inset: i32,
    shift: i32,
    output: *mut u8,
) {
    let cap = std::slice::from_raw_parts(cap, CAP_BYTES);
    let output = std::slice::from_raw_parts_mut(output, CAP_BYTES);
    let width = (CAP as i32 - 2 * h_inset) as usize;
    let height = (CAP as i32 - 2 * v_inset) as usize;
    let pixels = resample(cap, width, height);
    output.fill(0);
    output[..4].copy_from_slice(&((CAP_BYTES - 4) as u32).to_be_bytes());
    for (index, pixel) in pixels.as_chunks::<4>().0.iter().enumerate() {
        let x = ((index % width) as i32 + h_inset + shift) as usize;
        let y = ((index / width) as i32 + v_inset) as usize;
        if pixel[0] != 0 && x < CAP && y < CAP {
            let offset = 4 + byte_offset(x, y, CAP, 2);
            output[offset..offset + 4].copy_from_slice(pixel);
        }
    }
}

fn over(dst: &mut [u8], src: &[u8]) {
    let a = u32::from(src[0]);
    if a == 0 {
        return;
    }
    if a == 255 {
        dst.copy_from_slice(src);
        return;
    }
    let retained = u32::from(dst[0]) * (255 - a);
    let alpha = a + retained / 255;
    for (destination, &source) in dst[1..].iter_mut().zip(&src[1..]) {
        let mix = u32::from(source) * a + u32::from(*destination) * retained / 255;
        *destination = (mix * 255 / alpha) as u8;
    }
    dst[0] = alpha as u8;
}

#[repr(C)]
pub struct AtlasRegion {
    atlas_width: u32,
    atlas_height: u32,
    patch_width: u32,
    patch_height: u32,
    origin_x: i32,
    origin_y: i32,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_compose_keycap(
    atlas: *mut u8,
    atlas_len: usize,
    patch: *const u8,
    patch_len: usize,
    region: AtlasRegion,
    blend: bool,
) {
    if patch_len == 0 || atlas_len == 0 {
        return;
    }
    let atlas = std::slice::from_raw_parts_mut(atlas, atlas_len);
    let patch = std::slice::from_raw_parts(patch, patch_len);
    for y in 0..region.patch_height as usize {
        for x in 0..region.patch_width as usize {
            let px = (i64::from(region.origin_x) + x as i64) as usize;
            let py = (i64::from(region.origin_y) + y as i64) as usize;
            if px >= region.atlas_width as usize || py >= region.atlas_height as usize {
                continue;
            }
            let source = if blend {
                (y * region.patch_width as usize + x) * 4
            } else {
                4 + byte_offset(x, y, region.patch_width as usize, 2)
            };
            let dest = 4 + byte_offset(px, py, region.atlas_width as usize, 2);
            let Some(src) = patch.get(source..source + 4) else {
                continue;
            };
            let Some(dst) = atlas.get_mut(dest..dest + 4) else {
                continue;
            };
            if blend {
                over(dst, src);
            } else {
                dst.copy_from_slice(src);
            }
        }
    }
}
