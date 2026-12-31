"""Exercise the installed search command against the checkout manifests."""

import json
from pathlib import Path
import subprocess
import sys
import unittest


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.module_families import FEATURES


def query(*args, expected=0):
    result = subprocess.run([sys.executable, "-B", "tools/build_signature_catalog.py", *args],
                            cwd=ROOT, capture_output=True, text=True)
    if result.returncode != expected:
        raise AssertionError(result.stderr)
    return result.stdout


class EngineCatalog(unittest.TestCase):
    def test_design_map_has_implementations(self):
        design = (ROOT / "Docs/code_first_game_engine_architecture.md").read_text(encoding="utf-8")
        section = design.split("## 3. Target module map", 1)[1].split("### Responsibilities", 1)[0]
        rows = section.split("| --- | --- | --- |", 1)[1].strip().splitlines()
        self.assertTrue(rows)
        for row in rows:
            _, parent, names, _, _ = (cell.strip() for cell in row.split("|"))
            if parent == "Input (possible future parent)":
                continue
            for name in names.split(", "):
                feature = parent + "/" + name
                with self.subTest(feature=feature):
                    self.assertIn(feature, FEATURES)
                    self.assertTrue(FEATURES[feature]["TESTS"])
                    sources = FEATURES[feature]["SOURCES"].split()
                    self.assertTrue(sources)
                    for source in sources:
                        self.assertTrue((ROOT / "Modules" / feature / source).is_file(), source)

    def test_feature_index(self):
        query("--check-engine")
        entries = json.loads(query("--engine", "--json"))
        self.assertEqual(sorted(FEATURES), [item["name"] for item in entries])
        for item in entries:
            name = item["name"]
            self.assertEqual(item["dependencies"], FEATURES[name].get("DEPENDS", "").split())
            self.assertEqual(item["prefixes"], FEATURES[name]["TESTS"].split(","))
            self.assertEqual(item["test_target"], "test-" + name.replace("/", "-"))
            self.assertEqual(item["contract"], (ROOT / item["guide"]).read_text(encoding="utf-8").strip())
            for header in item["headers"]:
                self.assertTrue((ROOT / header).is_file())
                self.assertNotIn("_internal", header)

    def test_search(self):
        entries = json.loads(query("--engine", "ENTITY_REGISTRY.hpp", "--json"))
        self.assertEqual(["Engine/Entity"], [item["name"] for item in entries])
        self.assertIn("make test-Engine-Entity", query("--engine", "engine/entity"))
        self.assertEqual([], json.loads(query("--engine", "Unknown/Feature", "--json", expected=1)))

    def test_reference(self):
        entry, = json.loads(query("--engine", "Multiplayer/Session", "--json"))
        self.assertEqual("Test/Reference/test_multiplayer_session.cpp", entry["reference"])


if __name__ == "__main__":
    unittest.main()
