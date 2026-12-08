//! Read and rebuild directories in UI texture banks.

use std::borrow::Cow;
use std::ffi::c_void;
use std::ops::Range;

const HEADER: usize = 17;
const CHUNK_SIZE: usize = 64 * 1024;
const MAX_DIRECTORY: usize = 2 * 1024 * 1024;

struct Header {
    payload: usize,
    compressed: Range<usize>,
    table_len: usize,
}

struct DirectoryEntry {
    name: Range<usize>,
    payload: usize,
    size: usize,
}

fn number(bytes: &[u8], offset: usize) -> Option<usize> {
    let word = *bytes.get(offset..)?.first_chunk::<4>()?;
    usize::try_from(i32::from_be_bytes(word)).ok()
}

fn header(data: &[u8]) -> Option<Header> {
    if data.len() < HEADER + 2
        || data.len() > i32::MAX as usize
        || number(data, 4)? != 3
        || data[8] != 0
    {
        return None;
    }
    let payload = number(data, 0)?;
    let packed = number(data, 9)?;
    let table_len = number(data, 13)?;
    if !(HEADER..=data.len()).contains(&payload)
        || !(2..=payload - HEADER).contains(&packed)
        || !(4..=MAX_DIRECTORY).contains(&table_len)
    {
        return None;
    }
    let wrapper = u16::from_be_bytes([data[17], data[18]]);
    if wrapper >> 8 != 0x78 || !wrapper.is_multiple_of(31) || wrapper & 0x20 != 0 {
        return None;
    }
    Some(Header {
        payload,
        compressed: HEADER + 2..HEADER + packed,
        table_len,
    })
}

// Mip banks split long directories at DEFLATE sync-flush boundaries. Each
// continuation has its own packed and unpacked lengths and shares the first
// block's inflater history.
fn directory_stream<'a>(bytes: &'a [u8], header: &Header) -> Option<(Cow<'a, [u8]>, usize)> {
    let first = &bytes[header.compressed.clone()];
    let mut table_len = header.table_len;
    let mut offset = header.compressed.end;
    let prefix = &bytes[..header.payload];
    if table_len != CHUNK_SIZE || number(prefix, offset).unwrap_or(0) == 0 {
        return Some((Cow::Borrowed(first), table_len));
    }
    let mut stream = first.to_vec();
    let mut chunk_len = table_len;
    while chunk_len == CHUNK_SIZE {
        let packed = number(prefix, offset)?;
        if packed == 0 {
            break;
        }
        if packed > CHUNK_SIZE + 1024 {
            return None;
        }
        chunk_len = number(prefix, offset + 4)?;
        table_len = table_len.checked_add(chunk_len)?;
        if !(1..=CHUNK_SIZE).contains(&chunk_len) || table_len > MAX_DIRECTORY {
            return None;
        }
        let begin = offset + 8;
        offset = begin.checked_add(packed)?;
        stream.extend_from_slice(prefix.get(begin..offset)?);
    }
    Some((Cow::Owned(stream), table_len))
}

fn directory(table: &[u8], start: usize, bank_size: usize) -> Option<Vec<DirectoryEntry>> {
    let count = number(table, 0)?;
    if count > (table.len() - 4) / 14 {
        return None;
    }
    let mut cursor = 4;
    let mut entries = Vec::with_capacity(count);
    for _ in 0..count {
        let name_len = number(table, cursor)?;
        cursor += 4;
        let name_end = cursor.checked_add(name_len)?;
        if name_len < 2 || table.get(name_end - 1) != Some(&0) {
            return None;
        }
        let payload = start.checked_add(number(table, name_end)?)?;
        let size = number(table, name_end + 4)?;
        if payload.checked_add(size)? > bank_size {
            return None;
        }
        entries.push(DirectoryEntry {
            name: cursor..name_end - 1,
            payload,
            size,
        });
        cursor = name_end + 8;
    }
    (cursor == table.len()).then_some(entries)
}

type Inflate = unsafe extern "C" fn(*const u8, usize, *mut u8, usize) -> usize;
type Compress = unsafe extern "C" fn(*const u8, usize, *mut u8, usize) -> usize;
type Emit = unsafe extern "C" fn(*mut c_void, *const u8, usize, usize, usize) -> bool;
type EmitBank = unsafe extern "C" fn(*mut c_void, *const u8, usize) -> bool;

unsafe fn read_table(
    bytes: &[u8],
    inflate: Inflate,
    allow_chunks: bool,
) -> Option<(usize, Vec<u8>, Vec<DirectoryEntry>)> {
    let header = header(bytes)?;
    let (compressed, table_len) = if allow_chunks {
        directory_stream(bytes, &header)?
    } else {
        (
            Cow::Borrowed(&bytes[header.compressed.clone()]),
            header.table_len,
        )
    };
    // Give the inflater room to consume the end marker after the last byte.
    let mut table = vec![0; table_len + 64];
    let produced = inflate(
        compressed.as_ptr(),
        compressed.len(),
        table.as_mut_ptr(),
        table.len(),
    );
    if produced != table_len {
        return None;
    }
    table.truncate(produced);
    let entries = directory(&table, header.payload, bytes.len())?;
    Some((header.payload, table, entries))
}

// Data is borrowed for this call. The inflater fills the declared directory
// length. Entry names passed to emit are borrowed until the callback returns.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_texture_directory(
    bytes: *const u8,
    len: usize,
    inflate: Inflate,
    state: *mut c_void,
    emit: Emit,
) -> bool {
    if len < HEADER + 2 {
        return false;
    }
    let bytes = std::slice::from_raw_parts(bytes, len);
    let Some((_, table, entries)) = read_table(bytes, inflate, true) else {
        return false;
    };
    entries.into_iter().all(|entry| {
        let name = &table[entry.name];
        emit(state, name.as_ptr(), name.len(), entry.payload, entry.size)
    })
}

#[repr(C)]
pub struct Replacement {
    name: *const u8,
    name_len: usize,
    bytes: *const u8,
    len: usize,
}

#[repr(C)]
pub struct HeaderUpdate {
    name: *const u8,
    name_len: usize,
    bytes: u32,
    bc3: bool,
}

fn write_word(bytes: &mut [u8], offset: usize, value: u32) {
    bytes[offset..offset + 4].copy_from_slice(&value.to_be_bytes());
}

#[repr(C)]
pub struct BankInput {
    bytes: *const u8,
    length: usize,
    state: *mut c_void,
    emit: EmitBank,
    inflate: Inflate,
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rebuild_texture_bank(
    input: BankInput,
    replacements: *const Replacement,
    count: usize,
    offsets: *mut u64,
    compress: Compress,
) -> bool {
    if input.length < HEADER + 2 {
        return false;
    }
    let bytes = std::slice::from_raw_parts(input.bytes, input.length);
    let Some((payload, mut table, entries)) = read_table(bytes, input.inflate, false) else {
        return false;
    };
    let replacements = if count == 0 {
        &[]
    } else {
        std::slice::from_raw_parts(replacements, count)
    };
    let offsets = if count == 0 {
        &mut []
    } else {
        std::slice::from_raw_parts_mut(offsets, count)
    };
    offsets.fill(0);
    let mut extra = Vec::new();
    for entry in entries {
        let name = &table[entry.name.clone()];
        let Some(index) = replacements.iter().position(|change| {
            name.eq_ignore_ascii_case(std::slice::from_raw_parts(change.name, change.name_len))
        }) else {
            continue;
        };
        let replacement = &replacements[index];
        let absolute = bytes.len() + extra.len();
        let (Ok(relative), Ok(length)) = (
            i32::try_from(absolute - payload),
            i32::try_from(replacement.len),
        ) else {
            return false;
        };
        let fields = entry.name.end + 1;
        write_word(&mut table, fields, relative as u32);
        write_word(&mut table, fields + 4, length as u32);
        offsets[index] = absolute as u64;
        if replacement.len != 0 {
            extra.extend_from_slice(std::slice::from_raw_parts(
                replacement.bytes,
                replacement.len,
            ));
        }
        extra.resize(extra.len().next_multiple_of(8), 0);
    }
    let capacity = payload - HEADER - 2;
    // zlib needs output space to confirm completion when the final byte
    // lands exactly on the directory boundary.
    let mut compressed = vec![0; capacity + 1];
    let size = compress(
        table.as_ptr(),
        table.len(),
        compressed.as_mut_ptr(),
        compressed.len(),
    );
    if size == 0 || size > capacity {
        return false;
    }
    let mut bank = bytes.to_vec();
    write_word(&mut bank, 9, (size + 2) as u32);
    bank[HEADER + 2..HEADER + 2 + size].copy_from_slice(&compressed[..size]);
    bank.extend_from_slice(&extra);
    (input.emit)(input.state, bank.as_ptr(), bank.len())
}

#[no_mangle]
pub unsafe extern "C" fn fable2_ui_rebuild_header_bank(
    input: BankInput,
    updates: *const HeaderUpdate,
    count: usize,
) -> bool {
    if input.length < HEADER + 2 {
        return false;
    }
    let bytes = std::slice::from_raw_parts(input.bytes, input.length);
    let Some((_, table, entries)) = read_table(bytes, input.inflate, false) else {
        return false;
    };
    let updates = if count == 0 {
        &[]
    } else {
        std::slice::from_raw_parts(updates, count)
    };
    let mut bank = bytes.to_vec();
    for entry in entries {
        let name = &table[entry.name];
        let Some(change) = updates.iter().find(|change| {
            name.eq_ignore_ascii_case(std::slice::from_raw_parts(change.name, change.name_len))
        }) else {
            continue;
        };
        let Some(header) = bank.get_mut(entry.payload..entry.payload + 84) else {
            continue;
        };
        let (format, codec, tail) = if change.bc3 {
            (0xb0, 0x27, 2)
        } else {
            (0xa2, 2, 0x0d)
        };
        write_word(header, 4, change.bytes);
        write_word(header, 12, format);
        write_word(header, 24, codec);
        write_word(header, 80, tail);
    }
    (input.emit)(input.state, bank.as_ptr(), bank.len())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn mip_directory_keeps_continuations_in_the_same_stream() {
        let mut bytes = vec![0_u8; 39];
        write_word(&mut bytes, 0, 40);
        write_word(&mut bytes, 4, 3);
        write_word(&mut bytes, 9, 4);
        write_word(&mut bytes, 13, CHUNK_SIZE as u32);
        bytes[17..21].copy_from_slice(&[0x78, 0xDA, 1, 2]);
        write_word(&mut bytes, 21, 2);
        write_word(&mut bytes, 25, 128);
        bytes[29..31].copy_from_slice(&[3, 4]);
        bytes.push(0);
        let bank = header(&bytes).unwrap();
        let (compressed, size) = directory_stream(&bytes, &bank).unwrap();
        assert_eq!(&*compressed, &[1, 2, 3, 4]);
        assert_eq!(size, CHUNK_SIZE + 128);
        write_word(&mut bytes, 21, 40);
        assert!(directory_stream(&bytes, &bank).is_none());
    }

    #[test]
    fn directory_requires_terminated_names_and_in_bounds_payloads() {
        let mut table = vec![0, 0, 0, 1, 0, 0, 0, 2, b'A', 0, 0, 0, 0, 4, 0, 0, 0, 8];
        let parsed = directory(&table, 16, 28).unwrap();
        assert_eq!((parsed[0].payload, parsed[0].size), (20, 8));
        assert_eq!(&table[parsed[0].name.clone()], b"A");
        assert!(directory(&table, 16, 27).is_none());
        assert!(directory(&table[..17], 16, 28).is_none());
        table[9] = b'x';
        assert!(directory(&table, 16, 28).is_none());
    }
}
