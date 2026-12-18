# Basic secure bounded string copy/append audit

**Linux verification, 2026-12-18** — BSC-01–02 (2 new tests) passed. [Run details](../review_checkpoint.md#basic-test-progress)

Native Windows static declaration/body audit of `ft_strcpy_s`, `ft_strncpy_s`, `ft_strcat_s`, and `ft_strncat_s`. The broad Basic ledgers summarize these functions; this supplement checks each public method's own branches and historical FND overlap. Source/test review only: no code, tests, or builds changed or run.

## Declaration-to-body map

| Public declaration | Distinct behavior and direct FT_TEST evidence | Disposition |
|---|---|---|
| `ft_strcpy_s` | Valid copy, empty source, and exact-fit terminator: `test_basic_strcpy_s_basic`, `..._empty_source_succeeds`, and `..._exact_fit_succeeds` in `test_basic_strcpy_s.cpp`. | COVERED. |
| `ft_strcpy_s` | Destination size zero returns invalid argument without changing bytes: `test_basic_strcpy_s_zero_destination_size_preserves_buffer`. | COVERED. |
| `ft_strcpy_s` | Too-small source/terminator clears exactly the declared destination: `test_basic_strcpy_s_too_small`, `..._recovers_after_truncation`. | COVERED. |
| `ft_strcpy_s` | Null destination returns invalid pointer: `test_basic_strcpy_s_null_argument` asserts it directly. Null source returns invalid pointer in the same body, but that assertion does not check the documented-by-source destination clearing. | Null-pointer outcomes COVERED; **STRENGTHEN EXISTING**: assert the destination is zeroed after the null-source call. |
| `ft_strncpy_s` | Valid copy/exact fit/maximum equal to source: `test_strncpy_s_copies_within_bounds`, `..._exact_fit_succeeds`, `..._maximum_equal_source_length_succeeds` in `test_basic_string_bounds.cpp`. | COVERED. |
| `ft_strncpy_s` | Empty source with maximum zero succeeds and writes the terminator while preserving following bytes: `test_strncpy_s_empty_source_writes_terminator`. | COVERED. |
| `ft_strncpy_s` | Too-small destination or a maximum shorter than source returns invalid argument and clears declared destination: `test_strncpy_s_destination_too_small_for_terminator_zeroes_buffer`, `..._detects_truncation`. | COVERED. |
| `ft_strncpy_s` | Null source returns invalid pointer and clears destination: `test_strncpy_s_null_source_zeroes_destination`. | COVERED. |
| `ft_strncpy_s` | Null destination returns invalid pointer. | **MISSING BSC-01**. `basic_strncpy_s.cpp` checks `!destination || !source` before size validation, but no direct `ft_strncpy_s(nullptr, positive_size, valid_source, length)` body was found. Other secure-string functions' null-destination assertions do not cover this public method. |
| `ft_strncpy_s` | Destination size zero returns invalid argument without changing destination: `test_strncpy_s_zero_destination_size_preserves_buffer`. | COVERED. |
| `ft_strcat_s` | Ordinary append, appending into empty destination, empty source, and exact fit: `test_basic_strcat_s_basic`, `..._appends_into_empty_destination`, `..._append_empty_source_preserves_content`, `..._exact_fit_succeeds`. | COVERED. |
| `ft_strcat_s` | Too-small remaining capacity clears only the declared destination; recovery succeeds after caller reinitializes it: `test_basic_strcat_s_too_small`, `..._recovers_after_truncation`. | COVERED. |
| `ft_strcat_s` | Null destination/source return invalid pointer; null source clears the destination: `test_basic_strcat_s_null_argument`, `..._null_source_zeroes_destination`. | COVERED. |
| `ft_strcat_s` | Zero destination size preserves bytes: `test_basic_strcat_s_zero_destination_size_preserves_buffer`. | COVERED. |
| `ft_strcat_s` | Unterminated destination inside declared capacity returns invalid argument and does not write outside the declared span. | COVERED; `test_basic_strcat_s_preserves_bytes_outside_declared_capacity` passes `{'a','b','G','\0'}` with capacity 2 and empty source. It asserts invalid argument, both in-range bytes cleared, and sentinel `G` beyond capacity unchanged. This directly reaches `destination_length == destination_size` / zero remaining space. This is the existing FND-01f scenario and must not be added as missing again. |
| `ft_strncat_s` | Ordinary and exact-fit append; append maximum equal to source length: `test_strncat_s_appends_without_truncation`, `..._exact_fit_succeeds`, `..._maximum_equal_source_length_succeeds`. | COVERED. |
| `ft_strncat_s` | Empty source with maximum zero succeeds without changing destination; very large maximum does not overflow its scan bound: `test_strncat_s_empty_source_succeeds`, `test_basic_strncat_s_full_length_limit_keeps_exact_fit`. | COVERED. |
| `ft_strncat_s` | Capacity overflow and requested append length shorter than source return invalid argument and clear declared destination: `test_strncat_s_detects_capacity_overflow`, `..._respects_append_length_limit`, `..._destination_too_small_for_terminator_zeroes_buffer`. | COVERED. |
| `ft_strncat_s` | Existing destination has no terminator within declared span: returns invalid argument and preserves those bytes: `test_strncat_s_invalid_existing_length_preserves_buffer`. | COVERED. This differs from `ft_strcat_s`, whose source clears the destination on this error branch. |
| `ft_strncat_s` | Null source returns invalid pointer and clears destination: `test_strncat_s_null_source_zeroes_destination`. | COVERED. |
| `ft_strncat_s` | Null destination returns invalid pointer. | **MISSING BSC-02**. `basic_strncat_s.cpp` has the same null-destination guard but no direct public-method assertion; `ft_strcat_s` null coverage is not a substitute. |
| `ft_strncat_s` | Zero destination size returns invalid argument and leaves buffer unchanged: `test_strncat_s_zero_destination_size_returns_invalid_argument`. | COVERED. |

## Source contract and test-path notes

- All four methods are deterministic and allocate no memory. No allocation failure hook or native resource seam exists in these source paths; the tested calls reach the method branches directly.
- The secure string helpers clear the declared destination range on selected pointer or capacity failures, but `ft_strncat_s` deliberately leaves an already-unterminated destination unchanged. Tests must assert only bytes inside the caller-declared span; the FND-01f test additionally checks its adjacent sentinel remains unchanged.
- The implementations use `ft_memcpy` for copying/appending. The public README does not define overlap semantics for these secure string APIs, so this audit does not invent an overlap expectation or count it as a missing case.
- The two null-destination additions are independent: each public method has its own entry point and direct branch; existing assertions for sibling methods do not cover them.

## Count and historical deduplication

- **2 new missing cases:** BSC-01 (`ft_strncpy_s` null destination), BSC-02 (`ft_strncat_s` null destination).
- **1 strengthen-existing item:** check the cleared destination after `ft_strcpy_s` receives a null source in `test_basic_strcpy_s_null_argument`.
- **0 additional FND-01f cases:** its existing exact body is covered by `test_basic_strcat_s_preserves_bytes_outside_declared_capacity`; retain FND-01f as the canonical historical ID and reconcile its status at global intake.
- Do not add a separate Basic total; `basic_errno.md` and `basic_remaining.md` remain the parent inventories for this declaration family.
