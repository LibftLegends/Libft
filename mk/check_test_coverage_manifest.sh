#!/bin/sh

set -eu

manifest_path="${1:-Docs/test_coverage/test_failure_controller.tsv}"
test_executable="${2:-}"
case "${OS:-}" in
    Windows_NT) python_command=python ;;
    *) python_command=python3 ;;
esac
if [ -n "$test_executable" ]; then
    set -- --executable "$test_executable" "$manifest_path"
else
    set -- "$manifest_path"
fi
exec "${LIBFT_COVERAGE_PYTHON:-$python_command}" mk/check_test_coverage_manifest.py "$@"
