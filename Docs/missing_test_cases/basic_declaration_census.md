# Basic declaration-level FT_TEST census

The [UTF-8 boundary review](basic_utf8_boundary_bodies.md) records the current decoder, encoder, nullable-output and wide-conversion case dispositions. It includes a compile-only check for including `utf8.hpp` directly.

The broader source and test-body review also incorporates the [memory contract review](basic_memory_body_audit.md), [numeric boundary review](basic_numeric_boundary_bodies.md), and [string and ASCII boundary review](basic_string_boundary_bodies.md). The 79 unique names below were cross-checked against the current two declaration headers. For `class_nullptr.hpp`, `config.hpp`, and `limits.hpp`, see [Basic header support](basic_header_support.md). The [module scope matrix](../missing_test_scope_matrix.md) records the accepted total and remaining source fixes and Windows verification.

Native Windows static audit of every callable declaration and named header helper in [`basic.hpp`](../../Modules/Basic/basic.hpp) and [`utf8.hpp`](../../Modules/Basic/utf8.hpp). This is an evidence index, not a new count ledger. Each row represents one declaration/helper (templates are listed by dispatch specialization where behavior differs). Existing FT_TEST names are cited as body evidence; no tests/builds/source were changed or run. Compile-time checks and strengthening tasks are explicitly separated from new runnable registrations.

The initial inventory cross-check used the Basic headers and the focused Basic ledgers. The declaration map contains **79 distinct callable function/helper names** from the two headers; repeated declarations of `ft_utf8_next`, `ft_utf8_count`, and `ft_utf8_encode` are shown as header aliases, not extra names. The support types `ft_size_t` and `ft_bool` are discussed separately. The macros `FT_*_CAST` are not callable declarations and are outside this count. The two template families are `ft_memcpy_fixed<Size>` and `ft_memmove_fixed<Size>`; their dispatch-relevant specializations are listed separately below.

## Declaration map

| Declaration / helper | Direct FT_TEST body evidence and canonical ledger | Census status |
|---|---|---|
| `ft_platform_cast<TargetType, SourceType>` | Header `if constexpr` identity/cast helper; no direct assertion located. Used by public header/source conversions; no distinct externally observable contract beyond the cast. | No separate runtime gap; source-only helper, no independent FT_TEST result. |
| `ft_strlen_raw` | `test_basic_strlen.cpp`: `static_assert` through `ft_strlen` and `ft_strlen_size_t` on embedded NUL; `test_basic_strlen_simple`, `..._embedded_null`, `..._size_t_large_buffer`. See `basic_final_low_level.md`. | Covered through wrappers for nonnull strings; raw null is outside precondition. |
| `ft_strlen_size_t` | `test_basic_strlen_size_t_nullptr`, `..._size_t_large_buffer`, and constexpr assertion in `test_basic_strlen.cpp`. `basic_errno.md`, `basic_scalar_string_errno.md`. | Covered; no clamp because this API does not clamp. |
| `ft_strlen` | `test_basic_strlen_nullptr`, `..._simple`, `..._embedded_null`, plus constexpr assertion. `basic_scalar_string_errno.md`. | Covered for null, ordinary, constexpr, embedded NUL. Clamp above `INT32_MAX` is not practically fixture-backed; unresolved boundary, no count. |
| `ft_strchr` | `test_basic_strchr.cpp`: first match, terminator, miss, null, negative search value. `basic_errno.md`. | Covered for cited behavior. |
| `ft_atoi` | `test_basic_atoi.cpp`: null/no digits, sign/space/suffix, limits and wrap (`test_basic_atoi_handles_signed_limits_and_wraparound`). `basic_numeric_parse_audit.md`. | Covered; modulo behavior is documented. |
| `ft_validate_int` | `test_basic_validate_int.cpp`: syntax, signed endpoints, null/empty, malformed forms and overflow. `basic_numeric_parse_audit.md`. | Covered for enumerated syntax/range. |
| `ft_bzero` | `test_basic_bzero.cpp`: full/partial clear, zero length, null zero/positive span. `basic_errno.md`. | Covered; no errno contract despite some test names. |
| `ft_memchr` | `test_basic_memchr.cpp` plus `test_basic_additional_coverage.cpp`: found/miss, NUL, zero/null, signed byte and bounds. `basic_byte_memory.md`. | Covered. |
| `ft_memrchr` | `test_basic_memrchr.cpp`: last match, miss, NUL, zero/null, first byte, signed byte. `basic_byte_memory.md`. | Covered; global wildcard includes body. |
| `ft_memcpy` | `test_basic_memcpy.cpp`: copy, zero/null, identity, forward overlap, tails and overlap matrix. `basic_byte_memory.md`. | Covered for project-defined forward overlap. |
| `ft_memmove` | `test_basic_memmove.cpp`: both overlap directions, zero/null, identity, recovery and cross-block overlap. `basic_byte_memory.md`. | Covered; errno side effect is disputed/undocumented and excluded. |
| `ft_memcpy_fixed<0>` | `test_basic_memcpy_fixed_matches_runtime_copy`: null source with zero size returns destination. `basic_final_low_level.md`. | Covered. |
| `ft_memcpy_fixed<16>` | Same body checks every offset pair 0..24 against runtime `ft_memcpy`, including identity, overlap and separated spans; positive null checks. | Covered for this specialization only. |
| `ft_memcpy_fixed<32>` | No direct instantiation found; fixed-memmove tests instantiate a different template. `basic_byte_memory.md`. | MISSING alias **B-MEM-04a**: wrapped address subtraction route with backward overlap. |
| `ft_memcpy_fixed<33>` | No direct instantiation found; fixed-memmove `<33>` is not this wrapper. `basic_byte_memory.md`. | MISSING alias **B-MEM-04b**: runtime fallback with right overlap. |
| `ft_memmove_fixed<0,1,7,16,32,33>` | `test_basic_fixed_memmove_matches_standard_for_overlaps`; all offsets 0..35 for positive sizes, null checks and full-buffer comparison to `std::memmove`. `basic_final_low_level.md`. | Covered at zero, inline sizes, threshold and fallback. |
| `ft_memcpy_s` | `test_basic_memcpy_s.cpp`: normal, null/zero, overlap, undersize, destination and recovery cases; cross-reference FND rows in `basic_errno.md`. | Covered for asserted contracts; no duplicate FND count. |
| `ft_memmove_s` | `test_basic_memcpy_s.cpp` `test_basic_memmove_s_*`; FND-01a/b/c. `basic_errno.md`. | Covered for listed cases; no duplicate FND count. |
| `ft_strlcat` | `test_basic_strlcat.cpp`: null, zero/one size, truncation, exact fit, unterminated destination, empty source, recovery. `basic_remaining.md`. | Covered for listed cases. |
| `ft_strlcpy` | `test_basic_strlcpy.cpp`: null/zero, exact/truncating buffers, terminator, embedded NUL, self-copy and recovery. `basic_remaining.md`. | Covered for listed cases. |
| `ft_strnlen` | `test_basic_strlen.cpp` and `test_basic_additional_coverage.cpp`: zero/null, bounded stop, full length and embedded NUL. `basic_remaining.md`. | Covered. |
| `ft_strrchr` | `test_basic_strrchr.cpp` and `test_basic_additional_coverage.cpp`: last match, miss, null, terminator and high-bit/wrapped search. `basic_remaining.md`. | Covered. |
| `ft_strnstr` | `test_basic_strnstr.cpp` and `test_basic_additional_coverage.cpp`: bound, empty needle, zero count, limit/partial match, null operands and handoff. `basic_remaining.md`. | Covered for listed behavior. |
| `ft_strstr` | `test_basic_strstr.cpp`: empty needle/subject, match/miss, overlap and both null operands. `basic_remaining.md`. | Covered. |
| `ft_strncmp` | `test_basic_strncmp.cpp`: order/equality, zero/null, high-bit, embedded NUL and stop bound. `basic_remaining.md`. | Covered. |
| `ft_memcmp` | `test_basic_memcmp.cpp`: equality/order, unsigned high bit, bounded mismatch, zero/null and recovery. `basic_byte_memory.md`. | Covered. |
| `ft_constant_time_equal` | `test_basic_constant_time_compare.cpp`: equal/different, null-zero and positive-size null. `basic_errno.md`. | Covered for asserted outcomes. |
| `ft_strcasecmp` | `test_basic_string_predicates.cpp`: ASCII case-insensitive comparison and null-left. `basic_remaining.md`. | MISSING alias **BR-01**: isolate null right operand. |
| `ft_strncasecmp` | Same file: `test_strncasecmp_limits_the_comparison_length`; null-pointer case currently checks right-null. | Covered bound; MISSING aliases **BR-02** (zero count/null operands) and **BR-03** (null left, positive bound). |
| `ft_str_starts_with` | `test_basic_string_predicates.cpp`: positive, negative, empty and null subject. | MISSING alias **BR-04**: null prefix outcome. |
| `ft_str_ends_with` | Same file: positive, negative, empty and null suffix. | MISSING alias **BR-05**: null subject outcome. |
| `ft_str_contains` | Same file: positive/negative/empty and null haystack. | MISSING alias **BR-06**: null needle outcome. |
| `ft_isdigit` | `test_basic_isdigit.cpp`: endpoints, digit/non-digit, negative and extended byte. `basic_ascii_classification.md`. | Covered. |
| `ft_isalpha` | `test_basic_isalpha.cpp`: upper/lower, nonletter, negative and high-bit. | Covered. |
| `ft_isalnum` | `test_basic_isalnum.cpp`: letter/digit, exclusions, negative/high-bit. | Covered. |
| `ft_isascii` | `test_basic_ascii_utf8_trim.cpp` `test_basic_isascii`: 0/0x7f and adjacent outside values. | Covered. |
| `ft_isprint` | `test_basic_isprint.cpp`: space/printable endpoints, controls, delete, negative/high byte. | Covered. |
| `ft_islower` | `test_basic_islower.cpp`: a/z, exclusions and adjacent ASCII. | Covered. |
| `ft_isupper` | `test_basic_isupper.cpp`: A/Z, exclusions and adjacent ASCII. | Covered. |
| `ft_atol` | `test_basic_atol.cpp`: sign, whitespace, suffix, null/no digits. `basic_numeric_parse_audit.md`, `basic_text_utf_numeric.md`. | Covered for defined cases; signed overflow behavior is unresolved source-contract risk (already documented), not counted. |
| `ft_strtol` | `test_basic_strtol.cpp`: bases/prefixes, whitespace/sign, invalid base/digit, end cursor, limits and overflow; BTXT-12/14 remain canonical prefix gaps. | Covered plus existing IDs **BTXT-12**, **BTXT-14**; see `basic_text_utf_numeric.md`. |
| `ft_strtoul` | `test_basic_strtoul.cpp`: base variants, sign/modulo, end cursor, invalid inputs and limits; BTXT-13/15 remain canonical prefix gaps. | Covered plus existing IDs **BTXT-13**, **BTXT-15**. |
| `ft_strcmp` | `test_basic_strcmp.cpp`: equality/order, prefix, null operands, high-bit and recovery. `basic_remaining.md`. | Covered. |
| `ft_to_lower` | `test_basic_tolower.cpp`: ASCII/mixed, empty/null, high-byte and terminator behavior. `basic_remaining.md`. | Covered. |
| `ft_to_upper` | `test_basic_toupper.cpp`: ASCII/mixed, empty/null, high-byte and terminator behavior. | Covered. |
| `ft_strncpy` | `test_basic_strncpy.cpp`: zero/null, copy/truncate, NUL padding, tail and errno-state claims. `basic_remaining.md`. | Covered for buffer contract; no unsupported errno claim added. |
| `ft_strcpy_s` | `test_basic_strcpy_s.cpp` and `test_basic_string_bounds.cpp`: null/zero, empty, exact, small buffer and recovery. `basic_errno.md`. | Covered for asserted cases. |
| `ft_strncpy_s` | Same files; secure-copy append ledger. `basic_secure_string_copy_append.md`. | MISSING **BSC-01**: null destination case. |
| `ft_strcat_s` | `test_basic_string_bounds.cpp`: append/exact/empty/capacity cases; `basic_errno.md`. | Existing missing alias **FND-01f** is corrected to COVERED by `test_basic_strcat_s_preserves_bytes_outside_declared_capacity`; no active missing count. |
| `ft_strncat_s` | `test_basic_string_bounds.cpp`: zero/empty, exact fit, limit and invalid existing range. `basic_secure_string_copy_append.md`. | MISSING **BSC-02**: null destination case. |
| `ft_strtok` | `test_basic_strtok.cpp`: normal/delimiter-only tokenization and null continuation. `basic_remaining.md`. | Existing two-thread body exercises the cursor. BTE-22–24 and BTE-S01 in the [text boundary audit](basic_text_boundaries.md) specify new cursor cases and deterministic interleaving. |
| `ft_locale_compare` | `test_basic_locale.cpp`: ordering, null-left and invalid locale, guarded by `LIBFT_HAS_LOCALE_HELPERS`. `basic_remaining.md`. | The default enables the feature. Additional equality, reverse ordering and right-null bodies also exist. Native runtime remains unverified. |
| `ft_memset` | `test_basic_memset.cpp`: zero/null, fill conversion, partial/tail, large span, return pointer and recovery. `basic_byte_memory.md`. | Covered. |
| `ft_isspace` | `test_basic_isspace.cpp`: all six accepted whitespace bytes plus controls/high byte. `basic_ascii_classification.md`. | Covered. |
| `ft_isxdigit` | `test_basic_isxdigit.cpp`: all three accepted intervals and adjacent/outside values. | Covered. |
| `ft_ispunct` | `test_basic_ispunct.cpp`: punctuation and alphanumeric/control/high-byte exclusions. | Covered. |
| `ft_isgraph` | `test_basic_isgraph.cpp`: lower/upper endpoints and adjacent exclusions. | Covered. |
| `ft_iscntrl` | `test_basic_iscntrl.cpp`: both control ranges and separating/outside values. | Covered. |
| `ft_isblank` | `test_basic_isblank.cpp`: space/tab and newline/other exclusions. | Covered. |
| `ft_striteri` | `test_basic_striteri.cpp`: callback indices/mutation, terminator, empty and null inputs/callback. `basic_remaining.md`. | Covered for listed cases. |
| `ft_wstrlen` | `test_basic_wstrlen.cpp`: ordinary and null count. `basic_remaining.md`. | Covered. |
| `ft_utf8_is_leading_byte` | `test_basic_utf8.cpp` and `test_basic_ascii_utf8_trim.cpp`: leading-byte classes and invalid values. `basic_text_utf_numeric.md`. | Covered for represented classes. |
| `ft_utf8_is_trailing_byte` | Same test files: continuation-byte class and invalid values. | Covered for represented classes. |
| `ft_strtrim_left_in_place` | `test_basic_ascii_utf8_trim.cpp`: left trim and null behavior. `basic_remaining.md`. | The [text boundary audit](basic_text_boundaries.md) lists BTE-01/04/07/10 for empty, whitespace-only, directional and UTF-8 preservation cases. |
| `ft_strtrim_right_in_place` | Same test file: right trim. | BTE-02/05/08/11 cover empty, whitespace-only, directional and UTF-8 preservation cases. |
| `ft_strtrim_in_place` | Same test file: combined trim and null. | BTE-03/06/09/12 cover empty, whitespace-only, unchanged and UTF-8 preservation cases. |
| `ft_utf8_to_utf16` | `test_basic_wstrlen.cpp`: conversions and invalid/null cases. `basic_remaining.md`. | Missing existing alias **FND-02a**: CMA allocation failure. Invalid-input output-length sentinel is **BR-16a**. |
| `ft_utf8_to_utf32` | Same test file: conversion and invalid/null cases. | Missing existing alias **FND-02b**: CMA allocation failure. Invalid-input output-length sentinel is **BR-16b**. |
| `ft_size_add_checked` | `test_basic_size_add_checked.cpp`: success/overflow. `basic_byte_memory.md`. | BR-17 null output is covered; BR-18 sentinel assertion is strengthen-existing. |
| `ft_size_multiply_checked` | `test_basic_size_multiply_checked.cpp`: zero/product/overflow. | MISSING alias **BR-19** null output; BR-20 strengthen-existing sentinel assertion. |
| `ft_is_power_of_two` | `test_basic_is_power_of_two.cpp`: zero, one, power and adjacent non-power. | Covered. |
| `ft_align_up_checked` | `test_basic_align_up_checked.cpp`: round-up, aligned, invalid alignment and overflow. | MISSING alias **BR-21** null output; BR-22/23 strengthen-existing sentinel assertions. |
| `ft_memswap` | `test_basic_memswap.cpp`: ordinary distinct buffers only. `basic_byte_memory.md`. | Missing aliases **B-MEM-03a**, **B-MEM-03b**, **B-MEM-03c**, **B-MEM-03d** (self, zero/null precedence, null-left, null-right). |
| `ft_memmem` | `test_basic_memmem.cpp`: first binary match, miss, empty needle and seeded reference. `basic_byte_memory.md`. | Missing aliases **B-MEM-02a/b**: positive needle size with null haystack / null needle. |
| `ft_parse_uint32` | `test_basic_parse_uint32.cpp`: max/suffix, invalid/overflow/preservation. `basic_numeric_parse_audit.md`. | Missing aliases **BR-09**, **BR-12a**; **BTXT-16** is one strengthen-existing target. |
| `ft_parse_uint64` | `test_basic_parse_uint64.cpp`: max/suffix, negative, overflow and preservation. | Missing aliases **BR-10**, **BR-12b**, **BNUM-01** (no-conversion with cursor/output sentinels). |
| `ft_parse_int64` | `test_basic_parse_int64.cpp`: bounds/sign/suffix/overflow and preservation. | Missing aliases **BR-11**, **BR-12c**; strengthen-existing cursor assertions listed in `basic_numeric_parse_audit.md`. |
| `ft_utf8_validate` | `test_basic_utf8_validate.cpp`: valid ASCII/multibyte, malformed/truncated and null-positive. `basic_remaining.md`. | Covered for listed cases; null-zero shortcut lacks exact direct assertion and is unresolved/un-counted. |
| `ft_utf8_next` | `test_basic_utf8.cpp`: valid sequences, malformed/truncated, null and recovery. `basic_remaining.md`. | Missing alias **BR-13**: index exactly at end with outputs preserved; beyond-end remains contract-unresolved in this Basic API. |
| `ft_utf8_count` | `test_basic_utf8.cpp` and `test_basic_utf8_validate.cpp`: valid count, malformed/null input and output preservation. | Missing alias **BR-14**: null output pointer with valid input. |
| `ft_utf8_encode` | `test_basic_utf8.cpp`: representative 1/4-byte, invalid scalar, small capacity; exact-capacity branch asserted as non-success in `test_basic_utf8_encode_reports_small_buffer`. | Covered at outcome; strengthen exact error and unchanged buffer/length in that existing body. |
| `ft_utf8_next` (`utf8.hpp` declaration) | Same implementation/API as preceding declaration; this row is the second public header declaration of the same symbol. | Header alias, not a second callable behavior or registration; evidence/status is the preceding row. |
| `ft_utf8_count` (`utf8.hpp` declaration) | Same implementation/API as preceding declaration; duplicate declaration. | Header alias, not a second callable behavior or registration; evidence/status is the preceding row. |
| `ft_utf8_encode` (`utf8.hpp` declaration) | Same implementation/API as preceding declaration; duplicate declaration. | Header alias, not a second callable behavior or registration; evidence/status is the preceding row. |

## Named support declarations and compile-time-only evidence

`ft_nullptr_t`/`ft_nullptr`, `ft_size_t`, and `ft_bool` are named public support types, not functions. Ordinary object-pointer conversion is exercised broadly by Basic null-input bodies (for example `test_basic_strchr_nullptr`, `test_basic_memchr_*`, and `test_basic_memcpy_*`). `class_nullptr.hpp` has no direct member-pointer or function-pointer conversion body: **BHS-01** and **BHS-02** remain runtime missing aliases. `ft_size_t == uint64_t`, `ft_bool == uint8_t`, exact `FT_FALSE`/`FT_TRUE` values, and `FT_CHAR_BIT == 8` are absent direct compile-time assertions: **BHS-03..07** are compile-time-only tasks and do not count as runnable FT_TEST registrations. `FT_INT32_MAX/MIN`, `FT_LLONG_MAX/MIN`, `FT_ULLONG_MAX`, and `FT_SYSTEM_SIZE_MAX` are exercised at their use sites; no duplicate constant cases are added. BHS-08/09 strengthen one existing printf body, not new registrations.

## Reconciliation and unresolved boundaries

This census introduces **zero new IDs**. It routes existing Basic findings to their canonical focused ledgers and keeps aliases from inflating counts. Consult those ledgers and [`foundation_baseline.md`](foundation_baseline.md) for the complete current status and exact totals; this declaration map intentionally does not restate a partial ID list as a total. Strengthening-only tasks, compile-time-only tasks, and historical aliases remain distinct from runnable missing registrations.

Exact unresolved boundaries intentionally left open: `ft_strlen`'s >`INT32_MAX` clamp has no reliable practical fixture; `ft_atol` signed overflow lacks a stable contract and current source uses unchecked signed accumulation; locale tests depend on feature configuration; trim empty/all-whitespace/no-op variants lack a settled independent contract; UTF validation null-zero and end-beyond-length outcomes lack a direct assertion or explicit separately stated contract. These are not silently promoted to MISSING. Security workflow status remains potential/unresolved until a supported behavior is demonstrated; this static census establishes no confirmed defect or vulnerability.

No source, tests, builds, or global count tracker were changed.
