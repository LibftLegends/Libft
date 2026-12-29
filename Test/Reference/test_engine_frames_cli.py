"""Run with the paths to the built frame driver and checkpoint reference."""

import io
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import engine_frames as frames


def invoke(*arguments, status=0):
    result = subprocess.run(arguments, capture_output=True, timeout=120)
    if result.returncode != status:
        raise AssertionError((arguments, result.returncode, result.stderr[:512]))
    return result.stdout.decode("ascii")


class PilotCli(unittest.TestCase):
    def test_reused_samples_across_game_changes(self):
        # Exercise both directions. An unsampled frame must never inherit an image.
        trace = invoke(DRIVER, "--check-cycles", "2")
        self.assertEqual(frames.verify_cycles(io.StringIO(trace), 2),
                         {"cycles": 2, "frames": 41312})

    def test_usage(self):
        for args in [[], ["unknown"], ["vault", "--bad"], ["lanterns", "--check", "extra"]]:
            with self.subTest(args=args):
                self.assertEqual(invoke(DRIVER, *args, status=2), "")
        for mode in ["--soak", "--check-cycles"]:
            for count in ["", "-1", "0", "251", "1x", str(2**32)]:
                with self.subTest(mode=mode, count=count):
                    self.assertEqual(invoke(DRIVER, mode, count, status=2), "")

    def test_scratch_path_is_exclusive(self):
        self.assertEqual(invoke(REPLAY, status=2), "")
        with tempfile.TemporaryDirectory() as directory:
            slot = Path(directory) / "existing slot.tmp"
            slot.write_bytes(b"keep this save")
            self.assertEqual(invoke(REPLAY, slot, status=2), "")
            self.assertEqual(slot.read_bytes(), b"keep this save")
            scratch = Path(directory) / "unused slot.tmp"
            self.assertIn("Both routes matched", invoke(REPLAY, scratch))
            self.assertFalse(scratch.exists())


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("Pass paths to the frame driver and the replay executable")
    DRIVER, REPLAY = sys.argv[1:]
    unittest.main(argv=sys.argv[:1])
