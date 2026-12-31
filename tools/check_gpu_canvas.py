"""Build the hidden GPGR integration test against the current Libft test archive."""

import argparse
import csv
import math
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def save_trace(source, destination):
    with source.open(newline="") as stream:
        rows = [{key: int(value) for key, value in row.items()} for row in csv.DictReader(stream)]
    if [row["frame"] for row in rows] != list(range(10000)):
        raise ValueError("Incomplete trace")
    levels = (50, 90, 95, 99, 99.9, 100)
    for name in ("submit_ns", "swap_ns", "interval_ns", "gpu_ns"):
        values = sorted(row[name] for row in rows)
        if values[0] < 0 or values[-1] == 0:
            raise ValueError(f"No valid samples for {name}")
        print(name, " ".join(f"p{level}={values[math.ceil(level * len(rows) / 100) - 1] / 1e6:.4f}ms"
                             for level in levels))
    memory = [row["private_bytes"] for row in rows if row["private_bytes"]]
    if len(memory) != 101:
        raise ValueError("Missing process memory observations")
    print("Private bytes at start, peak and last observation", memory[0], max(memory), memory[-1])
    print("Queries pending at collection", sum(not row["ready"] for row in rows))
    with destination.open("xb") as stream:
        stream.write(source.read_bytes())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--archive", type=Path, default=ROOT / "Test/build/Full_Libft_test.a")
    parser.add_argument("--discrete", action="store_true", help="Request a Windows high-performance GPU")
    parser.add_argument("--require-renderer", help="Require a substring of the reported renderer")
    parser.add_argument("--trace", type=Path, help="Record a Windows 10,000-frame hardware trace to a new CSV")
    args = parser.parse_args()
    if args.trace and (os.name != "nt" or args.trace.exists() or not args.trace.parent.is_dir()):
        parser.error("--trace requires Windows and a new file in an existing directory")
    if sys.platform not in ("win32", "linux"):
        parser.error("The hidden probe requires WGL or GLX")
    if args.discrete and os.name != "nt":
        parser.error("--discrete requires Windows")
    archive = args.archive.resolve(strict=True)
    flags = ["-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror",
             "-DLIBFT_TEST_BUILD", "-DLIBFT_INTERNAL_HEADERS"]
    libraries = ["-pthread", "-lz", "-Wl,--allow-multiple-definition"]
    if os.name == "nt":
        libraries.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
        if args.trace:
            flags.append("-DFT_GPU_TRACE")
            libraries.append("-lpsapi")
        if args.discrete:
            flags.append("-DFT_REQUEST_DISCRETE")
    else:
        libraries.extend(["-Wl,--exclude-libs,ALL", "-Wl,--wrap=XMapWindow",
                          "-lGL", "-lX11", "-lssl", "-lcrypto", "-ldl"])
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=build) as temp:
        name = "gpu-canvas-discrete" if args.discrete else "gpu-canvas"
        target = Path(temp) / (name + ".exe" if os.name == "nt" else name)
        subprocess.run(["g++", *flags, "Test/Reference/test_gpgr_canvas.cpp", archive,
                        *libraries, "-o", target], cwd=ROOT, check=True)
        result = subprocess.run([target], cwd=temp, capture_output=True, text=True, timeout=600 if args.trace else 180)
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        if result.returncode:
            return result.returncode
        renderer = result.stdout.partition(", renderer ")[2].partition(", OpenGL ")[0]
        if not renderer or (args.require_renderer and args.require_renderer.casefold() not in renderer.casefold()):
            parser.error(f"Unexpected renderer {renderer!r}")
        if args.trace:
            save_trace(Path(temp) / "trace.csv", args.trace)
    return 0


if __name__ == "__main__":
    sys.exit(main())
