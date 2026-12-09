"""Compare two builds of the standalone WAV loading benchmark."""

import argparse
from pathlib import Path
import re
import statistics
import subprocess


RESULT = re.compile(r"wav (\d+(?:\.\d+)?) us/load checksum=(\d+)")


def measure(executable, fixture):
    result = subprocess.run(
        [executable, fixture], capture_output=True, text=True, timeout=100, check=True
    )
    match = RESULT.fullmatch(result.stdout.strip())
    if not match:
        raise ValueError(f"Unexpected output from {executable}: {result.stdout!r}")
    return float(match[1]), int(match[2])


def compare(baseline, candidate, fixture, pairs, candidate_first):
    # Warm the file cache and establish the expected checksum before measuring.
    _, expected_checksum = measure(baseline, fixture)
    _, candidate_checksum = measure(candidate, fixture)
    if candidate_checksum != expected_checksum:
        raise ValueError(f"Warm-up checksums differ for {fixture}")

    timings = {"baseline": [], "candidate": []}
    executables = [("baseline", baseline), ("candidate", candidate)]
    if candidate_first:
        executables.reverse()
    for pair in range(pairs):
        for label, executable in executables:
            elapsed, checksum = measure(executable, fixture)
            if checksum != expected_checksum:
                raise ValueError(f"{fixture}: {label} checksum changed in pair {pair + 1}")
            timings[label].append(elapsed)
        executables.reverse()

    before = timings["baseline"]
    after = timings["candidate"]
    faster = sum(candidate_time < baseline_time for baseline_time, candidate_time in zip(before, after))
    print(f"{fixture.name}: {statistics.median(before):.3f} to {statistics.median(after):.3f} us/load")
    print(f"Ranges {min(before):.3f}-{max(before):.3f} and {min(after):.3f}-{max(after):.3f} us/load")
    print(f"{faster}/{pairs} pairs faster, checksum {expected_checksum}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("fixtures", type=Path, nargs="+")
    parser.add_argument("--pairs", type=int, default=12)
    parser.add_argument("--candidate-first", action="store_true")
    args = parser.parse_args()
    if args.pairs < 1:
        parser.error("--pairs must be at least one")
    baseline = args.baseline.resolve(strict=True)
    candidate = args.candidate.resolve(strict=True)
    for fixture in args.fixtures:
        compare(baseline, candidate, fixture.resolve(strict=True), args.pairs, args.candidate_first)


if __name__ == "__main__":
    main()
