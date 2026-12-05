#!/usr/bin/env python3
"""Measure readability progress for 漢検トレーニング2 (no ROM needed, CI-safe).

    python3 tools/readability_report.py [--json out.json] [--markdown] [--check]

Reports honest, mechanically derived readability counters alongside matching progress:
- named creditable functions (total and within accepted matches), distinguishing real
  semantic/SDK/NW4C names from address-placeholder static initializers (`__sti___*_func_*`);
- named non-C functions (library, runtime, assembly, multi_entry, veneer) and data/BSS symbols;
- accepted units organized into semantic subsystem folders (`src/sdk/`, `src/nw4c/`,
  `src/hwr/`, `src/engine/`, `src/game/`) versus legacy intake-wave folders;
- accepted units carrying non-address filenames;
- subsystem documentation pages under `docs/subsystems/`.

Nothing here alters matching credit (`config/matches.json`) or the frozen denominator
(`config/catalogue.json`).
"""
from __future__ import annotations

import argparse
import collections
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AUTO_FUNC = re.compile(r"^func_([0-9a-fA-F]{8})$")
RESERVED = re.compile(r"^(func|data|bss)_[0-9a-fA-F]{8}$")
ADDR_STEM = re.compile(r"^func_[0-9a-fA-F]{8}(?:_[A-Za-z0-9_-]+)?$")
STI_ADDR_PLACEHOLDER = re.compile(r"^__sti___\d+_func_[0-9a-fA-F]{8}_")

SEMANTIC_ROOTS = ("src/sdk/", "src/nw4c/", "src/hwr/", "src/engine/", "src/game/")


def _pct(num: int, den: int) -> float:
    return round(100.0 * num / den, 2) if den else 0.0


# Known exheader BSS extent for CTR-P-B2KJ (0x29F9E4 B starting at data.address + data.size),
# kept here so CI runs without orig/exheader.bin.
DEFAULT_BSS_SIZE = 0x29F9E4


def _segment_of(addr: int, segments: list[dict], bss_size: int = DEFAULT_BSS_SIZE) -> str:
    data_end = None
    for seg in segments:
        start = seg["address"]
        span = seg.get("mapped_size", seg["size"])
        if seg["name"] == "data":
            data_end = start + seg["size"]
            if start <= addr < data_end:
                return "data"
        elif start <= addr < start + span:
            return seg["name"]
    if data_end is not None and data_end <= addr <= data_end + bss_size:
        return "bss"
    return "outside"


def _is_placeholder_name(name: str) -> bool:
    return bool(RESERVED.match(name) or STI_ADDR_PLACEHOLDER.match(name))


def compute(root: Path = ROOT) -> dict:
    catalogue = json.loads((root / "config/catalogue.json").read_text(encoding="utf-8"))
    matches = json.loads((root / "config/matches.json").read_text(encoding="utf-8"))
    names_path = root / "config/names.json"
    overlay = json.loads(names_path.read_text(encoding="utf-8"))["symbols"] if names_path.is_file() else {}

    segments = catalogue.get("segments", [])
    functions = catalogue["functions"]
    func_by_addr = {f["address"]: f for f in functions}

    by_name = {name: entry["address"] for name, entry in overlay.items()}
    addr_to_names: dict[int, list[str]] = collections.defaultdict(list)
    for name, entry in overlay.items():
        addr_to_names[entry["address"]].append(name)

    matched_addrs: set[int] = set()
    unit_rows = []
    semantic_units = 0
    semantic_funcs = 0
    semantic_bytes = 0
    named_file_units = 0
    folder_stats: dict[str, dict[str, int]] = collections.defaultdict(lambda: {"units": 0, "functions": 0, "bytes": 0})

    for unit in matches["units"]:
        src = unit["source"]
        addrs = []
        for fn in unit.get("functions", []):
            m = AUTO_FUNC.match(fn)
            addr = int(m.group(1), 16) if m else by_name.get(fn)
            if addr is not None and addr in func_by_addr:
                addrs.append(addr)
                matched_addrs.add(addr)
        u_bytes = sum(func_by_addr[a]["size"] for a in addrs)
        is_semantic = src.startswith(SEMANTIC_ROOTS)
        stem = Path(src).stem
        is_named_file = not bool(ADDR_STEM.match(stem))
        if is_semantic:
            semantic_units += 1
            semantic_funcs += len(addrs)
            semantic_bytes += u_bytes
        if is_named_file:
            named_file_units += 1
        parts = Path(src).parts
        top = "/".join(parts[:2]) if len(parts) >= 2 else src
        if is_semantic and len(parts) >= 3 and parts[2] != Path(src).name:
            bucket = "/".join(parts[:3])
        else:
            bucket = top
        fs = folder_stats[bucket]
        fs["units"] += 1
        fs["functions"] += len(addrs)
        fs["bytes"] += u_bytes
        unit_rows.append((src, is_semantic, is_named_file, len(addrs), u_bytes))

    creditable = [f for f in functions if f.get("kind", "function") == "function"]
    non_c = [f for f in functions if f.get("kind", "function") != "function"]

    def _has_any_name(addr: int) -> bool:
        return bool(addr_to_names.get(addr))

    def _has_semantic_name(addr: int) -> bool:
        return any(not _is_placeholder_name(n) for n in addr_to_names.get(addr, ()))

    cred_total = len(creditable)
    cred_bytes = sum(f["size"] for f in creditable)
    cred_named_any = [f for f in creditable if _has_any_name(f["address"])]
    cred_named_sem = [f for f in creditable if _has_semantic_name(f["address"])]

    matched_list = [f for f in creditable if f["address"] in matched_addrs]
    matched_bytes = sum(f["size"] for f in matched_list)
    matched_named_any = [f for f in matched_list if _has_any_name(f["address"])]
    matched_named_sem = [f for f in matched_list if _has_semantic_name(f["address"])]

    non_c_named = [f for f in non_c if _has_semantic_name(f["address"])]

    data_by_seg: dict[str, int] = collections.Counter()
    for addr, syms in addr_to_names.items():
        seg = _segment_of(addr, segments)
        if seg != "text":
            if any(not _is_placeholder_name(s) for s in syms):
                data_by_seg[seg] += 1

    subsystems_dir = root / "docs/subsystems"
    subsystem_pages = sorted(p.name for p in subsystems_dir.glob("*.md")) if subsystems_dir.is_dir() else []

    total_units = len(matches["units"])
    return {
        "schema_version": 1,
        "matching": {
            "matched_functions": len(matched_list),
            "creditable_functions": cred_total,
            "matched_bytes": matched_bytes,
            "creditable_bytes": cred_bytes,
            "matched_bytes_percent": _pct(matched_bytes, cred_bytes),
        },
        "naming": {
            "overlay_symbols_total": len(overlay),
            "overlay_unique_addresses": len(addr_to_names),
            "creditable_named_semantic": len(cred_named_sem),
            "creditable_named_semantic_percent": _pct(len(cred_named_sem), cred_total),
            "creditable_named_semantic_bytes": sum(f["size"] for f in cred_named_sem),
            "creditable_named_semantic_bytes_percent": _pct(sum(f["size"] for f in cred_named_sem), cred_bytes),
            "creditable_named_total": len(cred_named_any),
            "matched_named_semantic": len(matched_named_sem),
            "matched_named_semantic_percent": _pct(len(matched_named_sem), len(matched_list)),
            "matched_named_semantic_bytes": sum(f["size"] for f in matched_named_sem),
            "matched_named_semantic_bytes_percent": _pct(sum(f["size"] for f in matched_named_sem), matched_bytes),
            "matched_named_total": len(matched_named_any),
            "non_c_named_semantic": len(non_c_named),
            "non_c_total": len(non_c),
            "data_addresses_named": sum(data_by_seg.values()),
            "data_addresses_by_segment": dict(sorted(data_by_seg.items())),
        },
        "organization": {
            "total_units": total_units,
            "semantic_folder_units": semantic_units,
            "semantic_folder_units_percent": _pct(semantic_units, total_units),
            "semantic_folder_functions": semantic_funcs,
            "semantic_folder_bytes": semantic_bytes,
            "semantic_folder_bytes_percent": _pct(semantic_bytes, matched_bytes),
            "named_file_units": named_file_units,
            "named_file_units_percent": _pct(named_file_units, total_units),
            "legacy_intake_units": total_units - semantic_units,
            "semantic_breakdown": {
                k: v for k, v in sorted(folder_stats.items()) if f"{k}/".startswith(SEMANTIC_ROOTS) or k.startswith(tuple(r.rstrip("/") for r in SEMANTIC_ROOTS))
            },
        },
        "documentation": {
            "subsystems_guide": (root / "docs/SUBSYSTEMS.md").is_file(),
            "citations_guide": (root / "docs/SUBSYSTEM_CITATIONS.md").is_file(),
            "subsystem_pages_count": len(subsystem_pages),
            "subsystem_pages": subsystem_pages,
        },
    }


def validate_names(root: Path = ROOT) -> list[str]:
    errors: list[str] = []
    catalogue = json.loads((root / "config/catalogue.json").read_text(encoding="utf-8"))
    segments = catalogue.get("segments", [])
    names_path = root / "config/names.json"
    if not names_path.is_file():
        return ["config/names.json missing"]
    data = json.loads(names_path.read_text(encoding="utf-8"))
    symbols = data.get("symbols")
    if not isinstance(symbols, dict):
        return ["config/names.json: 'symbols' must be an object"]
    for name, entry in symbols.items():
        if RESERVED.match(name):
            errors.append(f"{name}: reserved address name not allowed in config/names.json")
        if not isinstance(entry, dict):
            errors.append(f"{name}: entry must be an object")
            continue
        addr = entry.get("address")
        if not isinstance(addr, int) or isinstance(addr, bool):
            errors.append(f"{name}: address must be an integer")
        elif _segment_of(addr, segments) == "outside":
            errors.append(f"{name}: address 0x{addr:08x} outside code.bin/BSS segments")
        ev = entry.get("evidence")
        if not isinstance(ev, str) or not ev.strip():
            errors.append(f"{name}: missing non-empty evidence string")
    return errors


def format_markdown(report: dict) -> str:
    n = report["naming"]
    o = report["organization"]
    m = report["matching"]
    d = report["documentation"]
    lines = [
        "| Metric | Progress | Notes |",
        "|---|---:|---|",
        f"| Semantic function names (all creditable) | {n['creditable_named_semantic']} / {m['creditable_functions']} ({n['creditable_named_semantic_percent']:.2f}%) | {n['creditable_named_semantic_bytes']:,} / {m['creditable_bytes']:,} B ({n['creditable_named_semantic_bytes_percent']:.2f}%); excludes address-named `__sti__` placeholders |",
        f"| Semantic function names (matched) | {n['matched_named_semantic']} / {m['matched_functions']} ({n['matched_named_semantic_percent']:.2f}%) | {n['matched_named_semantic_bytes']:,} / {m['matched_bytes']:,} B ({n['matched_named_semantic_bytes_percent']:.2f}%) |",
        f"| Named non-C & data symbols | {n['non_c_named_semantic']} / {n['non_c_total']} non-C; {n['data_addresses_named']} data/BSS | `config/names.json` overlay ({n['overlay_symbols_total']} entries) |",
        f"| Units in subsystem folders | {o['semantic_folder_units']} / {o['total_units']} ({o['semantic_folder_units_percent']:.2f}%) | {o['semantic_folder_functions']} functions / {o['semantic_folder_bytes']:,} B in `src/{{sdk,nw4c,hwr,engine,game}}/` |",
        f"| Units with descriptive filenames | {o['named_file_units']} / {o['total_units']} ({o['named_file_units_percent']:.2f}%) | Excludes `func_XXXXXXXX.*` filenames |",
        f"| Subsystem docs | {d['subsystem_pages_count']} pages | `docs/SUBSYSTEMS.md`, `docs/SUBSYSTEM_CITATIONS.md`, `docs/subsystems/` |",
    ]
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--json", type=Path, help="write full JSON report to this path")
    parser.add_argument("--markdown", action="store_true", help="print Markdown summary table")
    parser.add_argument("--check", action="store_true", help="validate config/names.json entries")
    args = parser.parse_args(argv)

    if args.check:
        errs = validate_names(ROOT)
        if errs:
            for e in errs[:20]:
                print(f"error: {e}", file=sys.stderr)
            print(f"FAILED: {len(errs)} config/names.json validation errors", file=sys.stderr)
            return 1

    report = compute(ROOT)
    if args.json:
        args.json.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
    if args.markdown:
        print(format_markdown(report))
    else:
        n = report["naming"]
        o = report["organization"]
        m = report["matching"]
        d = report["documentation"]
        print(
            f"readability: named {n['creditable_named_semantic']}/{m['creditable_functions']} creditable "
            f"({n['creditable_named_semantic_percent']:.2f}%, {n['matched_named_semantic']}/{m['matched_functions']} matched), "
            f"non-C {n['non_c_named_semantic']}/{n['non_c_total']}, data {n['data_addresses_named']}; "
            f"rehomed {o['semantic_folder_units']}/{o['total_units']} units ({o['semantic_folder_units_percent']:.2f}%), "
            f"named files {o['named_file_units']}/{o['total_units']} ({o['named_file_units_percent']:.2f}%); "
            f"docs {d['subsystem_pages_count']} pages"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
