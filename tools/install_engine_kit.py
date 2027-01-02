"""Copy selected prebuilt Libft features and their public headers to a new directory."""

import argparse
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys

from module_families import FEATURES, PATHS, ROOT


def public_header(name):
    path = Path(name)
    if (not re.fullmatch(r"Modules/(?:[\w-]+/)+[\w-]+\.hpp", name)
            or "_internal" in path.stem.lower() or not (ROOT / path).is_file()
            or (ROOT / path).resolve() != ROOT / path):
        raise ValueError(f"Not a public module header: {name}")
    return path


def consumer_flags(headers):
    # Voxel types are only declared with the region backend enabled.
    if any(path.parts[:2] == ("Modules", "Voxel") for path in headers):
        return ["-DGAME_USE_VOXEL_REGION_BACKEND=1"]
    return []


def dependencies(headers):
    source = "".join(f'#include "{path.as_posix()}"\n' for path in sorted(headers))
    command = os.environ.get("CXX", "g++")
    compiler = [command] if os.path.isfile(command) else shlex.split(command)
    if not compiler or not compiler[0]:
        raise ValueError("Expected a compiler in CXX")
    env = os.environ.copy()
    for name in ("CPATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH"):
        env.pop(name, None)
    result = subprocess.run([*compiler, "-std=c++17", *consumer_flags(headers), "-x", "c++",
                             "-fsyntax-only", "-MMD", "-MF", "-", "-MT", "kit", "-"],
                            input=source, cwd=ROOT, text=True, stdout=subprocess.PIPE,
                            check=True, timeout=180, env=env)
    rule = result.stdout.replace("\\\n", " ").strip()
    if not rule.startswith("kit:"):
        raise ValueError("Expected a GCC-compatible dependency rule")
    paths = set()
    # Clang on Windows emits native separators. Preserve Make escapes for spaces.
    names = re.sub(r"\\(?=[\w.-])", "/", rule[4:])
    for name in shlex.split(names):
        relative = Path(os.path.normpath(ROOT / name)).relative_to(ROOT)
        paths.add(public_header(relative.as_posix()))
    if not headers <= paths:
        raise ValueError("Incomplete compiler dependency list")
    return sorted(paths)


def feature_headers(feature):
    if feature not in FEATURES:
        raise ValueError(f"Unknown feature: {feature}")
    names = FEATURES[feature].get("HEADERS", "").split()
    headers = {public_header(f"Modules/{feature}/{name}") for name in names
               if "_internal" not in name}
    # Interfaces accepted by reference can be forward-declared in the feature header.
    headers.update(public_header(name) for name in FEATURES[feature].get("KIT_HEADERS", "").split())
    if not headers:
        raise ValueError(f"No public headers declared for {feature}")
    return headers


def plan(features, libraries, extra_headers, suffix):
    if not re.fullmatch(r"[a-zA-Z0-9_-]*", suffix):
        raise ValueError("Invalid archive suffix")
    headers = {public_header(name) for name in extra_headers}
    archives = []
    for module in dict.fromkeys(libraries):
        if module not in PATHS or len(PATHS[module].parts) != 2:
            raise ValueError(f"Unknown foundation module: {module}")
        manifest = (ROOT / "mk/modules" / f"{module}.mk").read_text()
        target = re.search(rf"^{module}_TARGET\s*:=\s*(\w+)\.a\s*$", manifest, re.M)
        if not target:
            raise ValueError(f"No static archive declared for {module}")
        archives.append(Path("Modules") / module / f"{target[1]}{suffix}.a")
    for feature in dict.fromkeys(features):
        headers.update(feature_headers(feature))
        archives.append(Path(f"build/features/{feature}{suffix}.a"))
    if not features:
        raise ValueError("Select at least one feature")
    for archive in archives:
        if not (ROOT / archive).is_file():
            raise ValueError(f"Missing {archive}. Build the selected targets first.")
    return dependencies(headers), archives


def install(destination, headers, archives):
    destination.mkdir(parents=True, exist_ok=False)
    try:
        for path in headers + archives:
            target = destination / path
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / path, target)
        manifest = {"compile_flags": consumer_flags(headers),
                    "headers": [p.as_posix() for p in headers],
                    "archives": [p.as_posix() for p in archives]}
        (destination / "kit.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                               encoding="utf-8")
    except BaseException:
        shutil.rmtree(destination)
        raise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("destination", type=Path, help="new kit directory")
    parser.add_argument("features", nargs="+", help="feature targets in link order")
    parser.add_argument("--library", action="append", default=[], help="foundation archive to link first")
    parser.add_argument("--header", action="append", default=[], help="additional Modules/... public header")
    parser.add_argument("--suffix", default="", help="LIBFT_ARCHIVE_SUFFIX used at build time")
    args = parser.parse_args()
    try:
        headers, archives = plan(args.features, args.library, args.header, args.suffix)
        install(args.destination, headers, archives)
    except (ValueError, OSError, subprocess.SubprocessError) as error:
        parser.exit(1, f"Cannot install kit: {error}\n")
    print(f"Installed {len(headers)} headers and {len(archives)} archives in {args.destination}")


if __name__ == "__main__":
    main()
