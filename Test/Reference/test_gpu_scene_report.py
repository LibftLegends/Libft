"""Check hidden-scene report validation without requiring a graphics device."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from tools.check_gpu_canvas import memory_summary, verify_scene


def report(cycle, memory=True):
    lines = [f"Cycle {cycle}"]
    if memory:
        lines.append("Memory before 1000 5 0 0")
    lines.append("Renderer Test GPU")
    if memory:
        lines.extend(["Memory initialized 2000 7 1 1", "Memory rendering 3000 7 1 1"])
    lines.append("100000 depth and shadow frames in 10.00 ms")
    if memory:
        lines.extend(["Memory drawn 3000 7 1 1", "Memory released 2000 7 1 1",
                      "Memory destroyed 1000 5 0 0"])
    result = []
    for line in lines:
        result.append(line)
        if line.startswith("Memory "):
            if line.startswith("Memory before"):
                result.append("CMA 0 0 0 0")
            elif line.startswith("Memory destroyed"):
                result.append("CMA 1 1 0 80")
            else:
                result.append("CMA 1 0 80 80")
    return "\n".join(result) + "\n"


class SceneReportTests(unittest.TestCase):
    def test_multiple_cycles(self):
        for memory in (True, False):
            verify_scene(report(1, memory) + report(2, memory), 2, 100000, "test gpu", memory)

    def test_balance_between_cycles(self):
        second = report(2).replace("CMA 0 0 0 0", "CMA 1 0 10 90").replace(
            "CMA 1 1 0 80", "CMA 2 1 10 90")
        with self.assertRaisesRegex(ValueError, "before cycle 2"):
            verify_scene(report(1) + second, 2, 100000, None, True)

    def test_memory_summary_requires_counters(self):
        rows = verify_scene(report(1, False), 1, 100000, None, False)
        with self.assertRaisesRegex(ValueError, "No memory samples"):
            memory_summary(rows)

    def test_last_sample_per_cycle(self):
        data = ""
        for cycle, value in enumerate((1200, 1700, 1100), 1):
            data += report(cycle)
            for size in (1900, value):
                data += f"Memory settled {size} 6 1 0\nCMA 1 1 0 80\n"
        endpoints = verify_scene(data, 3, 100000, None, True, settle_seconds=11)
        self.assertEqual([row["private_bytes"] for row in endpoints], [1200, 1700, 1100])
        self.assertIn("private_bytes first=1200 min=1100 peak=1700 peak_cycle=2 last=1100 delta=-100",
                      memory_summary(endpoints))
        self.assertNotIn("read_write", memory_summary(endpoints))

    def test_heap_endpoints(self):
        data = ""
        for line in report(1).splitlines():
            data += line + "\n"
            if line.startswith("CMA "):
                data += "Heap 50 80 100 900 600 200 30\n"
        rows = verify_scene(data, 1, 100000, None, True, heap_summary=True)
        self.assertEqual(rows[0]["read_write"], 600)
        self.assertEqual(rows[0]["write_combined"], 30)
        legacy = verify_scene(data.replace("200 30", "200"), 1, 100000, None, True,
                              heap_summary=True)
        self.assertNotIn("write_combined", memory_summary(rows + legacy))

    def test_retained_context(self):
        first = report(1).split("Memory destroyed")[0]
        second = report(2).replace("Memory before 1000 5 0 0\nCMA 0 0 0 0\n", "")
        rows = verify_scene(first + second, 2, 100000, None, True, reuse_context=True)
        self.assertEqual([row["live_bytes"] for row in rows], [80, 80])
        self.assertEqual([row["private_bytes"] for row in rows], [2000, 2000])
        for bad in (first + report(2), report(1) + second,
                    first + second.split("Memory destroyed")[0],
                    first + second.replace("CMA 1 1 0 80", "CMA 1 0 80 80"),
                    first + second.replace("CMA 1 0 80 80", "CMA 2 0 80 80", 1),
                    first.rstrip().removesuffix("CMA 1 0 80 80") + "CMA 1 0 40 80\n" + second):
            with self.assertRaises(ValueError):
                verify_scene(bad, 2, 100000, None, True, reuse_context=True)

    def test_retained_waits(self):
        sample = "Memory retained 1600 7 1 1\nCMA 1 0 80 80\n"
        first = report(1).split("Memory destroyed")[0]
        second = report(2).replace("Memory before 1000 5 0 0\nCMA 0 0 0 0\n", "")
        data = first + sample * 2 + second.replace("Memory destroyed", sample * 2 + "Memory destroyed")
        rows = verify_scene(data, 2, 100000, None, True, reuse_context=True, settle_seconds=11)
        self.assertEqual([row["private_bytes"] for row in rows], [1600, 1600])
        for bad in (data.replace(sample, "", 1), data.replace("retained", "settled", 1),
                    data.replace(sample, sample.replace("1 0 80", "2 0 80"), 1)):
            with self.assertRaises(ValueError):
                verify_scene(bad, 2, 100000, None, True, reuse_context=True, settle_seconds=11)

    def test_invalid_context_reuse(self):
        for cycles, memory, empty in ((1, True, False), (2, False, False), (2, True, True)):
            with self.assertRaisesRegex(ValueError, "Context reuse"):
                verify_scene("", cycles, 100000, None, memory, context_only=empty, reuse_context=True)

    def test_context_control(self):
        full = report(1)
        empty = full[:full.index("Memory rendering")] + full[full.index("Memory destroyed"):]
        verify_scene(empty, 1, 0, None, True, context_only=True)
        for data in (full, empty.replace("CMA 1 1 0 80", "CMA 1 0 80 80")):
            with self.assertRaises(ValueError):
                verify_scene(data, 1, 0, None, True, context_only=True)
        with self.assertRaises(ValueError):
            verify_scene(empty, 1, 100000, None, True)

    def test_setup_control(self):
        for memory in (False, True):
            full = report(1, memory)
            setup = full.replace("depth and shadow frames", "setup iterations").replace("drawn", "prepared")
            verify_scene(setup, 1, 100000, None, memory, setup_only=True)
            with self.assertRaises(ValueError):
                verify_scene(full, 1, 100000, None, memory, setup_only=True)
            with self.assertRaises(ValueError):
                verify_scene(setup, 1, 100000, None, memory)
        for bad in (setup.replace("prepared", "drawn"), setup.replace("CMA 1 1 0 80", "CMA 1 0 80 80")):
            with self.assertRaises(ValueError):
                verify_scene(bad, 1, 100000, None, True, setup_only=True)

    def test_no_readback(self):
        full = report(1)
        draws = full.replace("depth and shadow frames", "frames without readback")
        verify_scene(draws, 1, 100000, None, True, no_readback=True)
        with self.assertRaises(ValueError):
            verify_scene(draws, 1, 100000, None, True)
        with self.assertRaises(ValueError):
            verify_scene(full, 1, 100000, None, True, no_readback=True)
        with self.assertRaises(ValueError):
            verify_scene(draws, 1, 100000, None, True, setup_only=True, no_readback=True)

    def test_settle_control(self):
        sample = "Memory settled 1000 5 0 0\nCMA 1 1 0 80\n"
        data = report(1) + sample * 2 + report(2) + sample * 2
        verify_scene(data, 2, 100000, None, True, settle_seconds=11)
        for bad in (data[:-len(sample)], data.replace("settled", "idle", 1),
                    data[:-len(sample)] + sample.replace("1 1 0", "1 0 80")):
            with self.assertRaises(ValueError):
                verify_scene(bad, 2, 100000, None, True, settle_seconds=11)
        with self.assertRaises(ValueError):
            verify_scene(data, 2, 100000, None, True)

    def test_idle_control(self):
        idle = "Memory idle 3000 7 1 1\nCMA 1 0 80 80\n"
        data = report(1).replace("Memory released", idle * 2 + "Memory released")
        verify_scene(data, 1, 100000, None, True, 11)
        for seconds in (0, 10, 21):
            with self.subTest(seconds=seconds), self.assertRaises(ValueError):
                verify_scene(data, 1, 100000, None, True, seconds)

    def test_heap_summary(self):
        sample = "Heap 50 80 100 900 600 0"
        data = "".join(line + ("\n" + sample if line.startswith("CMA ") else "") + "\n"
                       for line in report(1).splitlines())
        verify_scene(data, 1, 100000, None, True, heap_summary=True)
        verify_scene(data.replace(sample, sample + " 300"), 1, 100000, None, True, heap_summary=True)
        for bad in (sample + " 301", sample + " -1", sample + " 1 1", "", "Heap 50 80 100 900 600", "Heap 50 80 100 900 600 -1",
                    "Heap 81 80 100 900 600 0", "Heap 50 101 100 900 600 0",
                    "Heap 50 80 100 900 901 0"):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                verify_scene(data.replace(sample, bad, 1), 1, 100000, None, True, heap_summary=True)

    def test_allocator_samples(self):
        for replacement in ("", "CMA 1 0 81 80", "CMA 1 -1 80 80", "CMA 1 0 80"):
            with self.subTest(replacement=replacement), self.assertRaises(ValueError):
                verify_scene(report(1).replace("CMA 1 0 80 80", replacement, 1), 1, 100000, None, True)

    def test_release_before_context_destruction(self):
        # A clean final teardown can hide resources retained until context destruction.
        prefix = "Memory released 2000 7 1 1\nCMA "
        for balance in ("2 0 80 80", "1 0 40 80"):
            second = report(2).replace(prefix + "1 0 80 80", prefix + balance)
            with self.subTest(balance=balance), self.assertRaisesRegex(ValueError, "scene release in cycle 2"):
                verify_scene(report(1) + second, 2, 100000, None, True)

    def test_unbalanced_teardown(self):
        for final in ("CMA 1 0 0 80", "CMA 1 1 40 80", "CMA 1 2 0 80"):
            with self.subTest(final=final), self.assertRaises(ValueError):
                verify_scene(report(1).replace("CMA 1 1 0 80", final), 1, 100000, None, True)

    def test_incomplete_or_extra_cycles(self):
        for second in ("", report(3), report(2) + report(3), report(2).replace("Test GPU", "Other")):
            with self.subTest(second=second), self.assertRaises(ValueError):
                verify_scene(report(1) + second, 2, 100000, "Test GPU", True)

    def test_inconsistent_measurements(self):
        for old, new in (("100000 depth", "99999 depth"), ("10.00 ms", "nan ms"),
                         ("Memory rendering", "Memory initialized"), ("2000 7", "0 7"),
                         ("1000 5", "1000 -1"), ("Memory released", "Memory drawn"),
                         ("Memory destroyed 1000 5 0 0", "")):
            with self.subTest(old=old), self.assertRaises(ValueError):
                verify_scene(report(1).replace(old, new), 1, 100000, None, True)


if __name__ == "__main__":
    unittest.main()
