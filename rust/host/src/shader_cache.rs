//! Build the shader cache index from opaque local shader data.

use std::collections::{btree_map::Entry, BTreeMap};
use std::fs::{self, File, OpenOptions};
use std::io::{self, Read, Write};
use std::path::Path;
use std::sync::atomic::{AtomicU64, Ordering};

const MAGIC: &[u8] = b"ShaderBankFile";
const SEED_HEADER: &[u8] = b"FSBK\x02\0\0\0";
const MAX_BANK: u64 = 8 * 1024 * 1024;
const MAX_GROUP: usize = 256 * 1024;
const PAYLOAD_OFFSET: usize = 32;

type Hash = unsafe extern "C" fn(*const u8, usize) -> u64;
type Inflate = unsafe extern "C" fn(*const u8, usize, *mut u8, usize) -> usize;

#[repr(u32)]
enum Status {
    Missing,
    Cached,
    Invalid,
    Empty,
    WriteFailed,
    Indexed,
}

#[repr(C)]
pub struct CacheResult {
    status: Status,
    programs: u32,
    groups: u32,
}

impl CacheResult {
    fn new(status: Status) -> Self {
        Self {
            status,
            programs: 0,
            groups: 0,
        }
    }
}

struct Program {
    pixel: bool,
    bytes: Vec<u8>,
}

fn read_bank(path: &Path) -> io::Result<Vec<u8>> {
    let mut file = File::open(path)?;
    let length = file.metadata()?.len();
    if length == 0 || length > MAX_BANK {
        return Ok(Vec::new());
    }
    let mut contents = vec![0; length as usize];
    file.read_exact(&mut contents)?;
    Ok(contents)
}

fn read_be(bytes: &[u8], offset: usize) -> Option<usize> {
    let block = bytes.get(offset..)?.first_chunk::<4>()?;
    Some(u32::from_be_bytes(*block) as usize)
}

fn find_groups(bank: &[u8]) -> Option<Vec<usize>> {
    if bank.len() < 24 || !bank.starts_with(MAGIC) || read_be(bank, MAGIC.len())? != 3 {
        return None;
    }
    // The last directory word is the total payload length. Earlier words
    // point at compressed groups, relative to the start of the payload.
    for start in 24..bank.len().saturating_sub(6) {
        if bank[start + 4] != 0x78 || read_be(bank, start - 4)? != bank.len() - start {
            continue;
        }
        let mut groups = vec![bank.len()];
        let mut next = bank.len();
        for word in (20..=start - 8).rev().step_by(4) {
            let group = start.checked_add(read_be(bank, word)?)?;
            if group >= next
                || next - group < 10
                || read_be(bank, group)? != next - group - 4
                || bank[group + 4] != 0x78
            {
                break;
            }
            groups.push(group);
            if group == start {
                groups.reverse();
                return Some(groups);
            }
            next = group;
        }
    }
    None
}

fn program_record(blob: &[u8], declared: usize) -> Option<(usize, &[u8])> {
    let virtual_size = read_be(blob, 4)?;
    let physical_size = read_be(blob, 8)?;
    let description = read_be(blob, 24)?;
    let record_size = virtual_size.checked_add(physical_size)?;
    if virtual_size < 36
        || record_size > blob.len()
        || record_size != declared
        || !(36..=virtual_size - 8).contains(&description)
    {
        return None;
    }
    let offset = read_be(blob, description)?;
    let size = read_be(blob, description + 4)?;
    if size == 0
        || !size.is_multiple_of(12)
        || offset > physical_size
        || size > physical_size - offset
    {
        return None;
    }
    let start = virtual_size + offset;
    Some((record_size, &blob[start..start + size]))
}

fn add_programs(
    data: &[u8],
    programs: &mut BTreeMap<u64, Program>,
    hash: impl Fn(&[u8]) -> u64,
) -> Option<()> {
    if data.len() < 20 || read_be(data, 0)? != 20 {
        return None;
    }
    let mut found = false;
    let mut offset = 20;
    while data.len().saturating_sub(offset) >= 36 {
        let magic = read_be(data, offset)?;
        if magic & !1 != 0x102a1100 {
            offset += 4;
            continue;
        }
        let (length, bytes) = program_record(&data[offset..], read_be(data, offset - 4)?)?;
        let pixel = magic & 1 == 0;
        match programs.entry(hash(bytes)) {
            Entry::Vacant(entry) => {
                entry.insert(Program {
                    pixel,
                    bytes: bytes.to_vec(),
                });
            }
            Entry::Occupied(entry) => {
                if entry.get().pixel != pixel || entry.get().bytes != bytes {
                    return None;
                }
            }
        }
        offset += length;
        found = true;
    }
    found.then_some(())
}

fn extract_bank(
    bank: &[u8],
    programs: &mut BTreeMap<u64, Program>,
    hash: impl Fn(&[u8]) -> u64 + Copy,
    inflate: impl Fn(&[u8], &mut [u8]) -> usize,
) -> Option<usize> {
    let groups = find_groups(bank)?;
    let mut output = vec![0; MAX_GROUP];
    for pair in groups.windows(2) {
        let [start, end] = [pair[0] + 4, pair[1]];
        if read_be(bank, end - 4)? != 0x0000ffff {
            return None;
        }
        let len = inflate(&bank[start..end], &mut output);
        if len == 0 || len >= output.len() {
            return None;
        }
        add_programs(&output[..len], programs, hash)?;
    }
    Some(groups.len() - 1)
}

fn seed_matches(seed: &[u8], signatures: [u64; 2], hash: impl Fn(&[u8]) -> u64) -> bool {
    if seed.len() <= PAYLOAD_OFFSET || !seed.starts_with(SEED_HEADER) {
        return false;
    }
    let word = |offset| u64::from_ne_bytes(seed[offset..offset + 8].try_into().unwrap());
    word(8) == signatures[0]
        && word(16) == signatures[1]
        && word(24) == hash(&seed[PAYLOAD_OFFSET..])
}

fn seed_payload(programs: &BTreeMap<u64, Program>) -> Vec<u8> {
    let mut payload = Vec::new();
    // The consumer keys records by hash. Sorting gives reproducible cache
    // bytes across fresh runs.
    for (&id, program) in programs {
        let kind_and_count = (u32::from(program.pixel) << 31) | (program.bytes.len() / 4) as u32;
        payload.extend_from_slice(&id.to_ne_bytes());
        payload.extend_from_slice(&kind_and_count.to_ne_bytes());
        payload.extend_from_slice(&program.bytes);
    }
    payload
}

fn write_seed(path: &Path, signatures: [u64; 2], checksum: u64, payload: &[u8]) -> io::Result<()> {
    static NEXT_TEMP: AtomicU64 = AtomicU64::new(0);
    if let Some(parent) = path.parent() {
        fs::create_dir_all(parent)?;
    }
    let mut temporary = path.as_os_str().to_os_string();
    temporary.push(format!(
        ".{}.{}.tmp",
        std::process::id(),
        NEXT_TEMP.fetch_add(1, Ordering::Relaxed)
    ));
    let temporary = Path::new(&temporary);
    let mut file = OpenOptions::new()
        .write(true)
        .create_new(true)
        .open(temporary)?;
    let result = (|| {
        file.write_all(SEED_HEADER)?;
        for signature in signatures {
            file.write_all(&signature.to_ne_bytes())?;
        }
        file.write_all(&checksum.to_ne_bytes())?;
        file.write_all(payload)?;
        file.flush()?;
        drop(file);
        fs::rename(temporary, path)
    })();
    if result.is_err() {
        let _ = fs::remove_file(temporary);
    }
    result
}

fn prepare(
    game_root: &Path,
    cache_root: &Path,
    hash: impl Fn(&[u8]) -> u64 + Copy,
    inflate: impl Fn(&[u8], &mut [u8]) -> usize + Copy,
) -> CacheResult {
    let directory = game_root.join("data/Shaders");
    let banks = ["ShadersRelease.sbk", "Shaders.sbk"]
        .map(|name| read_bank(&directory.join(name)).unwrap_or_default());
    if banks.iter().all(Vec::is_empty) {
        return CacheResult::new(Status::Missing);
    }
    let signatures = [hash(&banks[0]), hash(&banks[1])];
    let seed = cache_root.join("shaders/shareable/4D5307F1.bank.xsh");
    if let Ok(existing) = read_bank(&seed) {
        if seed_matches(&existing, signatures, hash) {
            return CacheResult::new(Status::Cached);
        }
    }
    let mut programs = BTreeMap::new();
    let mut groups = 0;
    for bank in banks.iter().filter(|bank| !bank.is_empty()) {
        let Some(count) = extract_bank(bank, &mut programs, hash, inflate) else {
            return CacheResult::new(Status::Invalid);
        };
        groups += count;
    }
    if programs.is_empty() {
        return CacheResult::new(Status::Empty);
    }
    let payload = seed_payload(&programs);
    if write_seed(&seed, signatures, hash(&payload), &payload).is_err() {
        return CacheResult::new(Status::WriteFailed);
    }
    CacheResult {
        status: Status::Indexed,
        programs: programs.len() as u32,
        groups: groups as u32,
    }
}

// The path buffers contain native Unix bytes or UTF-8 on Windows. Callbacks borrow the slices
// only during the call. Inflate returns zero on failure.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_prepare_shader_cache(
    game: *const u8,
    game_len: usize,
    cache: *const u8,
    cache_len: usize,
    hash: Hash,
    inflate: Inflate,
) -> CacheResult {
    if game_len == 0 || cache_len == 0 {
        return CacheResult::new(Status::Missing);
    }
    let (Some(game), Some(cache)) = (
        crate::native_path::from_bytes(std::slice::from_raw_parts(game, game_len)),
        crate::native_path::from_bytes(std::slice::from_raw_parts(cache, cache_len)),
    ) else {
        return CacheResult::new(Status::Missing);
    };
    prepare(
        game,
        cache,
        |input| hash(input.as_ptr(), input.len()),
        |input, output| {
            inflate(
                input.as_ptr(),
                input.len(),
                output.as_mut_ptr(),
                output.len(),
            )
        },
    )
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn reject_truncated_and_out_of_bounds_shader_records() {
        let mut blob = vec![0u8; 56];
        for (offset, value) in [(4, 44u32), (8, 12), (24, 36), (40, 12)] {
            blob[offset..offset + 4].copy_from_slice(&value.to_be_bytes());
        }
        assert_eq!(program_record(&blob, 56), Some((56, &blob[44..])));
        assert!(program_record(&blob[..55], 56).is_none());
        assert!(program_record(&blob, 55).is_none());
        blob[24..28].copy_from_slice(&u32::MAX.to_be_bytes());
        assert!(program_record(&blob, 56).is_none());
        assert!(find_groups(MAGIC).is_none());
    }
}
