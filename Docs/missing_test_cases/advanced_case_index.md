# Advanced case index and System_utils locale results

All **82 accepted Advanced cases** have unique registrations. The [first batch](advanced_implementation_batch.md) supplied 77 of these, with eight additional checks strengthening existing coverage. Five new cases cover four lifecycle guards and ADV-R04. The [eight System_utils locale cases](system_utils_health_locale.md) count separately. The Windows Advanced and locale selection passed **182/182** and repeated successfully five times (advanced_locale_final.log and advanced_locale_repeat_1.log through advanced_locale_repeat_5.log in build/regression_20261219).

## Verification

The final unfiltered Windows run passed **17,722/17,722** (build/regression_20261219/advanced_all_complete.log), including the older tests and the unchanged pathfinding deadline. The 201 additions since 17,521 are 70 Printf, 118 Compression, five Advanced and eight System_utils locale registrations. The linked object list matched all 1,375 test sources selected by the Windows graph with the template sample and four optional OpenSSL sources excluded.

- [Vector join](../../Modules/Advanced/advanced_join_format.cpp) rejects fresh and destroyed arguments before allocating the result or calling size. The string hash guard runs through the string accessor. Separate child processes verified SIGABRT and the method and state diagnostic for each of the four cases (advanced_lifecycle_probe.log).
- [Locale folding](../../Modules/System_utils/System_utils_locale.cpp) uses an owned array for the long temporary so Libft can observe allocation even when the standard library manages string storage separately. The wrapper denies the 130-byte request after owner allocation and the subsequent output allocation in separate tests. The direct tests distinguish the 130-byte temporary from the 259-byte growth request and verify unchanged prior output and a successful retry. Both changed library files passed production syntax checks.
- A synthetic collation facet caused a Windows process exit in the initial fixture. The replacement uses the supported C locale with thread-local selectors. The fixture records the requested name and construction count. SHL-12 supplies a C environment locale because the machine rejected its ambient locale. SHL-13 throws a controlled runtime error to exercise fallback. SHL-18 checks separate cache names, one construction per thread and repeated use after the second thread exits. This tests caching and lifetime with classic facets. It does not establish language-specific collation on this machine. The [existing cache test](../../Test/Test/test_system_utils_locale.cpp) now requires an observed named-cache construction (SHL-S02).
- ADV-UTF-07, ADV-UTF-08 and ADV-UTF-12 represent FND-04c.1, FND-04c.2 and FND-04e.1 once each. The two segmentation questions remain outside the approved inventory. The malformed-input test does not impose a new output-pointer postcondition.

## Advanced registrations

| Plan | Registration | Batch |
| --- | --- | --- |
| [AC-01](advanced_core.md) | [`test_advanced_strjoin_null_second`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AC-02](advanced_core.md) | [`test_advanced_strjoin_multiple_denied_length_cache`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-03](advanced_core.md) | [`test_advanced_strjoin_vector_null_separator`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AC-04](advanced_core.md) | [`test_advanced_join_fresh_argument`](../../Test/Test/test_advanced_argument_lifecycle.cpp) | Current |
| [AC-05](advanced_core.md) | [`test_advanced_split_empty_input`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AC-08](advanced_core.md) | [`test_advanced_span_to_string_denied_growth`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-09](advanced_core.md) | [`test_advanced_strjoin_vector_denied_owner`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-10](advanced_core.md) | [`test_advanced_strjoin_vector_denied_separator`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-11](advanced_core.md) | [`test_advanced_strjoin_vector_denied_element`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-12](advanced_core.md) | [`test_advanced_format_denied_owner`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-13](advanced_core.md) | [`test_advanced_format_denied_data`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AC-14](advanced_core.md) | [`test_advanced_join_destroyed_argument`](../../Test/Test/test_advanced_argument_lifecycle.cpp) | Current |
| [ADV-AL-01](advanced_allocation_helpers.md) | [`test_advanced_span_dup_embedded_null`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-AL-02](advanced_allocation_helpers.md) | [`test_advanced_span_dup_rejects_size_overflow`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-AL-03](advanced_allocation_helpers.md) | [`test_advanced_strndup_exact_bound`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-AL-04](advanced_allocation_helpers.md) | [`test_advanced_strndup_stops_at_terminator`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-AL-05](advanced_allocation_helpers.md) | [`test_advanced_memdup_normalizes_zero_length`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-AL-06](advanced_allocation_helpers.md) | [`test_advanced_memdup_denied_zero_length`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-AL-07](advanced_allocation_helpers.md) | [`test_advanced_strmapi_denied_before_callback`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-AL-08](advanced_allocation_helpers.md) | [`test_advanced_hash_string31_stops_at_embedded_null`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-AL-L01](advanced_allocation_helpers.md) | [`test_advanced_hash_fresh_argument`](../../Test/Test/test_advanced_argument_lifecycle.cpp) | Current |
| [ADV-AL-L02](advanced_allocation_helpers.md) | [`test_advanced_hash_destroyed_argument`](../../Test/Test/test_advanced_argument_lifecycle.cpp) | Current |
| [ADV-R01](advanced_module_review.md) | [`test_advanced_to_string_data_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R02](advanced_module_review.md) | [`test_advanced_casefold_owner_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R03](advanced_module_review.md) | [`test_advanced_casefold_short_output_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R04](advanced_module_review.md) | [`test_advanced_casefold_long_temporary_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Current |
| [ADV-R05](advanced_module_review.md) | [`test_advanced_casefold_long_output_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R06](advanced_module_review.md) | [`test_advanced_utf16_batch_append_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R07](advanced_module_review.md) | [`test_advanced_utf32_batch_append_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R08](advanced_module_review.md) | [`test_advanced_utf32_final_append_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R09](advanced_module_review.md) | [`test_advanced_itoa_zero_denied`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ADV-R10](advanced_module_review.md) | [`test_advanced_itoa_maximum`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-R11](advanced_module_review.md) | [`test_advanced_itoa_base_zero`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-R12](advanced_module_review.md) | [`test_advanced_itoa_base_minimum_hex`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-R13](advanced_module_review.md) | [`test_advanced_itoa_base_maximum_decimal`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ADV-UTF-02a](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_stray_byte`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-02b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_truncated_sequence`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-03a](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_null_input`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-03b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_null_output`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-03c](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_null_hook`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-04b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_combining_range_1ab0`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-04c](advanced_utf8_grapheme.md) | [`test_advanced_utf8_combining_range_1dc0`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-04d](advanced_utf8_grapheme.md) | [`test_advanced_utf8_combining_range_20d0`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-04e](advanced_utf8_grapheme.md) | [`test_advanced_utf8_combining_range_fe20`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-05](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_alloc_denied_request`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-06](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_alloc_stray_byte`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-06a](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_alloc_null_input`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-06b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_alloc_null_output`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-06c](advanced_utf8_grapheme.md) | [`test_advanced_utf8_transform_alloc_null_hook`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-07](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_at_end`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-08](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_past_end`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-09](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_stray_byte`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-12](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_denied_request`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-13a](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_at_end`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-13b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_past_end`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14a](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_null_input`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14b](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_null_index`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14c](advanced_utf8_grapheme.md) | [`test_advanced_utf8_next_grapheme_null_output`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14d](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_null_input`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14e](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_null_index`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [ADV-UTF-14f](advanced_utf8_grapheme.md) | [`test_advanced_utf8_duplicate_grapheme_null_output`](../../Test/Test/test_advanced_utf8_boundaries.cpp) | Earlier |
| [AJR-01](advanced_join_range_followup.md) | [`test_advanced_strtrim_denied_request`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AJR-02](advanced_join_range_followup.md) | [`test_advanced_substr_denied_request`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AJR-03](advanced_join_range_followup.md) | [`test_advanced_substr_at_terminator_empty_result`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AN-01](advanced_numeric_followup.md) | [`test_advanced_atoi_negative`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AN-02](advanced_numeric_followup.md) | [`test_advanced_atoi_zero`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AN-03](advanced_numeric_followup.md) | [`test_advanced_atoi_minimum`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AN-04](advanced_numeric_followup.md) | [`test_advanced_atoi_maximum`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [AN-05](advanced_numeric_followup.md) | [`test_advanced_atoi_rejects_underflow_before_allocation`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [AN-06](advanced_numeric_followup.md) | [`test_advanced_atoi_rejects_overflow_before_allocation`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ATF-01](advanced_transform_followup.md) | [`test_advanced_str_to_title_case_empty_result`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-02](advanced_transform_followup.md) | [`test_advanced_str_to_snake_case_empty_result`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-03](advanced_transform_followup.md) | [`test_advanced_str_to_camel_case_empty_result`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-04](advanced_transform_followup.md) | [`test_advanced_str_normalize_whitespace_empty_result`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-05](advanced_transform_followup.md) | [`test_advanced_casefold_past_stack_buffer`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-06](advanced_transform_followup.md) | [`test_advanced_utf16_isolated_low_surrogate`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-07](advanced_transform_followup.md) | [`test_advanced_utf16_pair_outside_count`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-08](advanced_transform_followup.md) | [`test_advanced_utf32_counted_embedded_null`](../../Test/Test/test_advanced_string_boundaries.cpp) | Earlier |
| [ATF-09](advanced_transform_followup.md) | [`test_advanced_str_to_title_case_denied_request`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ATF-10](advanced_transform_followup.md) | [`test_advanced_str_to_camel_case_denied_request`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [ATF-11](advanced_transform_followup.md) | [`test_advanced_str_normalize_whitespace_denied_request`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |
| [FND-05b](advanced_core.md) | [`test_advanced_split_rolls_back_first_token`](../../Test/Test/test_advanced_allocation_rollback.cpp) | Earlier |

## System_utils locale registrations

| Plan | Registration |
| --- | --- |
| [SHL-11](system_utils_health_locale.md) | [`test_system_utils_locale_null_right`](../../Test/Test/test_system_utils_locale_selection.cpp) |
| [SHL-12](system_utils_health_locale.md) | [`test_system_utils_locale_environment_empty_name`](../../Test/Test/test_system_utils_locale_selection.cpp) |
| [SHL-13](system_utils_health_locale.md) | [`test_system_utils_locale_environment_fallback`](../../Test/Test/test_system_utils_locale_selection.cpp) |
| [SHL-14](system_utils_health_locale.md) | [`test_system_utils_locale_stack_capacity`](../../Test/Test/test_system_utils_locale_growth.cpp) |
| [SHL-15](system_utils_health_locale.md) | [`test_system_utils_locale_above_stack`](../../Test/Test/test_system_utils_locale_growth.cpp) |
| [SHL-16](system_utils_health_locale.md) | [`test_system_utils_locale_temporary_failure`](../../Test/Test/test_system_utils_locale_growth.cpp) |
| [SHL-17](system_utils_health_locale.md) | [`test_system_utils_locale_output_failure`](../../Test/Test/test_system_utils_locale_growth.cpp) |
| [SHL-18](system_utils_health_locale.md) | [`test_system_utils_locale_distinct_thread_caches`](../../Test/Test/test_system_utils_locale_selection.cpp) |
