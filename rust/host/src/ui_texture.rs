//! Decode existing GUI texture banks into BC3 blocks or tiled ARGB pixels.

mod compose;
mod entropy;

const HEADER: usize = 48;

fn byte_offset(x: usize, y: usize, pitch: usize, log_bpp: usize) -> usize {
    // Xenia's Xenos tiled layout. See thirdparty/XenosTiling/LICENSE.txt.
    let macrotile = ((x >> 5) + (y >> 5) * (pitch >> 5)) << (7 + log_bpp);
    let microtile = ((x & 7) + ((y & 14) << 2)) << log_bpp;
    let offset = macrotile + ((microtile & !15) << 1) + (microtile & 15) + ((y & 1) << 4);
    let bank = (((y & 8) >> 2) + (x >> 3)) & 3;
    ((offset & !511) << 3) + ((y & 16) << 7) + ((offset & 448) << 2) + (bank << 6) + (offset & 63)
}

fn endpoints(block: &[u8; 8]) -> [u16; 2] {
    [
        u16::from_le_bytes([block[0], block[1]]),
        u16::from_le_bytes([block[2], block[3]]),
    ]
}

fn palette565(first: u16, second: u16) -> [[u8; 4]; 4] {
    let rgb = |value: u16| {
        [
            (((value >> 11) * 255 + 15) / 31) as u8,
            ((((value >> 5) & 63) * 255 + 31) / 63) as u8,
            (((value & 31) * 255 + 15) / 31) as u8,
        ]
    };
    let rgb0 = rgb(first);
    let rgb1 = rgb(second);
    let mut palette = [[0; 4]; 4];
    palette[0][0] = 255;
    palette[1][0] = 255;
    palette[2][0] = 255;
    palette[0][1..].copy_from_slice(&rgb0);
    palette[1][1..].copy_from_slice(&rgb1);
    if first > second {
        palette[3][0] = 255;
        for (channel, (&a, &b)) in rgb0.iter().zip(&rgb1).enumerate() {
            let (a, b) = (u16::from(a), u16::from(b));
            palette[2][1 + channel] = ((2 * a + b + 1) / 3) as u8;
            palette[3][1 + channel] = ((a + 2 * b + 1) / 3) as u8;
        }
    } else {
        for (channel, (&a, &b)) in rgb0.iter().zip(&rgb1).enumerate() {
            palette[2][1 + channel] = ((u16::from(a) + u16::from(b)) >> 1) as u8;
        }
    }
    palette
}

fn expand_bc1(block: &[u8; 8]) -> [[u8; 4]; 16] {
    let [first, second] = endpoints(block);
    let palette = palette565(first, second);
    let select = u32::from_le_bytes(block[4..].try_into().unwrap());
    std::array::from_fn(|i| palette[((select >> (2 * i)) & 3) as usize])
}

fn alpha_ramp(first: u8, second: u8) -> [u8; 8] {
    let mut ramp = [first, second, 0, 0, 0, 0, 0, 255];
    let mut interpolate = |steps: u16| {
        for i in 1..steps {
            ramp[usize::from(i) + 1] =
                (((steps - i) * u16::from(first) + i * u16::from(second) + steps / 2) / steps)
                    as u8;
        }
    };
    interpolate(if first > second { 7 } else { 5 });
    ramp
}

fn expand_bc4(block: &[u8; 8]) -> [u8; 16] {
    let ramp = alpha_ramp(block[0], block[1]);
    let mut indices = [0; 8];
    indices[..6].copy_from_slice(&block[2..]);
    let select = u64::from_le_bytes(indices);
    std::array::from_fn(|i| ramp[((select >> (3 * i)) & 7) as usize])
}

fn word(bytes: &[u8], at: usize) -> Option<usize> {
    Some(u32::from_be_bytes(*bytes.get(at..)?.first_chunk::<4>()?) as usize)
}

struct Texture<'a> {
    compression: usize,
    colour: &'a [u8],
    alpha: Option<&'a [u8]>,
}

impl<'a> Texture<'a> {
    fn parse(bytes: &'a [u8]) -> Option<Self> {
        let colour_len = word(bytes, 8)?;
        if word(bytes, 4)? != HEADER || colour_len == 0 || colour_len > i32::MAX as usize {
            return None;
        }
        let colour = bytes.get(HEADER..HEADER.checked_add(colour_len)?)?;
        let alpha = if matches!(word(bytes, 12)?, 2..=4) {
            let alpha_offset = word(bytes, 16)?;
            let alpha_len = word(bytes, 20)?;
            bytes.get(alpha_offset..alpha_offset.checked_add(alpha_len)?)
        } else {
            None
        };
        Some(Self {
            compression: word(bytes, 0)?,
            colour,
            alpha,
        })
    }
}

fn swap_words(input: &[u8], output: &mut [u8]) {
    for (input, output) in input
        .as_chunks::<2>()
        .0
        .iter()
        .zip(output.as_chunks_mut::<2>().0)
    {
        output.copy_from_slice(&[input[1], input[0]]);
    }
}

fn decode_bc3(texture: &Texture<'_>, width: usize, height: usize, output: &mut [u8]) -> Option<()> {
    if !width.is_multiple_of(4) || !height.is_multiple_of(4) {
        return None;
    }
    let count = width / 4 * (height / 4);
    let output = output.get_mut(..count * 16)?;
    if texture.compression == 7 {
        swap_words(texture.colour.get(..output.len())?, output);
        return Some(());
    }
    if !matches!(texture.compression, 1 | 11) {
        return None;
    }
    let colour = entropy::colour_plane(texture.colour)?;
    if colour.width != width || colour.height != height {
        return None;
    }
    let alpha = texture
        .alpha
        .and_then(|bytes| entropy::alpha_plane(bytes, count));
    for (i, block) in output.as_chunks_mut::<16>().0.iter_mut().enumerate() {
        if let Some(alpha) = &alpha {
            block[..8].copy_from_slice(&alpha[i]);
        } else {
            block[..8].copy_from_slice(&[255, 255, 0, 0, 0, 0, 0, 0]);
        }
        block[8..].copy_from_slice(&colour.blocks[i]);
    }
    Some(())
}

fn put_block(
    output: &mut [u8],
    width: usize,
    height: usize,
    index: usize,
    colour: &[u8; 8],
    alpha: Option<&[u8; 8]>,
) {
    let columns = width.div_ceil(4);
    let tile_x = index % columns * 4;
    let tile_y = index / columns * 4;
    let mut pixels = expand_bc1(colour);
    if let Some(alpha) = alpha {
        for (pixel, value) in pixels.iter_mut().zip(expand_bc4(alpha)) {
            pixel[0] = value;
        }
    }
    for (i, pixel) in pixels.iter().enumerate() {
        let x = tile_x + i % 4;
        let y = tile_y + i / 4;
        if x < width && y < height {
            let offset = (y * width + x) * 4;
            output[offset..offset + 4].copy_from_slice(pixel);
        }
    }
}

fn decode_tiled(
    texture: &Texture<'_>,
    width: usize,
    height: usize,
    output: &mut [u8],
) -> Option<()> {
    let len = width * height * 4;
    let mut linear = vec![0; len];
    if texture.compression == 7 {
        let count = width.div_ceil(4) * height.div_ceil(4);
        let raw = texture.colour.get(..count * 16)?;
        for (index, block) in raw.as_chunks::<16>().0.iter().enumerate() {
            let mut restored = [0; 16];
            swap_words(block, &mut restored);
            let (alpha, colour) = restored.split_at(8);
            put_block(
                &mut linear,
                width,
                height,
                index,
                colour.try_into().unwrap(),
                alpha.try_into().ok(),
            );
        }
    } else {
        if !matches!(texture.compression, 1..=4) {
            return None;
        }
        let colour = entropy::colour_plane(texture.colour)?;
        if colour.width * colour.height * 4 > len {
            return None;
        }
        let alpha = texture
            .alpha
            .and_then(|bytes| entropy::alpha_plane(bytes, colour.blocks.len()));
        for (index, block) in colour.blocks.iter().enumerate() {
            put_block(
                &mut linear,
                colour.width,
                colour.height,
                index,
                block,
                alpha.as_ref().map(|blocks| &blocks[index]),
            );
        }
    }
    output
        .get_mut(..4)?
        .copy_from_slice(&(len as u32).to_be_bytes());
    for y in 0..height {
        for x in 0..width {
            let source = (y * width + x) * 4;
            let target = 4 + byte_offset(x, y, width, 2);
            output
                .get_mut(target..target + 4)?
                .copy_from_slice(&linear[source..source + 4]);
        }
    }
    Some(())
}

fn encode_bc3(input: &[u8; 64]) -> [u8; 16] {
    let mut encoded = [0; 16];
    let pixels = input.as_chunks::<4>().0;
    let amin = pixels.iter().map(|pixel| pixel[0]).min().unwrap();
    let amax = pixels.iter().map(|pixel| pixel[0]).max().unwrap();
    encoded[..2].copy_from_slice(&[amax, amin]);
    if amax > amin {
        let ramp = alpha_ramp(amax, amin);
        let mut select = 0_u64;
        for (i, pixel) in pixels.iter().enumerate() {
            let nearest = (0..8).min_by_key(|&k| ramp[k].abs_diff(pixel[0])).unwrap();
            select |= (nearest as u64) << (3 * i);
        }
        encoded[2..8].copy_from_slice(&select.to_le_bytes()[..6]);
    }

    let visible = amax != 0;
    let mut low = [255; 3];
    let mut high = [0; 3];
    for pixel in pixels.iter().filter(|pixel| !visible || pixel[0] != 0) {
        for channel in 0..3 {
            low[channel] = low[channel].min(pixel[channel + 1]);
            high[channel] = high[channel].max(pixel[channel + 1]);
        }
    }
    let to_565 = |colour: [u8; 3]| {
        let [r, g, b] = colour.map(u16::from);
        (((r * 31 + 127) / 255) << 11) | (((g * 63 + 127) / 255) << 5) | ((b * 31 + 127) / 255)
    };
    let first = to_565(high);
    let second = to_565(low);
    encoded[8..10].copy_from_slice(&first.to_le_bytes());
    encoded[10..12].copy_from_slice(&second.to_le_bytes());
    if first != second {
        let palette = palette565(first, second);
        let mut select = 0_u32;
        for (i, pixel) in pixels.iter().enumerate() {
            let nearest = (0..4)
                .min_by_key(|&k| {
                    (1..4)
                        .map(|c| i32::from(pixel[c]) - i32::from(palette[k][c]))
                        .map(|difference| difference * difference)
                        .sum::<i32>()
                })
                .unwrap();
            select |= (nearest as u32) << (2 * i);
        }
        encoded[12..].copy_from_slice(&select.to_le_bytes());
    }
    encoded
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_decode_texture(
    bytes: *const u8,
    length: usize,
    width: u32,
    height: u32,
    output: *mut u8,
    capacity: usize,
    tiled: bool,
) -> bool {
    if length < HEADER
        || capacity == 0
        || !(1..=8192).contains(&width)
        || !(1..=8192).contains(&height)
    {
        return false;
    }
    let Some(texture) = Texture::parse(std::slice::from_raw_parts(bytes, length)) else {
        return false;
    };
    let output = std::slice::from_raw_parts_mut(output, capacity);
    let (width, height) = (width as usize, height as usize);
    if tiled {
        decode_tiled(&texture, width, height, output).is_some()
    } else {
        decode_bc3(&texture, width, height, output).is_some()
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_expand_bc1(block: *const [u8; 8], output: *mut [[u8; 4]; 16]) {
    output.write(expand_bc1(&*block));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_expand_bc4(block: *const [u8; 8], output: *mut [u8; 16]) {
    output.write(expand_bc4(&*block));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_encode_bc3(input: *const [u8; 64], output: *mut [u8; 16]) {
    output.write(encode_bc3(&*input));
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_wrap_bc3(blocks: *const u8, length: usize, output: *mut u8) {
    let body = std::slice::from_raw_parts_mut(output, HEADER + length);
    body.fill(0);
    for (word, value) in
        body[..12]
            .as_chunks_mut::<4>()
            .0
            .iter_mut()
            .zip([7, HEADER as u32, length as u32])
    {
        word.copy_from_slice(&value.to_be_bytes());
    }
    if length != 0 {
        swap_words(
            std::slice::from_raw_parts(blocks, length),
            &mut body[HEADER..],
        );
    }
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_tile_bc3(
    blocks: *const u8,
    length: usize,
    width: usize,
    output: *mut u8,
) {
    if length == 0 {
        return;
    }
    let blocks = std::slice::from_raw_parts(blocks, length);
    let output = std::slice::from_raw_parts_mut(output, length);
    output.fill(0);
    if width == 0 {
        return;
    }
    for (row, blocks) in blocks.chunks_exact(width * 16).enumerate() {
        for (column, block) in blocks.as_chunks::<16>().0.iter().enumerate() {
            let offset = byte_offset(column, row, width, 4);
            if let Some(dest) = output.get_mut(offset..offset + 16) {
                dest.copy_from_slice(block);
            }
        }
    }
}
