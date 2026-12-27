# File path follow-up

[Verified File public API cases and current results](file_public_implementation_batch.md) are recorded separately from this audit.

## Scope and evidence

Static audit of the File path join, normalize, relative, parts, and ordinary path predicates against current implementations and the ledgers `file_stdio_path_helpers.md`, `filesystem_canonicalization_ownership.md`, `file_public_api_remaining.md`, `compat_path_followup.md`, and `compat_path_canonicalization.md`. Source reviewed: `Modules/File/file_path_join.cpp`, `file_path_normalize.cpp`, `file_path_relative.cpp`, and `file_path_parts.cpp`; direct File assertions are in `Test/Test/test_file_utils.cpp`, `test_file_path_normalize.cpp`, and `test_file_path_relative.cpp`.

This is source and test-body inventory only. No tests/builds/platform execution were performed. Filesystem-owned wrappers and `cmp_*` compatibility entry points remain owned by their existing ledgers; their coverage is not credited to a distinct File API.

## New atomic cases

Each row is one proposed FT_TEST registration. Cases already listed in the existing ledgers are excluded, including normalize null input, join absolute-right/drive/missing-separator/empty-left, ordinary basename/dirname/extension/stem results, and relative root/component behavior.

| ID | Status | One case / assertion target | Evidence |
|---|---|---|---|
| FPF-01 | ALIAS | `file_path_normalize("")` returns an allocated, initialized empty `ft_string`. | Already accepted as FPH-04 in the [stdio and path inventory](file_stdio_path_helpers.md). |
| FPF-02 | MISSING | `file_path_relative("", "")` returns an allocated initialized path whose value is `"."`. | Both operands normalize successfully to empty strings; `file_relative_append_tail` emits `.` when there are no parent or target components. Relative tests cover equal nonempty paths but not this empty pair. |
| FPF-03 | HOLD | Decide whether `file_path_join(nonempty_left, "")` returns the normalized left path or a trailing-separator path. | Right normalizes to empty, and `file_path_append_normalized_relative` appends a separator based on the left path alone, then appends zero bytes. The current result has a trailing separator, but intended empty-right semantics are unstated. |

## Body correction / disposition

- **FPF-03 is held pending contract clarification.** The current join helper appends a separator to any nonempty left path whose last character is not the selected separator, even when normalized `right` is empty. Therefore `file_path_join("folder", "")` yields `folder/` (native separator on an absolute left). Existing cases cover empty-left and nonempty-right, not this behavior. Settle whether empty-right means normalized-left or directory-with-trailing-separator, then add a test for that decision. Do not write an assertion that silently blesses one interpretation as established behavior.
- `file_path_join` normalizes a null operand as an empty path because it delegates to `file_path_normalize`; this is observable, but the public null contract is not stated by the inspected API inventory. Hold null-left/null-right expectations until that contract is settled rather than counting them as missing invalid-argument tests.
- `file_path_is_relative(nullptr)` currently returns true because it is implemented as the inverse of `file_path_is_absolute`, whose null result is false. The earlier FPH-10a hold remains authoritative; this file does not add a duplicate test or infer intended semantics.
- `file_path_normalize` returns empty for both null and empty input. Null is covered. The separate empty-input case retains ID FPH-04.

## Ownership and deduplication

- `filesystem_normalize_path`, `filesystem_join_path`, `filesystem_split_path`, `filesystem_canonical_path`, and `filesystem_safe_join_path` remain owned by `file_stdio_path_helpers.md` and `filesystem_canonicalization_ownership.md`. Wrapper assertions do not cover the separate `file_*` symbols.
- Direct compatibility path translation, canonicalization, and path equality remain owned by `compat_path_followup.md` and `compat_path_canonicalization.md`.
- `file_path_parts.cpp` ordinary basename, dirname, extension, stem, heap-string variants, absolute/relative predicates, and split-directory behavior have direct File test bodies in `test_file_utils.cpp`; the current audit found no additional atomic ordinary-result gap beyond the null-relative contract hold above.

## Count

This follow-up adds one missing case, FPF-02. FPF-01 aliases FPH-04 and FPF-03 remains held. No Filesystem or compatibility-wrapper case is added.
