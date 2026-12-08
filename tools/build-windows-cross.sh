#!/usr/bin/env bash
set -euo pipefail
root=$(cd -- "$(dirname -- "$0")/.." && pwd)
cd -- "$root"

: "${F2_RS_MSVC_ROOT:?Point F2_RS_MSVC_ROOT at an xwin MSVC and Windows SDK sysroot}"
sdk="$root/thirdparty/rexglue-sdk"
export F2_RS_HOST_CODEGEN="${F2_RS_HOST_CODEGEN:-$sdk/out/linux-amd64/rexglue}"
if [[ ! -x $F2_RS_HOST_CODEGEN ]]; then
    printf '%s\n' 'Build the native Linux code generator first or set F2_RS_HOST_CODEGEN.' >&2
    exit 1
fi
if [[ ! -f default.xex ]]; then
    printf '%s\n' 'Supply a supported default.xex in the project root.' >&2
    exit 1
fi
build="$root/out/build/windows-amd64-cross-release"
mkdir -p -- "$build"
export F2_RS_CLANG_RESOURCE
F2_RS_CLANG_RESOURCE=$(clang -print-resource-dir)
export CARGO_TARGET_X86_64_PC_WINDOWS_MSVC_RUSTFLAGS="${CARGO_TARGET_X86_64_PC_WINDOWS_MSVC_RUSTFLAGS:--C target-feature=+crt-static}"

apply_patch_if_needed() {
    local checkout=$1 patch=$2
    if ! git -C "$checkout" apply --reverse --check "$patch" >/dev/null 2>&1; then
        git -C "$checkout" apply "$patch"
    fi
}

apply_patch_if_needed "$sdk" "$root/thirdparty/rexglue-sdk-f2rs.patch"
python3 tools/prepare_runtime_sdk.py "$sdk"
apply_patch_if_needed "$sdk/thirdparty/simde" "$root/thirdparty/rexglue-sdk-simde-windows.patch"

configure() {
    cmake -G Ninja -S "$root" -B "$build" \
        -DCMAKE_TOOLCHAIN_FILE="$root/tools/windows-msvc-cross.cmake" \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded \
        -DREXSDK_DIR="$sdk" -DFABLE2_CODEGEN_TOOL="$F2_RS_HOST_CODEGEN" \
        -DFABLE2_RUST_NAMES=ON -DFABLE2_RUST_HOST=ON \
        -DREXGLUE_USE_D3D12=ON -DREXGLUE_USE_VULKAN=ON \
        -DREXGLUE_ENABLE_TRACY=OFF -DREXGLUE_BUILD_TESTS=OFF -DFABLE2_NO_PE_CLEAN=ON "$@"
}

configure "$@"
if [[ ! -f generated/default/sources.cmake ]]; then
    cmake --build "$build" --target fable_2_codegen
    configure "$@"
fi
cmake --build "$build" --target fable_2 rexgpu-xenos
