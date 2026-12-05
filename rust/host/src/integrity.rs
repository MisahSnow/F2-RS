//! SHA-256 for verifying a local input file before the Linux app opens it.

use std::ffi::OsStr;
use std::fs::File;
use std::io::{self, Read};
use std::os::unix::ffi::OsStrExt;
use std::path::Path;

// The initial state and round constants are the SHA-256 constants from FIPS 180-4.
const INITIAL: [u32; 8] = [
    0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19,
];
const ROUNDS: [u32; 64] = [
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
];

fn compress(state: &mut [u32; 8], block: &[u8; 64]) {
    let mut words = [0u32; 64];
    for (word, bytes) in words.iter_mut().zip(block.as_chunks::<4>().0) {
        *word = u32::from_be_bytes(*bytes);
    }
    for i in 16..64 {
        let x = words[i - 15];
        let y = words[i - 2];
        let low = x.rotate_right(7) ^ x.rotate_right(18) ^ (x >> 3);
        let high = y.rotate_right(17) ^ y.rotate_right(19) ^ (y >> 10);
        words[i] = words[i - 16]
            .wrapping_add(low)
            .wrapping_add(words[i - 7])
            .wrapping_add(high);
    }

    let [mut a, mut b, mut c, mut d, mut e, mut f, mut g, mut h] = *state;
    for (constant, word) in ROUNDS.into_iter().zip(words) {
        let sum1 = e.rotate_right(6) ^ e.rotate_right(11) ^ e.rotate_right(25);
        let choice = (e & f) ^ (!e & g);
        let t1 = h
            .wrapping_add(sum1)
            .wrapping_add(choice)
            .wrapping_add(constant)
            .wrapping_add(word);
        let sum0 = a.rotate_right(2) ^ a.rotate_right(13) ^ a.rotate_right(22);
        let majority = (a & b) ^ (a & c) ^ (b & c);
        let t2 = sum0.wrapping_add(majority);
        [a, b, c, d, e, f, g, h] = [t1.wrapping_add(t2), a, b, c, d.wrapping_add(t1), e, f, g];
    }
    for (entry, word) in state.iter_mut().zip([a, b, c, d, e, f, g, h]) {
        *entry = entry.wrapping_add(word);
    }
}

fn digest(mut input: impl Read) -> io::Result<[u8; 32]> {
    let mut state = INITIAL;
    let mut buffer = [0; 65_536];
    let mut count = 0u64;
    let mut pending = 0;
    loop {
        let read = match input.read(&mut buffer[pending..]) {
            Ok(0) => break,
            Ok(read) => read,
            Err(err) if err.kind() == io::ErrorKind::Interrupted => continue,
            Err(err) => return Err(err),
        };
        count = count.wrapping_add(read as u64);
        let (blocks, extra) = buffer[..pending + read].as_chunks::<64>();
        for block in blocks {
            compress(&mut state, block);
        }
        pending = extra.len();
        let end = blocks.len() * 64;
        buffer.copy_within(end..end + pending, 0);
    }

    let mut last = [0u8; 128];
    last[..pending].copy_from_slice(&buffer[..pending]);
    last[pending] = 0x80;
    let end: usize = if pending < 56 { 64 } else { 128 };
    last[end - 8..end].copy_from_slice(&count.wrapping_mul(8).to_be_bytes());
    for block in last[..end].as_chunks::<64>().0 {
        compress(&mut state, block);
    }

    let mut bytes = [0; 32];
    for (target, word) in bytes.as_chunks_mut::<4>().0.iter_mut().zip(state) {
        target.copy_from_slice(&word.to_be_bytes());
    }
    Ok(bytes)
}

fn hex_digest(digest: [u8; 32]) -> [u8; 64] {
    const HEX: &[u8; 16] = b"0123456789abcdef";
    let mut output = [0; 64];
    for (pair, value) in output.as_chunks_mut::<2>().0.iter_mut().zip(digest) {
        pair[0] = HEX[usize::from(value >> 4)];
        pair[1] = HEX[usize::from(value & 15)];
    }
    output
}

// The caller supplies len readable path bytes and 64 writable output bytes.
// The output is written only when the file was read successfully.
#[no_mangle]
pub unsafe extern "C" fn fable2_host_sha256(path: *const u8, len: usize, output: *mut u8) -> bool {
    if len == 0 {
        return false;
    }
    let path = OsStr::from_bytes(std::slice::from_raw_parts(path, len));
    let Ok(hash) = File::open(Path::new(path)).and_then(digest) else {
        return false;
    };
    std::ptr::copy_nonoverlapping(hex_digest(hash).as_ptr(), output, 64);
    true
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn standard_vectors_with_single_and_double_padding_blocks() {
        for (bytes, expected) in [
            (
                b"".as_slice(),
                b"e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855".as_slice(),
            ),
            (
                b"abc",
                b"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
            ),
            (
                b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
                b"248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1",
            ),
        ] {
            assert_eq!(hex_digest(digest(bytes).unwrap()), expected);
        }
    }

    #[test]
    fn many_full_and_partial_reads() {
        struct SingleByte(&'static [u8]);
        impl Read for SingleByte {
            fn read(&mut self, target: &mut [u8]) -> io::Result<usize> {
                self.0.read(&mut target[..1])
            }
        }
        let input = vec![b'a'; 1_000_000];
        let expected = b"cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0";
        assert_eq!(&hex_digest(digest(input.as_slice()).unwrap()), expected);
        let short = b"abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
        assert_eq!(
            digest(SingleByte(short)).unwrap(),
            digest(short.as_slice()).unwrap()
        );
    }
}
