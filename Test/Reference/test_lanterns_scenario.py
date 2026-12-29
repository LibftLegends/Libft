"""Run with the built six-tick Lanterns reference as the only argument."""

from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


SOURCE = Path(__file__).resolve().parents[2] / "Examples" / "lanterns" / "menu_tap.yaml"
TRACE = SOURCE.read_text(encoding="ascii")


class MenuTap(unittest.TestCase):
    def run_trace(self, trace, expected):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "menu tap.yaml"
            path.write_bytes(trace.encode("ascii"))
            result = subprocess.run([DRIVER, path], capture_output=True, timeout=60)
        self.assertEqual(result.returncode, expected, result.stderr[:512])
        if expected == 0:
            self.assertIn(b"Dropped tap detected at tick 0. Retry matched.", result.stdout)
        else:
            self.assertEqual(result.stdout, b"")

    def test_seed_boundaries_and_same_process_recovery(self):
        for seed in (0, 1, 42, 2**64 - 1):
            with self.subTest(seed=seed):
                self.run_trace(TRACE.replace("seed: 42", f"seed: {seed}"), 0)

    def test_dropped_or_delayed_click_is_detected(self):
        for trace in (TRACE.replace("tick: 0, action: play, state: released",
                                    "tick: 1, action: play, state: released"),
                      TRACE.replace("action: play", "action: exit"),
                      TRACE.replace("action: back", "action: right"),
                      TRACE.replace("tick: 5, action: exit", "tick: 4, action: exit")):
            with self.subTest(trace=trace):
                self.run_trace(trace, 1)

    def test_incorrect_game_expectations(self):
        for bounds in ("minimum: 81, maximum: 81", "minimum: 64, maximum: 64",
                       "minimum: 40, maximum: 40", "minimum: 2, maximum: 2"):
            with self.subTest(bounds=bounds):
                self.run_trace(TRACE.replace(bounds, "minimum: 0, maximum: 0", 1), 1)
        self.run_trace(TRACE.replace("minimum: true, maximum: true",
                                     "minimum: false, maximum: false"), 1)

    def test_schema_or_fixture_shape_rejected(self):
        for old, new in (("menu", "unknown"), ("action: play", "action: missing"),
                         ("player.x", "player.y"), ("ticks: 6", "ticks: 7"),
                         ("tick_rate: 60", "tick_rate: 30"), ("content_version: 1", "content_version: 2")):
            with self.subTest(key=old):
                self.run_trace(TRACE.replace(old, new), 2)
        self.run_trace(TRACE[:TRACE.rindex("  -")], 2)
        self.run_trace(TRACE + " " * 65536, 2)

    def test_missing_input(self):
        with tempfile.TemporaryDirectory() as directory:
            for args in ([], [Path(directory) / "missing"], [SOURCE, SOURCE]):
                self.assertEqual(subprocess.run([DRIVER, *args], timeout=60).returncode, 2)


if __name__ == "__main__":
    DRIVER = Path(sys.argv.pop(1)).resolve()
    unittest.main()
