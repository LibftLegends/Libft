"""Check native CI summaries with isolated runner logs and no external services."""

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools.module_families import FEATURES


class SummaryTests(unittest.TestCase):
    def setUp(self):
        (ROOT / "build").mkdir(exist_ok=True)
        temp = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        (self.root / "build").mkdir()
        self.config = self.root / "build/ci-native-config.txt"
        self.config.write_text(
            "Compiler g++\nExcluded test sources optional.cpp\n"
            f"Test archive features {len(FEATURES)}\n"
            "Features " + " ".join(sorted(FEATURES)) + "\n")
        self.log = self.root / "runner.log"
        self.summary = self.root / "summary.md"
        self.summary.write_text("Previous step\n")

    def render(self, result="success", build="success", valid=True):
        env = dict(os.environ, GITHUB_STEP_SUMMARY=str(self.summary))
        process = subprocess.run([sys.executable, "-B", ROOT / "mk/ci_native_summary.py",
                                  self.log, build, result], cwd=self.root, env=env,
                                 capture_output=True, text=True)
        self.assertEqual(process.returncode, int(not valid), process.stderr)
        return self.summary.read_text(encoding="utf-8")

    def test_windows_tee(self):
        self.log.write_bytes("100 tests completed\r\n1234/1234 tests passed\r\n".encode("utf-16"))
        report = self.render()
        self.assertTrue(report.startswith("Previous step\n"))
        self.assertIn("1,234 of 1,234 tests passed", report)
        self.assertIn("Excluded test sources optional.cpp", report)
        self.assertIn("AI/Memory", report)

    def test_inconsistent_features(self):
        self.log.write_text("5/5 tests passed")
        settings = self.config.read_text()
        for invalid in (settings.replace("AI/Memory", "AI/Group"),
                        settings.replace("AI/Memory", ""),
                        settings.replace("Test archive features ", "Test archive features 0")):
            with self.subTest(config=invalid):
                self.config.write_text(invalid)
                self.render(valid=False)

    def test_failed_after_last_count(self):
        self.log.write_bytes(b"1/1 tests passed\ninvalid \xff\n9/10 tests passed\n")
        report = self.render("failure")
        self.assertIn("Tester **failure**", report)
        self.assertIn("9 of 10 tests passed", report)

    def test_incomplete_or_contradictory_success(self):
        for text in ("", "100 tests completed", "0/0 tests passed", "2/3 tests passed"):
            with self.subTest(text=text):
                self.log.write_text(text)
                self.render(valid=False)
        self.log.write_text("5/5 tests passed")
        self.config.unlink()
        self.render(valid=False)

    def test_skipped_and_interrupted(self):
        self.assertIn("No completed test count", self.render("failure"))
        self.log.write_text("9/9 tests passed")
        self.config.unlink()
        report = self.render("skipped", "failure")
        self.assertNotIn("9 of 9", report)
        self.assertIn("Build settings unavailable", report)


if __name__ == "__main__":
    unittest.main()
