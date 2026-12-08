//! Native name hashing and table lookup for the GOTY Xbox executable.
//! Guest memory translation and guest function calls stay in the ReXGlue adapter.

#[path = "../../guest_memory.rs"]
mod guest_memory;

use std::ffi::c_void;

const FNV_PRIME: i64 = 0x0100_0193;
const RECORD_BYTES: u32 = 12;

#[repr(C)]
pub struct HashResult {
    pub value: u64,
    pub product: u64,
    pub last_byte: u64,
    pub end: u32,
}

impl HashResult {
    fn new(seed: u64, end: u32) -> Self {
        Self {
            value: seed,
            product: 0,
            last_byte: 0,
            end,
        }
    }

    fn push(&mut self, byte: u64) {
        // Both generated hash routines expose the full signed product in a GPR.
        self.product = (i64::from(self.value as i32) * FNV_PRIME) as u64;
        self.last_byte = byte;
        self.value = self.product ^ byte;
    }
}

// Scan to the NUL before hashing. Preserve the 32-bit wrap at the end
// of the address space, even though the host's mapping uses 64-bit pointers.
unsafe fn terminator(base: *const u8, start: u32) -> u32 {
    let mut address = start;
    while base.wrapping_add(guest_memory::host_offset(address)).read_volatile() != 0 {
        address = address.wrapping_add(1);
    }
    address
}

/// 0x821F3C28. Case-sensitive FNV-1 over a NUL-terminated byte string.
///
/// # Safety
/// `base` is the linear guest memory mapping. All bytes from `start` to the
/// terminator must be mapped and readable.
#[no_mangle]
pub unsafe extern "C" fn fable2_name_hash(base: *const u8, start: u32, seed: u64) -> HashResult {
    let end = terminator(base, start);
    let mut hash = HashResult::new(seed, end);
    for address in start..end {
        hash.push(u64::from(
            base.wrapping_add(guest_memory::host_offset(address)).read_volatile(),
        ));
    }
    hash
}

type BeginFold = unsafe extern "C" fn(*mut c_void, u32);
type FoldByte = unsafe extern "C" fn(*mut c_void, u64, u8) -> u64;

/// 0x82448030. Use the guest CRT's active ctype table for each byte.
///
/// # Safety
/// The memory contract is the same as for `fable2_name_hash`. Both callbacks
/// operate on the same valid guest call. `begin_fold` receives the terminator
/// address and `fold_byte` returns the guest CRT's mapping for the supplied byte.
#[no_mangle]
pub unsafe extern "C" fn fable2_name_hash_folded(
    base: *const u8,
    start: u32,
    seed: u64,
    state: *mut c_void,
    begin_fold: BeginFold,
    fold_byte: FoldByte,
) -> HashResult {
    let end = terminator(base, start);
    begin_fold(state, end);
    let mut hash = HashResult::new(seed, end);
    for address in start..end {
        let byte = base.wrapping_add(guest_memory::host_offset(address)).read_volatile();
        hash.push(fold_byte(state, hash.value, byte));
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

/// 0x8236E1B0. Return the payload address on a hit. On a miss, return zero
/// with the lower-bound iterator in the guest frame for the allocator.
/// Returning first lets guest code allocate outside this Rust stack frame.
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
) -> u64 {
    let search = lower_bound(first, count, key, |at| read(state, at));
    let payload = u64::from(search.slot) + 4;
    let mut candidate_key = 0;
    if candidate(state, search, &mut candidate_key) && candidate_key == key {
        payload
    } else {
        0
    }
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
