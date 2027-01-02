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


def memory_summary(samples):
    """Compare the last post-teardown observation from each verified cycle."""
    if not samples:
        raise ValueError("No memory samples")
    lines = []
    for field in samples[0]:
        if not all(field in sample for sample in samples):
            continue
        values = [sample[field] for sample in samples]
        peak = max(values)
        lines.append(f"{field} first={values[0]} min={min(values)} peak={peak} "
                     f"peak_cycle={values.index(peak) + 1} last={values[-1]} "
                     f"delta={values[-1] - values[0]:+d}")
    return "\n".join(lines)


def verify_scene(output, cycles, frames, required, memory, idle_seconds=0, heap_summary=False,
                 context_only=False, setup_only=False, no_readback=False, settle_seconds=0,
                 reuse_context=False):
    if reuse_context and (not memory or context_only or cycles < 2):
        raise ValueError("Context reuse requires multiple measured scene cycles")
    if sum((setup_only, context_only, no_readback)) > 1:
        raise ValueError("Conflicting scene controls")
    lines = output.splitlines()
    endpoints = []
    initial_balance = None
    position = 0

    def take(prefix):
        nonlocal position
        if position >= len(lines) or not lines[position].startswith(prefix):
            raise ValueError(f"Expected {prefix!r} at scene output line {position + 1}")
        position += 1
        return lines[position - 1][len(prefix):]

    def counters(phase, endpoint=None):
        if memory:
            values = take(f"Memory {phase} ").split()
            if len(values) != 4 or not all(value.isdecimal() for value in values) or not int(values[0]):
                raise ValueError(f"Invalid process counters at {phase}")
            stats = take("CMA ").split()
            if len(stats) != 4 or not all(value.isdecimal() for value in stats) or int(stats[2]) > int(stats[3]):
                raise ValueError(f"Invalid allocator counters at {phase}")
            allocated, freed, current, _ = map(int, stats)
            if freed > allocated:
                raise ValueError(f"More frees than allocations at {phase}")
            if endpoint is not None:
                endpoint.clear()
                endpoint.update(zip(("private_bytes", "handles", "gdi_objects", "user_objects"),
                                    map(int, values)))
                endpoint["live_bytes"] = current
            if heap_summary:
                fields = take("Heap ").split()
                if len(fields) not in (6, 7) or not all(value.isdecimal() for value in fields):
                    raise ValueError(f"Invalid heap counters at {phase}")
                if endpoint is not None:
                    endpoint.update(zip(("default_heap_bytes", "heap_committed", "heap_reserved",
                                         "private_committed", "read_write", "mapped", "write_combined"),
                                        map(int, fields)))
                # Six-field reports predate the write-combined counter.
                used, committed, reserved, private, writable, _, *extra = map(int, fields)
                if extra and writable + extra[0] > private:
                    raise ValueError(f"Private page subsets exceed committed memory at {phase}")
                if not 0 < used <= committed <= reserved or not 0 < writable <= private:
                    raise ValueError(f"Inconsistent heap counters at {phase}")
            return allocated - freed, current

    for cycle in range(1, cycles + 1):
        if take("Cycle ") != str(cycle):
            raise ValueError(f"Expected scene cycle {cycle}")
        endpoint = {}
        if cycle == 1:
            initial_balance = counters("before")
        elif not reuse_context and counters("before") != initial_balance:
            raise ValueError(f"Libft allocation balance changed before cycle {cycle}")
        renderer = take("Renderer ")
        if not renderer or (required and required.casefold() not in renderer.casefold()):
            raise ValueError(f"Unexpected renderer {renderer!r} in cycle {cycle}")
        initialized = counters("initialized")
        if cycle == 1:
            context_balance = initialized
        elif reuse_context and initialized != context_balance:
            raise ValueError(f"Libft allocation balance changed between scenes before cycle {cycle}")
        if not context_only:
            if memory:
                for _ in range(frames // 100000):
                    counters("rendering")
            workload = "setup iterations" if setup_only else "depth and shadow frames"
            if no_readback:
                workload = "frames without readback"
            timing = take(f"{frames} {workload} in ")
            if not timing.endswith(" ms"):
                raise ValueError(f"Missing scene time unit in cycle {cycle}")
            elapsed = float(timing[:-3])
            if not math.isfinite(elapsed) or elapsed < 0:
                raise ValueError(f"Invalid scene time in cycle {cycle}")
            counters("prepared" if setup_only else "drawn")
            for _ in range((idle_seconds + 9) // 10):
                counters("idle")
            if counters("released", endpoint) != initialized:
                raise ValueError(f"Libft allocation balance changed at scene release in cycle {cycle}")
        if reuse_context:
            for _ in range((settle_seconds + 9) // 10):
                if counters("retained", endpoint) != context_balance:
                    raise ValueError(f"Libft allocation balance changed with retained context in cycle {cycle}")
            if cycle == cycles and counters("destroyed") != initial_balance:
                raise ValueError("Libft allocation balance changed after final context destruction")
        else:
            if counters("destroyed", endpoint) != initial_balance:
                raise ValueError(f"Libft allocation balance changed after cycle {cycle}")
            for _ in range((settle_seconds + 9) // 10):
                if counters("settled", endpoint) != initial_balance:
                    raise ValueError(f"Libft allocation balance changed while settling cycle {cycle}")
        if memory:
            endpoints.append(endpoint)
    if position != len(lines):
        raise ValueError("Unexpected extra scene output")
    return endpoints


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--archive", type=Path, default=ROOT / "Test/build/Full_Libft_test.a")
    parser.add_argument("--discrete", action="store_true", help="Request a Windows high-performance GPU")
    parser.add_argument("--require-renderer", help="Require a substring of the reported renderer")
    parser.add_argument("--trace", type=Path, help="Record a Windows 10,000-frame hardware trace to a new CSV")
    parser.add_argument("--scene", action="store_true", help="Check deferred lighting and shadow maps")
    parser.add_argument("--frames", type=int, help="Override the 2048-frame scene run")
    parser.add_argument("--resource-interval", type=int,
                        help="Resize the scene and re-upload its mesh every N frames (default 64)")
    parser.add_argument("--scene-cycles", type=int,
                        help="Repeat the scene with fresh contexts by default and report Windows counters")
    parser.add_argument("--reuse-context", action="store_true",
                        help="On Windows, keep one context across scene cycles and settle before destruction")
    parser.add_argument("--idle-seconds", type=int,
                        help="On Windows, hold the finished scene before release in each cycle")
    parser.add_argument("--settle-seconds", type=int,
                        help="On Windows, wait after each cycle before starting another")
    parser.add_argument("--memory-summary", action="store_true",
                        help="Summarize the last post-teardown sample of each Windows scene cycle")
    parser.add_argument("--heap-summary", action="store_true",
                        help="Sample Windows default heap and committed virtual memory by type")
    controls = parser.add_mutually_exclusive_group()
    controls.add_argument("--context-only", action="store_true",
                          help="Create and destroy Windows scene contexts without drawing")
    controls.add_argument("--setup-only", action="store_true",
                          help="Keep scene resource updates and deletion checks but skip drawing and readback")
    controls.add_argument("--no-readback", action="store_true",
                          help="Run scene draws without reading or validating pixel values")
    args = parser.parse_args()
    if (args.setup_only or args.no_readback) and not args.scene:
        parser.error("Scene controls require --scene")
    if args.context_only and (os.name != "nt" or args.scene_cycles is None or args.frames is not None
                              or args.resource_interval is not None or args.idle_seconds is not None):
        parser.error("--context-only requires Windows and --scene-cycles without frame, resource or idle options")
    if args.reuse_context and (os.name != "nt" or args.context_only or (args.scene_cycles or 0) < 2):
        parser.error("--reuse-context requires Windows and at least two cycles with scene resources")
    if args.memory_summary and (os.name != "nt" or args.scene_cycles is None):
        parser.error("--memory-summary requires Windows and --scene-cycles")
    if args.heap_summary and (os.name != "nt" or args.scene_cycles is None):
        parser.error("--heap-summary requires Windows and --scene-cycles")
    wait_seconds = (args.idle_seconds or 0) + (args.settle_seconds or 0)
    if args.idle_seconds is not None or args.settle_seconds is not None:
        if (os.name != "nt" or args.scene_cycles is None
                or any(n is not None and n < 1 for n in (args.idle_seconds, args.settle_seconds))
                or wait_seconds * args.scene_cycles > 300):
            parser.error("Waits require Windows, --scene-cycles, positive durations and at most 300 total seconds")
    if args.scene_cycles is not None and (not args.scene or not 1 <= args.scene_cycles <= 1000
                                         or args.scene_cycles * (args.frames or 2048) > 3000000):
        parser.error("--scene-cycles requires --scene, 1 to 1000 cycles and at most 3000000 total frames")
    if args.scene and args.trace:
        parser.error("--trace measures canvas presentation only")
    if args.frames is not None and (not args.scene or not 8 <= args.frames <= 3000000):
        parser.error("--frames requires --scene and 8 to 3000000 frames")
    if args.resource_interval is not None and (not args.scene or not 1 <= args.resource_interval <= 3000000):
        parser.error("--resource-interval requires --scene and 1 to 3000000 frames")
    if args.trace and (os.name != "nt" or args.trace.exists() or not args.trace.parent.is_dir()):
        parser.error("--trace requires Windows and a new file in an existing directory")
    if sys.platform not in ("win32", "linux"):
        parser.error("The hidden probe requires WGL or GLX")
    if args.discrete and os.name != "nt":
        parser.error("--discrete requires Windows")
    archive = args.archive.resolve(strict=True)
    flags = ["-std=c++17", "-O2", "-Wall", "-Wextra", "-Werror",
             "-DLIBFT_TEST_BUILD", "-DLIBFT_INTERNAL_HEADERS"]
    if args.scene_cycles is not None:
        flags.append(f"-DFT_SCENE_CYCLES={args.scene_cycles}")
    if args.frames is not None:
        flags.append(f"-DFT_SCENE_FRAMES={args.frames}")
    if args.resource_interval is not None:
        flags.append(f"-DFT_SCENE_RESOURCE_INTERVAL={args.resource_interval}")
    libraries = ["-pthread", "-lz", "-Wl,--allow-multiple-definition"]
    if os.name == "nt":
        libraries.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
        if args.scene_cycles is not None:
            flags.append("-DFT_SCENE_MEMORY")
            if args.reuse_context:
                flags.append("-DFT_SCENE_REUSE_CONTEXT")
            if args.context_only:
                flags.append("-DFT_SCENE_CONTEXT_ONLY")
            if args.heap_summary:
                flags.append("-DFT_SCENE_HEAP")
            if args.idle_seconds is not None:
                flags.append(f"-DFT_SCENE_IDLE_SECONDS={args.idle_seconds}")
            if args.settle_seconds:
                flags.append(f"-DFT_SCENE_SETTLE_SECONDS={args.settle_seconds}")
            libraries.append("-lpsapi")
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
        source = "test_gpgr_scene.cpp" if args.scene else "test_gpgr_canvas.cpp"
        subprocess.run(["g++", *flags, "Test/Reference/" + source, archive,
                        *libraries, "-o", target], cwd=ROOT, check=True)
        timeout = 600 if args.trace or args.frames or args.scene_cycles else 180
        if wait_seconds:
            timeout += wait_seconds * args.scene_cycles
        command = [target, "--setup-only"] if args.setup_only else [target]
        if args.no_readback:
            command.append("--no-readback")
        result = subprocess.run(command, cwd=temp, capture_output=True, text=True, timeout=timeout)
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        if result.returncode:
            return result.returncode
        if args.scene:
            try:
                endpoints = verify_scene(
                    result.stdout, args.scene_cycles or 1, args.frames or 2048,
                    args.require_renderer, os.name == "nt" and args.scene_cycles is not None,
                    args.idle_seconds or 0, args.heap_summary, args.context_only,
                    args.setup_only, args.no_readback, args.settle_seconds or 0, args.reuse_context)
                if args.memory_summary:
                    print(memory_summary(endpoints), file=sys.stderr)
            except ValueError as error:
                parser.error(str(error))
        else:
            renderer = result.stdout.partition(", renderer ")[2].partition(", OpenGL ")[0]
            if not renderer or (args.require_renderer and args.require_renderer.casefold() not in renderer.casefold()):
                parser.error(f"Unexpected renderer {renderer!r}")
        if args.trace:
            save_trace(Path(temp) / "trace.csv", args.trace)
    return 0


if __name__ == "__main__":
    sys.exit(main())
