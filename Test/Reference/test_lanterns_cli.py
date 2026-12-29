"""Run after building the Lanterns headless executable."""

import json
import subprocess
import unittest


def run(*arguments, status=0):
    command = ["./build/lanterns", "run", "--headless", *arguments, "--json"]
    result = subprocess.run(command, capture_output=True, text=True, timeout=60)
    if result.returncode != status:
        raise AssertionError(result)
    return json.loads(result.stdout)


class LanternsCli(unittest.TestCase):
    def test_seeded_run(self):
        expected = dict(schema_version=1, code="OK", seed=42, ticks=10000,
                        wins=55, scene=2, player=[130, 51])
        self.assertEqual(run(), expected)
        self.assertEqual(run("--seed", "42", "--ticks", "10000"), expected)

    def test_first_target(self):
        for seed, point in [(0, [123, 26]), (1, [31, 64]), (2, [37, 26]),
                            (3, [129, 64]), (2**64 - 1, [129, 64])]:
            result = run("--ticks", "50", "--seed", str(seed))
            self.assertEqual(result["seed"], seed)
            self.assertEqual(result["player"], point)
            self.assertEqual(result["wins"], 0)

    def test_malformed_commands(self):
        for options in [["--ticks", "0"], ["--ticks", "1.5"], ["--seed", "-1"],
                        ["--seed", str(2**64)], ["--ticks"], ["--bad-option"]]:
            self.assertEqual(run(*options, status=2), dict(schema_version=1, code="USAGE"))


if __name__ == "__main__":
    unittest.main()
