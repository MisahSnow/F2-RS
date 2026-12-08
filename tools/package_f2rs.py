"""Package an already-built F2-RS executable and its matching runtime."""
import argparse
import json
from pathlib import Path
import re
import shutil
import tarfile
import tempfile
from zipfile import ZIP_DEFLATED, ZipFile

ROOT = Path(__file__).resolve().parents[1]
LICENSES = {
    "ReXGlue.txt": "LICENSE",
    "SDL3.txt": "thirdparty/sdl3/LICENSE.txt",
    "FFmpeg-LGPL.txt": "thirdparty/FFmpeg/COPYING.LGPLv2.1",
}


def stage(package, platform, build, sdk_bin, version):
    windows = platform == "windows"
    if windows:
        files = {
            "fable_2.exe": build / "fable_2.exe",
            "rexruntime.dll": sdk_bin / "rexruntime.dll",
            "rexgpu-xenos.dll": sdk_bin / "rexgpu-xenos.dll",
            "rexgpu-xenos-vulkan.dll": sdk_bin / "rexgpu-xenos.dll",
        }
        launcher = package / "Launch Fable II.cmd"
        launcher.write_bytes(
            b'@echo off\r\nsetlocal\r\ncd /d "%~dp0"\r\n'
            b'"%~dp0fable_2.exe" --gpu_plugin=xenos-vulkan %*\r\n'
        )
    else:
        files = {
            "fable_2": build / "fable_2",
            "librexruntime.so": sdk_bin / "librexruntime.so",
            "librexgpu-xenos.so": sdk_bin / "librexgpu-xenos.so",
        }
        launcher = package / "run.sh"
        launcher.write_text(
            '#!/usr/bin/env bash\nset -euo pipefail\n'
            'cd -- "$(dirname -- "$0")"\n'
            'exec ./fable_2 --gpu_plugin=xenos "$@"\n',
            encoding="utf-8",
        )
        launcher.chmod(0o755)
    for filename, source in files.items():
        shutil.copy2(source, package / filename)

    shutil.copy2(ROOT / "config/fable2_config.toml", package)
    shutil.copy2(ROOT / "assets/app-icon.png", package)
    shutil.copytree(ROOT / "assets/fonts", package / "assets/fonts")
    shutil.copytree(ROOT / "src/lua", package / "data/scripts/recomp", ignore=shutil.ignore_patterns("__pycache__"))
    info = json.loads((build / "fable2_build.json").read_text(encoding="utf-8"))
    info["version"] = version
    (package / "fable2_build.json").write_text(json.dumps(info, indent=2) + "\n", encoding="utf-8")

    licenses = package / "licenses"
    licenses.mkdir()
    shutil.copy2(ROOT / "LICENSE", licenses / "F2-RS.txt")
    shutil.copy2(ROOT / "thirdparty/XenosTiling/LICENSE.txt", licenses / "XenosTiling.txt")
    shutil.copy2(ROOT / "thirdparty/tomlplusplus/LICENSE", licenses / "tomlplusplus.txt")
    for name, path in LICENSES.items():
        shutil.copy2(ROOT / "thirdparty/rexglue-sdk" / path, licenses / name)

    (package / "README.txt").write_text(
        f"F2-RS {version} for {platform.capitalize()} x64\n\n"
        "Put default.xex from a supported Fable II GOTY extraction beside the executable.\n"
        "Merge the extraction's data folder with the package's data folder. To use a\n"
        "separate extraction, pass --game_data_root with its full path.\n\n"
        f"Run {launcher.name} to start the game with Vulkan. The game stores its saves,\n"
        "settings and shader cache in this folder. Use a writable location.\n\n"
        "Game files and saves are supplied separately.\n",
        encoding="utf-8",
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platform", choices=("linux", "windows"))
    parser.add_argument("version")
    parser.add_argument("--build", required=True, type=Path)
    parser.add_argument("--sdk-bin", required=True, type=Path)
    parser.add_argument("--output", type=Path, default=ROOT / "out/dist")
    args = parser.parse_args()
    if not re.fullmatch(r"\d+\.\d+\.\d+(?:-[a-zA-Z0-9.-]+)?", args.version):
        parser.error("version must be a release number such as 0.1.0")
    args.output.mkdir(parents=True, exist_ok=True)
    name = f"F2-RS-v{args.version}-{args.platform}-x64"
    extension = ".zip" if args.platform == "windows" else ".tar.xz"
    destination = args.output / (name + extension)
    with tempfile.TemporaryDirectory(dir=args.output) as staging:
        temporary = Path(staging)
        package = temporary / name
        package.mkdir()
        stage(package, args.platform, args.build, args.sdk_bin, args.version)
        archive = temporary / destination.name
        if args.platform == "windows":
            with ZipFile(archive, "w", ZIP_DEFLATED) as bundle:
                for entry in sorted(package.rglob("*")):
                    if entry.is_file():
                        bundle.write(entry, entry.relative_to(temporary))
        else:
            with tarfile.open(archive, "w:xz", preset=4) as bundle:
                bundle.add(package, arcname=name)
        archive.replace(destination)
    print(destination)


if __name__ == "__main__":
    main()
