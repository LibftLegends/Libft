# Basic remaining behavior census

**Linux verification, 2026-12-18** — BR-01–06, BR-09–11, BR-12a/b/c, BR-13–14, BR-16a/b, BR-19, BR-21 (18 new tests) passed. Strengthened BR-15, BR-18, BR-20 and BR-22–23. [Run details](../review_checkpoint.md#basic-test-progress)

Native Windows static review; documentation only. No code, tests, or builds changed or run. This file complements [`basic_errno.md`](basic_errno.md): it excludes all APIs and IDs already recorded there. It focuses on signed comparisons, searches/ranges, bounded strings, numeric conversion, and UTF/wide conversion. Each MISSING row names one independently runnable expected outcome; IDs are local to this nonoverlapping supplement.

Test links are relative to `Libft/Test/Test`; implementation links are relative to `Libft/Modules/Basic` unless noted. A test name is counted as evidence only where its body assertion directly checks the stated outcome.

## Signed comparison, search, and predicates

| API / behavior | Expected outcome | Existing body evidence | Status |
|---|---|---|---|
| `ft_strcmp` equal, less, greater, prefix, null left/right/both, high-bit ordering, recovery | Signed result sign and documented null result | [`test_basic_strcmp.cpp`](../../Test/Test/test_basic_strcmp.cpp): named bodies cover each | COVERED. |
| `ft_strncmp` equal/ordering, zero-size/null, null positive-size, high-bit, embedded NUL, stop-at-limit and recovery | Compare only through bound and NUL | [`test_basic_strncmp.cpp`](../../Test/Test/test_basic_strncmp.cpp): named bodies cover these | COVERED. |
| `ft_strcasecmp` ASCII folding and ordering | ASCII-only case folding, stable ordering | [`test_basic_string_predicates.cpp`](../../Test/Test/test_basic_string_predicates.cpp) `test_strcasecmp_compares_ascii_case_insensitively` | COVERED for representative values. |
| `ft_strcasecmp` null right operand | Returns `-1` when right is null | Same file `test_string_predicates_handle_null_pointers` checks null left only; source [`basic_string_predicates.cpp`](../../Modules/Basic/basic_string_predicates.cpp) handles either operand | **MISSING BR-01**. |
| `ft_strncasecmp` comparison bound | Stops at maximum count; equality through count and differing character within count | Same file `test_strncasecmp_limits_the_comparison_length` | COVERED. |
| `ft_strncasecmp` zero count with null operands | Returns 0 before pointer checks | No zero-count/null body found; source has explicit `maximum_length == 0` early return | **MISSING BR-02**. |
| `ft_strncasecmp` null left with positive count | Returns `-1` | Null pointer test checks right-null only; source has joint pointer guard | **MISSING BR-03**. |
| `ft_str_starts_with` positive/negative/empty prefix | True for empty prefix; true/false examples | `test_str_starts_with_matches_prefixes` | COVERED. |
| `ft_str_starts_with` null prefix | False | Null test checks null subject only; source rejects either null | **MISSING BR-04**. |
| `ft_str_ends_with` positive/negative/empty suffix | True for empty suffix; true/false examples | `test_str_ends_with_matches_suffixes` | COVERED. |
| `ft_str_ends_with` null subject | False | Null test checks null suffix only; source rejects either null | **MISSING BR-05**. |
| `ft_str_contains` positive/negative/empty needle | True/false/true respectively | `test_str_contains_finds_substrings` | COVERED. |
| `ft_str_contains` null needle | False | Null test checks null haystack only; delegated `ft_strstr` rejects either null | **MISSING BR-06**. |
| `ft_strstr` empty needle, empty subject, match, miss, overlap, null subject | Standard first-match behavior | [`test_basic_strstr.cpp`](../../Test/Test/test_basic_strstr.cpp): named bodies cover these | COVERED for listed cases. |
| `ft_strstr` null operands | Returns null for either null haystack or null needle | [`test_basic_strstr.cpp`](../../Test/Test/test_basic_strstr.cpp) `test_basic_strstr_null` body asserts both operands separately | COVERED. |
| `ft_strnstr` bounds, empty needle, zero count, limit match, partial match, restart/handoff | Return only complete match entirely inside bound | [`test_basic_strnstr.cpp`](../../Test/Test/test_basic_strnstr.cpp), [`test_basic_additional_coverage.cpp`](../../Test/Test/test_basic_additional_coverage.cpp): boundary, zero, limit/handoff cases | COVERED for listed cases. |
| `ft_strnstr` null operands with positive bound | Returns null for null haystack and for null needle | [`test_basic_strnstr.cpp`](../../Test/Test/test_basic_strnstr.cpp) `test_basic_strnstr_null_arguments` asserts both operands separately | COVERED. |
| `ft_strrchr` last match/miss, null subject, terminator, high-bit and wrapped search value | Return last matching byte including terminator when requested | [`test_basic_strrchr.cpp`](../../Test/Test/test_basic_strrchr.cpp), [`test_basic_additional_coverage.cpp`](../../Test/Test/test_basic_additional_coverage.cpp) | COVERED. |
| `ft_strnlen` null positive bound, zero bound, bounded stop, full length and embedded NUL | Return no more than maximum length | [`test_basic_strlen.cpp`](../../Test/Test/test_basic_strlen.cpp), [`test_basic_additional_coverage.cpp`](../../Test/Test/test_basic_additional_coverage.cpp) | COVERED. |

## Bounded string copy/append

| API / behavior | Expected outcome | Existing body evidence | Status |
|---|---|---|---|
| `ft_strlcpy` size zero, null destination at size zero, one-byte/exact/source-sized buffers, truncation, tail preservation, embedded NUL, self-copy, errno clear/recovery | Return full source length; write at most size and NUL-terminate when size>0 | [`test_basic_strlcpy.cpp`](../../Test/Test/test_basic_strlcpy.cpp): named bodies cover these; `test_basic_extra_libft.cpp` adds compatibility assertions | COVERED. |
| `ft_strlcat` zero/one size, null args, exact capacity, empty source, truncation, unterminated destination and errno recovery | Return source plus bounded destination length; preserve safe range | [`test_basic_strlcat.cpp`](../../Test/Test/test_basic_strlcat.cpp): named bodies cover these | COVERED. |
| `ft_strncpy` zero-size/null combinations, copy/truncate, NUL padding, tail preservation and errno | Write exactly count, padding as specified | [`test_basic_strncpy.cpp`](../../Test/Test/test_basic_strncpy.cpp): named bodies cover these | COVERED. |
| `ft_strtrim_left_in_place`, `ft_strtrim_right_in_place`, `ft_strtrim_in_place` | Trim spaces in expected direction; null behavior for combined trim | [`test_basic_ascii_utf8_trim.cpp`](../../Test/Test/test_basic_ascii_utf8_trim.cpp): three trim bodies and null case | COVERED for tested edges. The [text boundary follow-up](basic_text_boundaries.md) specifies individual cases for empty, whitespace-only, unchanged and UTF-8 input. |
| `ft_strtok` | Split by delimiters, maintain continuation after null argument, return null at end | [`test_basic_strtok.cpp`](../../Test/Test/test_basic_strtok.cpp) bodies inspect normal tokenization, delimiter-only input and continuation | COVERED for listed behavior. The existing two-thread test needs deterministic interleaving. See BTE-S01 in the [text boundary follow-up](basic_text_boundaries.md). |

## Numeric conversion and fixed parsing

| API / behavior | Expected outcome | Existing body evidence | Status |
|---|---|---|---|
| `ft_atol` sign/space/suffix/null/no digits | Decimal prefix or 0 on null/no digits | [`test_basic_atol.cpp`](../../Test/Test/test_basic_atol.cpp): named body cases | COVERED. Signed overflow behavior is not counted; implementation uses signed arithmetic without a documented overflow contract. |
| `ft_strtol` bases 2..36 examples, base 0 prefixes, signs, whitespace, suffix/end pointer, invalid base, null, signed limits and overflow | Parse maximal valid prefix, set end pointer and saturate/error per implementation | [`test_basic_strtol.cpp`](../../Test/Test/test_basic_strtol.cpp): decimal, base-0 hex/octal, custom bases, invalid digits/base, whitespace/null, sign-only, limits and both overflow directions | COVERED for explicit body cases. `end_pointer == nullptr` is exercised by `test_basic_strtol_negative`; no stable gap found. |
| `ft_strtoul` decimal/hex/base0/base36, whitespace, negative modulo result, invalid base/digit, null, overflow and end pointer | Parse unsigned prefix, modulo sign handling, saturate on overflow | [`test_basic_strtoul.cpp`](../../Test/Test/test_basic_strtoul.cpp): named body cases cover these | COVERED for explicit body cases. |
| `ft_parse_uint32` success/suffix, invalid negative/digits, overflow, preserve output on failure | Exact decimal range and error code; output unchanged on failure | [`test_basic_parse_uint32.cpp`](../../Test/Test/test_basic_parse_uint32.cpp): success, overflow, negative, no digits and preservation | COVERED. |
| `ft_parse_uint64` max/suffix, negative, overflow and output preservation | Exact max accepted; invalid/overflow errors do not mutate output | [`test_basic_parse_uint64.cpp`](../../Test/Test/test_basic_parse_uint64.cpp): max/suffix and negative/overflow/preservation | COVERED. |
| `ft_parse_int64` min/max, plus, suffix, overflow/invalid and output preservation | Both signed bounds and failure rollback | [`test_basic_parse_int64.cpp`](../../Test/Test/test_basic_parse_int64.cpp): named bodies cover each | COVERED. |
| `ft_parse_uint32` null value output pointer | Returns `FT_ERR_INVALID_POINTER` before reading/writing output | Source [`basic_parse_fixed.cpp`](../../Modules/Basic/basic_parse_fixed.cpp) checks `value_pointer`; no test body for this pointer | **MISSING BR-09**. |
| `ft_parse_uint64` null value output pointer | Returns `FT_ERR_INVALID_POINTER` | Same shared helper branch, but public function separately delegates; no direct body | **MISSING BR-10**. |
| `ft_parse_int64` null value output pointer | Returns `FT_ERR_INVALID_POINTER` | Direct source guard in same file; no direct body | **MISSING BR-11**. |
| `ft_parse_uint32` null input | Return `FT_ERR_INVALID_POINTER`; preserve caller end-pointer sentinel and value output because the source guard returns before `parse_set_end` | [`test_basic_parse_uint32.cpp`](../../Test/Test/test_basic_parse_uint32.cpp) has no null-input body; source [`basic_parse_fixed.cpp`](../../Modules/Basic/basic_parse_fixed.cpp) returns before writing end pointer | **MISSING BR-12a**. |
| `ft_parse_uint64` null input | Same error and preservation behavior | [`test_basic_parse_uint64.cpp`](../../Test/Test/test_basic_parse_uint64.cpp) has no null-input body; shared-helper path returns before output writes | **MISSING BR-12b**. |
| `ft_parse_int64` null input | Same error and preservation behavior | [`test_basic_parse_int64.cpp`](../../Test/Test/test_basic_parse_int64.cpp) has no null-input body; implementation returns before `parse_set_end` | **MISSING BR-12c**. |

## UTF-8 and wide conversions

Basic declarations are in [`basic.hpp`](../../Modules/Basic/basic.hpp) and [`utf8.hpp`](../../Modules/Basic/utf8.hpp). `ft_utf8_to_utf16/32` implementation lives in Advanced `advanced_wide.cpp`; those functions are still Basic public declarations. Existing FND-02a/b allocation rows are not duplicated.

| API / behavior | Expected outcome | Existing body evidence | Status |
|---|---|---|---|
| `ft_utf8_next` valid ASCII/multibyte/four-byte, invalid overlong/surrogate, truncated sequence and null pointer | Return code point and advance index/sequence length only on success | [`test_basic_utf8.cpp`](../../Test/Test/test_basic_utf8.cpp): multibyte, four-byte, invalid, recovery, surrogate, truncated and null guard bodies | COVERED for acceptance/error classes. |
| `ft_utf8_next` index already at end | Return `FT_ERR_OUT_OF_RANGE` and preserve index, code-point and optional sequence-length outputs | Source [`basic_utf8_decode.cpp`](../../Modules/Basic/basic_utf8_decode.cpp) has direct bounds guard; no body at index==length found | **MISSING BR-13**. |
| `ft_utf8_count` valid count, invalid/truncated sequence, null input and output-preservation | Success writes count; failure leaves count untouched | [`test_basic_utf8.cpp`](../../Test/Test/test_basic_utf8.cpp), [`test_basic_utf8_validate.cpp`](../../Test/Test/test_basic_utf8_validate.cpp): ASCII count, null, malformed/truncated and unchanged sentinel count | COVERED for tested cases. Null output pointer shares the source guard but no direct test; **MISSING BR-14**: pass valid string and null count-output pointer; assert `FT_ERR_INVALID_POINTER`. A null output pointer has no count value to preserve. |
| `ft_utf8_encode` representative 1/4-byte values, invalid scalar, small buffer | Encode bytes and NUL; reject surrogate/out-of-range; too-small capacity returns range error | `test_basic_utf8.cpp`: emoji, small buffer and surrogate tests | COVERED for those cases. |
| `ft_utf8_encode` capacity exactly required byte count (no space for terminator) | Return `FT_ERR_OUT_OF_RANGE`; buffer and optional encoded-length output remain unchanged | [`test_basic_utf8_encode_reports_small_buffer`](../../Test/Test/test_basic_utf8.cpp) exercises U+20AC with `char buffer[3]`, exactly the required 3 encoded bytes without NUL room, and asserts non-success. [`basic_utf8_encode.cpp`](../../Modules/Basic/basic_utf8_encode.cpp) establishes the exact error and returns before buffer/output writes. The existing test already reaches the exact branch; strengthening its assertion to exact error plus sentinel buffer/output is **STRENGTHEN-EXISTING**, not a new missing registration. |
| `ft_utf8_validate` valid ASCII/multibyte and invalid overlong/truncated/null-positive | Return success or precise decoder error | [`test_basic_utf8_validate.cpp`](../../Test/Test/test_basic_utf8_validate.cpp) | COVERED for these cases. No exact null-zero assertion body located; implementation returns success for length zero without dereferencing, but contract-level need is unverified and not counted. |
| `ft_utf8_to_utf16`, `ft_utf8_to_utf32` roundtrip, invalid, null/nonzero and null/zero | Return allocated NUL-terminated output and set output length; invalid/null errors return null | [`test_basic_wstrlen.cpp`](../../Test/Test/test_basic_wstrlen.cpp) tests both directions and input edges | COVERED for listed cases. Existing missing allocation failure cases remain FND-02a/b. Output-length sentinel on invalid input is not directly asserted; implementations reset length at entry. **MISSING BR-16a** (`ft_utf8_to_utf16`) and **BR-16b** (`ft_utf8_to_utf32`): separately test invalid UTF-8 with sentinel output length; assert null and zero output length. |
| `adv_utf16_to_utf8`, `adv_utf32_to_utf8` (Advanced APIs tested through this prefix) | Roundtrip, invalid code points/surrogates, null/zero, and owner allocation failure | `test_basic_wstrlen.cpp` named cases | COVERED for listed behavior. See the [Advanced wide-conversion follow-up](advanced_transform_followup.md) for separate UTF-16 append failure and input cases. |
| `ft_wstrlen` | Null gives zero; otherwise count wide units | `test_basic_wstrlen.cpp` count/null bodies | COVERED. |

## Delta and reconciliation

New missing IDs in this nonoverlapping supplement before the continuation: **16** (BR-01 through BR-06, BR-09 through BR-14, BR-16a and BR-16b; BR-12 is split into 12a/b/c). BR-15 strengthens an existing test body and is excluded from new registrations. Existing `FND-02a/b` remain baseline allocation gaps. No code, tests, or builds changed or run.



## Remaining declared Basic helpers in this continuation

These declarations are outside the priority families above but appear in the same public headers; listed to close the declaration inventory. No new missing count is assigned without a concrete uncovered branch and settled contract.

| API(s) | Body evidence / behavior reviewed | Status |
|---|---|---|
| `ft_strcasecmp`, `ft_strncasecmp`, `ft_str_starts_with`, `ft_str_ends_with`, `ft_str_contains` | [`test_basic_string_predicates.cpp`](../../Test/Test/test_basic_string_predicates.cpp) has named case-insensitive comparison, bounded comparison, prefix/suffix/contains positive and negative/empty, and combined null cases | Covered except the isolated operand outcomes BR-01 through BR-06. |
| `ft_to_lower`, `ft_to_upper` | [`test_basic_tolower.cpp`](../../Test/Test/test_basic_tolower.cpp), [`test_basic_toupper.cpp`](../../Test/Test/test_basic_toupper.cpp): ASCII, mixed, empty, null, non-ASCII preservation/handling, stop-at-terminator and recovery | Covered. |
| `ft_striteri` | [`test_basic_striteri.cpp`](../../Test/Test/test_basic_striteri.cpp): callback mutation/index order, terminator stop, empty string, null callback/string with no mutation | Covered. |
| `ft_locale_compare` | [`test_basic_locale.cpp`](../../Test/Test/test_basic_locale.cpp): ordering, null-left and invalid locale; tests are guarded by `LIBFT_HAS_LOCALE_HELPERS` | Enabled by default. Additional tests assert equality, reverse ordering and null right operand. Native execution remains to be verified. |
| `ft_memset` | [`test_basic_memset.cpp`](../../Test/Test/test_basic_memset.cpp): null/positive, zero, negative and >byte fill values, partial/tail, large buffer, return pointer, recovery | Covered. |
| `ft_size_add_checked`, `ft_size_multiply_checked`, `ft_is_power_of_two`, `ft_align_up_checked` | [`test_basic_size_add_checked.cpp`](../../Test/Test/test_basic_size_add_checked.cpp), [`test_basic_size_multiply_checked.cpp`](../../Test/Test/test_basic_size_multiply_checked.cpp), [`test_basic_is_power_of_two.cpp`](../../Test/Test/test_basic_is_power_of_two.cpp), [`test_basic_align_up_checked.cpp`](../../Test/Test/test_basic_align_up_checked.cpp): representative success, overflow, powers and alignment cases | Covered for tested boundaries; BR-17 is directly covered, while BR-18/20/22/23 are strengthen-existing assertions and BR-19/21 are new missing null-output cases. |
| `ft_isdigit`, `ft_isalpha`, `ft_isalnum`, `ft_isascii`, `ft_isprint`, `ft_islower`, `ft_isupper`, `ft_isspace`, `ft_isxdigit`, `ft_ispunct`, `ft_isgraph`, `ft_iscntrl`, `ft_isblank` | Individual `test_basic_is*.cpp` bodies in the same directory exercise representative in/out classes; selected high-bit and errno-recovery cases exist in alpha/digit/print/case tests | Covered for enumerated classes; not a full domain truth table. |
| `ft_utf8_is_leading_byte`, `ft_utf8_is_trailing_byte` | `test_basic_ascii_utf8_trim.cpp` `test_basic_utf8_byte_classification` checks ASCII, valid lead limits, continuation range and rejected bytes | Covered for representative byte classes. |
| `ft_platform_cast` (template utility) | Header body returns identity for same type or static cast otherwise; no standalone test body located | No independent fallible/error branch; not counted. |

## Count correction

Before the continuation below, this supplement had **16 confirmed missing IDs** (BR-01..06, BR-09..14, BR-16a/b, with BR-12 split as 12a/b/c). BR-15 is strengthen-existing and adds no new registration. BR-07/08 were removed after body inspection confirmed both null operands are already tested for `ft_strstr` and `ft_strnstr`. Existing Basic allocation IDs FND-02a/b remain baseline-only.




### Checked arithmetic public argument and failure boundaries

These IDs are unique within this supplement. BR-17 is already covered. BR-18/20/22/23 strengthen exact existing failure assertions; BR-19/21 are missing registrations.

| ID | API / independently assertable behavior | Implementation and existing body evidence | Status |
|---|---|---|---|
| BR-17 | `ft_size_add_checked(..., nullptr)` returns `FT_ERR_INVALID_POINTER`. | `test_basic_size_add_checked.cpp` directly asserts `FT_ERR_INVALID_POINTER` for `ft_size_add_checked(1, 1, ft_nullptr)`; `basic_checked_arithmetic.cpp` confirms the null guard is first. | **COVERED** |
| BR-18 | Strengthen existing `ft_size_add_checked` overflow assertion to also preserve a sentinel result. | `test_basic_size_add_checked.cpp` already directly asserts `FT_ERR_OUT_OF_RANGE` for the exact max-plus-one call; implementation returns before writing. Add a post-call sentinel assertion to the existing fixture. | **STRENGTHEN-EXISTING** |
| BR-19 | `ft_size_multiply_checked(..., nullptr)` returns `FT_ERR_INVALID_POINTER`. | `basic_checked_arithmetic.cpp` checks `result_pointer` first; `test_basic_size_multiply_checked.cpp` has no null-output assertion. | **MISSING** |
| BR-20 | Strengthen existing `ft_size_multiply_checked` overflow assertion to also preserve a sentinel result. | `test_basic_size_multiply_checked.cpp` already directly asserts `FT_ERR_OUT_OF_RANGE` for the exact max-times-two call; implementation returns before assigning. Add a post-call sentinel assertion to the existing fixture. | **STRENGTHEN-EXISTING** |
| BR-21 | `ft_align_up_checked(..., nullptr)` returns `FT_ERR_INVALID_POINTER`, before validating alignment. | `basic_alignment.cpp` checks output pointer first; `test_basic_align_up_checked.cpp` has no null-output assertion. | **MISSING** |
| BR-22 | Strengthen the existing invalid-alignment assertion to also preserve a sentinel result. | `test_basic_align_up_checked.cpp` already directly asserts `FT_ERR_INVALID_ARGUMENT` for alignment 3; implementation returns before assignment. Add a post-call sentinel assertion to this same fixture. | **STRENGTHEN-EXISTING** |
| BR-23 | Strengthen the existing align-up overflow assertion to also preserve a sentinel result. | `test_basic_align_up_checked.cpp` already directly asserts `FT_ERR_OUT_OF_RANGE` for the exact max/2 call; implementation returns before assignment. Add a post-call sentinel assertion to this same fixture. | **STRENGTHEN-EXISTING** |

**Continuation subtotal:** 7 distinct scenarios — 1 COVERED (BR-17), 2 MISSING registrations (BR-19/21), and 4 STRENGTHEN-EXISTING assertions (BR-18/20/22/23). Final supplement count: **18 confirmed missing IDs** (16 prior + BR-19/21), plus **5 strengthen-existing** items (BR-15/18/20/22/23). Existing Basic allocation IDs FND-02a/b remain outside this supplement count.


