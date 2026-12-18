# Basic trim, predicate and tokenizer boundary cases

**Linux verification, 2026-12-18** — BTE-01–24 (24 new tests) passed. BTE-S01 now forces alternating tokenizer calls across threads. [Run details](../review_checkpoint.md#basic-test-progress)

The [Basic README](../../Modules/Basic/README.md) defines the trim direction and ASCII whitespace contract. The source and test comparisons below cover the remaining cases in these function families. Each ID denotes one test registration. Existing null-argument gaps BR-01–06 remain in [the earlier Basic review](basic_remaining.md).

## In-place ASCII trim

[basic_string_trim.cpp](../../Modules/Basic/basic_string_trim.cpp) implements left and right trimming and composes them in the combined entry point. The four trim bodies in [test_basic_ascii_utf8_trim.cpp](../../Test/Test/test_basic_ascii_utf8_trim.cpp) verify typical left, right and combined conversions and all three null outcomes. The remaining cases check the zero-length boundaries, directionality and unsigned classification. Use real mutable storage and assert the returned address equals its original start. For empty input, include one sentinel byte after the initial terminator and assert it is unchanged. For whitespace-only input, check the string becomes empty and the byte beyond the original terminator is untouched. No assertion depends on erased bytes between the new and old terminators.

| Case | Function | Input and expected result |
| --- | --- | --- |
| BTE-01 | `ft_strtrim_left_in_place` | Mutable empty string stays empty. |
| BTE-02 | `ft_strtrim_right_in_place` | Mutable empty string stays empty. |
| BTE-03 | `ft_strtrim_in_place` | Mutable empty string stays empty. |
| BTE-04 | `ft_strtrim_left_in_place` | Input containing all six ASCII whitespace characters becomes empty. |
| BTE-05 | `ft_strtrim_right_in_place` | Input containing all six ASCII whitespace characters becomes empty. |
| BTE-06 | `ft_strtrim_in_place` | Input containing all six ASCII whitespace characters becomes empty. |
| BTE-07 | `ft_strtrim_left_in_place` | `"hello  "` stays unchanged, including its trailing spaces. |
| BTE-08 | `ft_strtrim_right_in_place` | `"  hello"` stays unchanged, including its leading spaces. |
| BTE-09 | `ft_strtrim_in_place` | `"one two"` stays unchanged, including its interior separator. |
| BTE-10 | `ft_strtrim_left_in_place` | A space, the UTF-8 bytes for é and a trailing space become those same two bytes followed by a space. |
| BTE-11 | `ft_strtrim_right_in_place` | A leading space, the UTF-8 bytes for é and a trailing space become a space followed by those same two bytes. |
| BTE-12 | `ft_strtrim_in_place` | Whitespace outside the UTF-8 bytes for é is removed and both bytes are preserved. |

Use space, tab, LF, CR, vertical tab and form feed for the whitespace-only cases. Compare the non-ASCII cases by exact bytes using the valid sequence C3 A9. No locale selection is needed.

## Case-insensitive comparisons and predicates

[basic_string_predicates.cpp](../../Modules/Basic/basic_string_predicates.cpp) folds ASCII uppercase only and compares unsigned byte values. The test bodies in [test_basic_string_predicates.cpp](../../Test/Test/test_basic_string_predicates.cpp) cover a normal equality/order example, bound truncation, match and miss, empty patterns and selected null arguments. Check ordering signs, since callers need ordering rather than an implementation-specific difference magnitude.

| Case | Call | Expected result and targeted branch |
| --- | --- | --- |
| BTE-13 | `ft_strcasecmp` comparing first bytes C3 and 7F | Positive. This distinguishes unsigned ordering from sign extension on signed-char builds. Both input arrays are terminated. |
| BTE-14 | `ft_strcasecmp("a", "AB")` | Negative after the folded prefix matches and the left operand reaches NUL. |
| BTE-15 | `ft_strcasecmp("aB", "A")` | Positive after the folded prefix matches and the right operand reaches NUL. |
| BTE-16 | `ft_strncasecmp` comparing first bytes C3 and 7F with a bound of one | Positive. This covers the distinct bounded function's unsigned conversion. |
| BTE-17 | `ft_strncasecmp` with arrays `{'A', 0, 'x', 0}` and `{'a', 0, 'y', 0}` and bound three | Zero. The matched NUL ends the comparison before the different following bytes. |
| BTE-18 | `ft_strncasecmp("a", "AB", 2)` | Negative because the bound includes the terminating NUL on the shorter operand. |
| BTE-19 | `ft_str_starts_with("ab", "abc")` | False after matching the available prefix characters and reaching the subject terminator. |
| BTE-20 | `ft_str_ends_with("ab", "zab")` | False at the suffix-longer-than-subject guard, before calculating the comparison offset. |
| BTE-21 | `ft_str_ends_with("ab", "ab")` | True with the comparison offset exactly zero. |

## Tokenizer state

[basic_strtok.cpp](../../Modules/Basic/basic_strtok.cpp) keeps the cursor in thread-local state and consults the supplied delimiter set on each call. The reviewed bodies in [test_basic_strtok.cpp](../../Test/Test/test_basic_strtok.cpp) already verify delimiter-only input, leading and trailing delimiters, changing the delimiter set, reinitializing with a new input, an empty delimiter set and retry by supplying the original input after null delimiters. [test_basic_additional_coverage.cpp](../../Test/Test/test_basic_additional_coverage.cpp) independently covers delimiter-only input.

| Case | Setup | Expected result |
| --- | --- | --- |
| BTE-22 | Start reading a two-token buffer, then supply a distinct mutable empty string with a valid delimiter. | The empty call returns null. A following continuation also returns null, proving the new empty input replaced and cleared the old cursor. |
| BTE-23 | Tokenize `"alpha,,beta"` with comma delimiters. | The continuation points to the exact start of `beta` in the same buffer, skipping the empty field. |
| BTE-24 | Read the first token of `"alpha beta"`, then call with both arguments null. Restore only the delimiter argument on the next call. | The null-delimiter call returns null while the later continuation points to `beta`. The current null-delimiter guard returns before advancing the cursor. |

**Strengthen existing BTE-S01.** The current `test_basic_strtok_thread_local_state` starts two threads but each can complete its pair of calls before the other starts. Use ordered synchronization to require the sequence “first thread starts, second thread starts, first thread continues, second thread continues”. Keep both buffers alive and preserve the existing four token assertions. Ordering calls also prevents a data race between tokenizer calls in a build that mistakenly reverts the cursor to shared state. This modifies one existing registration.

**Locale evidence correction.** The default configuration enables locale helpers. The primary tests cover ordering, null-left and invalid locale, while `test_basic_additional_coverage.cpp` also asserts equality, null-right and reverse ordering under the same feature guard. This proves default source coverage and leaves native execution to the later validation phase.

## Count

24 new missing ordinary cases and one existing registration to strengthen. No historical missing row is retired. Scope is limited to the named Basic functions.
