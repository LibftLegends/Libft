"""Run release-only Errno checks with a real, isolated process per case."""

import subprocess
import sys
import unittest
from pathlib import Path


class ErrnoDiagnostics(unittest.TestCase):
    def check_child(self, mode, status, expected, first_line=False):
        result = subprocess.run([child, mode], capture_output=True, timeout=10)
        output = result.stderr
        if sys.platform == "win32":
            output = output.replace(b"\r\n", b"\n")
        if first_line:
            line, newline, _ = output.partition(b"\n")
            output = line + newline
        self.assertEqual(result.returncode, status, result.stderr)
        self.assertEqual(output, expected, result.stderr)

    def test_control(self):
        self.check_child("control", 0, b"ready\n")

    def test_exit(self):
        for mode, status, record in [
            ("ERR-O-01", 37, b""),
            ("ERR-O-03b", 38, b"fixture\n"),
            ("ERR-O-03c", 39, b"Object not found\n"),
            ("ERR-O-03d", 40, b"fixture: Object not found\n"),
        ]:
            with self.subTest(case=mode):
                self.check_child(mode, status, record)

    def test_lifecycle(self):
        common = "called while object is uninitialised or destroyed"
        for mode, state, method, reason in [
            ("ERD-L01", 0, "audit::explicit", "fixture reason"),
            ("ERD-L02", 0, "unknown", "fixture reason"),
            ("ERD-L03", 0, "audit::explicit", "unknown"),
            ("ERD-L04", 255, "audit::explicit", "fixture reason"),
            ("ERD-L05", 0, "audit::common", common),
            ("ERD-L06", 1, "audit::common", common),
            ("ERD-L07", 0, "audit::uninitialised_only", "called while object is uninitialised"),
        ]:
            with self.subTest(case=mode):
                record = f"lifecycle error: state={state} method={method} reason={reason}\n"
                self.check_child(mode, 83, record.encode("ascii"), first_line=True)


if __name__ == "__main__":
    child = Path(sys.argv.pop(1)).resolve(strict=True)
    unittest.main()
