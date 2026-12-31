#!/usr/bin/env python3
"""Generate module and test scaffolds that follow Libft conventions."""
import argparse
import os
import re
import sys
from pathlib import Path

if __package__:
    from .module_families import FEATURES, MODULES, PATHS
else:
    from module_families import FEATURES, MODULES, PATHS

MODULE_HELP = "Create paired header/source files for a new module class."
TEST_HELP = "Create a regression test skeleton that uses the FT_TEST harness."


def compute_include_guard(header_name: str) -> str:
    guard = header_name.upper()
    guard = guard.replace("/", "_")
    guard = guard.replace("-", "_")
    guard = guard.replace(".", "_")
    if not guard.endswith("_HPP"):
        guard = guard + "_HPP"
    return guard


def ensure_parent(path: Path) -> None:
    parent = path.parent
    if not parent.exists():
        parent.mkdir(parents=True, exist_ok=True)
    return None


def write_file(path: Path, content: str, force: bool) -> bool:
    if path.exists() and not force:
        return False
    ensure_parent(path)
    path.write_text(content)
    return True


def build_module_header(name: str) -> str:
    guard = compute_include_guard(name + ".hpp")
    return (
        "#ifndef "
        + guard
        + "\n# define "
        + guard
        + "\n\n#include \"../Errno/errno.hpp\"\n\nclass "
        + name
        + "\n{\n    private:\n        mutable int _error_code;\n\n        void set_error(int error_code) const;\n\n    public:\n        "
        + name
        + "();\n        ~"
        + name
        + "();\n\n        int get_error() const;\n        const char *get_error_str() const;\n};\n\n#endif\n"
    )


def build_module_source(name: str) -> str:
    return (
        "#include \""
        + name
        + ".hpp\"\n#include \"../Errno/errno.hpp\"\n\n"
        + name
        + "::"
        + name
        + "()\n    : _error_code(FT_ERR_SUCCESS)\n{\n    this->set_error(FT_ERR_SUCCESS);\n    return ;\n}\n\n"
        + name
        + "::~"
        + name
        + "()\n{\n    return ;\n}\n\nint "
        + name
        + "::get_error() const\n{\n    return (this->_error_code);\n}\n\nconst char *"
        + name
        + "::get_error_str() const\n{\n    return (ft_strerror(this->_error_code));\n}\n\nvoid "
        + name
        + "::set_error(int error_code) const\n{\n    this->_error_code = error_code;\n    ft_errno = error_code;\n    return ;\n}\n"
    )


def build_test_source(name: str) -> str:
    return (
        "#include \"../../Modules/System/System_utils/test_system_utils_runner.hpp\"\n#include \"../../Modules/Core/Errno/errno.hpp\"\n\nFT_TEST("
        + name
        + ")\n{\n    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ERR_SUCCESS);\n    return (1);\n}\n"
    )


def handle_module(args: argparse.Namespace) -> int:
    header_name = args.name + ".hpp"
    source_name = args.name + ".cpp"
    directory = Path(args.directory)
    relative = directory.resolve().relative_to(MODULES) if MODULES in directory.resolve().parents else None
    if relative is not None and relative not in PATHS.values() and relative.as_posix() not in FEATURES:
        sys.stderr.write("Choose a canonical module directory listed in mk/module_families.mk.\n")
        return 1
    if relative is not None and len(relative.parts) == 2:
        prefix = "_".join(relative.parts).lower() + "_"
        if relative.as_posix() in FEATURES:
            prefix = "_".join(re.sub(r"(?<=[a-z])(?=[A-Z])", "_", part).lower()
                              for part in relative.parts) + "_"
        source_name = prefix + source_name.removeprefix(prefix)
    header_path = directory / header_name
    source_path = directory / source_name
    header = build_module_header(args.name)
    source = build_module_source(args.name)
    if relative is not None:
        error_path = Path(os.path.relpath(MODULES / PATHS["Errno"] / "errno.hpp", directory)).as_posix()
        header = header.replace("../Errno/errno.hpp", error_path)
        source = source.replace("../Errno/errno.hpp", error_path)
    header_written = write_file(header_path, header, args.force)
    source_written = write_file(source_path, source, args.force)
    if not header_written or not source_written:
        sys.stderr.write("Skipped existing files. Use --force to overwrite.\n")
        return 1
    return 0


def handle_test(args: argparse.Namespace) -> int:
    directory = Path(args.directory)
    test_path = directory / ("test_" + args.name + ".cpp")
    written = write_file(test_path, build_test_source(args.test_name), args.force)
    if not written:
        sys.stderr.write("Skipped existing files. Use --force to overwrite.\n")
        return 1
    return 0


def handle_feature(args: argparse.Namespace) -> int:
    feature = args.selector
    parent, _, name = feature.partition("/")
    if (parent not in {key.split("/")[0] for key in FEATURES}
            or not re.fullmatch(r"[A-Z][a-zA-Z0-9]*", name)
            or re.fullmatch(r"CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9]", name.upper())):
        sys.stderr.write("Choose an existing feature parent and a portable PascalCase name.\n")
        return 1
    slug = re.sub(r"(?<=[a-z])(?=[A-Z])", "_", name).lower()
    prefix = parent.lower() + "_" + slug
    guard = "FT_" + prefix.upper() + "_HPP"
    function = prefix + "_validate"
    directory = MODULES / feature
    tests = MODULES.parent / "Test/Test"
    test = tests / ("test_" + prefix + "_validation.cpp")
    if (directory.parent.resolve() != directory.parent or tests.resolve() != tests
            or any(item.name.casefold() == name.casefold() for item in directory.parent.iterdir())
            or test.exists() or test.is_symlink()):
        sys.stderr.write("Choose a new feature with unused local paths.\n")
        return 1
    header = f"""#ifndef {guard}
# define {guard}

#include "../../Core/Errno/errno.hpp"

int32_t {function}(uint32_t count) noexcept;

#endif
"""
    source = f"""#include "{prefix}.hpp"

int32_t {function}(uint32_t count) noexcept
{{
    if (count == 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    return (FT_ERR_SUCCESS);
}}
"""
    checks = f"""#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/{feature}/{prefix}.hpp"

FT_TEST(test_{prefix}_accepts_one)
{{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, {function}(1U));
    return (1);
}}

FT_TEST(test_{prefix}_rejects_zero_then_recovers)
{{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, {function}(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, {function}(UINT32_MAX));
    return (1);
}}
"""
    guide = f"""# {feature}

Replace this sample validation contract and its tests with the feature's own
behaviour before registering it. Include a runnable example.

## Contract

`{function}(1U)` returns `FT_ERR_SUCCESS`. Zero returns
`FT_ERR_INVALID_ARGUMENT`. The call uses only values, owns no resources,
and can run concurrently. It depends on Core/Errno.

## Verification

Run `make test-{parent}-{name}` after registering the feature.
Cover valid inputs, boundaries, error propagation, output preservation and
retry. For owners, also exercise fresh, live, failed, moved and destroyed
states, repeated teardown and reinitialization.
"""
    created = []
    try:
        directory.mkdir()
        for path, content in ((directory / (prefix + ".hpp"), header),
                              (directory / (prefix + ".cpp"), source),
                              (directory / "README.md", guide), (test, checks)):
            with path.open("x", encoding="utf-8", newline="\n") as stream:
                created.append(path)
                stream.write(content)
    except OSError as error:
        for path in reversed(created):
            path.unlink()
        if created:
            directory.rmdir()
        sys.stderr.write(f"Failed to create {feature} files: {error}\n")
        return 1
    print(f"Review these additions for mk/modules/{parent}.mk before source expansion:")
    print(f"{parent}_FEATURES += {feature}")
    print(f"{feature}_TESTS := test_{prefix}_")
    print(f"{feature}_SOURCES := {prefix}.cpp")
    print(f"{feature}_HEADERS := {prefix}.hpp")
    return 0


def parse_arguments() -> argparse.Namespace:
    parser = argparse.ArgumentParser(description="Generate Libft scaffolds.")
    subparsers = parser.add_subparsers(dest="command")

    feature_parser = subparsers.add_parser("feature", help="Create a nested feature and focused tests.")
    feature_parser.add_argument("selector", help="Existing parent and new feature, e.g. Engine/ClockDemo.")

    module_parser = subparsers.add_parser("module", help=MODULE_HELP)
    module_parser.add_argument("name", help="Snake_case class name for the scaffold.")
    module_parser.add_argument("--directory", default=".", help="Destination directory.")
    module_parser.add_argument("--force", action="store_true", help="Overwrite existing files.")

    test_parser = subparsers.add_parser("test", help=TEST_HELP)
    test_parser.add_argument("name", help="Short identifier appended to the test file name.")
    test_parser.add_argument("--test-name", default="test_placeholder_case", help="FT_TEST identifier.")
    test_parser.add_argument("--directory", default="Test/Test", help="Destination directory.")
    test_parser.add_argument("--force", action="store_true", help="Overwrite existing files.")

    return parser.parse_args()


def main() -> int:
    args = parse_arguments()
    if args.command == "feature":
        return handle_feature(args)
    if args.command == "module":
        return handle_module(args)
    if args.command == "test":
        return handle_test(args)
    sys.stderr.write("No command specified. Use --help for usage information.\n")
    return 1


if __name__ == "__main__":
    sys.exit(main())
