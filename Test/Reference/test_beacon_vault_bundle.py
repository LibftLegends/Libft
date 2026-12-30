"""Run each replay in a fresh process. Only the bundle crosses the boundary."""
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest


def changed(data, row, column, value):
    lines = data.splitlines()
    fields = lines[row].split()
    fields[column] = str(value).encode("ascii")
    lines[row] = b" ".join(fields)
    return b"\n".join(lines) + b"\n"


def fingerprint(*fields):
    result = 14695981039346656037
    for field in fields:
        result = ((result ^ field) * 1099511628211) % (1 << 64)
    return result


class Bundle(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory()
        self.addCleanup(work.cleanup)
        self.path = Path(work.name) / "room one.bvr"

    def run_cli(self, *args, data=b"", status=0):
        result = subprocess.run([DRIVER, *map(str, args)], input=data,
                                capture_output=True, timeout=30, cwd=self.path.parent)
        self.assertEqual(status, result.returncode, result.stderr[:512])
        if status:
            self.assertEqual(b"", result.stdout)
            self.assertTrue(result.stderr)
        else:
            self.assertEqual(b"", result.stderr)
        return result

    def custom(self, masks=(1, 8, 0), checkpoint=0):
        data = b"".join(b"I %d\n" % mask for mask in masks)
        self.run_cli("record", self.path, "stdin", checkpoint, len(masks), data=data)
        return self.path.read_bytes()

    def reject(self, data):
        self.path.write_bytes(data)
        result = self.run_cli("replay", self.path, status=1)
        self.assertIn(b"Repeat:", result.stderr)
        self.assertIn(b'room one.bvr"', result.stderr)
        self.assertEqual(data, self.path.read_bytes())
        return result.stderr

    def test_first_key_movement_regression(self):
        fixture = Path(__file__).resolve().parents[1] / "Fixtures/beacon_vault/first_key.bvr"
        self.path.write_bytes(fixture.read_bytes())
        self.assertEqual(self.run_cli("replay", self.path).stdout.strip(),
                         b"ticks=433 horizontal=-620 depth=-350 keys=1 won=0")

    @unittest.skipUnless(sys.platform == "linux", "requires file size limits")
    def test_short_write_discards_partial_recording(self):
        import resource
        import signal

        def limit_output():
            signal.signal(signal.SIGXFSZ, signal.SIG_IGN)
            resource.setrlimit(resource.RLIMIT_FSIZE, (64, 64))

        result = subprocess.run([DRIVER, "record", self.path, "west", "0"],
                                capture_output=True, timeout=30, preexec_fn=limit_output)
        self.assertEqual(result.returncode, 1, result.stderr)
        self.assertFalse(self.path.exists())
        self.custom()

    @unittest.skipUnless(Path("/dev/full").exists(), "requires /dev/full")
    def test_failed_output_is_reported(self):
        original = self.custom()
        with open("/dev/full", "wb") as stream:
            result = subprocess.run([DRIVER, "replay", self.path], stdout=stream, timeout=30)
        self.assertEqual(result.returncode, 1)
        self.assertEqual(original, self.path.read_bytes())

    def test_both_routes_all_restart_boundaries(self):
        for route in ("west", "east"):
            for checkpoint in (0, 180, 432, 747, 997, 1272, 1332):
                with self.subTest(route=route, checkpoint=checkpoint):
                    self.run_cli("record", self.path, route, checkpoint)
                    rows = self.path.read_bytes().splitlines()
                    self.assertEqual(len(rows), 1332 - checkpoint + 3)
                    self.assertEqual(rows[1].split()[1], str(checkpoint).encode())
                    self.assertEqual(rows[1].split()[3], b"4" if route == "west" else b"8")
                    self.assertEqual(rows[1].split()[6], b"300000000")
                    self.assertEqual(self.run_cli("replay", self.path).stdout.strip(),
                                     b"ticks=1332 horizontal=0 depth=-425 keys=3 won=1")
                    self.path.unlink()

    def test_golden_empty_checkpoint_and_footer(self):
        digest = fingerprint(0, 0, 0, 0, 0, 0, 0, 0, 350, 0, 0, 0, 0)
        self.assertEqual(self.custom(()), (
            f"V 1 1 1 1 1 60 42 0\nS 0 0 0 0 0 0 0 775 825 0 {digest}\nE 0 {digest}\n"
        ).encode())
        self.assertIn(b"ticks=0", self.run_cli("replay", self.path).stdout)

    def test_custom_held_press_release_and_restart(self):
        masks = (4, 4, 8, 0, 1, 2, 15, 0)
        full = self.custom(masks)
        expected = self.run_cli("replay", self.path).stdout
        self.assertIn(b"horizontal=-5 depth=350", expected)
        self.assertIn(b"T 2 8 8 4 ", full)
        for boundary in range(len(masks) + 1):
            self.path.unlink()
            partial = self.custom(masks, boundary)
            self.assertEqual(partial.splitlines()[2:], full.splitlines()[2 + boundary:])
            self.assertEqual(self.run_cli("replay", self.path).stdout, expected)

    def test_first_divergence_and_retry(self):
        original = self.custom()
        wrong = changed(changed(original, 2, 2, 2), 3, 5, 800)
        error = self.reject(wrong)
        self.assertIn(b"tick=0 entity=player field=depth expected=345 actual=355", error)
        self.assertNotIn(b"tick=1", error)
        self.path.write_bytes(original)
        self.run_cli("replay", self.path)

    def test_absolute_tick_after_checkpoint(self):
        original = self.custom(checkpoint=1)
        for column, value, field in ((5, 774, "horizontal"), (6, 475, "depth"),
                                     (7, 3, "keys"), (8, 0, "fingerprint")):
            error = self.reject(changed(original, 2, column, value))
            self.assertIn(f"tick=1 entity=player field={field} ".encode(), error)

    def test_metadata_mismatch(self):
        data = self.custom()
        for column in range(1, 9):
            with self.subTest(column=column):
                self.assertIn(b"Incompatible", self.reject(changed(data, 0, column, 99)))

    def test_invalid_snapshots_with_recomputed_hash(self):
        original = self.custom(checkpoint=1)
        for column, value in ((5, 2**64 - 1), (6, 10**9), (7, 2), (8, 1551),
                              (9, 951), (10, 4), (2, 16), (1, 1000001)):
            data = changed(original, 1, column, value)
            _, tick, held, press, release, debt, fraction, pause, x, z, keys, _ = (
                data.splitlines()[1].split())
            digest = fingerprint(int(tick), int(debt), int(fraction), int(pause),
                                 int(held), int(press), int(release), int(x) - 775,
                                 int(z) - 475, int(keys), 0, 0, 0)
            self.reject(changed(data, 1, 11, digest))

    def test_corrupt_each_checkpoint_field(self):
        original = self.custom()
        for column in range(1, 12):
            self.reject(changed(original, 1, column, 1))

    def test_missing_duplicate_reordered_and_extra_rows(self):
        original = self.custom()
        lines = original.splitlines(keepends=True)
        for index in range(len(lines)):
            self.reject(b"".join(lines[:index] + lines[index + 1:]))
            self.reject(b"".join(lines[:index + 1] + lines[index:]))
        self.reject(b"".join(lines[:2] + lines[2:4][::-1] + lines[4:]))
        for tail in (b"\n", b"\x00", original, b"E 3 0\n"):
            self.reject(original + tail)
        self.reject(original[:-1])

    def test_numbers_and_bounded_rows(self):
        data = self.custom()
        for invalid in ("-1", "+1", "01", " 1", "1 ", "1x", "1\0", "1\t",
                        "18446744073709551616", "9" * 400, "", "16"):
            self.reject(changed(data, 2, 2, invalid))
        for column, value in ((3, 16), (4, 16), (5, 1551), (6, 951), (7, 4)):
            self.reject(changed(data, 2, column, value))
        self.reject(changed(data, -1, 1, 4))
        self.reject(changed(data, -1, 2, 0))

    def test_exclusive_create_and_missing_files(self):
        self.run_cli("replay", self.path, status=2)
        for existing in (b"", b"existing save\0"):
            self.path.write_bytes(existing)
            self.run_cli("record", self.path, "west", 0, status=2)
            self.assertEqual(existing, self.path.read_bytes())
        self.run_cli("record", self.path / "child", "west", 0, status=2)

    def test_failed_input_cleans_up_and_retries(self):
        for data in (b"", b"I 0", b"I 16\n", b"I 0\nI 1\n", b"I 0\nX", b"I -1\n"):
            self.run_cli("record", self.path, "stdin", 0, 1, data=data, status=1)
            self.assertFalse(self.path.exists())
        self.custom()
        self.run_cli("replay", self.path)

    def test_last_legal_tick_and_terminal_checkpoint(self):
        for checkpoint in (999999, 1000000):
            self.run_cli("record", self.path, "stdin", checkpoint, 1000000,
                         data=b"I 0\n" * 1000000)
            self.assertIn(b"ticks=1000000 ", self.run_cli("replay", self.path).stdout)
            self.assertEqual(len(self.path.read_bytes().splitlines()), 1000003 - checkpoint)
            self.path.unlink()

    def test_impossible_room_even_with_matching_fingerprint(self):
        original = self.custom(())
        # Inside the central wall or over the west key without collecting it.
        for x, z in ((0, 30), (-625, -350)):
            data = changed(changed(original, 1, 8, x + 775), 1, 9, z + 475)
            digest = fingerprint(0, 0, 0, 0, 0, 0, 0, x % 2**32, z % 2**32, 0, 0, 0, 0)
            self.reject(changed(changed(data, 1, 11, digest), 2, 2, digest))

    def test_usage_and_limits(self):
        for args in ((), ("replay",), ("bad", self.path), ("record", self.path, "west", 1333),
                     ("record", self.path, "stdin", 1, 0), ("record", self.path, "east", -1),
                     ("record", self.path, "stdin", 0, 1000001), ("record", self.path, "east", "0x"),
                     ("record", self.path, "west", 0, 0), ("record", self.path, "stdin", 0)):
            self.run_cli(*args, status=2)
            self.assertFalse(self.path.exists())


if __name__ == "__main__":
    DRIVER = Path(sys.argv.pop(1)).resolve()
    unittest.main()
