"""Run from the checkout root with python3 Test/Reference/test_engine_frames.py."""

import hashlib
import io
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import engine_frames as frames


HEADER = "frame,input_ns,tick_ns,draw_ns,held,x,y,progress,image\n"
FIRST = "1,0,1,2,16,80,45,0,123\n"
SECOND = "2,3,4,0,2,79,-1,1,0\n"
LANTERNS = HEADER + FIRST + SECOND
VAULT = HEADER + "1,0,0,0,3,-625,-350,1,18446744073709551615\n"


def fingerprint(text):
    return hashlib.sha256(text.encode("ascii")).hexdigest()


class Trace(unittest.TestCase):
    def setUp(self):
        identities = {
            "lanterns": (2, fingerprint("16,80,45,0,123\n2,79,-1,1,0\n")),
            "vault": (1, fingerprint("3,-625,-350,1,18446744073709551615\n")),
        }
        fixtures = patch.dict(frames.FIXTURES, identities, clear=True)
        fixtures.start()
        self.addCleanup(fixtures.stop)

    def test_timing_is_independent_of_identity(self):
        text = LANTERNS.replace(",0,1,2,", ",100,123,456,").replace("\n", "\r\n")
        self.assertEqual(frames.read_samples(io.StringIO(text), "lanterns"),
                         [[100, 123, 456], [3, 4, 0]])

    def test_missing_extra_or_reordered_frames(self):
        for text in ("", HEADER, HEADER + FIRST, LANTERNS + SECOND,
                     HEADER + SECOND + FIRST, HEADER + FIRST + FIRST, FIRST + SECOND):
            with self.subTest(trace=text), self.assertRaises(ValueError):
                frames.read_samples(io.StringIO(text), "lanterns")

    def test_bad_values_and_wrong_column_count(self):
        for row in ("1,1,2\n", FIRST.rstrip() + ",0\n", FIRST.replace("16", "abc"),
                    FIRST.replace("16", "1.5"), FIRST.replace("16", "")):
            with self.subTest(row=row), self.assertRaises(ValueError):
                frames.read_samples(io.StringIO(HEADER + row + SECOND), "lanterns")

    def test_negative_or_overflowing_time(self):
        for triple in ("-1,2,3", "0,-1,0", "1,1,-1", f"1,0,{2**63 - 1}"):
            with self.subTest(durations=triple), self.assertRaisesRegex(ValueError, "duration"):
                frames.read_samples(io.StringIO(LANTERNS.replace("0,1,2", triple)), "lanterns")

    def test_changed_workload_at_an_intermediate_frame(self):
        for index in range(4, 9):
            row = FIRST.strip().split(",")
            row[index] = str(int(row[index]) + 1)
            text = HEADER + ",".join(row) + "\n" + SECOND
            with self.subTest(column=index), self.assertRaisesRegex(ValueError, "changed"):
                frames.read_samples(io.StringIO(text), "lanterns")

    def test_repeated_cycles(self):
        text = (LANTERNS + VAULT) * 2
        self.assertEqual(frames.verify_cycles(io.StringIO(text), 2), {"cycles": 2, "frames": 6})

    def test_identifies_failed_cycle_and_workload(self):
        text = LANTERNS + VAULT + LANTERNS + HEADER
        with self.assertRaisesRegex(ValueError, "cycle 2, vault"):
            frames.verify_cycles(io.StringIO(text), 2)

    def test_out_of_order_or_extra_blocks(self):
        for text in (VAULT + LANTERNS, LANTERNS * 2, LANTERNS + VAULT + HEADER):
            with self.subTest(trace=text), self.assertRaises(ValueError):
                frames.verify_cycles(io.StringIO(text), 1)

    def test_bounded_cycle_count(self):
        for count in [-1, 0, 251]:
            with self.subTest(count=count), self.assertRaisesRegex(ValueError, "250"):
                frames.verify_cycles(io.StringIO(""), count)


class Statistics(unittest.TestCase):
    def test_nearest_rank_on_unsorted_samples(self):
        self.assertEqual(frames.distribution(range(1000, 0, -1)),
                         {"p50": 500, "p90": 900, "p95": 950, "p99": 990,
                          "p99.9": 999, "max": 1000})

    def test_single_zero_frame(self):
        result = frames.summarize([[0, 0, 0]], 60)
        self.assertEqual(result["longest_streak_over_one"], 0)
        self.assertEqual(result["slowest_frame"], 1)
        self.assertEqual(set(result["duration_ns"]["draw"].values()), {0})

    def test_thresholds_are_strict_and_streaks_reset(self):
        samples = [[0, 0, n] for n in [10, 11, 10, 20, 30, 31, 31]]
        result = frames.summarize(samples, 100000000)
        self.assertEqual(result["over_1_2_3_periods"], [5, 3, 2])
        self.assertEqual(result["longest_streak_over_one"], 4)
        self.assertEqual(result["slowest_frame"], 6)

    def test_fractional_refresh_period(self):
        result = frames.summarize([[0, 0, 16666666], [0, 0, 16666667]], 60)
        self.assertEqual(result["over_1_2_3_periods"], [1, 0, 0])

    def test_aggregate_identifies_actual_slowest_frame(self):
        result = frames.summarize([[5, 0, 0], [0, 4, 3], [0, 0, 6]], 60)
        self.assertEqual(result["duration_ns"]["total"]["max"], 7)
        self.assertEqual(result["duration_ns"]["total"]["p50"], 6)
        self.assertEqual(result["slowest_frame"], 2)

    def test_invalid_rate_or_empty_input(self):
        for samples, hz in [([], 60), ([[1, 2, 3]], 0), ([[1, 2, 3]], -60)]:
            with self.subTest(rate=hz), self.assertRaises(ValueError):
                frames.summarize(samples, hz)


if __name__ == "__main__":
    unittest.main()
