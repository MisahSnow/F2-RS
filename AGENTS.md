# Repository Guidelines

See the [agent to-do list](AGENT_TODO.md) for open tasks and reproduction screenshots.

## Rust Rewrite Workflow

F2-RS aims for a native Rust engine that runs the original game files. Follow the NVRS approach and migrate one function or cohesive subsystem at a time. Original Xbox code still uses ReXGlue during the migration.

1. Identify the existing implementation and record its inputs, outputs, side effects, and source location.
2. Keep the original implementation callable as a reference. Use native Rust types and direct calls within the engine. Keep guest memory access and PowerPC ABI details in a narrow C ABI adapter for recompiled callers. Preserve register, byte-order, and ownership semantics. Remove the adapter once its last recompiled caller has migrated.
3. Run both paths on identical inputs. Compare return values, relevant memory and register changes, and edge cases before enabling the replacement.
4. Verify the separate Rust build with a copied save. When performance benchmarking is requested, use the private Bowerstone crowd route with matched settings and report FPS and the slowest 1% and 0.1% frame times.

Track native engine ports separately from PowerPC compatibility work.

Always update the progress tracker in `config/rust_progress.json` before finishing work. Record applicable verification and benchmark receipts for the tested executable.
Add identified subsystems to the Engine inventory with a source reference. Use Native for the listed scope implemented in Rust, Partial for a mix of Rust and existing code, and Unported for existing code.

## Project Structure

- `rust/host/` contains Linux runtime helpers. `rust/name_lookup/` contains the existing name lookup implementation.
- `src/core/` holds adapters and runtime integration. Input, diagnostics, UI, and Lua code sit under `src/`.
- `tests/` holds Python, Catch2, and launcher tests. `assets/` holds app media. SDK changes live in `thirdparty/rexglue-sdk-f2rs.patch`.

## Build and Test

Follow [Linux.md](Linux.md) for the toolchain and game file setup. Run `./build.sh` for the Rust build and `./run.sh` to launch it. Run `F2_RS_RUST=OFF ./build.sh` for a C++ comparison build in a separate checkout.

- Install Python dependencies with `python -m pip install -r tests/requirements.txt`, then run `python -m pytest`. Name new cases `test_should_<behavior>`.
- Run `cargo test --locked --offline --manifest-path rust/host/Cargo.toml` or use the manifest for the affected crate. See [tests/README.md](tests/README.md) for Catch2 and coverage commands.

## Style and Reviews

Use `cargo fmt`, Rust snake_case, and two-space indentation in hand-written C++. Name manifest functions `Subsystem_Action_ADDRESS` and document the evidence for names. Check edits with `python tools/check_manifest_names.py --base origin/main`.

Use short, imperative commit subjects such as “Port UI texture decoding.” Include reproduction steps, test results, and screenshots for visual changes in pull requests. Commit source, fixtures, and configuration templates. Keep disc images, extracted game data, generated guest code, saves, and credentials local.
