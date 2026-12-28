#!/usr/bin/env python3
"""Read the Make family map and verify sources and generated family indexes."""

import argparse
from functools import lru_cache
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


def load_features():
    result = {}
    for domain, path in PATHS.items():
        if len(path.parts) != 1:
            continue
        manifest = (ROOT / "mk/modules" / (domain + ".mk")).read_text()
        units = re.search(rf"^{domain}_FEATURES := (.+)$", manifest, re.M)
        if not units:
            continue
        for unit in units[1].split():
            if unit in result or not re.fullmatch(rf"{domain}/\w+", unit):
                raise ValueError(f"Invalid or duplicate feature {unit}")
            result[unit] = dict(re.findall(rf"^{unit}_(\w+) := (.+)$", manifest, re.M))
    return result


FEATURES = load_features()
DOMAINS = {name for name, relative in PATHS.items() if len(relative.parts) == 1}


@lru_cache(maxsize=None)
def domain_redirect(path):
    if path.suffix == ".hpp" and path.is_file():
        match = re.fullmatch(r'#include "([^"]+)"', path.read_text().strip())
        if match:
            return Path(os.path.normpath(path.parent / match[1]))
    return path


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
    if len(parts) == 2 and parts[0] in DOMAINS:
        target = domain_redirect(path)
        if target != path and MODULES in target.parents:
            return target.relative_to(MODULES).parts[0]
    return parts[0] if parts[0] in PATHS else None


def canonical(path):
    if path.parent.parent == MODULES and path.parent.name in DOMAINS:
        return domain_redirect(path)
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
                if selector in FEATURES and canonical(header).parent == MODULES / selector:
                    return True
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
    entries = (ROOT / "full_libft_manifest.txt").read_text().splitlines()
    headers = [entry.strip() for entry in entries if entry.strip() and not entry.startswith("#")]
    if headers != sorted(set(headers)):
        errors.append("Keep full_libft_manifest.txt sorted and free of duplicates")
    for entry in headers:
        header = ROOT / entry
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
    for unit, fields in FEATURES.items():
        folder = MODULES / unit
        expected = set(fields["SOURCES"].split() + fields["HEADERS"].split())
        actual = {p.name for p in folder.glob("*") if p.suffix in {".hpp", ".cpp"}}
        if expected != actual:
            errors.append(f"{unit} manifest mismatch: {sorted(expected ^ actual)}")
        if not fields.get("TESTS") or not (folder / "README.md").is_file():
            errors.append(f"Missing test selector or README for {unit}")
        for dependency in fields.get("DEPENDS", "").split():
            if dependency not in FEATURES:
                errors.append(f"Unknown dependency {dependency} in {unit}")
    for path in MODULES.rglob("*"):
        if path.suffix in {".cpp", ".mm", ".c", ".hpp", ".tpp"}:
            if path.parent.parent == MODULES and path.parent.name in DOMAINS:
                target = canonical(path)
                if (not target.is_file() or MODULES not in target.parents
                        or target.parent.relative_to(MODULES).as_posix() not in FEATURES):
                    errors.append(f"Broken domain forwarding header {path}")
            elif path.relative_to(MODULES).parts[0] in DOMAINS:
                if path.parent.relative_to(MODULES).as_posix() not in FEATURES:
                    errors.append(f"Unregistered feature for {path}")
            if not module_name(path) or (path.suffix in {".cpp", ".mm", ".c"} and canonical(path) != path):
                errors.append(f"Unmapped or misplaced source {path}")
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Verified {len(PATHS)} modules across {len(FAMILIES)} families and {len(FEATURES)} domain features.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--write-indexes", action="store_true", help="Refresh family README tables.")
    parser.add_argument("--test-files", choices=sorted(set(FAMILIES) | set(PATHS) | set(FEATURES)),
                        help="List test units referencing this family or module through local fixtures.")
    args = parser.parse_args()
    if args.test_files:
        for source in test_files(args.test_files):
            print(source)
    else:
        verify(args.write_indexes)
