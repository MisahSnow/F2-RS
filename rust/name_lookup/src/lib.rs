//! Native name hashing and table lookup for the GOTY Xbox executable.
//! Guest memory translation and guest function calls stay in the ReXGlue adapter.

use std::ffi::c_void;

const FNV_PRIME: i64 = 0x0100_0193;
const RECORD_BYTES: u32 = 12;

#[repr(C)]
pub struct HashResult {
    pub value: u64,
    pub product: u64,
    pub last_byte: u64,
}

impl HashResult {
    fn new(seed: u64) -> Self {
        Self {
            value: seed,
            product: 0,
            last_byte: 0,
        }
    }

    fn push(&mut self, byte: u64) {
        // Both generated hash routines expose the full signed product in a GPR.
        self.product = (i64::from(self.value as i32) * FNV_PRIME) as u64;
        self.last_byte = byte;
        self.value = self.product ^ byte;
    }
}

/// 0x821F3C28. The adapter has already scanned to the terminator.
///
/// # Safety
/// `bytes` must address `len` readable, contiguous guest bytes.
#[no_mangle]
pub unsafe extern "C" fn fable2_name_hash(bytes: *const u8, len: u32, seed: u64) -> HashResult {
    let mut hash = HashResult::new(seed);
    for i in 0..len {
        hash.push(u64::from(bytes.add(i as usize).read_volatile()));
    }
    hash
}

type LowerNext = unsafe extern "C" fn(*mut c_void, u64) -> u64;

/// 0x82448030. Use the guest CRT's active ctype table for each byte.
///
/// # Safety
/// `lower_next` must read and lowercase the next guest byte from `state`.
#[no_mangle]
pub unsafe extern "C" fn fable2_name_hash_folded(
    state: *mut c_void,
    count: u32,
    seed: u64,
    lower_next: LowerNext,
) -> HashResult {
    let mut hash = HashResult::new(seed);
    for _ in 0..count {
        hash.push(lower_next(state, hash.value));
    }
    hash
}

#[repr(C)]
pub struct Search {
    pub slot: u32,
    pub last_probe: u32,
    pub last_key: u32,
}

fn lower_bound(
    mut first: u32,
    mut count: i32,
    key: u32,
    mut read: impl FnMut(u32) -> u32,
) -> Search {
    let mut last_probe = 0;
    let mut last_key = 0;
    while count > 0 {
        let half = count / 2;
        last_probe = first.wrapping_add((half as u32).wrapping_mul(RECORD_BYTES));
        last_key = read(last_probe);
        if last_key < key {
            first = last_probe.wrapping_add(RECORD_BYTES);
            count -= half + 1;
        } else {
            count = half;
        }
    }
    Search {
        slot: first,
        last_probe,
        last_key,
    }
}

type ReadKey = unsafe extern "C" fn(*mut c_void, u32) -> u32;
type Candidate = unsafe extern "C" fn(*mut c_void, Search, *mut u32) -> bool;

/// 0x8236E1B0. Leave the lower-bound iterator in the guest frame and report
/// whether it is a hit. On a miss the adapter calls the guest allocator once.
///
/// # Safety
/// All callbacks must operate on the same live guest call. `candidate` validates
/// the iterator and writes the key on success.
#[no_mangle]
pub unsafe extern "C" fn fable2_name_lookup(
    state: *mut c_void,
    first: u32,
    count: i32,
    key: u32,
    read: ReadKey,
    candidate: Candidate,
) -> bool {
    let search = lower_bound(first, count, key, |at| read(state, at));
    let mut candidate_key = 0;
    candidate(state, search, &mut candidate_key) && candidate_key == key
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn lower_bound_covers_duplicates_and_unsigned_keys() {
        let keys = [0, 1, 1, 0x8000_0000, u32::MAX];
        for count in 0..=keys.len() {
            for key in [0, 1, 2, 0x7fff_ffff, 0x8000_0000, u32::MAX] {
                let first = 0x8000_4000;
                let search = lower_bound(first, count as i32, key, |at| {
                    keys[((at - first) / 12) as usize]
                });
                assert_eq!(
                    search.slot,
                    first + 12 * keys[..count].partition_point(|v| *v < key) as u32
                );
            }
        }
    }
}
