"""Compare the Rust replacements with this checkout's generated GOTY functions."""
import argparse
from pathlib import Path
import re
import shlex
import subprocess
from tempfile import TemporaryDirectory

project = Path(__file__).resolve().parents[3]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("build", type=Path, help="configured native Linux Ninja build")
parser.add_argument("--work", type=Path, help="parent directory for temporary build outputs")
args = parser.parse_args()
build = args.build.resolve()
generated = project / "generated/default"
names = {
    "FNV1Hash_821F3C28", "FNV1Hash_CaseInsensitive_82448030", "GetOrCreateByNameHash_8236E1B0",
    "ToLower_SdkRuntime_82CA4288", "ToLower_Ascii_821EE9E8", "Ctype_IsUpper_82CA6AD0",
    "__savegprlr_28", "__restgprlr_28",
}
pattern = re.compile(r"^DEFINE_REX_FUNC\((" + "|".join(names) + r")\) \{.*?^\}", re.M | re.S)
bodies = {}
for file in generated.glob("fable_2_recomp.*.cpp"):
    for match in pattern.finditer(file.read_text()):
        bodies[match[1]] = match[0]
if bodies.keys() != names:
    raise RuntimeError(f"Missing generated reference functions: {names - bodies.keys()}")
commands = subprocess.check_output(["ninja", "-C", build, "-t", "commands", "fable_2"], text=True)
compile_line = next(line for line in commands.splitlines() if line.endswith("/InitRenderSettings_8238DE58.cpp"))
cc = shlex.split(compile_line)
cc = cc[:cc.index("-MD")]
if "-include-pch" in cc:
    index = cc.index("-include-pch")
    del cc[index-1:index+3]
link = shlex.split(commands.splitlines()[-1])
runtime = next((Path(arg) for arg in link if arg.endswith("/librexruntime.so")), None)
if runtime is None:
    raise RuntimeError("Could not locate the native SDK runtime in the game link command")
sdk = (build / runtime).resolve().parent
with TemporaryDirectory(dir=args.work) as tmp:
    work = Path(tmp)
    reference = work / "reference.cpp"
    declarations = names | {"InitNameHash_8236D358", "Array_InsertOne_8236FDD8"}
    reference.write_text('#include "fable_2_pch.h"\n' +
                         "".join(f"DECLARE_REX_FUNC({name});\n" for name in sorted(declarations)) +
                         "\n".join(bodies.values()))
    subprocess.run(["cargo", "build", "--offline", "--locked", "--release", "--target-dir", work,
                    "--manifest-path", project/"rust/name_lookup/Cargo.toml"], check=True)
    subprocess.run([*cc, reference, Path(__file__).with_name("compare.cpp"),
                    project/"src/core/rust_names/name_lookup.cpp", work/"release/libfable2_names.a",
                    "-L", sdk, f"-Wl,-rpath,{sdk}", "-lrexruntime", "-lspdlog", "-lfmt",
                    "-pthread", "-ldl", "-o", work/"compare"], cwd=build, check=True)
    subprocess.run([work/"compare"], check=True)
