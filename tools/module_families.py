#!/usr/bin/env python3
"""Read the Make family map and verify sources and generated family indexes."""

import argparse
import os
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MODULES = ROOT / "Modules"
MAP = ROOT / "mk/module_families.mk"


def load_map():
    definitions = dict(re.findall(r"^(LIBFT_\w+) := (.+)$", MAP.read_text(), re.M))
    families = {name: definitions["LIBFT_FAMILY_" + name].split()
                for name in definitions["LIBFT_FAMILIES"].split()}
    paths = {name: Path(name) for name in definitions["LIBFT_DOMAIN_ROOTS"].split()}
    for family, members in families.items():
        for name in members:
            if name in paths:
                raise ValueError(f"{name} has multiple homes in {MAP}")
            paths[name] = Path(family) / name
    return families, paths


FAMILIES, PATHS = load_map()


def module_name(path):
    """Recognise canonical paths and legacy forwarding headers by stable ID."""
    try:
        parts = path.relative_to(MODULES).parts
    except ValueError:
        return None
    if len(parts) < 2:
        return None
    if parts[0] in FAMILIES:
        if len(parts) >= 3 and parts[1] in FAMILIES[parts[0]]:
            return parts[1]
        return None
    return parts[0] if parts[0] in PATHS else None


def canonical(path):
    name = module_name(path)
    if name and path.parent == MODULES / name:
        return MODULES / PATHS[name] / path.name
    return path


def family_index(family, members):
    lines = [f"# {family}", "", f"Build the family with `make {family}` from the Libft root.",
             "Select one module to build only its archive.", "",
             "| Module | Build command |", "| --- | --- |"]
    for name in members:
        lines.append(f"| [{name}]({name}/README.md) | `make {family}/{name}` |")
    return "\n".join(lines) + "\n"


def test_files(selector):
    """Follow local fixtures up to the first module boundary in either layout."""
    members = FAMILIES.get(selector, [selector])
    include = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
    dependencies = {}

    def matches(source):
        pending = [source]
        seen = set()
        while pending:
            path = pending.pop()
            if path in seen:
                continue
            seen.add(path)
            if path not in dependencies:
                names = include.findall(path.read_text(encoding="utf-8"))
                dependencies[path] = [Path(os.path.normpath(path.parent / name)) for name in names]
            for header in dependencies[path]:
                if module_name(header) in members:
                    return True
                if ROOT / "Test" in header.parents and header.is_file():
                    pending.append(header)
        return False

    for folder in ("Test", "API"):
        for path in sorted((ROOT / "Test" / folder).glob("*.cpp")):
            if matches(path):
                yield path.relative_to(ROOT).as_posix()


def verify(write_indexes=False):
    errors = []
    overview = MODULES / "README.md"
    text = overview.read_text(encoding="utf-8")
    rows = [f"| [{family}]({family}/README.md) | {', '.join(members)} |"
            for family, members in FAMILIES.items()]
    start = text.index("| Family | Modules |")
    end = text.index("\n\n", start)
    table = "\n".join(["| Family | Modules |", "| --- | --- |", *rows])
    if write_indexes:
        overview.write_text(text[:start] + table + text[end:], encoding="utf-8")
    elif text[start:end] != table:
        errors.append(f"Regenerate {overview} with --write-indexes")
    for entry in (ROOT / "full_libft_manifest.txt").read_text().splitlines():
        if entry.strip() and not entry.startswith("#"):
            header = ROOT / entry.strip()
            if not header.is_file() or canonical(header) != header:
                errors.append(f"Missing or noncanonical umbrella header {entry}")
    manifests = {p.stem for p in (ROOT / "mk/modules").glob("*.mk")}
    if manifests != set(PATHS):
        errors.append(f"Unmatched manifests or modules: {sorted(manifests ^ set(PATHS))}")
    for family, members in FAMILIES.items():
        index = MODULES / family / "README.md"
        expected = family_index(family, members)
        if write_indexes:
            index.write_text(expected, encoding="utf-8")
        if not index.is_file() or index.read_text(encoding="utf-8") != expected:
            errors.append(f"Regenerate {index} with --write-indexes")
    for name, relative in PATHS.items():
        directory = MODULES / relative
        if not (directory / "README.md").is_file():
            errors.append(f"Missing documentation in {directory}")
        if len(relative.parts) == 1:
            continue
        if not (directory / "Makefile").is_file():
            errors.append(f"Missing standalone Makefile in {directory}")
        manifest = (ROOT / "mk/modules" / (name + ".mk")).read_text()
        sources = set(re.findall(r"\b[\w.-]+\.(?:cpp|mm|c)\b", manifest))
        actual = {p.name for p in directory.iterdir() if p.suffix in {".cpp", ".mm", ".c"}}
        if sources != actual:
            errors.append(f"{name} source list mismatch: {sorted(sources ^ actual)}")
        for header in (MODULES / name).glob("*"):
            if header.suffix in {".hpp", ".tpp"}:
                expected = f'#include "../{relative.as_posix()}/{header.name}"'
                if not canonical(header).is_file() or header.read_text().strip() != expected:
                    errors.append(f"Broken forwarding header {header}")
    for path in MODULES.rglob("*"):
        if path.suffix in {".cpp", ".mm", ".c", ".hpp", ".tpp"}:
            if not module_name(path) or (path.suffix in {".cpp", ".mm", ".c"} and canonical(path) != path):
                errors.append(f"Unmapped or misplaced source {path}")
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Verified {len(PATHS)} modules across {len(FAMILIES)} families and independent domains.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write-indexes", action="store_true", help="Refresh family README tables.")
    parser.add_argument("--test-files", choices=sorted(set(FAMILIES) | set(PATHS)),
                        help="List test units referencing this family or module through local fixtures.")
    args = parser.parse_args()
    if args.test_files:
        for source in test_files(args.test_files):
            print(source)
    else:
        verify(args.write_indexes)
