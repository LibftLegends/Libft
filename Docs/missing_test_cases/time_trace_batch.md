# Time trace results

All 13 accepted trace cases passed on Windows and Linux. The six held stream failure cases remain outside this count.

## Verification

Both focused runs passed 16/16, including the three existing tests. The logs are build/regression_20261219/ttrace_windows.log and ttrace_linux.log. The Linux run used WSL with rebuilt trace sources and an existing archive for unchanged dependencies. The initial Windows run passed 12/16. The shared libstdc++ DLL bypassed the executable's CMA hooks for string allocations. Static linking made all four failures observable but caused four older failures and a parser crash in the wider run. That linker change was reverted. Test builds now use a distinct string traits type to instantiate trace string operations locally with the same character behavior. Production retains std::string. All 16 trace cases passed again in the [clock and timezone runs](time_clock_batch.md) with the normal linker settings.

| Plan | Regression | Passed on |
| --- | --- | --- |
| [TTR-01](time_trace_followup.md) | [`test_time_trace_null_path`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-02](time_trace_followup.md) | [`test_time_trace_missing_parent`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-03](time_trace_followup.md) | [`test_time_trace_duplicate_session`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-04](time_trace_followup.md) | [`test_time_trace_inactive_close`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-05](time_trace_followup.md) | [`test_time_trace_inactive_begin_event`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-06](time_trace_followup.md) | [`test_time_trace_inactive_end_event`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-07](time_trace_followup.md) | [`test_time_trace_inactive_instant`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-08](time_trace_followup.md) | [`test_time_trace_empty_stack`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-09](time_trace_followup.md) | [`test_time_trace_name_allocation`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-10](time_trace_followup.md) | [`test_time_trace_category_allocation`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-11](time_trace_followup.md) | [`test_time_trace_frame_allocation`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-12](time_trace_followup.md) | [`test_time_trace_instant_allocation`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
| [TTR-13](time_trace_followup.md) | [`test_time_trace_duration_allocation`](../../Test/Test/test_time_trace_failures.cpp) | Windows, Linux |
