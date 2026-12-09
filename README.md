# F2-RS

Fable II on Linux and Windows, with more of the engine moving to Rust in each build. F2-RS builds on Fable-2-Recomp and uses ReXGlue to run the original Xbox 360 game on Linux and Windows. Name lookup, register handling, texture decoding, shader indexing, and a growing slice of GameFace already run through Rust. The rest of the engine is still being worked through one piece at a time.

## Play

1. Download the Linux x64 or Windows x64 build from [Releases](https://github.com/MisahSnow/F2-RS/releases) and extract it to a writable folder.
2. Put `default.xex` from a supported **Fable II Game of the Year Edition** extraction beside the executable. Merge the extraction's `data/` folder with the one in the package. [Supported editions](constants/game_versions.json) · [Extraction instructions](Linux.md)
3. Run `./run.sh` on Linux or open **Launch Fable II.cmd** on Windows. Both launchers use Vulkan. For a separate extraction, pass `--game_data_root=<path>` to the launcher.

Saves, settings, and shader caches live beside the executable. Keep each install in its own folder. To bring over a save, close the game and copy the complete `saves/` folder, including its profile and headers.

The Windows executable has been smoke-tested under Proton with Vulkan. The native Linux download needs an x86-64-v2 CPU, a Vulkan driver, glibc 2.44 or newer, and libstdc++ with `GLIBCXX_3.4.36`. Build from source for older Linux userspaces.

## What changed in Albion

- **Menus.** Fast navigation uses elapsed time, interrupted moves pick up from the current position, and the highlight settles on the intended row. Menus use the active display's refresh rate.
- **Graphics.** Open **Pause → Options → Graphics** for internal resolution, gameplay frame limit, display mode, monitor, VSync, aspect ratio, MSAA, FXAA, texture filtering, motion blur, and shadow softness. Settings that need a restart say so in the menu. The gameplay frame limit controls the guest's old 30 FPS pacing separately from display VSync.
- **Loading and rendering.** The original loading artwork and animated gear cover shader preparation. The Vulkan build includes a texture fallback fix for green corruption on windows and other reflective or translucent surfaces.

## Build from source

Clone with submodules, supply a supported `default.xex`, and use Rust 1.88 or newer along with the C++ toolchain in the build guide. On Linux, run `./build.sh` and then `./run.sh`. Set `F2_RS_RUST=OFF` when building a C++ comparison in a separate checkout. [Linux build guide](Linux.md)

The pinned ReXGlue SDK is patched locally. Both Rust crates are enabled in the downloadable builds. [SDK patch](thirdparty/rexglue-sdk-f2rs.patch) · [Tests and fixtures](tests/README.md)

For a Windows x64 cross-build from Linux, first build the pinned native code generator. Install the Rust target `x86_64-pc-windows-msvc`, prepare an xwin MSVC and Windows SDK sysroot, and set `F2_RS_MSVC_ROOT` to that sysroot before running `tools/build-windows-cross.sh`. It uses the SDK's native `rexglue` for code generation and clang and LLD for the Windows binaries. Package either build with `python tools/package_f2rs.py --help`.

## Follow the rewrite

The [F2-RS Project Tracker](https://misahsnow.github.io/F2-RS/) follows the engine rewrite, Xbox and UI entry points, and the roadmap. It updates from the published repository.

Run `python tools/progress_tracker.py` with GTK 4 and PyGObject to browse the engine inventory, Rust entry points, and build-matched results. Each row links to the code behind it. [Progress data](config/rust_progress.json)

F2-RS started from Himdo’s [Fable-2-Recomp at 431d23c](https://github.com/himdo/Fable-2-Recomp/commit/431d23cec1d1742f00f6ab62de758f0237157cb6). [Upstream README](README.upstream.md) · [MIT license](LICENSE)
