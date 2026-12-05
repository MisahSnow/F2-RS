# Fable II native Rust name lookup

The opt-in Linux build replaces three GOTY functions. The guest addresses identify the corresponding routines in the manifest and in the locally generated code.

| Address | Native behavior |
| --- | --- |
| `0x821F3C28` | Case-sensitive FNV-1 over a NUL-terminated guest byte string with the supplied seed |
| `0x82448030` | Seeded FNV-1 with the active guest CRT lowercase mapping |
| `0x8236E1B0` | Search the 12-byte records by unsigned key, return the first match or insert at the lower bound |

The caller supplies the table key as an already-computed 32-bit word. The separate name initializer constructs the default value for the record. On insertion the adapter obtains a fresh iterator from the guest helper because growth can relocate the array. The C++ adapter also preserves the full guest hash return register, scratch registers, stack writes, and condition fields. The generated `__imp__` functions remain available as references.

## Building and comparing

From a Linux checkout prepared according to [Linux.md](../../Linux.md), configure a separate build directory with the same SDK, compiler and release options as your working build. Add `-DFABLE2_RUST_NAMES=ON` to the CMake configure command. Build target `fable_2` normally. Cargo builds the dependency-free crate offline. Both Rust options default to off.

Configure an additional diagnostic build with `-DFABLE2_RUST_NAMES_VERIFY=ON` to compare both hashes against the generated functions during gameplay. It checks the guest registers, verifies the case-folded routine’s stack writes, independently finds the expected table slot, and checks the inserted record’s key. The diagnostic stops on the first mismatch and prints per-path milestones. Use the ordinary Rust build for frame-time measurements.

The standalone differential test compiles the three generated originals from the local checkout and runs them against the replacements with cloned guest registers and memory. It uses the generated CRT lowercase helper and its active character classification table. Deterministic initialization and relocating insertion helpers exercise the table on hits, misses, and duplicate keys. Run it from the repository root with a configured native Ninja build directory.

```sh
cargo test --locked --offline --manifest-path rust/name_lookup/Cargo.toml
python tests/native/rust_names/run.py out/build/linux-amd64-release
```
