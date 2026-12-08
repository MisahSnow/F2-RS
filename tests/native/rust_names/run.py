"""Compare the Rust replacements with this checkout's generated GOTY functions."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import shlex
import subprocess
from tempfile import TemporaryDirectory

project = Path(__file__).resolve().parents[3]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("build", type=Path, help="configured native Linux Ninja build")
parser.add_argument("--work", type=Path, help="parent directory for temporary build outputs")
parser.add_argument("--generated", type=Path, default=project / "generated/default",
                    help="locally generated GOTY functions for the reference build")
parser.add_argument("--suite", choices=("names", "register-stack", "ui-properties", "ui-menu"), default="names")
parser.add_argument("--ui-address", action="append", default=[], metavar="ADDRESS",
                    help="run a mapped UI property entry, repeat to select several")
parser.add_argument("--ui-trace-fallback", action="store_true",
                    help="run the UI property candidates with guest tracing enabled")
parser.add_argument("--jobs", type=int, default=1, help="parallel C++ compilation jobs")
args = parser.parse_args()
if (args.ui_address or args.ui_trace_fallback) and args.suite != "ui-properties":
    parser.error("--ui-address and --ui-trace-fallback require --suite ui-properties")
if args.jobs < 1:
    parser.error("--jobs must be positive")
build = args.build.resolve()
generated = args.generated.resolve()
reference_only_calls = set()
reference_aliases = {}
imports = set()
names = {
    "FNV1Hash_821F3C28", "FNV1Hash_CaseInsensitive_82448030", "GetOrCreateByNameHash_8236E1B0",
    "ToLower_SdkRuntime_82CA4288", "ToLower_Ascii_821EE9E8", "Ctype_IsUpper_82CA6AD0",
    "__savegprlr_28", "__restgprlr_28",
}
if args.suite in ("ui-properties", "ui-menu"):
    crate, library = "host", "fable2_host"
    ui = project / "src/core/hotfunc/ui"
    if args.suite == "ui-menu":
        manifests = [ui / "RustUiMenu.inc"]
        comparison = project / "tests/native/rust_ui_menu/compare.cpp"
        slots = (25, 26, 27)
    else:
        manifests = [ui / name for name in
                     ("RustUiEntries.inc", "RustUiRecords.inc", "RustUiFlow.inc", "RustUiLookup.inc",
                      "RustUiTree.inc", "RustUiPool.inc", "RustUiOwnership.inc", "RustUiMethods.inc",
                      "RustUiScriptValues.inc", "RustUiScriptTables.inc", "RustUiVectors.inc",
                      "RustUiUserdata.inc", "RustUiFields.inc", "RustUiStringLibrary.inc", "RustUiPatterns.inc", "RustUiPatternMatch.inc", "RustUiStringSearch.inc", "RustUiSubstitution.inc", "RustUiStringFormat.inc", "RustUiTextCommands.inc",
                      "RustUiFontResources.inc", "RustUiTextWidgets.inc",
                      "RustUiOptionValues.inc", "RustUiOptionTree.inc", "RustUiOptionScopes.inc",
                      "RustUiRenderQueue.inc", "RustUiTextRegistry.inc", "RustUiRequests.inc", "RustUiTextPool.inc", "RustUiTextElements.inc", "RustUiTextBuffers.inc", "RustUiTextOrder.inc", "RustUiTextFrame.inc", "RustUiTextProvider.inc", "RustUiTextObject.inc", "RustUiTextResources.inc", "RustUiTextMarkup.inc", "RustUiFontDispatch.inc", "RustUiFontRoutes.inc", "RustUiTextLifetime.inc", "RustUiTextAssembly.inc", "RustUiTextLayout.inc", "RustUiFrontMenu.inc", "RustUiFrontMenuEvents.inc", "RustUiSetup.inc", "RustUiContentLoad.inc", "RustUiResourceRequests.inc", "RustUiResourceQueue.inc")]
        comparison = project / "tests/native/rust_ui_entries/compare.cpp"
        manifests.append(ui / "RustUiModuleCallbacks.inc")
        manifests.append(ui / "RustUiScriptLifecycle.inc")
        manifests.append(ui / "RustUiScriptVector.inc")
        manifests.append(ui / "RustUiDisplayDevice.inc")
        manifests.append(ui / "RustUiIndexedValues.inc")
        manifests.append(ui / "RustUiControlState.inc")
        manifests.append(ui / "RustUiIndexedOwner.inc")
        manifests.append(ui / "RustUiIndexedOwnerCleanup.inc")
        manifests.append(ui / "RustUiIndexedCommands.inc")
        manifests.append(ui / "RustUiIndexedData.inc")
        manifests.append(ui / "RustUiWidgetNodes.inc")
        manifests.append(ui / "RustUiWidgetRebuild.inc")
        manifests.append(ui / "RustUiWidgetData.inc")
        manifests.append(ui / "RustUiScriptWidget.inc")
        manifests.append(ui / "RustUiCurve.inc")
        manifests.append(ui / "RustUiScriptOwner.inc")
        manifests.append(ui / "RustUiScriptRegistration.inc")
        manifests.append(ui / "RustUiScriptApply.inc")
        manifests.append(ui / "RustUiOwnedCollection.inc")
        manifests.append(ui / "RustUiStreamSections.inc")
        manifests.append(ui / "RustUiWidgetSearch.inc")
        manifests.append(ui / "RustUiScriptDebug.inc")
        manifests.append(ui / "RustUiScriptState.inc")
        manifests.append(ui / "RustUiPoolStatistics.inc")
        manifests.append(ui / "RustUiPoolReport.inc")
        manifests.append(ui / "RustUiPoolSnapshot.inc")
        manifests.append(ui / "RustUiPaths.inc")
        slots = (16, 20, 21, 22, 24, 25, 26, 27, 28, 29)
    pattern = re.compile(r"^UI_(?:ENTRY|HOOK)\((0x[\da-fA-F]+),\s*(\w+),", re.M)
    entries = [(int(address, 16), name) for manifest in manifests
               for address, name in pattern.findall(manifest.read_text())]
    names = {name for _, name in entries}
    adapter = [manifest.with_suffix(".cpp") for manifest in manifests]
    flags = ["-DFABLE2_RUST_HOST=1", f"-I{project / 'src'}"]
    dependencies = {symbol for manifest in manifests for symbol in
                    re.findall(r"^UI_CALLEE\((\w+)(?:,|\))", manifest.read_text(), re.M)}
    imports = {symbol for manifest in manifests for symbol in
               re.findall(r"^UI_IMPORT\((\w+),", manifest.read_text(), re.M)}
    overlapping_dependencies = names & (dependencies | imports)
    if overlapping_dependencies:
        duplicates = ", ".join(sorted(overlapping_dependencies))
        raise RuntimeError(f"Migrated UI entries still declared as callback stubs: {duplicates}")
    stack_helpers = {f"__{kind}gprlr_{slot}" for kind in ("save", "rest") for slot in slots}
    if args.suite == "ui-properties":
        stack_helpers |= {"__savegprlr_15", "__restgprlr_15", "__savefpr_26", "__restfpr_26", "__savegprlr_14", "__restgprlr_14", "__savegprlr_17", "__restgprlr_17", "__savegprlr_18", "__restgprlr_18", "__savegprlr_19", "__restgprlr_19", "__savefpr_14", "__restfpr_14", "__savefpr_16", "__restfpr_16", "__savefpr_19", "__restfpr_19", "__savefpr_25", "__restfpr_25", "__savegprlr_23", "__restgprlr_23",
                          "ToLower_Ascii_821EE9E8", "ToUpper_SdkRuntime_821EEB10", "FindSubstring_821E6388",
                          "ListNodeInsert_8234D268", "SpliceListNode_82301AE0", "sub_82728A68",
                          "ProcessDispatch6_822D8FF8",
                          "GrowRegion_823F9AE0", "ProcessFloat_8229DE10",
                          "sub_82188568",
                          "SearchElementArray_822CDF48",
                          "List_SpliceNode_827C6448", "sub_827C64C0", "ProcessAndProcessAndProcess763_82FFFB40",
                          "List_SpliceNode4_82C239D0", "ProcessAndUpdateLinkedList_82C23A48", "sub_82BE7530"}
    declarations = names | dependencies | stack_helpers | {"Free_SizeBucketed_Thunk_8221BE68", "Free_Thunk_824FE010"}
    registrations = {(int(address, 16), name) for address, name in
                     re.findall(r"SetFunction\((0x[\da-fA-F]+),\s*(\w+)\)",
                                (generated / "fable_2_register.cpp").read_text())}
    if (len(entries) != len(names) or len({address for address, _ in entries}) != len(entries)
            or not set(entries) <= registrations):
        raise RuntimeError("Every UI override must match a distinct mapped guest address")

    tracker = json.loads((project / "config/rust_progress.json").read_text())
    inventory = tracker["ui_inventory"]
    ranges = [(int(region["start"], 16), int(region["end"], 16)) for region in inventory["regions"]]
    named = set(inventory["named_entries"])
    mapped_ui = {address for address, name in registrations
                 if name in named or any(start <= address < end for start, end in ranges)}
    if len(mapped_ui) != inventory["mapped"] or not {address for address, _ in entries} <= mapped_ui:
        raise RuntimeError("The tracker inventory does not match the GOTY dispatch map")
    print(f"Matched UI inventory of {len(mapped_ui)} mapped addresses", flush=True)
    if args.suite == "ui-properties":
        reference_only_calls = names.copy()
        reference_aliases["FloatToIntProcess_82284810"] = "WidgetRecordAppendReference"
        reference_aliases["StringCopyN_822CD828"] = "ScriptLabelCopyReference"
        reference_aliases["ProcessMatrix_8229DBD8"] = "MatrixComposeReference"
        reference_aliases["sub_82188568"] = "ReadScriptFloatReference"
        reference_aliases["SearchElementArray_822CDF48"] = "FindScriptTableElementReference"
        names.update(reference_aliases)
    names |= stack_helpers
elif args.suite == "register-stack":
    names = {f"__{kind}_{slot}" for kind in ("savegprlr", "restgprlr", "savefpr", "restfpr")
             for slot in range(27, 32)}
    crate, library = "host", "fable2_host"
    adapter = [project / "src/core/hotfunc/memory/RustRegisterStack.cpp"]
    comparison = project / "tests/native/rust_register_stack/compare.cpp"
    flags = ["-DFABLE2_RUST_HOST=1", f"-I{project / 'src'}"]
    declarations = names
    # Confirm coverage of distinct executable addresses, including the linker aliases.
    registrations = re.findall(r"SetFunction\((0x[\da-fA-F]+),\s*(\w+)\)",
                               (generated / "fable_2_register.cpp").read_text())
    matches = [(address, name) for address, name in registrations if name in names]
    if {name for _, name in matches} != names or len({address for address, _ in matches}) != 20:
        raise RuntimeError("The register stack suite must cover 20 mapped guest addresses")
else:
    crate, library = "name_lookup", "fable2_names"
    adapter = [project / "src/core/rust_names/name_lookup.cpp"]
    comparison = Path(__file__).with_name("compare.cpp")
    flags = []
    declarations = names | {"InitNameHash_8236D358", "Array_InsertOne_8236FDD8"}
pattern = re.compile(r"^DEFINE_REX_FUNC\((" + "|".join(names) + r")\) \{.*?^\}", re.M | re.S)
bodies = {}
for file in generated.glob("fable_2_recomp.*.cpp"):
    for match in pattern.finditer(file.read_text()):
        bodies[match[1]] = match[0]
if bodies.keys() != names:
    raise RuntimeError(f"Missing generated reference functions: {names - bodies.keys()}")
for original, alias in reference_aliases.items():
    bodies[alias] = bodies.pop(original).replace(f"DEFINE_REX_FUNC({original})", f"DEFINE_REX_FUNC({alias})", 1)
if reference_only_calls:
    # Calls within a migrated subsystem must stay on the reference side.
    call = re.compile(r"^(\s*)(" + "|".join(sorted(reference_only_calls)) + r")\(ctx, base\);", re.M)
    bodies = {name: call.sub(r"\1__imp__\2(ctx, base);", body) for name, body in bodies.items()}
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
    reference.write_text('#include "fable_2_pch.h"\n' +
                         "".join(f"DECLARE_REX_FUNC({name});\n" for name in sorted(declarations)) +
                         "".join(f"REX_EXTERN(__imp__{name});\n" for name in sorted(imports)) +
                         "\n".join(bodies.values()))
    subprocess.run(["cargo", "build", "--offline", "--locked", "--release", "--target-dir", work,
                    "--manifest-path", project / "rust" / crate / "Cargo.toml"], check=True)
    sources = [reference, comparison, *adapter]
    if args.jobs > 1:
        def compile_one(item):
            index, source = item
            obj = work / f"{index}-{source.stem}.o"
            subprocess.run([*cc, *flags, "-c", source, "-o", obj], cwd=build, check=True)
            return obj

        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            sources = list(pool.map(compile_one, enumerate(sources)))
        link_command = [cc[0]]
    else:
        link_command = [*cc, *flags]
    subprocess.run([*link_command, *sources,
                    work / "release" / f"lib{library}.a",
                    "-L", sdk, f"-Wl,-rpath,{sdk}", "-lrexruntime", "-lspdlog", "-lfmt",
                    "-pthread", "-ldl", "-o", work/"compare"], cwd=build, check=True)
    trace_fallback = ["--trace-fallback"] if args.ui_trace_fallback else []
    subprocess.run([work/"compare", *trace_fallback, *args.ui_address], check=True)
