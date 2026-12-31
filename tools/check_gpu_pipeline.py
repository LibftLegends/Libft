"""Measure the hidden Windows GPGR pipeline separately from unit tests."""

import argparse
import csv
import math
import os
from pathlib import Path
import statistics
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]


def report(trace):
    with trace.open(newline="") as stream:
        samples = list(csv.DictReader(stream))
    if [int(row["frame"]) for row in samples] != list(range(10000)):
        raise ValueError("Incomplete frame sequence")
    fields = ["render_ns", "present_ns", "total_ns"]
    if any(int(row.get("submit_ns", 0)) for row in samples):
        fields.extend(["scale_ns", "submit_ns"])
    for field in fields:
        values = sorted(int(row[field]) / 1e6 for row in samples)
        if values[0] < 0 or values[-1] <= 0:
            raise ValueError(f"Invalid timing for {field}")
        print(field, "milliseconds", " ".join(
            f"p{q}={values[math.ceil(q * len(values) / 100) - 1]:.5f}"
            for q in (50, 90, 95, 99, 99.9, 100)))
    durations = [int(row["total_ns"]) for row in samples]
    streak = longest = 0
    for value in durations:
        streak = streak + 1 if value * 60 > 1_000_000_000 else 0
        longest = max(longest, streak)
    print("Frames exceeding 1, 2, 3 nominal 60 Hz periods:",
          *(sum(value * 60 > periods * 1_000_000_000 for value in durations)
            for periods in (1, 2, 3)), "longest streak over one period:", longest)
    memory = [int(row["private_bytes"]) for row in samples if int(row["private_bytes"])]
    handles = [int(row["gdi_handles"]) for row in samples if int(row["gdi_handles"])]
    if len(memory) != 101 or len(handles) != 101:
        raise ValueError("Incomplete memory samples")
    print("Private bytes at frame 0, 1000, end, peak:", memory[0], memory[10], memory[-1], max(memory))
    print("GDI handles min/max:", min(handles), max(handles))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--archive", type=Path, default=ROOT / "Test/build/Full_Libft_test.a")
    parser.add_argument("--discrete", action="store_true")
    parser.add_argument("--require-renderer")
    args = parser.parse_args()
    if os.name != "nt":
        parser.error("This test uses the Windows hidden-window hook")
    folder = ROOT / "Test/build_logs"
    folder.mkdir(exist_ok=True)
    (ROOT / "build").mkdir(exist_ok=True)
    name = "discrete" if args.discrete else "default"
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as directory:
        executable = Path(directory) / f"pipeline-{name}.exe"
        trace = Path(directory) / "pipeline.csv"
        flags = ["-DFT_REQUEST_DISCRETE"] if args.discrete else []
        subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror", "-O3",
                        "-DLIBFT_INTERNAL_HEADERS", "-DLIBFT_TEST_BUILD", *flags,
                        "Test/Efficiency/Standalone/check_gpu_pipeline.cpp",
                        "Modules/Backends/GPGR/backends_gpgr_window.cpp",
                        "Modules/Backends/GPGR/backends_gpgr_window_windows.cpp",
                        "Modules/Backends/GPGR/backends_gpgr_canvas.cpp",
                        "Modules/Backends/GPGR/backends_gpgr_texture.cpp",
                        "Modules/Backends/GPGR/backends_gpgr_shader.cpp",
                        "Modules/System/Compatebility/system_Compatebility_gpu_surface.cpp",
                        args.archive.resolve(strict=True), "-Wl,--allow-multiple-definition",
                        "-pthread", "-lz", "-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp",
                        "-lopengl32", "-lpsapi", "-o", executable], cwd=ROOT, check=True)
        run = subprocess.run([executable, trace], cwd=directory, text=True, timeout=600,
                             stdout=subprocess.PIPE)
        print(run.stdout, end="")
        run.check_returncode()
        renderer = run.stdout.splitlines()[0]
        if args.require_renderer and args.require_renderer.casefold() not in renderer.casefold():
            parser.error(f"Unexpected {renderer}")
        for cached in (0, 1):
            values = [int(row.split("ns=")[1]) / 1e6 for row in run.stdout.splitlines()
                      if row.startswith(f"Texture cached={cached} ")]
            if len(values) != 3:
                raise ValueError("Incomplete texture measurements")
            print(f"Median ms per 1000 refresh calls, cached={cached}: {statistics.median(values):.5f}")
        report(trace)
        with tempfile.NamedTemporaryFile(dir=folder, prefix=f"pipeline-{name}-",
                                         suffix=".csv", delete=False) as output:
            output.write(trace.read_bytes())
            print(output.name)


if __name__ == "__main__":
    main()
