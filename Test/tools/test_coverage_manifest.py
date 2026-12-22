import contextlib
import importlib.util
import io
from pathlib import Path
import subprocess
import unittest
from unittest import mock


checker_path = Path(__file__).resolve().parents[2] / "mk" / "check_test_coverage_manifest.py"
checker_spec = importlib.util.spec_from_file_location("check_test_coverage_manifest", checker_path)
checker = importlib.util.module_from_spec(checker_spec)
checker_spec.loader.exec_module(checker)


class CoverageTestResultTest(unittest.TestCase):
    def test_complete_and_unavailable_tests(self):
        executable = Path("libft_tests")
        test_directory = Path("Test")
        for status, output in (
            (0, "2/2 tests passed\n"),
            (1, "0/0 tests passed\n"),
        ):
            with self.subTest(status=status, output=output), mock.patch.object(
                checker.subprocess, "run", return_value=subprocess.CompletedProcess([], status, output)
            ) as launch:
                checker.run_test(executable, "example", {}, test_directory)
                self.assertEqual(launch.call_args.args[0], [str(executable)])
                self.assertEqual(launch.call_args.kwargs["cwd"], test_directory)
                self.assertEqual(launch.call_args.kwargs["env"]["FT_TEST_NAME_FILTER"], "example")

    def test_rejects_bad_exit_partial_result_and_missing_result(self):
        for status, output in (
            (7, "1/1 tests passed\n"),
            (7, "0/0 tests passed\n"),
            (0, "1/2 tests passed\n"),
            (0, ""),
        ):
            with self.subTest(status=status, output=output), mock.patch.object(
                checker.subprocess, "run", return_value=subprocess.CompletedProcess([], status, output)
            ), contextlib.redirect_stderr(io.StringIO()):
                with self.assertRaisesRegex(ValueError, rf"example \(exit code {status}\)"):
                    checker.run_test(Path("libft_tests"), "example", {})


if __name__ == "__main__":
    unittest.main()
