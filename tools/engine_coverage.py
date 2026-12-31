"""Measure one engine feature with the project's registered tests and GCC.

Provide a matching, freshly built test archive. Results describe the executed
configuration. They cannot establish that the tests assert correct behavior.
"""

import argparse
import gzip
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]


def select(feature):
    parent, leaf = feature.split("/")
    if not parent.isalnum() or not leaf.isalnum():
        raise ValueError(feature)
    if feature == "GPGR/Canvas":
        return ([Path("Modules/Backends/GPGR/backends_gpgr_canvas.cpp")],
                sorted(Path("Test/Test").glob("test_gpgr_canvas_*.cpp")), ("test_gpgr_canvas_",))
    manifest = (ROOT / "mk/modules" / (parent + ".mk")).read_text()
    fields = dict(re.findall("^" + re.escape(feature) + r"_(\w+)\s*:=\s*(.+)$", manifest, re.M))
    prefixes = tuple(fields["TESTS"].strip().split(","))
    implementations = [Path("Modules") / feature / name for name in fields["SOURCES"].split()]
    tests = []
    seen = {}
    for path in sorted((ROOT / "Test/Test").glob("test_*.cpp")):
        registrations = re.findall(rb"FT_TEST\s*\(\s*(\w+)", path.read_bytes())
        selected = [name.decode() for name in registrations if name.decode().startswith(prefixes)]
        if selected:
            tests.append(path.relative_to(ROOT))
        for name in selected:
            if name in seen:
                raise RuntimeError(f"Duplicate test {name} in {seen[name]} and {path.name}")
            seen[name] = path.name
    if not implementations or not tests:
        raise RuntimeError("Missing tests or implementation for " + feature)
    return implementations, tests, prefixes


def measure(feature, archive, sanitize=False, dependencies=()):
    sources, tests, prefixes = select(feature)
    destination = ROOT / "build/coverage" / feature
    destination.mkdir(parents=True, exist_ok=True)
    flags = ["g++", "-std=c++17", "-O0", "-g", "-I.", "-DLIBFT_INTERNAL_HEADERS",
             "-DLIBFT_TEST_BUILD", "-Wall", "-Wextra", "-Werror"]
    if sanitize:
        flags.extend(["-fsanitize=address,undefined", "-fno-omit-frame-pointer",
                      "-Wconversion", "-Wshadow", "-Wfloat-equal", "-Wuseless-cast"])
    instrumentation = [] if sanitize else ["--coverage"]
    with tempfile.TemporaryDirectory(dir=destination) as folder:
        work = Path(folder)
        main = work / "main.cpp"
        main.write_text('#include "Modules/System/System_utils/test_system_utils_runner.hpp"\n'
                        'int main()\n{\n    return (ft_run_registered_tests());\n}\n')
        objects = []
        for source in sources:
            obj = work / (source.stem + ".o")
            subprocess.run([*flags, *instrumentation, "-c", source, "-o", obj], cwd=ROOT, check=True)
            objects.append(obj)
        libraries = ["-pthread", "-lz"]
        if os.name == "nt":
            libraries.extend(["-lws2_32", "-lgdi32", "-lwinmm", "-ldbghelp", "-lopengl32"])
        else:
            libraries.extend(["-lssl", "-lcrypto", "-ldl", "-lX11", "-lXext", "-lasound"])
            if feature == "GPGR/Canvas":
                libraries.append("-lGL")
        if not sanitize:
            libraries.append("-lgcov")
        program = work / "suite.exe"
        subprocess.run([*flags, "Modules/Memory/CMA/memory_cma_global_overloads.cpp",
                        main, *tests, *objects, *dependencies, archive, "-Wl,--allow-multiple-definition",
                        *libraries, "-o", program], cwd=ROOT, check=True)
        env = dict(os.environ, FT_TEST_HIDE_SUCCESSFUL="1",
                   FT_TEST_TRACE_CURRENT_TEST="1", FT_TEST_PRESERVE_TEST_TRACE="1",
                   FT_TEST_PRESERVE_FAILURE_LOG="1", FT_TEST_NAME_FILTER=",".join(prefixes))
        if sanitize:
            env.update(ASAN_OPTIONS="detect_leaks=1:halt_on_error=1",
                       UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1")
        result = subprocess.run([program], cwd=work, env=env, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, text=True, errors="replace")
        print(result.stdout, flush=True)
        if result.returncode:
            for name in ("test_current.log", "test_failures.log"):
                log = work / "tmp/build_logs" / name
                if log.exists():
                    print(log.read_text(errors="replace")[-4096:], flush=True)
        result.check_returncode()
        summary_match = re.search(r"^([1-9]\d*)/([1-9]\d*) tests passed", result.stdout, re.M)
        if not summary_match or summary_match[1] != summary_match[2]:
            raise RuntimeError("Missing or incomplete test results for " + feature)
        if sanitize:
            return
        report = {"feature": feature, "tests": summary_match[0], "files": {}}
        for source, obj in zip(sources, objects):
            subprocess.run(["gcov", "-j", "-b", "-c", obj], cwd=work, check=True,
                           stdout=subprocess.DEVNULL)
            with gzip.open(work / (source.stem + ".gcov.json.gz")) as stream:
                data = json.load(stream)
            entry = next(item for item in data["files"] if Path(item["file"]).name == source.name)
            lines = entry["lines"]
            missing = sorted({line["line_number"] for line in lines if not line["count"]})
            branches = [(line["line_number"], branch) for line in lines
                        for branch in line["branches"] if not branch["throw"]]
            missed = [number for number, branch in branches if not branch["count"]]
            summary = {"lines": len(lines), "unexecuted": missing,
                       "branches": len(branches), "untaken": missed}
            print(source, summary)
            report["files"][str(source)] = summary
        (destination / "report.json").write_text(json.dumps(report, indent=2) + "\n")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("feature")
    parser.add_argument("--archive", required=True, type=Path)
    parser.add_argument("--sanitize", action="store_true",
                        help="Run with ASan and UBSan instead of generating gcov data")
    parser.add_argument("--dependency", action="append", type=Path, default=[],
                        help="Compile a new dependency absent from the last full test archive")
    arguments = parser.parse_args()
    measure(arguments.feature, arguments.archive.resolve(strict=True), arguments.sanitize,
            arguments.dependency)
