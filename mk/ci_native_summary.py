"""Summarize the native full tester separately from focused and diagnostic reruns."""

import os
from pathlib import Path
import platform
import re
import sys


def read_totals(log):
    if not log.is_file():
        return None
    with log.open("rb") as stream:
        bom = stream.read(2)
    encoding = "utf-16" if bom in (b"\xff\xfe", b"\xfe\xff") else "utf-8-sig"
    totals = None
    with log.open(encoding=encoding, errors="replace") as stream:
        for line in stream:
            match = re.fullmatch(r"([0-9]+)/([0-9]+) tests passed", line.strip())
            if match:
                totals = tuple(map(int, match.groups()))
    return totals


def main(log, build, result):
    config = Path("build/ci-native-config.txt")
    settings = config.read_text(encoding="utf-8", errors="replace").strip() if config.is_file() else ""
    totals = read_totals(log) if result in ("success", "failure") else None
    count = "No completed test count"
    if totals is not None:
        count = f"{totals[0]:,} of {totals[1]:,} tests passed"
    lines = [f"### Native full suite on {platform.system()} ({platform.machine()})", "",
             f"Build **{build}** | Tester **{result}** | {count}", "",
             "No test name filters. Counts exclude focused suites and diagnostic reruns.", ""]
    lines.extend("    " + line for line in (settings or "Build settings unavailable").splitlines())
    summary = "\n".join(lines) + "\n\n"
    if os.environ.get("GITHUB_STEP_SUMMARY"):
        with open(os.environ["GITHUB_STEP_SUMMARY"], "a", encoding="utf-8") as stream:
            stream.write(summary)
    else:
        print(summary, end="")
    if build == "success" and not settings:
        raise SystemExit("Missing native build configuration")
    if build == "success":
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
        from tools.module_families import FEATURES
        selected = [name for line in settings.splitlines() if line.startswith("Features ")
                    for name in line.split()[1:]]
        if (f"Test archive features {len(FEATURES)}" not in settings.splitlines()
                or sorted(selected) != sorted(FEATURES)):
            raise SystemExit("Native feature list differs from the module manifests")
    if result == "success" and (not totals or totals[0] != totals[1] or totals[1] == 0):
        raise SystemExit("Full tester succeeded without a matching nonzero pass count")


if __name__ == "__main__":
    main(Path(sys.argv[1]), sys.argv[2], sys.argv[3])
