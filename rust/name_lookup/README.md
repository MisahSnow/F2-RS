# Fable II native Rust name lookup

The opt-in Linux build replaces three GOTY functions. The guest addresses identify the corresponding routines in the manifest and in the locally generated code.

| Address | Native behavior |
| --- | --- |
| `0x821F3C28` | Scan for the NUL terminator and compute case-sensitive FNV-1 with the supplied seed |
| `0x82448030` | Scan for the terminator and compute seeded FNV-1 with the active guest CRT lowercase mapping |
| `0x8236E1B0` | Search the 12-byte records by unsigned key, return the first match or insert at the lower bound |

Rust owns the length scans, hash loops, lower-bound search, and payload selection. The C++ adapter supplies the linear guest memory mapping and preserves the full guest hash return register, scratch registers, stack writes, and condition fields. It invokes the guest CRT for lowercase conversion and calls the existing initializer and allocator on a table miss. The allocator can relocate the array, so the adapter gets a fresh iterator after the call. The generated `__imp__` functions remain available as references.

## Building and comparing

From a Linux checkout prepared according to [Linux.md](../../Linux.md), configure a separate build directory with the same SDK, compiler and release options as your working build. Add `-DFABLE2_RUST_NAMES=ON` to the CMake configure command. Build target `fable_2` normally. Cargo builds the dependency-free crate offline. Both Rust options default to off.

Configure an additional diagnostic build with `-DFABLE2_RUST_NAMES_VERIFY=ON` to compare both hashes against the generated functions during gameplay. It checks the guest registers, verifies the case-folded routine’s stack writes, independently finds the expected table slot, and checks the inserted record’s key. The diagnostic stops on the first mismatch and prints per-path milestones. Use the ordinary Rust build for frame-time measurements.

The standalone differential test compiles the three locally generated originals and runs them against the replacements with cloned guest registers and memory. Hash fixtures include a guest address wrap and terminators immediately before an unreadable page. The tests use the generated CRT lowercase helper and its active character classification table. Deterministic initialization and relocating insertion helpers exercise hits, misses, and duplicate keys. Run from the repository root with a configured native Ninja build directory. Supply `--generated` if the original functions were generated in a separate checkout.

```sh
cargo test --locked --offline --manifest-path rust/name_lookup/Cargo.toml
python tests/native/rust_names/run.py out/build/linux-amd64-release
```
