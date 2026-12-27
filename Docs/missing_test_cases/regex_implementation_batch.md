# Regex regression coverage

The 72 planned behaviors are covered by 71 new registrations and one pre-existing standalone locale check verified separately on Windows. The four older registrations and all new ones passed on Windows and Ubuntu (75/75 in regex_after_assign.log and regex_posix.log). The Ubuntu executable linked current Regex, string, allocator, abort and runner sources with the existing archive. The Windows locale check used static libstdc++ (regex_locale.log).

The unfiltered Windows suite passed **17,911/17,911** (build/regression_20261219/regex_batch_all_complete.log) with 1,389 linked test objects. This verifies the 71 new Regex registrations and assignment-owned lifecycle guards alongside all older tests.

## Lifecycle and output preservation

The caller initializes output and checks the result. The wrapper checks null pointers and delegates lifecycle enforcement to the string assignment. REG-O14 and REG-L01 verify valid replacements abort for fresh and destroyed outputs. REG-B13 now verifies malformed syntax returns before assignment on destroyed output. The three tests failed against the old state check (72/75 in regex_before_assign.log). This supersedes the earlier conflicting requirements for a wrapper abort or an uninitialized error return.

REG-O08 and REG-O10 now check count preservation on invalid arguments and malformed patterns. REG-BS01 checks all slots on insufficient capacity and the unmatched group's start index on success. These strengthen [two existing tests](../../Test/Test/test_regex_count_matches.cpp). REG-O09 was already covered.

## Error injection

The test-only thread-local hook selects an exact operation before throwing. The insertion path stages a compiled copy before swapping it into the cache. REG-R01 denies a real CMA reallocation during final output assignment. The separate [native match check](../../Test/Efficiency/Standalone/check_regex_match_allocation.cpp) confirmed that Windows routed a 96-byte allocation through CMA at the match stage and successfully retried after lifting the cap (regex_allocator.log). The request size is an observation for this build. The exception tests do not assume that copying a compiled expression allocates.

## Case index

| Plan | Test |
| --- | --- |
| [REG-A01](regex_owner_broader_followup.md) | [test_regex_replace_aliased_text](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-A02](regex_owner_broader_followup.md) | [test_regex_replace_aliased_replacement](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-A03](regex_owner_broader_followup.md) | [test_regex_replace_aliased_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B01](regex_behavior_broader_followup.md) | [test_regex_validate_empty](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B02](regex_behavior_broader_followup.md) | [test_regex_empty_full_match](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B03](regex_behavior_broader_followup.md) | [test_regex_partial_text](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B04](regex_behavior_broader_followup.md) | [test_regex_empty_search](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B05](regex_behavior_broader_followup.md) | [test_regex_count_noncapturing](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B06](regex_behavior_broader_followup.md) | [test_regex_capture_empty_participant](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B07](regex_behavior_broader_followup.md) | [test_regex_capture_byte_offset](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B08](regex_behavior_broader_followup.md) | [test_regex_capture_zero_capacity](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B09](regex_behavior_broader_followup.md) | [test_regex_capture_unused_slot](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-B10](regex_behavior_broader_followup.md) | [test_regex_replace_no_match](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B11](regex_behavior_broader_followup.md) | [test_regex_replace_erase_all](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B12](regex_behavior_broader_followup.md) | [test_regex_replace_literal_dollar](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-B13](regex_behavior_broader_followup.md) | [test_regex_replace_compile_error_precedes_assignment](../../Test/Test/test_regex_output_lifecycle.cpp) |
| [REG-C01](regex_behavior_broader_followup.md) | [test_regex_cache_equal_contents](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-C02](regex_behavior_broader_followup.md) | [test_regex_cache_longer_prefix](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-C03](regex_behavior_broader_followup.md) | [test_regex_cache_second_slot](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-C04](regex_behavior_broader_followup.md) | [test_regex_cache_evicted](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-C05](regex_behavior_broader_followup.md) | [Standalone locale check](../../Test/Efficiency/Standalone/check_regex_locale.cpp) |
| [REG-F01](regex_fault_boundary_followup.md) | [test_regex_denied_cold_compile](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F02](regex_fault_boundary_followup.md) | [test_regex_denied_cache_hit](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F03](regex_fault_boundary_followup.md) | [test_regex_denied_cache_insert](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F05](regex_fault_boundary_followup.md) | [test_regex_denied_match](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F06](regex_fault_boundary_followup.md) | [test_regex_denied_search](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F07a](regex_fault_boundary_followup.md) | [test_regex_denied_iterator_start](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F07b](regex_fault_boundary_followup.md) | [test_regex_denied_iterator_advance](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F08](regex_fault_boundary_followup.md) | [test_regex_denied_replace](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F09](regex_fault_boundary_followup.md) | [test_regex_denied_capture](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F10](regex_fault_boundary_followup.md) | [test_regex_denied_counted_compile](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F11](regex_fault_boundary_followup.md) | [test_regex_unexpected_compile](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F12](regex_fault_boundary_followup.md) | [test_regex_unexpected_match](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F13](regex_fault_boundary_followup.md) | [test_regex_unexpected_search](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F14](regex_fault_boundary_followup.md) | [test_regex_unexpected_advance](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F15](regex_fault_boundary_followup.md) | [test_regex_unexpected_replace](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-F16](regex_fault_boundary_followup.md) | [test_regex_unexpected_capture](../../Test/Test/test_regex_operation_failures.cpp) |
| [REG-G01](regex_behavior_broader_followup.md) | [test_regex_positive_ahead_matches](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-G02](regex_behavior_broader_followup.md) | [test_regex_positive_ahead_rejects](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-G03](regex_behavior_broader_followup.md) | [test_regex_negative_ahead_matches](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-G04](regex_behavior_broader_followup.md) | [test_regex_negative_ahead_rejects](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-G05](regex_behavior_broader_followup.md) | [test_regex_validate_lookbehind](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-G06](regex_behavior_broader_followup.md) | [test_regex_validate_negative_lookbehind](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-G07](regex_behavior_broader_followup.md) | [test_regex_anchor_start](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-G08](regex_behavior_broader_followup.md) | [test_regex_anchor_end](../../Test/Test/test_regex_matching_boundaries.cpp) |
| [REG-L01](regex.md) | [test_regex_replace_destroyed_assignment_aborts](../../Test/Test/test_regex_output_lifecycle.cpp) |
| [REG-O01](regex.md) | [test_regex_validate_invalid](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O02](regex.md) | [test_regex_match_null_text](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O03](regex.md) | [test_regex_match_null_output](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O04](regex.md) | [test_regex_search_null_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O05](regex.md) | [test_regex_search_null_text](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O06](regex.md) | [test_regex_search_null_output](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O07](regex.md) | [test_regex_search_malformed](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O11](regex.md) | [test_regex_replace_null_replacement](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O12](regex.md) | [test_regex_replace_null_text](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O13](regex.md) | [test_regex_replace_null_output](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O14](regex.md) | [test_regex_replace_fresh_assignment_aborts](../../Test/Test/test_regex_output_lifecycle.cpp) |
| [REG-O15](regex.md) | [test_regex_replace_invalid_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O16](regex.md) | [test_regex_count_null](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O17](regex.md) | [test_regex_capture_count_null_output](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O18](regex.md) | [test_regex_count_malformed](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O19](regex.md) | [test_regex_capture_null_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O20](regex.md) | [test_regex_capture_null_text](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O21](regex.md) | [test_regex_capture_null_storage](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O22](regex.md) | [test_regex_capture_null_count](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O23](regex.md) | [test_regex_capture_invalid_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O24](regex.md) | [test_regex_capture_not_found](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O25](regex.md) | [test_regex_match_null_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O26](regex.md) | [test_regex_validate_null](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O27](regex.md) | [test_regex_replace_null_pattern](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-O28](regex.md) | [test_regex_search_no_match](../../Test/Test/test_regex_argument_guards.cpp) |
| [REG-R01](regex_owner_broader_followup.md) | [test_regex_replace_growth_denied](../../Test/Test/test_regex_replacement_growth.cpp) |
