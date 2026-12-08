"""Exercise progress counts against a partially installed batch."""

import importlib.util
import json
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
SPEC = importlib.util.spec_from_file_location("progress_tracker", ROOT / "tools/progress_tracker.py")
tracker = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(tracker)


def test_should_keep_installed_manifest_entries_when_a_new_helper_is_pending(tmp_path, monkeypatch):
    guest_entries = tmp_path / "RustUi.inc"
    guest_entries.write_text(
        "UI_ENTRY(0x82BA1110, installed_port, Read)\n"
        "UI_HOOK(0x82BA1120, pending_port, Replace)\n",
        encoding="utf-8",
    )
    manifest = tmp_path / "rust_progress.json"
    manifest.write_text(json.dumps({
        "engine": [],
        "compatibility": [
            {
                "entry_manifest": guest_entries.name,
                "subsystem": "ui",
                "rust_symbols": ["installed_helper", "pending_helper"],
            },
            {
                "entries": ["legacy_entry"],
                "rust_symbols": ["legacy_helper"],
            },
        ],
    }), encoding="utf-8")
    executable = tmp_path / "fable_2"
    executable.touch()
    symbols = {"installed_port", "installed_helper", "__imp__pending_port", "legacy_entry"}
    monkeypatch.setattr(tracker, "PROJECT", tmp_path)
    monkeypatch.setattr(tracker, "MANIFEST", manifest)
    monkeypatch.setattr(tracker, "inspect_build", lambda *_: ("fixture", symbols))

    result = tracker.snapshot(executable, tmp_path)

    assert result["ui_count"] == result["guest_count"] == 1
    assert result["compatibility"][0]["linked"] == ["installed_port"]
    assert result["compatibility"][1]["linked"] == []
