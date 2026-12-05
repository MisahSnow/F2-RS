# F2-RS

F2-RS is a native Linux development build of Fable II. It builds on Fable-2-Recomp and uses ReXGlue for the Xbox 360 executable. The Rust work covers name lookup and parts of the Linux runtime, including input, display sizing, settings, frame statistics, and screenshot capture.

## Build on Linux

Follow [Linux setup](Linux.md) to install the build tools and extract a supported copy of Fable II Game of the Year Edition. Run `./build.sh` to build the Rust variant, then `./run.sh` to launch it. The build requires Rust 1.88 or newer.

The source tree pins the ReXGlue SDK submodule and carries its local changes in [the SDK patch](thirdparty/rexglue-sdk-f2rs.patch). The build script applies that patch to the submodule. The disc, extracted game content, caches, generated game code, and local saves are supplied or produced on the build machine.

## Upstream

The starting point was Himdo's [Fable-2-Recomp at 431d23c](https://github.com/himdo/Fable-2-Recomp/commit/431d23cec1d1742f00f6ab62de758f0237157cb6). The [upstream README](README.upstream.md) and [MIT license](LICENSE) are included.
