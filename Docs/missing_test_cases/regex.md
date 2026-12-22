# Regex test case census (Windows)

Scope is every public declaration in `Modules/Regex/regex.hpp`, its implementation in `regex.cpp`, and registered body `Test/Test/test_regex_count_matches.cpp`. Docs-only audit; no source/tests/builds were changed or run.

## Count and historical reconciliation

- **Accepted in this slice:** two lifecycle argument guards and 24 ordinary cases. REG-O08/O10 strengthen one existing body. REG-O09 is covered.
- `regex_pattern_cache` is an internal `thread_local` two-entry cache, not a public lifecycle object. Public contract does not promise cleanup, eviction, or cross-thread synchronization semantics; PAR-92/PAR-93 remain provisional.
- The [broader module review](regex_module_review.md) incorporates 46 further cases. PAR-98 and PAR-100 are replaced by exact fault and grammar cases respectively.

## Accepted ordinary cases

Each row is one independently assertable method/input or output-state behavior. Existing registered assertions are credited only when the body checks that result.

| ID | Public method and case | Expected assertion | Existing body / deterministic basis |
|---|---|---|---|
| REG-O01 | `regex_validate_pattern`: malformed syntax | Returns `FT_ERR_INVALID_ARGUMENT`. | Invalid syntax is checked through `regex_is_match`, not this declaration. `regex_compile_pattern` catches `std::regex_error` and maps it to the same status. |
| REG-O02 | `regex_is_match`: null text | Returns `FT_ERR_INVALID_POINTER`; caller result remains unchanged. | Existing body checks invalid pattern output preservation, not null text. Guard precedes write. |
| REG-O03 | `regex_is_match`: null output pointer | Returns `FT_ERR_INVALID_POINTER`. | The registered `regex_is_match` assertions do not pass null arguments; direct guard is present. |
| REG-O04 | `regex_search`: null pattern | Returns `FT_ERR_INVALID_POINTER`; output remains unchanged when supplied. | Existing body tests success only. |
| REG-O05 | `regex_search`: null text | Returns `FT_ERR_INVALID_POINTER`; output remains unchanged. | Same direct guard; no assertion for this argument. |
| REG-O06 | `regex_search`: null output | Returns `FT_ERR_INVALID_POINTER`. | Same direct guard; no assertion for this argument. |
| REG-O07 | `regex_search`: malformed syntax | Returns `FT_ERR_INVALID_ARGUMENT` and preserves a true/false output sentinel. | Compilation occurs before result assignment; current malformed-syntax sentinel assertion is only on `regex_is_match`. |
| REG-O08 | `regex_count_matches`: null text with count sentinel | **Strengthen existing body; exclude from accepted count:** assert sentinel remains unchanged in addition to the already asserted `FT_ERR_INVALID_POINTER`. | `test_regex_count_matches_reports_invalid_arguments_and_patterns` checks exact status at lines 27–32. Source returns before writing output. |
| REG-O09 | `regex_count_matches`: null count output | **COVERED; exclude from accepted count.** | `test_regex_count_matches_reports_invalid_arguments_and_patterns` asserts the exact `FT_ERR_INVALID_POINTER` result at lines 27–32. |
| REG-O10 | `regex_count_matches`: malformed syntax with count sentinel | **Strengthen existing body:** assert count sentinel remains unchanged in addition to the already asserted `FT_ERR_INVALID_ARGUMENT`. | `test_regex_count_matches_reports_invalid_arguments_and_patterns` checks exact error at lines 27–32; source compiles before assigning count. |
| REG-O11 | `regex_replace_all`: null replacement | Returns `FT_ERR_INVALID_POINTER`; initialized output remains unchanged. | No null-argument body found. Guard precedes compilation/assignment. |
| REG-O12 | `regex_replace_all`: null text | Returns `FT_ERR_INVALID_POINTER`; output remains unchanged. | Same guard; no direct assertion. |
| REG-O13 | `regex_replace_all`: null output | Returns `FT_ERR_INVALID_POINTER`. | Same guard; no direct assertion. |
| REG-O14 | `regex_replace_all`: non-null but uninitialized `ft_string` output | Require the string argument lifecycle abort before regex compilation. | Existing implementation returns `FT_ERR_NOT_INITIALISED`. Existing replacement tests use an active output; this API assigns to existing storage. |
| REG-L01 | `regex_replace_all`: non-null, explicitly destroyed `ft_string` output | Require the string argument lifecycle abort before regex compilation. | Use valid small inputs and a real destroyed string. Existing C++ source may defer rejection to assignment after regex work. |
| REG-O15 | `regex_replace_all`: malformed syntax | Returns `FT_ERR_INVALID_ARGUMENT`; initialized output retains its prior bytes. | Compile precedes replacement and `assign`; no malformed-pattern replacement assertion. |
| REG-O16 | `regex_capture_count`: null pattern | Returns `FT_ERR_INVALID_POINTER`; count sentinel unchanged. | Existing body checks valid pattern only. |
| REG-O17 | `regex_capture_count`: null count output | Returns `FT_ERR_INVALID_POINTER`. | No direct null-output assertion. |
| REG-O18 | `regex_capture_count`: malformed syntax | Returns `FT_ERR_INVALID_ARGUMENT`; count sentinel unchanged. | Compile precedes writing mark count. |
| REG-O19 | `regex_capture_groups`: null pattern | Returns `FT_ERR_INVALID_POINTER`; capture array/count sentinels unchanged. | Existing capture body uses valid pointers. |
| REG-O20 | `regex_capture_groups`: null text | Returns `FT_ERR_INVALID_POINTER`; outputs unchanged. | Direct guard not asserted by current body. |
| REG-O21 | `regex_capture_groups`: null capture array | Returns `FT_ERR_INVALID_POINTER`; count sentinel unchanged. | Direct guard not asserted. |
| REG-O22 | `regex_capture_groups`: null count output | Returns `FT_ERR_INVALID_POINTER`. | Direct guard not asserted. |
| REG-O23 | `regex_capture_groups`: malformed syntax | Returns `FT_ERR_INVALID_ARGUMENT`; capture array and count sentinels unchanged. | Compile precedes search/output writes. |
| REG-O24 | `regex_capture_groups`: valid pattern with no match | Returns `FT_ERR_NOT_FOUND`, sets `*capture_count` to zero, leaves capture slots unchanged. | Source has an explicit no-match branch; existing tests only exercise a match. |
| REG-O25 | `regex_is_match`: null pattern | Returns `FT_ERR_INVALID_POINTER`; result sentinel unchanged. | Existing `regex_is_match` body does not pass null arguments; malformed-pattern sentinel is asserted only. |
| REG-O26 | `regex_validate_pattern`: null pattern | Returns `FT_ERR_INVALID_POINTER`. | Public declaration has a direct null guard; no current body calls this function with null. |
| REG-O27 | `regex_replace_all`: null pattern with initialized output | Returns `FT_ERR_INVALID_POINTER`; existing output bytes remain unchanged. | Public guard precedes compilation/assignment; no null-pattern replacement assertion. |
| REG-O28 | `regex_search`: valid pattern with no match | Returns `FT_ERR_SUCCESS` and writes `FT_FALSE`. | Existing search assertion covers a match; the no-match branch is explicit and independently observable. |

## Historical parent and proposal-only dispositions

- **PAR-98 replaced.** The [fault boundary follow-up](regex_fault_boundary_followup.md) specifies compile, insertion, and public operation failures with exact stage evidence.
- **PAR-100 replaced.** The [grammar follow-up](regex_behavior_broader_followup.md) specifies positive and negative lookahead, unsupported lookbehind, and anchored boundary behavior.
- **PAR-92/PAR-93 provisional:** cache cleanup, eviction, and synchronization are not public contracts. Local cache storage is thread-local, so do not claim shared cache behavior from the implementation alone.
- Pattern/input size, two-entry eviction, locale path and maximum count remain provisional: implementation's 256-byte cache shortcut and bypass rules are not documented public limits.

## Existing direct assertions

`test_regex_count_matches.cpp` registers four bodies. They assert non-overlapping counts and no match; null argument/error cases for count (with exact errors for null text/output); count sentinel preservation for null pattern; empty input/pattern and zero-width anchor/alternation counts; and same-content reuse, capture count/spans/unmatched group, too-small capture capacity reporting, replacement, mutable pattern content change, invalid-pattern `regex_is_match` output preservation, search, and counted repetition. These direct assertions are the evidence for covered results stated above.

## Evidence

- `Modules/Regex/regex.hpp/.cpp`: seven public functions; pointer checks, compile-before-output ordering, error mapping, and capture no-match branch.
- `Test/Test/test_regex_count_matches.cpp`: four registered FT_TEST bodies, inspected directly.
- `mk/modules/Regex.mk`: one production source (`regex.cpp`).





