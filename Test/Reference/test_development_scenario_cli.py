"""Run from the checkout root after building the development scenario example."""

import json
import shlex
import subprocess
import unittest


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


if __name__ == "__main__":
    unittest.main()
