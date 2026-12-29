"""Validate the sprite crowd CSV workload and summarize measured time."""

import argparse
import csv
import math
from pathlib import Path
from statistics import median


def summarize(path, frame_count, window, large=False):
    expected = {(10000, extent, 1080) for extent in (8, 16)}
    if large:
        expected = {(10000, extent, 1080) for extent in (32, 64, 128)}
    elif not window:
        expected.update({(1000, 8, 1080), (5000, 8, 1080)})
        expected.update((10000, extent, height)
                        for height in (720, 1440, 2160) for extent in (8, 16))
    samples = {}
    with path.open() as stream:
        for record in csv.DictReader(stream):
            extent = int(record["extent"])
            if window:
                key = (10000, extent, 1080)
                offset = {8: 20, 16: 240}[extent]
                first, second = int(record["update_draw_ns"]), int(record["copy_present_ns"])
            else:
                key = (int(record["actors"]), extent, int(record["height"]))
                offset = 0
                first, second = int(record["update_ns"]), int(record["draw_ns"])
            rows = samples.setdefault(key, [])
            if int(record["frame"]) != len(rows) + offset or first < 0 or second <= 0:
                raise ValueError(f"Bad sample {record}")
            rows.append((first / 1e6, second / 1e6))
    if samples.keys() != expected or any(len(rows) != frame_count for rows in samples.values()):
        raise ValueError("Incomplete workload")
    if window:
        print("actors size height update_draw_ms present_ms total_ms p95_ms p99_ms worst_ms over_60Hz frames")
    else:
        print("actors size height update_ms draw_ms total_ms p95_ms p99_ms worst_ms over_60Hz frames")
    for key, rows in samples.items():
        total = sorted(map(sum, rows))
        stats = [*map(median, zip(*rows)), median(total),
                 total[math.ceil(0.95 * frame_count) - 1],
                 total[math.ceil(0.99 * frame_count) - 1], total[-1]]
        print(*key, *(f"{value:.3f}" for value in stats),
              sum(elapsed > 1000 / 60 for elapsed in total), frame_count)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--window", action="store_true")
    mode.add_argument("--large", action="store_true")
    parser.add_argument("--frames", type=int, default=100)
    args = parser.parse_args()
    summarize(args.path, 200 if args.window else args.frames, args.window, args.large)
