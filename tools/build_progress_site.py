#!/usr/bin/env python3
"""Build the public F2-RS tracker from the committed progress inventory."""

import argparse
from collections import Counter
from html import escape
import json
from pathlib import Path
import re
import shutil
from string import Template
import subprocess
from urllib.parse import quote


PROJECT = Path(__file__).resolve().parents[1]
REPOSITORY = "https://github.com/MisahSnow/F2-RS"
UI_ENTRY = re.compile(r"^UI_(?:ENTRY|HOOK)\((0x[\da-fA-F]+),\s*(\w+)\s*,", re.M)


def source_link(path, label, revision):
    if not path:
        return ""
    relative = Path(path)
    if relative.is_absolute() or ".." in relative.parts:
        return ""
    source = PROJECT / relative
    if not source.exists():
        return ""
    kind = "tree" if source.is_dir() else "blob"
    url = f"{REPOSITORY}/{kind}/{revision}/{quote(relative.as_posix())}"
    return f'<a class="source" href="{url}" aria-label="Source for {escape(label)}">Source</a>'


def row(item, revision, status="", engine=False):
    name = escape(item["name"])
    detail = escape(item["detail"])
    css = "native" if status == "Native" else "partial" if status == "Partial" else ""
    pill = f'<span class="pill {css}">{escape(status)}</span>' if status else ""
    mark = f' data-status="{escape(status)}"' if engine else ""
    source = source_link(item.get("source"), item["name"], revision)
    return (
        f'<li{mark}><div class="row-head"><span class="row-title">{name}</span>{pill}</div>'
        f"<p>{detail}</p>{source}</li>"
    )


def inventory(items, revision, engine=False):
    groups = {}
    for item in items:
        groups.setdefault(item["area"], []).append(row(item, revision, item["status"], engine))
    return "\n".join(
        f'<section class="inventory-group"><h3>{escape(area)}</h3><ul class="rows">{"".join(rows)}</ul></section>'
        for area, rows in groups.items()
    )


def metric(name, amount, detail, limit=None, heading="h2"):
    value = f"{amount:,} / {limit:,}" if limit else f"{amount:,}"
    bar = f'<progress value="{amount}" max="{limit}" aria-label="{escape(name)}"></progress>' if limit else ""
    return (
        f'<article class="metric"><{heading}>{escape(name)}</{heading}><strong>{value}</strong>'
        f"{bar}<p>{escape(detail)}</p></article>"
    )


def entry_points(batches, revision):
    ui = set()
    guest = set()
    rows = []
    for batch in batches:
        manifest = batch.get("entry_manifest")
        if manifest:
            entries = {
                (int(address, 16), symbol)
                for address, symbol in UI_ENTRY.findall((PROJECT / manifest).read_text(encoding="utf-8"))
            }
            ui.update(address for address, _ in entries)
            guest.update(symbol for _, symbol in entries)
        else:
            entries = set(batch["entries"])
            guest.update(entries)
        rows.append(row({**batch, "source": manifest}, revision, f"{len(entries):,} entries"))
    return len(ui), len(guest), "\n".join(rows)


def roadmap(items):
    return "\n".join(
        f'<article id="{escape(item["id"])}"><h3>{escape(item["name"])}</h3><p>{escape(item["detail"])}</p></article>'
        for item in items
    )


def build(output):
    data = json.loads((PROJECT / "config/rust_progress.json").read_text(encoding="utf-8"))
    revision = subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=PROJECT, text=True).strip()
    statuses = Counter(item["status"] for item in data["engine"])
    ui, guest, batches = entry_points(data["compatibility"], revision)
    ui_total = data["ui_inventory"]["mapped"]
    metrics = [
        metric("Native Rust components", statuses["Native"], "Of the identified engine components", len(data["engine"])),
        metric("Partial ports", statuses["Partial"], f'{statuses["Unported"]:,} components are unported'),
        metric("UI entry points", ui, "Rust-backed entries in the source manifests", ui_total),
    ]
    entry_summary = [
        metric("GameFace and text-widget entries", ui, "Mapped UI source inventory", ui_total, heading="h3"),
        metric("Xbox entry points", guest, "Replacement entries listed in source, including UI", data["guest_entries"], heading="h3"),
    ]
    template = Template((PROJECT / "site/index.html").read_text(encoding="utf-8"))
    page = template.substitute(
        repository=REPOSITORY,
        revision=revision,
        short_revision=revision[:8],
        metrics="\n".join(metrics),
        engine=inventory(data["engine"], revision, engine=True),
        entry_summary="\n".join(entry_summary),
        entry_batches=batches,
        translation=inventory(data["translation_layers"], revision),
        roadmap=roadmap(data["roadmap"] + data.get("extra_features", [])),
    )
    output.mkdir(parents=True, exist_ok=True)
    (output / "index.html").write_text(page, encoding="utf-8")
    for asset in ("tracker.css", "tracker.js"):
        shutil.copyfile(PROJECT / "site" / asset, output / asset)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path, help="directory for the generated site")
    build(parser.parse_args().output)


if __name__ == "__main__":
    main()
