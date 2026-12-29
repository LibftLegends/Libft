"""Compare paired serial runs of test_graphics_frame_times.cpp."""

import argparse
import csv
import math
from pathlib import Path
from statistics import median

WORKLOADS = ("clear", "menu", "opaque", "mixed", "sprites")
FRAMES = {(160, 90): 200, (1280, 720): 30, (1366, 768): 30,
          (1920, 1080): 20, (3840, 2160): 8}


def read_run(path):
    samples = {}
    with path.open() as stream:
        for record in csv.DictReader(stream):
            size = int(record["width"]), int(record["height"])
            workload = int(record["workload"])
            times = samples.setdefault((*size, workload), [])
            duration = int(record["nanoseconds"])
            if (size not in FRAMES or workload not in range(len(WORKLOADS))
                    or int(record["frame"]) != len(times) or duration <= 0):
                raise ValueError(f"Bad sample in {path} at {record}")
            times.append(duration / 1e6)
    for size, count in FRAMES.items():
        for workload in range(len(WORKLOADS)):
            if len(samples.get((*size, workload), [])) != count:
                raise ValueError(f"Incomplete run {path}")
    with path.with_suffix(".hash").open() as stream:
        hashes = [tuple(map(int, row)) for row in csv.reader(stream)]
    if sorted(row[:3] for row in hashes if len(row) == 4) != sorted(samples):
        raise ValueError(f"Incomplete checksums for {path}")
    return samples, sorted(hashes)


def compare(directory, pairs):
    runs = []
    reference = None
    for number in range(1, pairs + 1):
        pair = []
        for build in ("before", "candidate"):
            path = directory / f"{build}-{number}.csv"
            samples, hashes = read_run(path)
            if reference is None:
                reference = hashes
            if hashes != reference:
                raise ValueError(f"Frame mismatch in {path}")
            pair.append(samples)
        runs.append(pair)

    print("size workload before_ms candidate_ms paired_speedup min max candidate_p95_ms worst_ms over_60Hz frames")
    for key in runs[0][0]:
        baseline = [median(first[key]) for first, _ in runs]
        candidate = [median(second[key]) for _, second in runs]
        ratios = [first / second for first, second in zip(baseline, candidate)]
        times = sorted(time for _, second in runs for time in second[key])
        tail = times[math.ceil(0.95 * len(times)) - 1]
        print(f"{key[0]}x{key[1]} {WORKLOADS[key[2]]} {median(baseline):.4f} "
              f"{median(candidate):.4f} {median(ratios):.2f} {min(ratios):.2f} "
              f"{max(ratios):.2f} {tail:.4f} {max(times):.4f} "
              f"{sum(time > 1000 / 60 for time in times)} {len(times)}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    parser.add_argument("--pairs", type=int, default=5)
    options = parser.parse_args()
    if options.pairs < 1:
        parser.error("At least one pair is required")
    compare(options.directory, options.pairs)
