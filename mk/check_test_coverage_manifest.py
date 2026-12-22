#!/usr/bin/env python3

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys


TEST_DECLARATION = re.compile(r"^[ \t]*FT_TEST\(([A-Za-z0-9_]+)\)", re.MULTILINE)
TEST_RESULT = re.compile(r"^([0-9]+)/([0-9]+) tests passed$", re.MULTILINE)
COVERAGE_MANIFESTS = tuple(
    Path("Docs/test_coverage") / name
    for name in (
        "test_failure_controller.tsv",
        "crypto_test_hooks.tsv",
        "networking_test_hooks.tsv",
        "compression_stream_test_hooks.tsv",
    )
)


def read_manifest(manifest):
    symbols = set()
    sources = {}
    test_names = {}
    for line_number, line in enumerate(manifest.read_text(encoding="utf-8").splitlines(), 1):
        if not line or line.startswith("#"):
            continue
        fields = line.split("|", 4)
        if len(fields) != 5 or any(not field for field in fields):
            raise ValueError(f"{manifest}:{line_number}: malformed coverage manifest row")
        _, symbol, declaration_path, test_path, _ = fields
        if symbol in symbols:
            raise ValueError(f"{manifest}:{line_number}: duplicate coverage symbol: {symbol}")
        symbols.add(symbol)
        for path in (declaration_path, test_path):
            if path not in sources:
                sources[path] = Path(path).read_text(encoding="utf-8")
            if symbol not in sources[path]:
                raise ValueError(f"{manifest}:{line_number}: {symbol} is missing from {path}")
        if test_path not in test_names:
            test_names[test_path] = TEST_DECLARATION.findall(sources[test_path])
            if not test_names[test_path]:
                raise ValueError(f"{test_path}: coverage test file has no registered tests")
    if not symbols:
        raise ValueError(f"{manifest}: coverage manifest has no entries")
    names = [name for path in sorted(test_names) for name in test_names[path]]
    return len(symbols), names


def run_test(executable, name, environment, test_directory=None):
    environment["FT_TEST_NAME_FILTER"] = name
    result = subprocess.run(
        [str(executable)],
        cwd=test_directory,
        env=environment,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        encoding="utf-8",
        errors="replace",
        check=False,
    )
    match = TEST_RESULT.search(result.stdout)
    if result.returncode == 1 and match is not None and match.groups() == ("0", "0"):
        return
    if result.returncode or match is None or match[1] != match[2]:
        if result.stdout:
            print(result.stdout, end="" if result.stdout.endswith("\n") else "\n", file=sys.stderr)
        raise ValueError(f"coverage test failed: {name} (exit code {result.returncode})")


def main():
    parser = argparse.ArgumentParser(description="Validate Libft test coverage manifests.")
    parser.add_argument("--executable", type=Path)
    parser.add_argument("--test-directory", type=Path)
    parser.add_argument("manifests", type=Path, nargs="*")
    arguments = parser.parse_args()
    environment = os.environ.copy()
    environment["FT_TEST_HIDE_SUCCESSFUL"] = "1"
    environment.pop("FT_TEST_SKIP_NAME_FILTER", None)
    try:
        executable = arguments.executable.resolve(strict=True) if arguments.executable else None
        checked = set()
        for manifest in arguments.manifests or COVERAGE_MANIFESTS:
            entries, names = read_manifest(manifest)
            if executable is not None:
                for name in names:
                    if name not in checked:
                        run_test(executable, name, environment, arguments.test_directory)
                        checked.add(name)
            print(f"test coverage manifest passed: {manifest} ({entries} entries)")
    except (OSError, ValueError) as error:
        print(error, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
