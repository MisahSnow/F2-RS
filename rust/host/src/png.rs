//! RGB PNG encoding for the Linux runtime's screenshot tool.

use std::ffi::OsStr;
use std::fs::{self, File};
use std::io::{self, BufWriter, Write};
use std::os::unix::ffi::OsStrExt;
use std::path::Path;

const MAX_BLOCK: usize = u16::MAX as usize;
const ADLER_MODULUS: u32 = 65_521;

const fn crc_table() -> [u32; 256] {
    let mut table = [0; 256];
    let mut i = 0;
    while i < table.len() {
        let mut crc = i as u32;
        let mut bit = 0;
        while bit < 8 {
            crc = (crc >> 1) ^ if crc & 1 != 0 { 0xedb8_8320 } else { 0 };
            bit += 1;
        }
        table[i] = crc;
        i += 1;
    }
    table
}

static CRC_TABLE: [u32; 256] = crc_table();

fn crc_update(mut crc: u32, data: &[u8]) -> u32 {
    for &byte in data {
        crc = CRC_TABLE[((crc as u8) ^ byte) as usize] ^ (crc >> 8);
    }
    crc
}

struct Adler32 {
    low: u32,
    high: u32,
}

impl Adler32 {
    fn update(&mut self, data: &[u8]) {
        // Up to 5552 bytes can be accumulated without overflowing either sum.
        for batch in data.chunks(5552) {
            for &byte in batch {
                self.low += u32::from(byte);
                self.high += self.low;
            }
            self.low %= ADLER_MODULUS;
            self.high %= ADLER_MODULUS;
        }
    }

    fn sum(&self) -> u32 {
        (self.high << 16) | self.low
    }
}

fn write_chunk(writer: &mut impl Write, kind: &[u8; 4], data: &[u8]) -> io::Result<()> {
    writer.write_all(&(data.len() as u32).to_be_bytes())?;
    writer.write_all(kind)?;
    writer.write_all(data)?;
    let crc = !crc_update(crc_update(u32::MAX, kind), data);
    writer.write_all(&crc.to_be_bytes())
}

#[derive(Clone, Copy)]
struct ImageSize {
    width: u32,
    height: u32,
    rgb_bytes: usize,
    row_bytes: usize,
    filtered_bytes: usize,
    zlib_bytes: usize,
}

impl ImageSize {
    fn new(width: u32, height: u32) -> Option<Self> {
        if width == 0 || height == 0 {
            return None;
        }
        let row_bytes = (width as usize).checked_mul(3)?;
        let rgb_bytes = row_bytes.checked_mul(height as usize)?;
        let filtered_bytes = rgb_bytes.checked_add(height as usize)?;
        let blocks = filtered_bytes.div_ceil(MAX_BLOCK);
        let zlib_bytes = filtered_bytes.checked_add(blocks.checked_mul(5)?.checked_add(6)?)?;
        // PNG chunk data lengths and both image dimensions are signed-31-bit.
        if zlib_bytes > i32::MAX as usize {
            return None;
        }
        Some(Self {
            width,
            height,
            rgb_bytes,
            row_bytes,
            filtered_bytes,
            zlib_bytes,
        })
    }
}

fn stored_scanlines(size: ImageSize, rgb: &[u8]) -> Vec<u8> {
    let mut payload = Vec::with_capacity(size.zlib_bytes);
    payload.extend_from_slice(&[0x78, 0x01]);
    let mut rows = rgb.chunks_exact(size.row_bytes);
    let mut row: &[u8] = &[];
    let mut remaining = size.filtered_bytes;
    let mut adler = Adler32 { low: 1, high: 0 };
    while remaining > 0 {
        let block = remaining.min(MAX_BLOCK);
        remaining -= block;
        let block_size = block as u16;
        payload.push(u8::from(remaining == 0));
        payload.extend_from_slice(&block_size.to_le_bytes());
        payload.extend_from_slice(&(!block_size).to_le_bytes());
        let begin = payload.len();
        let mut available = block;
        while available > 0 {
            if row.is_empty() {
                row = rows.next().expect("length validated before encoding");
                payload.push(0); // No PNG scanline filter.
                available -= 1;
            }
            let take = available.min(row.len());
            payload.extend_from_slice(&row[..take]);
            row = &row[take..];
            available -= take;
        }
        adler.update(&payload[begin..]);
    }
    payload.extend_from_slice(&adler.sum().to_be_bytes());
    payload
}

fn encode(writer: &mut impl Write, size: ImageSize, rgb: &[u8]) -> io::Result<()> {
    let mut header = [0; 13];
    header[..4].copy_from_slice(&size.width.to_be_bytes());
    header[4..8].copy_from_slice(&size.height.to_be_bytes());
    header[8] = 8;
    header[9] = 2;
    writer.write_all(b"\x89PNG\r\n\x1a\n")?;
    write_chunk(writer, b"IHDR", &header)?;
    write_chunk(writer, b"IDAT", &stored_scanlines(size, rgb))?;
    write_chunk(writer, b"IEND", &[])
}

fn save(path: &Path, size: ImageSize, rgb: &[u8]) -> io::Result<()> {
    if let Some(parent) = path.parent().filter(|path| !path.as_os_str().is_empty()) {
        fs::create_dir_all(parent)?;
    }
    let mut writer = BufWriter::new(File::create(path)?);
    encode(&mut writer, size, rgb)?;
    writer.flush()
}

/// Caller supplies a path and width * height * 3 readable RGB bytes for a valid size.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_save_png(
    path: *const u8,
    path_len: usize,
    width: u32,
    height: u32,
    rgb: *const u8,
) -> bool {
    let Some(size) = ImageSize::new(width, height) else {
        return false;
    };
    if path_len == 0 {
        return false;
    }
    let path = OsStr::from_bytes(std::slice::from_raw_parts(path, path_len));
    save(
        Path::new(path),
        size,
        std::slice::from_raw_parts(rgb, size.rgb_bytes),
    )
    .is_ok()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn checksum_fixtures() {
        assert_eq!(!crc_update(u32::MAX, b"123456789"), 0xcbf4_3926);
        let mut adler = Adler32 { low: 1, high: 0 };
        adler.update(b"Wikipedia");
        assert_eq!(adler.sum(), 0x11e6_0398);
        adler.update(&[255; 6_000]);
    }

    #[test]
    fn dimension_validation() {
        assert!(ImageSize::new(0, 1).is_none());
        assert!(ImageSize::new(1, 0).is_none());
        assert!(ImageSize::new(1, u32::MAX).is_none());
        assert!(ImageSize::new(u32::MAX, u32::MAX).is_none());
    }
}
