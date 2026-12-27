# Debug regression results

All **24 planned Debug cases** have independent tests. Thirteen exercise public state, diagnostics and native argument or capacity boundaries. Six isolate symbolization and fallback decisions with a scripted backend, one verifies recovery using the native backend and four capture stderr. The seven separately assigned Compatebility cases remain outside this count. Unknown addresses and concurrent access to shared Debug state are still unspecified.

## Verification

The native Windows run passed **27/27** including the three earlier Windows tests (build/regression_20261219/debug_cases.log). The Linux-only frame order case was excluded by its platform guard. Debug passed a production syntax check without test hooks.

## Case index

| Case | Registration |
| --- | --- |
| DB-Q01 | [`test_debug_enable_resets_error`](../../Test/Test/test_debug_public.cpp) |
| DB-Q02 | [`test_debug_enable_twice_resets_error`](../../Test/Test/test_debug_public.cpp) |
| DB-Q03 | [`test_debug_disable_resets_error`](../../Test/Test/test_debug_public.cpp) |
| DB-Q04 | [`test_debug_disable_twice_resets_error`](../../Test/Test/test_debug_public.cpp) |
| DB-Q05 | [`test_debug_symbolize_null_address`](../../Test/Test/test_debug_public.cpp) |
| DB-Q06 | [`test_debug_symbolize_null_symbol`](../../Test/Test/test_debug_public.cpp) |
| DB-Q07 | [`test_debug_symbolize_null_location`](../../Test/Test/test_debug_public.cpp) |
| DB-Q08 | [`test_debug_symbolize_zero_symbol_capacity`](../../Test/Test/test_debug_public.cpp) |
| DB-Q09 | [`test_debug_symbolize_zero_location_capacity`](../../Test/Test/test_debug_public.cpp) |
| DB-Q10 | [`test_debug_symbolize_one_byte_symbol`](../../Test/Test/test_debug_public.cpp) |
| DB-Q11 | [`test_debug_symbolize_one_byte_location`](../../Test/Test/test_debug_public.cpp) |
| DB-Q12 | [`test_debug_last_error_after_invalid_address`](../../Test/Test/test_debug_public.cpp) |
| DB-Q13 | [`test_debug_error_string_after_invalid_address`](../../Test/Test/test_debug_public.cpp) |
| DB-S01 | [`test_debug_empty_location_fallback`](../../Test/Test/test_debug_script.cpp) |
| DB-S02 | [`test_debug_truncated_symbol_fallback`](../../Test/Test/test_debug_script.cpp) |
| DB-S03 | [`test_debug_system_error_no_fallback`](../../Test/Test/test_debug_script.cpp) |
| DB-S04 | [`test_debug_native_location_has_priority`](../../Test/Test/test_debug_script.cpp) |
| DB-S05 | [`test_debug_other_address_no_fallback`](../../Test/Test/test_debug_script.cpp) |
| DB-S06 | [`test_debug_formatter_failure`](../../Test/Test/test_debug_script.cpp) |
| DB-S07 | [`test_debug_success_replaces_previous_error`](../../Test/Test/test_debug_public.cpp) |
| DT-F01 | [`test_debug_trace_null_is_silent`](../../Test/Test/test_debug_trace.cpp) |
| DT-F02 | [`test_debug_trace_empty_newline`](../../Test/Test/test_debug_trace.cpp) |
| DT-F03 | [`test_debug_trace_literal_percent`](../../Test/Test/test_debug_trace.cpp) |
| DT-F04 | [`test_debug_stack_trace_noop`](../../Test/Test/test_debug_trace.cpp) |
