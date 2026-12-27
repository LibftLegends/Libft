# Advanced transform and wide-conversion follow-up

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

Static Windows workspace audit of `Modules/Advanced/advanced_text_transform.cpp`, `advanced_wide.cpp`, `advanced_locale_casefold.cpp`, and `advanced_utf8.cpp`, compared with `advanced_core.md`, `advanced_utf8_grapheme.md`, and existing `FT_TEST` bodies. No source, tests, or builds were changed or run. Cross-prefix test bodies count when they directly call the Advanced API.

## Source-to-doc mapping

| Source/API group | Existing inventory and test evidence | Follow-up result |
|---|---|---|
| `adv_str_to_title_case`, `adv_str_to_snake_case`, `adv_str_to_camel_case`, `adv_str_normalize_whitespace` | `test_advanced_text_transform.cpp` covers normal output and null input for each helper and allocation failure for snake case. | ATF-01–04 cover empty nonnull inputs. ATF-09–11 cover the other three helpers' allocation-failure returns. |
| `adv_locale_casefold` | `advanced_core.md` marks success, null input, and invalid locale covered; `test_advanced_strings.cpp` and `test_basic_locale.cpp` provide direct Advanced calls. | Those cases are covered. The `length > 128` `std::string` path in `su_locale_casefold` is not exercised; see ATF-05. Locale-dependent environment behavior and allocation exceptions have no stable deterministic fixture in the reviewed test seam and are not counted. |
| `adv_utf16_to_utf8`, `adv_utf32_to_utf8` | `basic_remaining.md` records cross-prefix success, invalid/null inputs, and allocation failure. `test_basic_wstrlen.cpp` additionally checks UTF-16 batch boundaries and embedded zero bytes. | The isolated low surrogate and truncated high surrogate take distinct rejection paths with no direct assertion. See ATF-06/07. UTF-32 counted embedded-zero preservation is absent. See ATF-08. |
| `ft_utf8_to_utf16`, `ft_utf8_to_utf32` | Existing cases and gaps are enumerated in `basic_text_utf_numeric.md`, `basic_errno.md`, `basic_remaining.md`, `foundation_baseline.md`, and `foundation_fixture_review.md`. | Do not recount BTXT-07–10, BR-16a/b, or FND-02a/b here. |
| UTF-8 transforms and grapheme helpers | `advanced_utf8_grapheme.md` maps `advanced_utf8.cpp` to existing UTF transform/grapheme bodies and enumerates outstanding cases. | No additional unique missing case is registered here. Keep its aliases and held segmentation semantics as recorded there. |

## Verified missing cases

| ID | Atomic case | Fixture and expected assertion | Source/test basis |
|---|---|---|---|
| ATF-01 | Empty input to `adv_str_to_title_case` | Call with `""`; assert a nonnull allocated result equal to `""`, then `cma_free` it. | The function accepts nonnull input, allocates a one-byte result, and terminates it. Current transform tests use only nonempty inputs. |
| ATF-02 | Empty input to `adv_str_to_snake_case` | Call with `""`; assert a nonnull allocated empty result, then free it. | Same one-byte allocation path; current snake test is nonempty. |
| ATF-03 | Empty input to `adv_str_to_camel_case` | Call with `""`; assert a nonnull allocated empty result, then free it. | Same one-byte allocation path; current camel test is nonempty. |
| ATF-04 | Empty input to `adv_str_normalize_whitespace` | Call with `""`; assert a nonnull allocated empty result, then free it. | Same one-byte allocation path; current whitespace test is nonempty. |
| ATF-05 | Locale casefold input longer than the 128-byte stack buffer | Use an ASCII mixed-case input of 129 bytes with locale `"C"`; assert a nonnull result of length 129 with all ASCII letters folded, then destroy/delete the returned `ft_string`. | `su_locale_casefold` selects `std::string` only when length exceeds `sizeof(stack_buffer)` (128); current locale tests use short strings. |
| ATF-06 | UTF-16 isolated low surrogate rejection | Pass a counted one-unit array containing `0xDC00`; assert `adv_utf16_to_utf8` returns null. | `ft_utf16_decode_unit` has an explicit isolated-low-surrogate rejection. Current invalid-surrogate test uses a high surrogate. |
| ATF-07 | UTF-16 high surrogate at the end of the declared input | Use `{0xD800, 0xDC00}` and pass a count of one. Assert null. | The second array element lies outside the declared span. This checks the length guard independently of the non-low second-unit guard, which the existing two-unit test reaches with a counted NUL. |
| ATF-08 | UTF-32 counted embedded NUL preservation | Pass counted `{ 'A', 0, 'B' }` with length 3; assert result `size() == 3` and bytes `A, 0, B` at those offsets. | `adv_utf32_to_utf8` iterates the explicit count and appends buffered bytes with a counted length. UTF-16 has a cross-batch embedded-NUL test, but no UTF-32 equivalent. |
| ATF-09 | Title-case output allocation failure | Fail the single allocation for `adv_str_to_title_case("mix")`. Check one four-byte request failed and the wrapper returned null. | Own failure return after the shared allocation helper. |
| ATF-10 | Camel-case output allocation failure | Fail the single allocation for `adv_str_to_camel_case("a b")`. Check one four-byte request failed and the wrapper returned null. | Own failure return after the shared allocation helper. |
| ATF-11 | Whitespace normalization output allocation failure | Fail the single allocation for `adv_str_normalize_whitespace(" a ")`. Check one four-byte request failed and the wrapper returned null. | The buffer is sized from the input before collapsing whitespace. |

## Failure-fixture corrections

The existing `test_adv_text_transform_allocation_failure` invokes only `adv_str_to_snake_case("allocation failure")`. Add exact request-size and failure evidence for that wrapper's 19-byte buffer. The other helpers' failure tests have their own IDs above.

`test_basic_adv_utf16_to_utf8_late_growth_failure_releases_memory` in `test_basic_wstrlen.cpp` labels its second call as a late-growth failure but sets the global CMA allocation limit to 32. The source first creates a heap `ft_string` owner (`new (std::nothrow)`) before any append; the native x64 layout is 40 bytes per `advanced_core.md` AC-08 analysis, so that cap rejects the owner. The test therefore establishes owner-allocation failure and balance, not cleanup after append growth fails.

Prepare 128 counted ASCII units before enabling the controller. This input stays within the batch buffer and grows the string only in the final append. Arm failure for the first `TEST_CMA_FAILURE_REALLOCATE`. Capture one reallocation attempt, one allocation attempt for the owner, and zero remaining controller slots before ending the controller, then assert the result was null. The existing owner-allocation failure test remains separate.

## Count and unresolved contracts

This follow-up specifies **11 unique missing cases** (ATF-01–11) and two existing-body corrections. The text transforms use ASCII case mapping and the project's character predicates. `adv_locale_casefold` delegates to the selected `std::ctype<char>` facet. Non-ASCII folding and environment-selected locale behavior remain open. The UTF-16 and UTF-32 conversion APIs report conversion and allocation failure through a null result.
