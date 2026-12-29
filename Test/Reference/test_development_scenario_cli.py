"""Run from the checkout root after building the development scenario example."""

import json
import shlex
from pathlib import Path
import subprocess
import tempfile
import unittest


FIXTURE = (Path(__file__).resolve().parents[2] / "Examples" / "development_scenario"
           / "player_cannot_walk_through_wall.yaml").read_bytes().replace(b"\r\n", b"\n")
COMMAND = ["./build/bin/libft", "scenario", "run", "player_cannot_walk_through_wall"]


def invoke(arguments, expected):
    completed = subprocess.run(arguments + ["--json"], capture_output=True, text=True, timeout=5)
    if completed.returncode != expected:
        raise AssertionError(completed)
    result = json.loads(completed.stdout)
    if result["schema_version"] != 1:
        raise AssertionError(result)
    return result


class ScenarioCli(unittest.TestCase):
    def test_exact_seed(self):
        for seed in [0, 42, 2**64 - 1]:
            result = invoke(COMMAND + ["--seed", str(seed)], 0)
            self.assertEqual(result, dict(schema_version=1, code="OK", seed=seed, ticks=121, checks=2))
        self.assertEqual(invoke(COMMAND, 0)["seed"], 42)

    def test_faults_reproduce(self):
        for fault, tick, lower, upper, actual in [
            ("--no-wall", 120, 4.49, 4.5, 6),
            ("--no-motion", 19, 1, 1, 0),
        ]:
            result = invoke(COMMAND + [fault, "--seed", "93"], 1)
            self.assertEqual(result["code"], "SCENARIO_RANGE_FAILED")
            self.assertEqual(result["tick"], tick)
            self.assertEqual(result["entity"], "player")
            self.assertEqual(result["property"], "position.z")
            self.assertEqual(result["expected"], dict(minimum=lower, maximum=upper))
            self.assertEqual(result["actual"], actual)
            replay = shlex.split(result["reproduce"])
            self.assertEqual(replay, COMMAND + ["--seed", "93", fault])
            self.assertEqual(invoke(replay, 1), result)

    def test_usage(self):
        for arguments in [COMMAND[:1], COMMAND[:-1], COMMAND + ["--unknown"],
                          COMMAND + ["--no-wall", "--no-motion"],
                          COMMAND + ["--seed", "1", "--seed", "2"]]:
            self.assertEqual(invoke(arguments, 2)["code"], "USAGE")
        for value in ["", "-1", " 1", "7x", str(2**64)]:
            self.assertEqual(invoke(COMMAND + ["--seed", value], 2)["code"], "USAGE")

    def test_human_output(self):
        self.assertIn("passed", subprocess.check_output(COMMAND, text=True, timeout=5))
        failure = subprocess.run(COMMAND + ["--no-wall"], capture_output=True, text=True, timeout=5)
        self.assertEqual(failure.returncode, 1)
        self.assertIn("Tick 120 player.position.z", failure.stdout)


class ScenarioFiles(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.path = Path(temporary.name) / "player's wall fixture.yaml"
        self.path.write_bytes(FIXTURE)
        self.command = COMMAND[:3] + ["--file", str(self.path)]

    def test_matches_compiled_fixture(self):
        for options in [[], ["--seed", "0"], ["--seed", str(2**64 - 1)]]:
            with self.subTest(options=options):
                self.assertEqual(invoke(self.command + options, 0), invoke(COMMAND + options, 0))

    def test_file_seed_and_override(self):
        self.path.write_bytes(FIXTURE.replace(b"seed: 42", b"seed: 18446744073709551615"))
        self.assertEqual(invoke(self.command, 0)["seed"], 2**64 - 1)
        self.assertEqual(invoke(self.command + ["--seed", "7"], 0)["seed"], 7)

    def test_faults_match_and_replay_from_path_with_quotes(self):
        for fault, line in [("--no-motion", 12), ("--no-wall", 13)]:
            with self.subTest(fault=fault):
                compiled = invoke(COMMAND + [fault], 1)
                result = invoke(self.command + [fault], 1)
                self.assertEqual(result["file"], str(self.path))
                self.assertEqual(result["line"], line)
                for key in ["schema_version", "code", "entity", "property", "tick", "expected", "actual"]:
                    self.assertEqual(result[key], compiled[key])
                command = shlex.split(result["reproduce"])
                self.assertEqual(command, self.command + ["--seed", "42", fault])
                self.assertEqual(invoke(command, 1), result)

    def test_changed_tick_and_precise_threshold(self):
        data = FIXTURE.replace(b"tick: 19", b"tick: 9").replace(b"1.0, maximum: 1.0",
                                                                b"0.50001, maximum: 0.50002")
        self.path.write_bytes(data)
        result = invoke(self.command, 1)
        self.assertEqual((result["line"], result["tick"], result["actual"]), (12, 9, 0.5))
        self.assertEqual(result["expected"], {"minimum": 0.50001, "maximum": 0.50002})

    def test_reordered_fields_crlf_and_blank_lines(self):
        lines = FIXTURE.decode("ascii").splitlines()
        lines[8] = "  - { state: pressed, tick: 0, action: move_forward }"
        lines = lines[7:] + lines[:7]
        self.path.write_bytes("\r\n\r\n".join(lines).encode("ascii"))
        self.assertEqual(invoke(self.command, 0)["checks"], 2)
        self.assertEqual(invoke(self.command + ["--no-wall"], 1)["line"], 11)

    def test_action_changes_affect_simulation(self):
        self.path.write_bytes(FIXTURE.replace(b"state: pressed", b"state: released"))
        result = invoke(self.command, 1)
        self.assertEqual((result["tick"], result["actual"]), (19, 0))
        self.assertEqual(invoke(shlex.split(result["reproduce"]), 1), result)

    def test_invalid_fixtures_are_rejected_before_first_check(self):
        # Even with a deliberate tick 19 failure, an invalid later row must fail to load.
        for old, new, line in [
            (b"version: 1", b"version: 9", 1),
            (b"scene: collision_test", b"scene: missing", 4),
            (b"seed: 42", b"seed: 18446744073709551616", 3),
            (b"tick_rate: 60", b"tick_rate: 61", 5),
            (b"content_version: 1", b"content_version: 0", 6),
            (b"ticks: 121", b"ticks: 1000001", 7),
            (b"move_forward", b"missing", 9),
            (b"pressed", b"unknown", 9),
            (b"tick: 0", b"tick: 0, tick: 1", 9),
            (b"minimum: 4.49", b"minimum: nan", 13),
            (b"maximum: 4.5", b"maximum: 4.0", 13),
            (b"maximum: 4.5", b"maximum: 4.5, extra: 7", 13),
            (b"maximum: 4.5", b"maximum: 4.5\x00", 13),
            (b"tick: 120, entity", b"tick: 18, entity", 13),
            (b"tick: 120, entity", b"tick: 121, entity", 13),
            (b"property: position.z, minimum: 4.49", b"property: missing, minimum: 4.49", 13),
        ]:
            with self.subTest(new=new):
                self.path.write_bytes(FIXTURE.replace(old, new))
                result = invoke(self.command + ["--no-motion"], 1)
                self.assertEqual(result["code"], "SCENARIO_LOAD_FAILED")
                self.assertEqual(result["line"], line)
                self.assertNotEqual(result["error"], 0)

    def test_maximum_file_and_one_byte_excess(self):
        self.path.write_bytes(FIXTURE.ljust(65536, b" "))
        self.assertEqual(invoke(self.command, 0)["checks"], 2)
        self.path.write_bytes(FIXTURE.ljust(65537, b" "))
        result = invoke(self.command, 1)
        self.assertEqual((result["code"], result["line"]), ("SCENARIO_LOAD_FAILED", 0))

    def test_empty_truncated_missing_then_retry(self):
        for data in [b"", FIXTURE[:-15], FIXTURE + b"seed: 1\n"]:
            self.path.write_bytes(data)
            self.assertEqual(invoke(self.command, 1)["code"], "SCENARIO_LOAD_FAILED")
        self.path.unlink()
        self.assertEqual(invoke(self.command, 1)["code"], "SCENARIO_LOAD_FAILED")
        self.assertFalse(self.path.exists())
        self.path.write_bytes(FIXTURE)
        self.assertEqual(invoke(self.command, 0)["code"], "OK")

    def test_usage(self):
        for arguments in [COMMAND[:3] + ["--file", ""], COMMAND[:3] + ["--file", "--json"],
                          self.command + ["--file", "other"],
                          self.command + ["--seed", "0", "--seed", "1"],
                          self.command + ["--no-wall", "--no-motion"]]:
            self.assertEqual(invoke(arguments, 2)["code"], "USAGE")

    def test_human_error(self):
        result = subprocess.run(self.command + ["--no-wall"], capture_output=True, text=True, timeout=10)
        self.assertEqual(result.returncode, 1)
        self.assertIn(f"{self.path}:13 Tick 120", result.stdout)
        self.assertIn("--no-wall", result.stdout)

    @unittest.skipUnless(Path("/dev/full").exists(), "requires the Linux full device")
    def test_failed_output(self):
        with open("/dev/full", "wb") as stream:
            result = subprocess.run(self.command + ["--json"], stdout=stream, timeout=10)
        self.assertEqual(result.returncode, 1)


if __name__ == "__main__":
    unittest.main()
