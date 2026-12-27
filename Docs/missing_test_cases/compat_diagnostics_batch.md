# Stack traces and syslog regression results

The [diagnostics inventory](compat_diagnostics.md) and [seven compatibility cases from the Debug follow-up](debug_trace_followup.md#compatibility-ownership) have 40 new registrations. The checkpoint credits 37 verified cases. CDI-10, CDI-11 and CDI-24 passed in simulation and still require native macOS runs. Four aliases in the follow-up and three strengthened bodies add no registrations.

The unfiltered Windows suite passed **18,390/18,390** (build/regression_20261219/native_diag_batch_all_complete.log) with 1,433 linked test objects, including 15 new Windows diagnostics tests and all older registrations.

## Verification

- Windows passed 17/17 including 15 new cases. A fresh process isolates DbgHelp initialization and the executable cache. The concurrency fixture warms one executable entry, then checks one helper invocation and 32 DLL lookups across two threads.
- Linux passed 31/31 under Ubuntu on WSL including 27 new cases. The helper fixtures use temporary streams, instrumented descriptor ownership, real spawn action setup and a scripted process result. The syslog fixture records native arguments without sending messages to the system log.
- The macOS branch passed 13/13 in a Linux build selecting that branch and substituting native symbol lookups. Ten of these cases also ran against the Linux adapter.
- Production syntax checks passed with the hooks disabled on Windows and Linux. Focused logs are in build/regression_20261219/diagnostic_windows.log, diagnostic_linux.log and diagnostic_sim.log.

## Strengthened tests

| Plan | Registration | Added evidence |
| --- | --- | --- |
| CDI-S01 | [`test_debug_stack_trace_print_preserves_order_across_batches`](../../Test/Test/test_debug_symbolization.cpp) | Exact raw representation of frame three |
| CDI-S02 | [`test_debug_symbolize_address_handles_cached_and_dll_frames_concurrently`](../../Test/Test/test_debug_symbolization.cpp) | Cache and DLL lookup counts |
| CDI-S03 | [`test_logger_syslog_owns_configured_identifier`](../../Test/Test/test_logger_syslog.cpp) | Identifier observed during the write after caller mutation |

## New cases

| Plan | Regression | Coverage |
| --- | --- | --- |
| [CDI-01](compat_diagnostics.md) | [`test_cmp_diagnostic_null_storage`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows, Linux |
| [CDI-02](compat_diagnostics.md) | [`test_cmp_diagnostic_empty_storage`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows, Linux |
| [CDI-03](compat_diagnostics.md) | [`test_cmp_diagnostic_skip_limit`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Linux |
| [CDI-04](compat_diagnostics.md) | [`test_cmp_diagnostic_capped_capture`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Linux |
| [CDI-05](compat_diagnostics.md) | [`test_cmp_diagnostic_all_skipped`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Linux |
| [CDI-06](compat_diagnostics.md) | [`test_cmp_diagnostic_no_frames`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Linux |
| [CDI-07](compat_diagnostics.md) | [`test_cmp_diagnostic_native_capacity_limit`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
| [CDI-08](compat_diagnostics.md) | [`test_cmp_diagnostic_native_skip_limit`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
| [CDI-09](compat_diagnostics.md) | [`test_cmp_diagnostic_empty_trace`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows, Linux |
| [CDI-10](compat_diagnostics.md) | [`test_cmp_diagnostic_mac_raw_lines`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | macOS simulation |
| [CDI-11](compat_diagnostics.md) | [`test_cmp_diagnostic_mac_release_symbols`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | macOS simulation |
| [CDI-12](compat_diagnostics.md) | [`test_cmp_diagnostic_missing_module`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-13](compat_diagnostics.md) | [`test_cmp_diagnostic_pipe_failure`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-14](compat_diagnostics.md) | [`test_cmp_diagnostic_stream_failure`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-15](compat_diagnostics.md) | [`test_cmp_diagnostic_actions_failure`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-16](compat_diagnostics.md) | [`test_cmp_diagnostic_duplicate_failure`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-17](compat_diagnostics.md) | [`test_cmp_diagnostic_missing_helper`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-18](compat_diagnostics.md) | [`test_cmp_diagnostic_missing_location`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-19](compat_diagnostics.md) | [`test_cmp_diagnostic_long_symbol`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-20](compat_diagnostics.md) | [`test_cmp_diagnostic_interrupted_wait`](../../Test/Test/test_cmp_diagnostic_linux.cpp) | Linux |
| [CDI-21](compat_diagnostics.md) | [`test_cmp_diagnostic_initialization_failure`](../../Test/Test/test_cmp_diagnostic_windows.cpp) | Windows |
| [CDI-22](compat_diagnostics.md) | [`test_cmp_diagnostic_dll_raw_address`](../../Test/Test/test_cmp_diagnostic_windows.cpp) | Windows |
| [CDI-23](compat_diagnostics.md) | [`test_cmp_diagnostic_incomplete_helper`](../../Test/Test/test_cmp_diagnostic_windows.cpp) | Windows |
| [CDI-24](compat_diagnostics.md) | [`test_cmp_diagnostic_mac_single_underscore`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | macOS simulation |
| [CDI-25](compat_diagnostics.md) | [`test_cmp_diagnostic_unsupported_syslog`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Windows |
| [CDI-26](compat_diagnostics.md) | [`test_cmp_diagnostic_initial_allocation`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-27](compat_diagnostics.md) | [`test_cmp_diagnostic_failed_replacement`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-28](compat_diagnostics.md) | [`test_cmp_diagnostic_default_open`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-29](compat_diagnostics.md) | [`test_cmp_diagnostic_repeat_default`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-30](compat_diagnostics.md) | [`test_cmp_diagnostic_equal_identifiers`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-31](compat_diagnostics.md) | [`test_cmp_diagnostic_replace_with_default`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-32](compat_diagnostics.md) | [`test_cmp_diagnostic_reopen_identifier`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [CDI-33](compat_diagnostics.md) | [`test_cmp_diagnostic_literal_percent`](../../Test/Test/test_cmp_diagnostic_syslog.cpp) | Linux |
| [DT-F08](debug_trace_followup.md) | [`test_cmp_diagnostic_exact_capture`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Linux |
| [DT-F10](debug_trace_followup.md) | [`test_cmp_diagnostic_null_stream`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows, Linux |
| [DT-F11](debug_trace_followup.md) | [`test_cmp_diagnostic_null_frames`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows, Linux |
| [DT-F12](debug_trace_followup.md) | [`test_cmp_diagnostic_windows_short_capture`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
| [DT-F13](debug_trace_followup.md) | [`test_cmp_diagnostic_raw_frame`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
| [DT-F14](debug_trace_followup.md) | [`test_cmp_diagnostic_located_frame`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
| [DT-F15](debug_trace_followup.md) | [`test_cmp_diagnostic_symbol_only`](../../Test/Test/test_cmp_diagnostic_capture.cpp) | Windows |
