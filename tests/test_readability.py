"""Unit tests for tools/readability_report.py (no ROM required)."""
from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import readability_report


class ReadabilityReportTests(unittest.TestCase):
    def test_repo_names_overlay_valid(self) -> None:
        self.assertEqual(readability_report.validate_names(ROOT), [])

    def test_repo_compute_consistent(self) -> None:
        r = readability_report.compute(ROOT)
        m = r["matching"]
        n = r["naming"]
        o = r["organization"]
        self.assertGreater(m["creditable_functions"], 0)
        self.assertLessEqual(m["matched_functions"], m["creditable_functions"])
        self.assertLessEqual(n["creditable_named_semantic"], n["creditable_named_total"])
        self.assertLessEqual(n["matched_named_semantic"], m["matched_functions"])
        self.assertEqual(o["semantic_folder_units"] + o["legacy_intake_units"], o["total_units"])
        md = readability_report.format_markdown(r)
        self.assertIn("Semantic function names", md)
        self.assertIn("Units in subsystem folders", md)

    def test_synthetic_placeholder_and_validation(self) -> None:
        with tempfile.TemporaryDirectory() as td:
            base = Path(td)
            (base / "config").mkdir()
            (base / "docs/subsystems").mkdir(parents=True)
            (base / "docs/SUBSYSTEMS.md").write_text("# Subsystems\n", encoding="utf-8")
            (base / "docs/SUBSYSTEM_CITATIONS.md").write_text("# Citations\n", encoding="utf-8")
            (base / "docs/subsystems/scene.md").write_text("# Scene\n", encoding="utf-8")
            catalogue = {
                "segments": [
                    {"name": "text", "address": 0x100000, "size": 0x1000},
                    {"name": "data", "address": 0x200000, "size": 0x1000},
                ],
                "functions": [
                    {"address": 0x100000, "size": 16, "kind": "function"},
                    {"address": 0x100010, "size": 32, "kind": "function"},
                    {"address": 0x100030, "size": 8, "kind": "library"},
                ],
            }
            matches = {
                "units": [
                    {"source": "src/engine/scene/scene_select.c", "profile": "game", "functions": ["func_00100000"]},
                    {"source": "src/wave1/func_00100010.cpp", "profile": "game", "functions": ["func_00100010"]},
                ]
            }
            names = {
                "schema_version": 1,
                "symbols": {
                    "Scene_Select": {"address": 0x100000, "evidence": "test witness"},
                    "__sti___17_func_00100010_cpp_deadbeef": {"address": 0x100010, "evidence": "placeholder"},
                    "__aeabi_memcpy": {"address": 0x100030, "evidence": "arm runtime"},
                    "g_scene_table": {"address": 0x200000, "evidence": "data witness"},
                },
            }
            (base / "config/catalogue.json").write_text(json.dumps(catalogue), encoding="utf-8")
            (base / "config/matches.json").write_text(json.dumps(matches), encoding="utf-8")
            (base / "config/names.json").write_text(json.dumps(names), encoding="utf-8")

            self.assertEqual(readability_report.validate_names(base), [])
            r = readability_report.compute(base)
            self.assertEqual(r["naming"]["creditable_named_semantic"], 1)
            self.assertEqual(r["naming"]["creditable_named_total"], 2)
            self.assertEqual(r["naming"]["non_c_named_semantic"], 1)
            self.assertEqual(r["naming"]["data_addresses_named"], 1)
            self.assertEqual(r["organization"]["semantic_folder_units"], 1)
            self.assertEqual(r["organization"]["named_file_units"], 1)
            self.assertEqual(r["documentation"]["subsystem_pages_count"], 1)

            # Reserved name and missing evidence must fail validation
            names["symbols"]["func_00100000"] = {"address": 0x100000, "evidence": ""}
            (base / "config/names.json").write_text(json.dumps(names), encoding="utf-8")
            errs = readability_report.validate_names(base)
            self.assertTrue(any("reserved address name" in e for e in errs))
            self.assertTrue(any("missing non-empty evidence" in e for e in errs))


if __name__ == "__main__":
    unittest.main()
