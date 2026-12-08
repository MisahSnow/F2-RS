"""Build a focused Rust UI comparison using callable generated GOTY originals."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import shlex
import subprocess

PROJECT = Path(__file__).resolve().parents[3]
SUITES = {
    "indexed-owner": ("RustUiIndexedOwner", "compare.cpp", (29,), (
        "ProcessAndSerializeAndProcess_82BABEE8", "sub_82BAC1C8",
    )),
    "paths": ("RustUiPaths", "compare_paths.cpp", (28, 29), (
        "StringInsert_82BA8850", "ProcessAndCompareAndProcess_82BA8AC8",
        "EraseByteFromBuffer_82BA8938", "MemMove_SdkRuntime_82CAA2E0",
    )),
}


def build_reference(generated, entry_names, declarations, helpers, destination):
    names = set(entry_names) | helpers
    pattern = re.compile(
        r"^DEFINE_REX_FUNC\((" + "|".join(sorted(names)) + r")\) \{.*?^\}",
        re.M | re.S,
    )
    bodies = {}
    for source in sorted(generated.glob("fable_2_recomp.*.cpp")):
        for match in pattern.finditer(source.read_text()):
            bodies[match[1]] = match[0]
        if names == bodies.keys():
            break
    if names != bodies.keys():
        raise RuntimeError(f"Missing generated bodies: {sorted(names - bodies.keys())}")
    entry_calls = re.compile(r"^(\s*)(" + "|".join(sorted(entry_names)) + r")\(ctx, base\);", re.M)
    destination.write_text(
        '#include "fable_2_pch.h"\n'
        + "".join(f"DECLARE_REX_FUNC({name});\n" for name in sorted(names | declarations))
        + "\n".join(entry_calls.sub(r"\1__imp__\2(ctx, base);", body) for body in bodies.values())
        + "\n",
    )


def native_tools(build):
    commands = subprocess.check_output(["ninja", "-C", build, "-t", "commands", "fable_2"], text=True)
    compile_line = next(line for line in commands.splitlines() if line.endswith("/InitRenderSettings_8238DE58.cpp"))
    compile_args = shlex.split(compile_line)
    compile_args = compile_args[:compile_args.index("-MD")]
    if "-include-pch" in compile_args:
        index = compile_args.index("-include-pch")
        del compile_args[index - 1:index + 3]
    link = shlex.split(commands.splitlines()[-1])
    runtime = next((Path(arg) for arg in link if arg.endswith("/librexruntime.so")), None)
    if runtime is None:
        raise RuntimeError("Missing librexruntime.so from the existing Linux build")
    return compile_args, (build / runtime).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("build", type=Path, help="configured native Linux Ninja build")
    parser.add_argument("--generated", type=Path, required=True, help="generated GOTY sources")
    parser.add_argument("--work", type=Path, required=True, help="scratch output directory")
    parser.add_argument("--suite", choices=SUITES, default="indexed-owner")
    parser.add_argument("--opt", choices=("1", "3"), default="3")
    args = parser.parse_args()
    build, generated, work = (path.resolve() for path in (args.build, args.generated, args.work))
    work.mkdir(parents=True, exist_ok=True)
    module, fixture, slots, extra_callees = SUITES[args.suite]
    manifest = PROJECT / "src/core/hotfunc/ui" / f"{module}.inc"
    source = manifest.read_text()
    entries = set(re.findall(r"^UI_ENTRY\((0x[\dA-F]+),\s*(\w+),", source, re.M))
    callees = set(re.findall(r"^UI_CALLEE\((\w+)\)", source, re.M)) | set(extra_callees)
    registration = (generated / "fable_2_register.cpp").read_text()
    mapped = set(re.findall(r"SetFunction\((0x[\dA-F]+),\s*(\w+)\)", registration))
    if not entries or not entries <= mapped:
        raise RuntimeError(f"Incorrect guest address registration: {entries - mapped}")
    entry_names = {name for _, name in entries}
    print("Matched GOTY dispatch entries:", ", ".join(address for address, _ in sorted(entries)), flush=True)

    reference = work / "reference.cpp"
    if entry_names & callees:
        raise RuntimeError("An entry is also declared as a fixture callee")
    helpers = {f"__{kind}gprlr_{slot}" for kind in ("save", "rest") for slot in slots}
    build_reference(generated, entry_names, callees, helpers, reference)
    compile_args, sdk = native_tools(build)
    subprocess.run(
        ["cargo", "build", "--offline", "--locked", "--release", "--target-dir", work / "cargo",
         "--manifest-path", PROJECT / "rust/host/Cargo.toml"],
        check=True,
    )

    # As in prepare-debug-scratch.py, compile sources separately to keep
    # optimized reference and adapter objects available for inspection.
    def compile_one(source):
        obj = work / f"{source.stem}.o"
        subprocess.run(
            [*compile_args, "-DFABLE2_RUST_HOST=1", f"-I{PROJECT / 'src'}", f"-O{args.opt}",
             "-gline-tables-only", "-c", source, "-o", obj],
            cwd=build, check=True,
        )
        return obj

    comparison = Path(__file__).with_name(fixture)
    with ThreadPoolExecutor(max_workers=2) as pool:
        objects = list(pool.map(compile_one, [reference, comparison, manifest.with_suffix(".cpp")]))
    executable = work / "compare"
    subprocess.run(
        [compile_args[0], *objects, work / "cargo/release/libfable2_host.a",
         "-L", sdk, f"-Wl,-rpath,{sdk}", "-lrexruntime", "-lspdlog", "-lfmt", "-pthread",
         "-ldl", "-o", executable],
        cwd=build, check=True,
    )
    subprocess.run([executable], check=True)


if __name__ == "__main__":
    main()
