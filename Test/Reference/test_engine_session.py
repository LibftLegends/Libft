"""Exercise check_engine_session without real-time pacing."""

import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


class SessionCli(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.slot = Path(directory.name) / "unused slot.tmp"

    def invoke(self, *args, status=2):
        result = subprocess.run([DRIVER, *args], capture_output=True, timeout=120)
        self.assertEqual(result.returncode, status, result.stderr[:512])
        self.assertFalse(self.slot.exists())
        if status:
            self.assertEqual(result.stdout, b"")
        return result.stdout.splitlines()

    def test_alternating_routes_and_slot_reuse(self):
        lines = self.invoke("--check", "2", self.slot, status=0)
        self.assertEqual(len(lines), 2)
        for cycle, line in enumerate(lines, 1):
            row = json.loads(line)
            self.assertEqual(row["cycle"], cycle)
            self.assertEqual(row["frames"], 1440)
            self.assertEqual(row["ticks"], 1332)
            self.assertTrue(1 <= row["slowest_frame"] <= 1440)
            self.assertTrue(0 <= row["over_budget"] <= 1440)
            self.assertEqual(row["over_budget"] > 0, row["longest_ns"] > 16666666)
            for key in ("save_ns", "load_ns"):
                self.assertTrue(0 <= row[key] <= row["longest_ns"])

    def test_argument_count_and_mode(self):
        self.invoke()
        self.invoke("--check", "1")
        self.invoke("--unknown", "1", self.slot)
        self.invoke("--check", "1", self.slot, "extra")

    def test_invalid_cycles_never_start(self):
        for count in ("", "0", "3601", "4294967296", "-1", "+1", " 1", "1 ", "1.5"):
            with self.subTest(count=count):
                self.invoke("--check", count, self.slot)

    def test_missing_parent(self):
        self.invoke("--check", "1", self.slot / "missing")

    def test_existing_slot_is_preserved(self):
        existing = self.slot.with_suffix(".save")
        for content in (b"", b"existing save\x00"):
            existing.write_bytes(content)
            self.invoke("--check", "1", existing)
            self.assertEqual(existing.read_bytes(), content)

    @unittest.skipUnless(Path("/dev/full").exists(), "requires /dev/full")
    def test_output_failure_releases_slot(self):
        with open("/dev/full", "wb") as stream:
            result = subprocess.run([DRIVER, "--check", "1", self.slot],
                                    stdout=stream, timeout=120)
        self.assertEqual(result.returncode, 1)
        self.assertFalse(self.slot.exists())


if __name__ == "__main__":
    DRIVER = Path(sys.argv.pop(1)).resolve()
    unittest.main()
