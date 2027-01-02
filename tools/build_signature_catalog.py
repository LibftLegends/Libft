#!/usr/bin/env python3
"""Generate a document summarizing function, constructor, destructor, and operator signatures."""

from __future__ import annotations

import argparse
import json
import re
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path
from typing import DefaultDict, Dict, Iterable, Mapping, Sequence, Set, Tuple

if __package__:
    from .module_families import canonical
else:
    from module_families import canonical


SOURCE_EXTENSIONS: Set[str] = {
    ".c",
    ".cc",
    ".cpp",
    ".cxx",
    ".hh",
    ".hpp",
    ".h",
    ".ipp",
}

EXCLUDED_DIRS: Set[str] = {"Docs", "tools", "build", ".git"}

CONTROL_KEYWORDS: Set[str] = {
    "if",
    "for",
    "while",
    "switch",
    "catch",
    "return",
    "else",
    "sizeof",
    "throw",
    "do",
    "static_assert",
    "using",
    "typedef",
    "namespace",
}


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL)
    text = re.sub(r"//.*", "", text)
    return text


def collapse_whitespace(fragment: str) -> str:
    return re.sub(r"\s+", " ", fragment.strip())


def collect_source_files(root: Path) -> Sequence[Path]:
    files: list[Path] = []
    for path in root.rglob("*"):
        if not path.is_file():
            continue
        if path.suffix.lower() not in SOURCE_EXTENSIONS:
            continue
        if EXCLUDED_DIRS & set(path.relative_to(root).parts) or canonical(path) != path:
            continue
        files.append(path)
    return sorted(files)


def is_control_structure(snippet: str) -> bool:
    trimmed = snippet.strip()
    first_word_match = re.match(r"([A-Za-z_]\w*)", trimmed)
    if not first_word_match:
        return False
    return first_word_match.group(1) in CONTROL_KEYWORDS


def find_class_bodies(text: str) -> Iterable[Tuple[str, str]]:
    pattern = re.compile(
        r"\b(class|struct)\s+([A-Za-z_]\w*)(?:\s*<[^>]*>)?(?:\s*[^;{]+)?\{",
        flags=re.DOTALL,
    )
    index = 0
    while True:
        match = pattern.search(text, index)
        if not match:
            break
        class_name = match.group(2)
        body_start = match.end() - 1
        brace_depth = 1
        cursor = body_start + 1
        while cursor < len(text) and brace_depth > 0:
            character = text[cursor]
            if character == "{":
                brace_depth += 1
            elif character == "}":
                brace_depth -= 1
            cursor += 1
        body = text[body_start:cursor]
        yield class_name, body
        index = cursor


def collect_inline_constructors(
    class_name: str, body: str
) -> Tuple[Set[str], Set[str]]:
    constructors: Set[str] = set()
    destructors: Set[str] = set()
    pattern = re.compile(
        rf"\b(~?{re.escape(class_name)})\s*\([^;{{}}]*\)[^;{{}}]*[;{{}}]",
        flags=re.DOTALL,
    )
    for match in pattern.finditer(body):
        snippet = collapse_whitespace(match.group())
        if snippet.startswith(f"{class_name}") and "~" not in snippet.split("(", 1)[0]:
            constructors.add(snippet)
        if snippet.startswith(f"~{class_name}"):
            destructors.add(snippet)
    return constructors, destructors


def iter_top_level_candidates(text: str) -> Iterable[str]:
    depth = 0
    buffer: list[str] = []
    class_scope_depths: list[int] = []
    function_scope_depths: list[int] = []
    class_header_pattern = re.compile(r"(?:template\s*<[^>]+>\s*)?(class|struct|union)\b")
    namespace_pattern = re.compile(r"(?:template\s*<[^>]+>\s*)?namespace\b")

    def is_function_definition(candidate: str) -> bool:
        stripped = candidate.lstrip()
        if "(" not in stripped:
            return False
        if is_control_structure(stripped):
            return False
        if stripped.startswith(("class ", "struct ", "union ", "namespace ")):
            return False
        return True

    for character in text:
        buffer.append(character)
        if character == "{":
            candidate = "".join(buffer[:-1]).strip()
            if candidate and depth <= 1 and not (class_scope_depths and depth >= class_scope_depths[-1]):
                yield collapse_whitespace(candidate)
            if class_header_pattern.match(candidate):
                class_scope_depths.append(depth + 1)
            elif namespace_pattern.match(candidate):
                class_scope_depths.append(depth + 1)
            elif is_function_definition(candidate):
                function_scope_depths.append(depth + 1)
            depth += 1
            buffer = []
        elif character == ";":
            if (
                depth <= 1
                and not (class_scope_depths and depth >= class_scope_depths[-1])
                and not (function_scope_depths and depth >= function_scope_depths[-1])
            ):
                candidate = "".join(buffer).strip()
                if candidate:
                    yield collapse_whitespace(candidate)
            buffer = []
        elif character == "}":
            depth -= 1
            while class_scope_depths and depth < class_scope_depths[-1]:
                class_scope_depths.pop()
            while function_scope_depths and depth < function_scope_depths[-1]:
                function_scope_depths.pop()
            buffer = []


def scan_file(path: Path) -> Mapping[str, Set[str]]:
    text = strip_comments(path.read_text(encoding="utf-8"))
    signatures: DefaultDict[str, Set[str]] = defaultdict(set)

    for snippet in iter_top_level_candidates(text):
        if "(" not in snippet:
            continue
        if snippet.lstrip().startswith(("class ", "struct ", "union ")):
            continue
        if is_control_structure(snippet):
            continue
        if "static_assert" in snippet or snippet.startswith("#"):
            continue
        prefix = snippet.split("(", 1)[0]
        if "::" not in prefix and "=" in prefix:
            continue
        if "::" not in prefix and ("->" in prefix or "." in prefix):
            continue
        if "::" not in prefix and not re.search(r"\s", prefix):
            continue
        if "operator" in snippet:
            signatures["operators"].add(snippet)
            continue
        qualified_match = re.search(
            r"([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*::\s*(~?[A-Za-z_]\w*)\s*\(", snippet
        )
        if qualified_match:
            class_full = qualified_match.group(1)
            method_name = qualified_match.group(2)
            base_name = class_full.rsplit("::", 1)[-1]
            prefix_before_qualifier = prefix.split("::", 1)[0]
            has_return_type = bool(re.search(r"\s", prefix_before_qualifier))
            if method_name == base_name:
                signatures["constructors"].add(snippet)
                continue
            if method_name == f"~{base_name}":
                signatures["destructors"].add(snippet)
                continue
            if not has_return_type:
                continue
        signatures["functions"].add(snippet)

    for class_name, body in find_class_bodies(text):
        constructors, destructors = collect_inline_constructors(class_name, body)
        signatures["constructors"].update(constructors)
        signatures["destructors"].update(destructors)

    return signatures


def build_document(
    root: Path, scanned: Mapping[Path, Mapping[str, Set[str]]], script_path: Path
) -> str:
    lines = [
        "# Function Signature Catalog",
        "",
        "Generated by `tools/build_signature_catalog.py`.",
        "",
        "The catalog lists the function declarations and definitions that appear in the"
        " C/C++ sources so maintainers can quickly find overloads, constructors, destructors,"
        " and other helpers without reading every file manually.",
        "",
    ]

    sections: Sequence[Tuple[str, str]] = (
        ("Functions", "functions"),
        ("Constructors", "constructors"),
        ("Destructors", "destructors"),
        ("Operator Overloads", "operators"),
    )

    for title, key in sections:
        lines.append(f"## {title}")
        lines.append("")
        entries_exist = False
        for path in sorted(scanned):
            entries = scanned[path].get(key, set())
            if not entries:
                continue
            entries_exist = True
            rel_path = path.relative_to(root)
            lines.append(f"### {rel_path.as_posix()}")
            lines.append("")
            for snippet in sorted(entries):
                lines.append(f"- `{snippet}`")
            lines.append("")
        if not entries_exist:
            lines.append("_None yet recorded._")
            lines.append("")
    lines.append(f"Document regenerated via `{script_path.name}`.")
    return "\n".join(lines)


# These declarations are shared by several separately linkable archives.
VOXEL_API = "Modules/Voxel/Generation/api.hpp"
VOXEL_CONFIG = "Modules/Voxel/Block/config.hpp"
VOXEL_SHARED_HEADERS = {
    "Voxel/Block": [VOXEL_API],
    "Voxel/Chunk": [VOXEL_API, VOXEL_CONFIG, "Modules/Voxel/Generation/generation.hpp"],
    "Voxel/Storage": [VOXEL_API, VOXEL_CONFIG],
}


def voxel_exports(root, name):
    if __package__:
        from .module_families import FEATURES
    else:
        from module_families import FEATURES

    exports = set()
    for filename in FEATURES[name]["SOURCES"].split():
        source = (root / "Modules" / name / filename).read_text(encoding="utf-8")
        exports.update(re.findall(r"^(?:const )?\w+ [*&]?(voxel_\w+)\(", strip_comments(source), re.M))
    return exports


def reviewed_methods(root, name, headers, review):
    if not review:
        return []
    groups = review if isinstance(review, list) else [review]
    owners = [group.get("owner") for group in groups]
    if len(set(owners)) != len(owners):
        raise ValueError(f"Duplicate contract owner for {name}")
    for path in {path for group in groups for path in group["examples"]}:
        if not (root / path).is_file():
            raise ValueError(f"Missing example {path}")
    # Read each header once per feature, even for multi-class APIs.
    sources = {header: strip_comments((root / header).read_text(encoding="utf-8")) for header in headers}
    classes = {header: dict(find_class_bodies(source)) for header, source in sources.items()} if any(owners) else {}
    return [method for group in groups for method in reviewed_group(root, name, sources, classes, group)]


def reviewed_group(root, name, sources, classes, review):
    methods = []
    owner = review.get("owner")
    pattern = re.compile(
        r"^(?:static )?(?:inline )?(?:constexpr )?(?:const )?(?!typedef\b)\w+(?:<[^;{}]+>)? [*&]?(\w+)"
        r"\((?:[^;{}]|\{\})*?\)(?:\s+noexcept)?(?=;|\s*\{)", re.M)
    if owner:
        pattern = re.compile(
            r"^\s*(?:template\s*<[^;{}>]+>\s*)?(?:(?:virtual|static|explicit)\s+)?(?:const\s+)?"
            r"(?:\w+(?:<[^;{}]+>)?\s+[*&]?)?(operator\(\)|~?\w+)\((?:[^;{}]|\{\})*?\)"
            r"(?:\s+const)?(?:\s+noexcept)?(?:\s+override)?(?:\s*=\s*0)?(?=;|\s*\{)", re.M)
    for header, source in sources.items():
        if owner:
            body = classes[header].get(owner)
            if not body:
                continue
            # The final public section excludes the conditional test-only exposure.
            source = body[1:-1].rsplit("public:", 1)[-1]
        # Some headers also guard individual declarations within a public section.
        source = re.sub(r"#\s*ifdef\s+LIBFT_TEST_BUILD\b[^#]*#\s*endif\b", "", source)
        if owner:
            source = re.sub(r"[^;]*= delete;", "", source)
            # Ignore statements inside inline definitions, preserving empty brace defaults.
            while re.search(r"\{[^{}]+\}", source):
                source = re.sub(r"\s*\{[^{}]+\}", ";", source)
        exports = voxel_exports(root, name) if not owner and header == VOXEL_API else None
        for match in pattern.finditer(source):
            symbol = match[1]
            if exports is not None and symbol not in exports:
                continue
            if owner and header == VOXEL_CONFIG:
                storage_method = symbol in ("serialize_json", "save_json_file")
                if storage_method != (name == "Voxel/Storage"):
                    continue
            if symbol not in review["methods"]:
                raise ValueError(f"Missing contract for {name}/{symbol}")
            methods.append(dict(name=symbol, owner=owner, header=header, signature=collapse_whitespace(match[0]) + ";",
                                usage=review["usage"], contract=review["methods"][symbol],
                                examples=review["examples"]))
    if set(review["methods"]) != {item["name"] for item in methods}:
        raise ValueError(f"Stale method contracts for {name}")
    return methods


def engine_records(root):
    if __package__:
        from .module_families import FEATURES
    else:
        from module_families import FEATURES

    reviews = json.loads((root / "tools/engine_contracts.json").read_text(encoding="utf-8"))
    if reviews.keys() - FEATURES.keys():
        raise ValueError("Method contracts reference an unknown feature")
    for name, fields in sorted(FEATURES.items()):
        directory = Path("Modules") / name
        guide = directory / "README.md"
        headers = []
        for header in fields["HEADERS"].split():
            path = directory / header
            if not (root / path).is_file():
                raise ValueError(f"Missing header {path}")
            if "_internal" not in header and "_test" not in header:
                headers.append(path.as_posix())
        for header in fields.get("KIT_HEADERS", "").split():
            if header not in headers:
                headers.append(header)
        headers.extend(VOXEL_SHARED_HEADERS.get(name, []))
        dependencies = fields.get("DEPENDS", "").split()
        if any(dependency not in FEATURES for dependency in dependencies):
            raise ValueError(f"Unknown dependency of {name}")
        example = Path("Test/Reference") / ("test_" + Path(fields["SOURCES"].split()[0]).stem + ".cpp")
        yield dict(name=name, guide=guide.as_posix(), headers=headers,
                   methods=reviewed_methods(root, name, headers, reviews.get(name)),
                   build_target=name, test_target="test-" + name.replace("/", "-"),
                   dependencies=dependencies, prefixes=fields["TESTS"].split(","),
                   reference=example.as_posix() if (root / example).is_file() else None,
                   contract=(root / guide).read_text(encoding="utf-8").strip())


def engine_index(records):
    lines = ["// Generated by tools/build_signature_catalog.py --write-engine"]
    for entry in records:
        values = [entry["name"], entry["guide"], entry["test_target"], " ".join(entry["dependencies"])]
        lines.append("    {" + ", ".join(map(json.dumps, values)) + "},")
    return "\n".join(lines) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Build a document listing function, constructor, destructor, and operator signatures."
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("Docs").resolve() / "function_signature_catalog.md",
        help="Destination document path.",
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--engine", nargs="?", const="", help="Search engine features by name, header or reviewed method")
    mode.add_argument("--check-engine", action="store_true", help="Verify the compiled feature index")
    mode.add_argument("--write-engine", action="store_true", help="Regenerate the compiled feature index")
    parser.add_argument("--json", action="store_true", help="Emit machine-readable engine results")
    args = parser.parse_args()
    if args.json and args.engine is None:
        parser.error("--json requires --engine")

    repo_root = Path(__file__).resolve().parents[1]
    if args.write_engine or args.check_engine:
        path = repo_root / "Modules/Development/Documentation/feature_index.inc"
        expected = engine_index(engine_records(repo_root))
        if args.write_engine:
            path.write_bytes(expected.encode("utf-8"))
        elif not path.is_file() or path.read_text(encoding="utf-8") != expected:
            parser.error("Stale feature index. Run with --write-engine")
        return 0
    if args.engine is not None:
        query = args.engine.casefold()
        def matches_feature(item):
            return query in item["name"].casefold() or any(query in path.casefold() for path in item["headers"])

        def matches_method(method):
            return query in ((method["owner"] or "") + "::" + method["name"]).casefold()

        records = [item for item in engine_records(repo_root)
                   if matches_feature(item) or any(map(matches_method, item["methods"]))]
        if args.json:
            print(json.dumps(records, indent=2))
        else:
            for item in records:
                print(item["name"], item["guide"])
                print("make", item["build_target"])
                print("make", item["test_target"])
                if query:
                    whole_feature = matches_feature(item)
                    if whole_feature:
                        print(item["contract"])
                    for method in item["methods"]:
                        if not whole_feature and not matches_method(method):
                            continue
                        print(method["header"], method["owner"] or "(free function)")
                        print(method["signature"])
                        print(method["usage"])
                        print(method["contract"])
                        print("Examples", *method["examples"])
        return 0 if records else 1
    source_files = collect_source_files(repo_root)
    scanned: Dict[Path, Mapping[str, Set[str]]] = {}

    for source in source_files:
        result = scan_file(source)
        if any(result.values()):
            scanned[source] = result

    doc_text = build_document(repo_root, scanned, Path(__file__))
    args.output.write_text(doc_text, encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
