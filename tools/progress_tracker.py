#!/usr/bin/env python3
"""Local GTK dashboard for the F2-RS engine rewrite."""

import argparse
from datetime import datetime
from functools import lru_cache, partial
import hashlib
import json
import os
import re
from pathlib import Path
import subprocess
from tempfile import NamedTemporaryFile
from threading import Thread


PROJECT = Path(__file__).resolve().parents[1]
MANIFEST = PROJECT / "config/rust_progress.json"
BUILD = PROJECT.parent / "fable2-rust-names/game/fable_2"
STATE = Path(os.environ.get("XDG_STATE_HOME", Path.home() / ".local/state")) / "f2-rs-progress/roadmap.json"
PHASES = {"natural-walk": "Walk to the crowd", "crowd-facing": "Facing the crowd", "crowd-pan": "Panning at the crowd"}
PLANNING_STATES = ("Planned", "In progress", "Ready for parity checks")
FEATURE_STATES = ("Planned", "In progress", "Ready for testing", "Complete")
AUTO_REFRESH_MS = 5000


def read_json(path):
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {}
    return data if isinstance(data, dict) else {}


def save_roadmap(path, state):
    path.parent.mkdir(parents=True, exist_ok=True)
    temp = NamedTemporaryFile(mode="w", dir=path.parent, encoding="utf-8", delete=False)
    temporary = Path(temp.name)
    try:
        with temp:
            json.dump(state, temp, indent=2)
            temp.write("\n")
        temporary.replace(path)
    finally:
        temporary.unlink(missing_ok=True)


def read_symbols(build):
    try:
        process = subprocess.run(
            ["nm", "-g", "--defined-only", str(build)], capture_output=True,
            text=True, errors="replace", check=True, timeout=10,
        )
    except (OSError, subprocess.SubprocessError):
        return None
    if not process.stdout.strip():
        return None
    return {columns[2] for line in process.stdout.splitlines()
            if len(columns := line.split()) == 3 and columns[1] == "T"}


def build_identity(build):
    info = build.stat()
    return (info.st_dev, info.st_ino, info.st_size, info.st_mtime_ns, info.st_ctime_ns)


@lru_cache(maxsize=1)
def inspect_build(build, identity):
    with build.open("rb") as executable:
        digest = hashlib.file_digest(executable, "sha256").hexdigest()
    symbols = read_symbols(build)
    if build_identity(build) != identity:
        raise OSError("Executable changed during inspection")
    return digest, symbols


def read_benchmark(artifacts, digest):
    if not digest:
        return None
    receipts = sorted(artifacts.glob("fable2-rust-*/installed.json"), reverse=True)
    matches = []
    for receipt_path in receipts:
        receipt = read_json(receipt_path)
        if receipt.get("sha256") != digest:
            continue
        data = read_json(receipt_path.with_name("performance.json"))
        if data.get("hashes", {}).get("Updated Rust") != digest:
            continue
        results = data.get("median", data.get("runs", {})).get("Updated Rust", {})
        if all(metric in results.get(phase, {}) for phase in PHASES
               for metric in ("average_fps", "slow1_ms", "slow01_ms")):
            matches.append((receipt_path, data, results))
    return max(matches, key=lambda item: item[0].stat().st_mtime, default=None)


def read_install(artifacts, digest):
    if not digest:
        return None, {}
    matches = []
    for path in artifacts.glob("fable2-rust-*/installed.json"):
        receipt = read_json(path)
        if receipt.get("sha256") == digest:
            matches.append((path, receipt))
    return max(matches, key=lambda item: item[0].stat().st_mtime, default=(None, {}))


def read_verification(evidence, digest):
    checks = []
    viewports = evidence.get("ui_resolutions", {}).values()
    sizes = [view["size"].replace("x", " × ") for view in viewports
             if view.get("binary") == digest and view.get("size")]
    if sizes:
        checks.append(("UI smoke tests", ", ".join(sizes)))
    geometry = evidence.get("geometry_comparisons")
    keycaps = evidence.get("keycap_comparisons")
    if geometry and keycaps:
        checks.append(("Layout and keyboard prompts", f"{geometry:,} geometry cases and {keycaps:,} keycap image stages"))
    ui_entries = evidence.get("ui_entries", {})
    if ui_entries.get("binary") == digest and ui_entries.get("matched") and ui_entries.get("cases"):
        checks.append(("Gameface entry points",
                       f"{ui_entries['matched']:,} entry points across {ui_entries['cases']:,} differential cases"))
    parity = evidence.get("parity", {})
    if all(name in parity for name in ("bc3", "argb", "rebuilt")):
        checks.append(("GUI texture parity", f"{parity['bc3']:,} BC3 textures, {parity['argb']:,} ARGB textures, and {parity['rebuilt']} rebuilt banks"))
    return checks


def snapshot(build, artifacts):
    data = json.loads(MANIFEST.read_text(encoding="utf-8"))
    try:
        digest, symbols = inspect_build(build, build_identity(build))
    except OSError:
        digest, symbols = None, None
    else:
        if symbols is None:
            inspect_build.cache_clear()
    for component in data["engine"]:
        required = component.get("rust_symbols")
        if required and (symbols is None or not symbols.issuperset(required)):
            component["status"] = "Awaiting build"
    guest_batches = []
    replacements = set()
    ui_replacements = set()
    for batch in data["compatibility"]:
        entries = batch.get("entries")
        uses_manifest = entries is None
        if uses_manifest:
            manifest = (PROJECT / batch["entry_manifest"]).read_text(encoding="utf-8")
            entries = re.findall(r"^UI_(?:ENTRY|HOOK)\(0x[0-9a-fA-F]+,\s*(\w+)\s*,", manifest, re.M)
        linked = set()
        # Manifest replacements are strong symbols. Unported entries still have
        # weak guest aliases, so a pending Rust helper cannot hide installed ports.
        if symbols is not None and (uses_manifest or symbols.issuperset(batch["rust_symbols"])):
            linked = symbols.intersection(entries)
        guest_batches.append({**batch, "entries": entries, "linked": sorted(linked)})
        replacements.update(linked)
        if batch.get("subsystem") == "ui":
            ui_replacements.update(linked)
    benchmark = read_benchmark(artifacts, digest)
    receipt, install = read_install(artifacts, digest)
    evidence = {**(benchmark[1] if benchmark else {}), **install.get("verification", {})}
    return {**data, "build": str(build), "sha256": digest,
            "guest_count": len(replacements) if symbols is not None else None,
            "ui_count": len(ui_replacements) if symbols is not None else None,
            "compatibility": guest_batches, "benchmark": benchmark,
            "install_receipt": str(receipt) if receipt else None,
            "verification": read_verification(evidence, digest)}


CSS = b"""
window, headerbar { background: #111a23; color: #e7edf4; }
headerbar { min-height: 38px; padding: 0 8px; border-bottom: 1px solid #283644; }
.screen { background: #111a23; }
.heading { font-size: 25px; font-weight: 750; }
.subheading { font-size: 18px; font-weight: 720; }
.muted { color: #a8b7c6; }
.metric { font-size: 27px; font-weight: 750; color: #f7fafc; }
.card, .panel { background: #192531; border: 1px solid #2b3b4a; border-radius: 10px; }
.metric-name { font-size: 12px; font-weight: 700; color: #b3c2d0; }
progressbar text { font-size: 12px; color: #b3c2d0; }
progressbar trough { min-height: 8px; background: #2b3b4a; border: none; border-radius: 4px; }
progressbar progress { min-height: 8px; min-width: 2px; margin: 0; background: #a2edcf; border: none; border-radius: 4px; }
.row-title { font-weight: 700; }
.pill { padding: 4px 9px; border-radius: 8px; font-weight: 700; background: #263647; color: #c6d5e4; }
.native { background: #183c37; color: #a2edcf; }
.partial { background: #41351b; color: #f4d69a; }
.build-id { font-family: monospace; color: #d6e2ed; }
button, dropdown > button { color: #edf4fa; background: #253646; border: 1px solid #3b5368; border-radius: 7px; }
button:hover, dropdown > button:hover { background: #34506a; }
button:checked { color: #12202a; background: #a2edcf; }
stackswitcher button { min-width: 70px; min-height: 30px; padding: 0 11px; margin-right: 3px; }
headerbar button.refresh { min-height: 25px; padding: 0 8px; margin-right: 8px; }
.panel dropdown > button { min-width: 157px; min-height: 28px; padding: 0 8px; }
.panel button { min-height: 28px; padding: 0 8px; }
popover contents, popover modelbutton { color: #edf4fa; background: #243646; }
"""


def run_ui(build, artifacts, state_path, guide):
    import gi
    gi.require_version("Gtk", "4.0")
    from gi.repository import Gdk, Gio, GLib, Gtk

    GLib.set_prgname("io.github.F2RS.Progress")

    def label(text, class_name=None, wrap=False):
        widget = Gtk.Label(label=text, xalign=0, wrap=wrap)
        if class_name:
            widget.add_css_class(class_name)
        return widget

    def box(*children, horizontal=False, spacing=8, padding=0):
        orientation = Gtk.Orientation.HORIZONTAL if horizontal else Gtk.Orientation.VERTICAL
        widget = Gtk.Box(orientation=orientation, spacing=spacing)
        widget.set_margin_start(padding)
        widget.set_margin_end(padding)
        widget.set_margin_top(padding)
        widget.set_margin_bottom(padding)
        for child in children:
            widget.append(child)
        return widget

    def panel(*children, style="panel"):
        widget = box(box(*children, spacing=8, padding=15))
        widget.add_css_class(style)
        return widget

    def progress_bar(name, count, total, show_text=False):
        fraction = min(count / total, 1.0)
        bar = Gtk.ProgressBar(fraction=fraction, show_text=show_text)
        if show_text:
            bar.set_text(f"{fraction:.1%}")
        bar.update_property([Gtk.AccessibleProperty.LABEL], [name])
        return bar

    def metric(name, count, total, detail, show_progress=True):
        value = f"{count:,} / {total:,}" if count is not None else "Unavailable"
        content = [label(name, "metric-name"), label(value, "metric")]
        if show_progress and count is not None and total:
            content.append(progress_bar(name, count, total, show_text=True))
        content.append(label(detail, "muted", wrap=True))
        return panel(*content, style="card")

    def row(name, detail, right):
        description = box(label(name, "row-title"), label(detail, "muted", wrap=True), spacing=3)
        description.set_hexpand(True)
        right.set_valign(Gtk.Align.CENTER)
        return box(description, right, horizontal=True, spacing=16, padding=8)

    def show_error(window, message, detail):
        Gtk.AlertDialog(message=message, detail=detail).show(window)

    def link_button(window, name, path):
        button = Gtk.Button(label=name)
        button.set_sensitive(path.exists())

        def open_file(_button):
            try:
                Gio.AppInfo.launch_default_for_uri(path.resolve().as_uri(), None)
            except GLib.Error as error:
                show_error(window, f"Could not open {name.lower()}", str(error))

        button.connect("clicked", open_file)
        return button

    def inventory_page(data, _window, key, description):
        areas = {}
        for item in data[key]:
            status = label(item["status"], "pill")
            status.add_css_class(item["status"].lower().replace(" ", "-"))
            component = row(item["name"], item["detail"], status)
            component.set_tooltip_text(item.get("source"))
            areas.setdefault(item["area"], []).append(component)
        legend = label(description, "muted", wrap=True)
        return box(legend, *(panel(label(area, "subheading"), *rows) for area, rows in areas.items()), spacing=12)

    def roadmap_page(data, window, key="roadmap", title="Roadmap", states=PLANNING_STATES):
        state = data["roadmap_state"]
        roadmap = []
        for item in data[key]:
            chooser = Gtk.DropDown.new_from_strings(states)
            current = state.get(item["id"], states[0])
            chooser.set_selected(states.index(current) if current in states else 0)
            chooser.update_property([Gtk.AccessibleProperty.LABEL], [f"Status for {item['name']}"])

            def update(widget, _property, task=item["id"]):
                changed = {**read_json(state_path), task: states[widget.get_selected()]}
                try:
                    save_roadmap(state_path, changed)
                except OSError as error:
                    show_error(window, "Could not save roadmap status", str(error))

            chooser.connect("notify::selected", update)
            roadmap.append(row(item["name"], item["detail"], chooser))
        return panel(label(title, "subheading"), *roadmap)

    def benchmarks_page(data, window):
        benchmark = data["benchmark"]
        if not benchmark:
            return panel(label("Crowd benchmark", "subheading"),
                         label("No benchmark receipt matches the installed executable.", "muted"))
        receipt, evidence, metrics = benchmark
        previous = evidence.get("median", evidence.get("runs", {})).get("Previous Rust", {})
        scene_size = evidence.get("smoke_test", evidence.get("cold_index_runtime", {})).get("scene")
        grid = Gtk.Grid(column_spacing=22, row_spacing=14, column_homogeneous=True)
        for column, title in enumerate(("Scene", "Average FPS", "Slowest 1%", "Slowest 0.1%")):
            grid.attach(label(title, "metric-name"), column, 0, 1, 1)
        for index, (key, scene) in enumerate(PHASES.items(), 1):
            record = metrics[key]
            grid.attach(label(scene, "row-title", wrap=True), 0, index, 1, 1)
            for column, (field, suffix) in enumerate((("average_fps", ""), ("slow1_ms", " ms"),
                                                      ("slow01_ms", " ms")), 1):
                value = record[field]
                cell = label(f"{value:.1f}{suffix}")
                prior = previous.get(key, {}).get(field)
                footnote = label(f"Previous {prior:.1f}{suffix}", "muted") if prior is not None else None
                grid.attach(box(cell, footnote, spacing=4) if footnote else cell, column, index, 1, 1)
        note = label(f"{scene_size.replace('x', ' × ')} render resolution" if scene_size else "Bowerstone Old Town", "muted")
        links = box(link_button(window, "Benchmark report", receipt.with_name("Progress.md")),
                    link_button(window, "Raw measurements", receipt.with_name("performance.json")), horizontal=True)
        return panel(label("Bowerstone crowd benchmark", "subheading"), note, grid,
                     label("Slowest 1% and 0.1% are averages over those frames.", "muted", wrap=True), links)

    def build_page(data, window):
        digest = data["sha256"]
        executable = Path(data["build"])
        build_status = label(f"SHA-256  {digest}" if digest else "Executable unavailable", "build-id", wrap=True)
        build_status.set_selectable(True)
        build_path = label(str(executable), "muted", wrap=True)
        build_path.set_selectable(True)
        receipt = Path(data["install_receipt"]) if data["install_receipt"] else None
        actions = [link_button(window, "Build folder", executable.parent), link_button(window, "Contributor guide", guide)]
        if receipt:
            actions.append(link_button(window, "Install receipt", receipt))
        details = [label("Fable II - Rust Build", "subheading"), build_path, build_status]
        if receipt:
            installed = datetime.fromtimestamp(receipt.stat().st_mtime)
            details.append(label(f"Install verified on {installed:%Y-%m-%d}", "muted"))
        info = panel(*details, box(*actions, horizontal=True))
        groups = []
        for batch in data["compatibility"]:
            count = len(batch["linked"])
            total = len(batch["entries"])
            available = data["guest_count"] is not None
            title = f"{count:,} / {total:,} linked" if available else "Unavailable"
            status = label(title, "pill")
            if available and total and count == total:
                status.add_css_class("native")
            batch_progress = box(status, spacing=4)
            batch_progress.set_size_request(128, -1)
            if available and total:
                batch_progress.append(progress_bar(batch["name"], count, total))
            groups.append(row(batch["name"], batch["detail"], batch_progress))
        content = [info]
        if data["verification"]:
            checks = [box(label(name, "row-title"), label(result, "muted", wrap=True), spacing=3)
                      for name, result in data["verification"]]
            content.append(panel(label("Build verification", "subheading"), *checks))
        content.append(panel(label("PowerPC compatibility", "subheading"), *groups))
        return box(*content, spacing=16)

    def overview(data):
        native = sum(item["status"] == "Native" for item in data["engine"])
        ui_count = data["ui_count"]
        ui_total = data["ui_inventory"]["mapped"]
        cards = box(metric("Native Rust components", native, len(data["engine"]), "Among identified components",
                           show_progress=False),
                    metric("Xbox entry points replaced", data["guest_count"], data["guest_entries"], "Mapped Xbox entry points"),
                    metric("UI entry points replaced", ui_count, ui_total,
                           f"{ui_total - ui_count:,} UI entry points remaining" if ui_count is not None else "GOTY UI inventory"),
                    horizontal=True, spacing=12)
        cards.set_homogeneous(True)
        return cards

    pages = (
        ("engine", "Engine", partial(inventory_page, key="engine", description=(
            "Native means Rust implements the component listed here. Partial means some of its work runs in Rust. "
            "Unported means it uses the original game or C++ host."
        )), ("engine",)),
        ("translation_layers", "Translation Layer", partial(inventory_page, key="translation_layers", description=(
            "Guest runtime entries support code that still uses the Xbox 360 execution model. "
            "Original data entries cover Xbox formats that the native engine needs to read or convert."
        )), ("translation_layers",)),
        ("roadmap", "Roadmap", roadmap_page, ("roadmap", "roadmap_state")),
        ("extra_features", "Extra Features",
         partial(roadmap_page, key="extra_features", title="Extra Features Roadmap", states=FEATURE_STATES),
         ("extra_features", "roadmap_state")),
        ("benchmarks", "Benchmarks", benchmarks_page, ("benchmark",)),
        ("build", "Build", build_page, ("build", "sha256", "install_receipt", "verification", "compatibility", "guest_count")),
    )
    overview_keys = ("engine", "guest_count", "guest_entries", "ui_count", "ui_inventory")

    class ProgressApp(Gtk.Application):
        def do_activate(self):
            if self.get_active_window():
                self.get_active_window().present()
                return
            css = Gtk.CssProvider()
            css.load_from_data(CSS)
            Gtk.StyleContext.add_provider_for_display(Gdk.Display.get_default(), css, Gtk.STYLE_PROVIDER_PRIORITY_APPLICATION)
            self.window = Gtk.ApplicationWindow(application=self, title="F2-RS Progress", default_width=1020, default_height=780)
            self.data = None
            self.reading = False
            self.refresh_timer = None

            header = Gtk.HeaderBar()
            refresh_button = Gtk.Button(label="Refresh")
            refresh_button.add_css_class("refresh")
            refresh_button.connect("clicked", self.refresh)
            header.pack_end(refresh_button)
            auto_refresh = Gtk.ToggleButton(label="Auto-refresh · 5 s", active=True)
            auto_refresh.add_css_class("refresh")
            auto_refresh.connect("toggled", self.toggle_auto_refresh)
            header.pack_end(auto_refresh)
            self.window.set_titlebar(header)

            self.status = label("Reading tracker data…", "muted", wrap=True)
            self.cards = box()
            self.stack = Gtk.Stack()
            for name, title, _, _ in pages:
                scroller = Gtk.ScrolledWindow(hscrollbar_policy=Gtk.PolicyType.NEVER, vexpand=True)
                scroller.set_child(Gtk.Viewport())
                self.stack.add_titled(scroller, name, title)
            tabs = Gtk.StackSwitcher(stack=self.stack, halign=Gtk.Align.START)
            body = box(label("Engine rewrite", "heading"), self.status, self.cards, tabs, self.stack,
                       spacing=14, padding=20)
            body.add_css_class("screen")
            self.window.set_child(body)
            self.window.present()
            self.toggle_auto_refresh(auto_refresh)

        def toggle_auto_refresh(self, button):
            if self.refresh_timer is not None:
                GLib.source_remove(self.refresh_timer)
                self.refresh_timer = None
            if button.get_active():
                self.refresh()
                self.refresh_timer = GLib.timeout_add(AUTO_REFRESH_MS, self.refresh_tick)

        def refresh_tick(self):
            self.refresh()
            return GLib.SOURCE_CONTINUE

        def refresh(self, _button=None):
            if self.reading:
                return
            self.reading = True
            Thread(target=self.read_snapshot, daemon=True).start()

        def read_snapshot(self):
            try:
                data = snapshot(build, artifacts)
            except (OSError, ValueError, KeyError) as error:
                GLib.idle_add(self.finish_refresh, None, str(error))
            else:
                GLib.idle_add(self.finish_refresh, data, None)

        def finish_refresh(self, data, error):
            self.reading = False
            if not self.get_active_window():
                return
            if error is not None:
                self.status.set_text(f"Could not refresh tracker data. {error}")
                self.status.set_visible(True)
                return
            self.status.set_visible(False)
            data["roadmap_state"] = read_json(state_path)
            if self.data is None or any(data[key] != self.data[key] for key in overview_keys):
                previous = self.cards.get_first_child()
                if previous is not None:
                    self.cards.remove(previous)
                self.cards.append(overview(data))
            for name, _, render, keys in pages:
                if self.data is None or any(data[key] != self.data[key] for key in keys):
                    scroller = self.stack.get_child_by_name(name)
                    scroller.get_child().set_child(box(render(data, self.window), padding=2))
            self.data = data

        def do_shutdown(self):
            if self.refresh_timer is not None:
                GLib.source_remove(self.refresh_timer)
            Gtk.Application.do_shutdown(self)

    return ProgressApp(application_id="io.github.F2RS.Progress").run([])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build", type=Path, default=BUILD)
    parser.add_argument("--artifacts", type=Path, default=PROJECT.parent)
    parser.add_argument("--state", type=Path, default=STATE)
    parser.add_argument("--summary", action="store_true", help="Print the current data without opening a window")
    args = parser.parse_args()
    if args.summary:
        data = snapshot(args.build, args.artifacts)
        if data["benchmark"]:
            receipt, _, results = data["benchmark"]
            data["benchmark"] = {"report": str(receipt.with_name("Progress.md")), "results": results}
        print(json.dumps(data, indent=2))
        return 0
    return run_ui(args.build, args.artifacts, args.state, PROJECT / "AGENTS.md")


if __name__ == "__main__":
    raise SystemExit(main())
