"""Verify the deterministic workload before reporting headless CPU times."""

import argparse
import csv
import hashlib
import json
from itertools import islice
from pathlib import Path


COLUMNS = ["frame", "input_ns", "tick_ns", "draw_ns", "held", "x", "y", "progress", "image"]
# SHA-256 over canonical decimal held,x,y,progress,image rows including LF.
FIXTURES = {
    "lanterns": (10000, "01ba014788f983303914b0e525f2c984c293a5f8905fb822f0947f6f8ecd2ca4"),
    "vault": (10656, "672da785a3e02302c8f09303cbadc1c529e5f2c816f367e28223272b1337ed7d"),
}


def read_samples(stream, fixture):
    """Require a complete ordered run. Exclude all timings from its identity."""
    expected_count, expected_digest = FIXTURES[fixture]
    reader = csv.reader(stream, strict=True)
    if next(reader, None) != COLUMNS:
        raise ValueError("unexpected frame header")
    samples = []
    digest = hashlib.sha256()
    for number, row in enumerate(reader, 1):
        if number > expected_count or len(row) != len(COLUMNS):
            raise ValueError(f"unexpected record at frame {number}")
        values = [int(field) for field in row]
        if values[0] != number:
            raise ValueError(f"expected frame {number}, got {values[0]}")
        durations = values[1:4]
        if min(durations) < 0 or sum(durations) > 2**63 - 1:
            raise ValueError(f"invalid duration at frame {number}")
        samples.append(durations)
        digest.update((",".join(map(str, values[4:])) + "\n").encode("ascii"))
    if len(samples) != expected_count:
        raise ValueError(f"expected {expected_count} frames, got {len(samples)}")
    if digest.hexdigest() != expected_digest:
        raise ValueError(f"{fixture} actions, positions, progress or captured pixels changed")
    return samples


def distribution(values):
    """Nearest-rank quantiles. Report individual observations in nanoseconds."""
    ordered = sorted(values)
    result = {}
    for label, per_mille in (("p50", 500), ("p90", 900), ("p95", 950),
                             ("p99", 990), ("p99.9", 999), ("max", 1000)):
        result[label] = ordered[(len(ordered) * per_mille - 1) // 1000]
    return result


def summarize(samples, hz):
    if not samples or hz <= 0:
        raise ValueError("expected frames and a positive reference rate")
    totals = [sum(row) for row in samples]
    streak = longest = 0
    over = [0, 0, 0]
    for total in totals:
        for index in range(3):
            if total * hz > (index + 1) * 1_000_000_000:
                over[index] += 1
        streak = streak + 1 if total * hz > 1_000_000_000 else 0
        longest = max(longest, streak)
    times = {key: distribution(values)
             for key, values in zip(("input", "tick", "draw"), zip(*samples))}
    times["total"] = distribution(totals)
    return {
        "frames": len(samples),
        "reference_hz": hz,
        "duration_ns": times,
        "over_1_2_3_periods": over,
        "longest_streak_over_one": longest,
        "slowest_frame": totals.index(max(totals)) + 1,
    }


def verify_cycles(stream, cycles):
    """Check all blocks in order with at most one workload in memory."""
    if not 1 <= cycles <= 250:
        raise ValueError("expected 1 to 250 cycles")
    frames = 0
    for cycle in range(1, cycles + 1):
        for fixture, (count, _) in FIXTURES.items():
            try:
                read_samples(islice(stream, count + 1), fixture)
            except (ValueError, csv.Error) as error:
                raise ValueError(f"cycle {cycle}, {fixture}: {error}") from error
            frames += count
    if next(stream, None) is not None:
        raise ValueError("unexpected data after last cycle")
    return {"cycles": cycles, "frames": frames}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("fixture", choices=[*FIXTURES, "soak"])
    parser.add_argument("trace", type=Path)
    parser.add_argument("--hz", type=int, default=60)
    parser.add_argument("--cycles", type=int)
    args = parser.parse_args()
    if (args.fixture == "soak") != (args.cycles is not None):
        parser.error("--cycles is required for soak only")
    try:
        with args.trace.open(encoding="ascii", newline="") as stream:
            if args.fixture == "soak":
                result = verify_cycles(stream, args.cycles)
            else:
                result = summarize(read_samples(stream, args.fixture), args.hz)
    except (OSError, ValueError, csv.Error) as error:
        parser.error(str(error))
    print(json.dumps({"schema_version": 1, "fixture": args.fixture, **result}, indent=2))


if __name__ == "__main__":
    main()
