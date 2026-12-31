"""Exercise nested scaffolds in a scratch tree, including their C++ tests."""

import contextlib
import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
from tools import generate_scaffold as generator


class FeatureScaffold(unittest.TestCase):
    def setUp(self):
        (ROOT / "build").mkdir(exist_ok=True)
        scratch = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(scratch.cleanup)
        self.root = Path(scratch.name).resolve()
        self.parent = self.root / "Modules/Engine"
        self.tests = self.root / "Test/Test"
        self.parent.mkdir(parents=True)
        self.tests.mkdir(parents=True)
        self.test = self.tests / "test_engine_clock_demo_validation.cpp"
        self.feature = self.parent / "ClockDemo"

    def run_generator(self, selector, expected=1):
        output = io.StringIO()
        argv = ["generate_scaffold.py", "feature", selector]
        with patch.object(generator, "MODULES", self.parent.parent), patch.object(sys, "argv", argv), \
                contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            self.assertEqual(expected, generator.main(), output.getvalue())
        return output.getvalue()

    def test_feature_and_tests_compile(self):
        output = self.run_generator("Engine/ClockDemo", 0)
        self.assertIn("Engine/ClockDemo_TESTS := test_engine_clock_demo_", output)
        self.assertIn("Engine/ClockDemo_HEADERS := engine_clock_demo.hpp", output)
        self.assertIn("Engine/ClockDemo_SOURCES := engine_clock_demo.cpp", output)
        self.assertIn("make test-Engine-ClockDemo", (self.feature / "README.md").read_text())
        self.assertEqual(2, self.test.read_text().count("FT_TEST(test_engine_clock_demo_"))
        subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-fsyntax-only",
                        "-DLIBFT_INTERNAL_HEADERS",
                        "-I", ROOT / "Modules/Engine/Core", "-I", ROOT / "Test/Test",
                        self.feature / "engine_clock_demo.cpp", self.test], check=True)

    def test_invalid_selectors(self):
        for name in ("Engine", "Engine/", "Engine/../Foo", "Engine/../../Foo", "Unknown/A",
                     "Engine/CON", "Engine/lower", "Engine/Bad-name", "Engine/A/B", "Engine/A.h"):
            with self.subTest(name=name):
                self.run_generator(name)
        self.assertEqual([], list(self.parent.iterdir()))
        self.assertEqual([], list(self.tests.iterdir()))

    def test_existing_directory_ignores_case(self):
        (self.parent / "clockdemo").mkdir()
        self.run_generator("Engine/ClockDemo")
        self.assertFalse(self.test.exists())

    def test_existing_test_is_preserved(self):
        self.test.write_text("original")
        self.run_generator("Engine/ClockDemo")
        self.assertEqual("original", self.test.read_text())
        self.assertFalse(self.feature.exists())

    def test_late_write_failure_rolls_back_and_retries(self):
        self.tests.rmdir()
        self.run_generator("Engine/ClockDemo")
        self.assertFalse(self.feature.exists())
        self.tests.mkdir()
        self.run_generator("Engine/ClockDemo", 0)
        self.assertTrue(self.test.is_file())

    def test_repeat_preserves_edits(self):
        self.run_generator("Engine/ClockDemo", 0)
        guide = self.feature / "README.md"
        guide.write_text("custom")
        self.run_generator("Engine/ClockDemo")
        self.assertEqual("custom", guide.read_text())


if __name__ == "__main__":
    unittest.main()
