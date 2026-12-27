# Advanced module review

[Updated Windows verification and case index](advanced_case_index.md) covers 82 Advanced and eight System_utils locale cases. The original review or batch notes follow.

The six follow-ups and the core inventory map the 20 [compiled sources](../../mk/modules/Advanced.mk) to public behavior and test bodies. This pass specifies 13 more ordinary cases and three existing-body corrections. The audit is static on the native Windows workspace.

## Result construction and rollback

Use the CMA failure controller around the single call under test. Prepare inputs, warm any shared runtime before arming the fixture, and snapshot counters and live slots before ending it. For direct allocation failures, capture the CMA failure marker and confirm its request size and failure reason. For reallocation failures, require the expected attempt number and record the request at the reallocation callback if the existing counter alone cannot distinguish the intended branch.

| ID | Independent case | Fixture and assertions |
|---|---|---|
| ADV-R01 | `adv_to_string` result-data allocation fails | Format the integer `12345`. Allow owner allocation, fail the first string-data reallocation in `initialize(const char *)`, and assert null with one owner allocation attempt, one reallocation attempt, and zero remaining slots. All six overloads share this construction helper. The existing failure body sets a cap of 1 and rejects the owner. |
| ADV-R02 | `adv_locale_casefold` owner allocation fails | With a short valid input and locale `"C"`, fail the first allocation. Verify null, a failed `sizeof(ft_string)` request, zero reallocation attempts, and zero remaining slots. |
| ADV-R03 | `adv_locale_casefold` short output assignment fails | Warm the classic locale before injection. Use `"MiXeD"` and fail the first reallocation after owner allocation. Assert null and release of the wrapper-owned string. The short temporary is stack-backed, so only the result owner should have allocated before the failure. |
| ADV-R04 | `adv_locale_casefold` long temporary allocation fails | Use a 129-byte input and warmed classic locale. Allow the wrapper owner, then deny the allocation for the temporary string. Verify the failed request is at least 130 bytes, output reallocation was never attempted, and the wrapper released its owner. This adds owner-cleanup coverage to the lower-level SHL-16 scenario. |
| ADV-R05 | `adv_locale_casefold` long output assignment fails | Use the same input but allow both the owner and the temporary string, then fail the first result reallocation. Verify both allocations occurred ahead of the failure, the wrapper returns null, and neither allocation remains. SHL-17 uses caller-owned output and checks that its value survives. |
| ADV-R06 | `adv_utf16_to_utf8` in-loop batch append fails | Pass 256 counted ASCII units. The converter flushes the first 252 bytes before processing the 253rd unit. Fail that first reallocation and assert null and owner cleanup. The corrected existing UTF-16 test in [the transform follow-up](advanced_transform_followup.md) uses 128 units and exercises final append instead. |
| ADV-R07 | `adv_utf32_to_utf8` in-loop batch append fails | Pass 256 counted ASCII units and fail the first reallocation during the in-loop flush. Verify owner creation preceded the failure and the wrapper returns null with zero slots. |
| ADV-R08 | `adv_utf32_to_utf8` final append fails | Pass 128 counted ASCII units so no in-loop flush occurs. Fail final append reallocation after owner allocation. Verify null with the owner released. |

## Integer formatting

| ID | Independent case | Fixture and assertions |
|---|---|---|
| ADV-R09 | `adv_itoa(0)` allocation failure | Fail the zero-specific two-byte request. Verify null and the failed request size. The existing failure body calls `adv_itoa(123)` and reaches a different allocation site. |
| ADV-R10 | `adv_itoa` at the positive signed limit | Verify `FT_INT32_MAX` returns the owned string `"2147483647"`. The existing boundary body checks only the minimum. |
| ADV-R11 | `adv_itoa_base` at zero | Convert zero in base 16. Verify an owned `"0"`. This exercises the zero branch of the digit count. |
| ADV-R12 | `adv_itoa_base` at the negative signed limit | Convert `FT_INT32_MIN` in base 16. Verify the unsigned magnitude representation `"80000000"` with no sign. The base-2 `-10` body does not exercise the magnitude limit. |
| ADV-R13 | `adv_itoa_base` at the positive signed limit | Convert `FT_INT32_MAX` in base 10. Verify the owned string `"2147483647"`. |

Strengthen `test_adv_to_string_allocation_failure` to capture a failed `sizeof(ft_string)` owner request. Strengthen `test_adv_itoa_allocation_failure` and `test_adv_itoa_base_allocation_failure` to capture their exact four-byte and three-byte output requests. The current bodies verify null but omit evidence of which request the cap rejected. These are three corrections to existing bodies.

## Module review cross-reference

| Build sources | Source and test-body review |
|---|---|
| `advanced_calloc.cpp`, `advanced_strdup.cpp`, `advanced_strndup.cpp`, `advanced_memdup.cpp`, `advanced_string.cpp` | [Allocation helpers and hash](advanced_allocation_helpers.md), [core census](advanced_core.md) |
| `advanced_atoi.cpp` | [Numeric conversion follow-up](advanced_numeric_followup.md) |
| `advanced_to_string.cpp`, `advanced_itoa.cpp`, `advanced_itoa_base.cpp` | [Result construction and integer formatting](#result-construction-and-rollback), [core census](advanced_core.md) |
| `advanced_strjoin.cpp`, `advanced_strjoin_multiple.cpp`, `advanced_split.cpp`, `advanced_strtrim.cpp`, `advanced_substr.cpp` | [Core census](advanced_core.md), [join and range follow-up](advanced_join_range_followup.md) |
| `advanced_join_format.cpp`, `advanced_span_to_string.cpp` | [Core census and exact allocation sequencing](advanced_core.md) |
| `advanced_locale_casefold.cpp`, `advanced_text_transform.cpp`, `advanced_wide.cpp` | [Transform and wide-conversion follow-up](advanced_transform_followup.md), [result construction and rollback](#result-construction-and-rollback), [lower-level locale evidence](system_utils_health_locale.md#locale-helpers), [reverse-conversion cases](basic_text_utf_numeric.md) |
| `advanced_utf8.cpp` | [UTF-8 transform and grapheme review](advanced_utf8_grapheme.md), [foundation aliases](foundation_baseline.md#advanced--4-missing-2-provisional) |

The checked inputs to `adv_to_string` fit its fixed formatting buffers on the reviewed target. The negative and oversize `snprintf` returns remain pending a controllable formatting seam. The broader review also preserves the held destroyed-vector contract, mapping callback index limit, and malformed-lookahead and output-state issues. Test implementations, source fixes, and native Windows verification remain pending.
