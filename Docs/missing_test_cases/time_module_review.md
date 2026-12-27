# Time module review

**Time update.** All [228 original Time cases](time_parser_batch.md) are resolved. All 364 Time tests passed on Windows and Linux, including the strengthened FLC-14 self-copy and self-move checks. Earlier findings below describe the audit baseline.

All [66 owner, synchronization, sleep and benchmark cases](time_owner_batch.md) passed on Windows and Linux.

All [13 display and allocation cases](time_display_batch.md) passed on Windows and Linux.

All [27 timer, FPS and wall clock cases](time_pacing_batch.md) passed on Windows and Linux.

All [22 clock and seven timezone cases](time_clock_batch.md) passed on Windows and Linux.

All [18 remaining calendar cases](time_calendar_batch.md) passed on Windows and Linux, plus two extra year boundary tests.

All [13 accepted trace cases](time_trace_batch.md) passed on Windows and Linux. The audit below describes the earlier baseline.

The broader source and assertion-bearing test review covers all 27 compiled sources and four headers from [the build manifest](../../mk/modules/Time.mk). The count includes 46 lifecycle cases and 182 ordinary cases. Each accepted case describes an individual test registration. The linked reports above record implementation and verification.

| Manifest entries | Case inventory and test evidence |
|---|---|
| `time_now.cpp`, `time_now_ms.cpp`, `time_basic.cpp` | [Wall seconds and legacy display](time_wall_clock_followup.md). The existing `test_time_core.cpp` asserts hooked millisecond values and full-width epochs. |
| `time_active_clock.cpp`, `time_monotonic.cpp`, `time_high_resolution.cpp`, `time_monotonic_translate.cpp` | [Clock boundaries](time_clock_boundary_followup.md) and [state owners](time_owners.md). Active-clock, high-resolution and monotonic-point bodies cover ordinary advances and translation. |
| `time_monotonic_point.cpp`, `time_monotonic_point_thread_safety.cpp`, `time_duration.cpp`, `time_duration_thread_safety.cpp`, `time_info_thread_safety.cpp`, `time_local.cpp` | [State owners](time_owners.md), [synchronization](time_synchronization_followup.md) and [calendar conversion](time_wall_clock_followup.md). Thread-safety bodies cover successful lock cycles. Injected caller-level failures and output preservation have separate cases. |
| `time_sleep.cpp`, `time_sleep_ms.cpp`, `time_sleep_async.cpp`, `time_benchmark.cpp` | [Sleep, event loop and benchmark](time_sleep_benchmark_followup.md) and [state owners](time_owners.md). The async and benchmark bodies cover immediate waits, actual completion, aggregate statistics and negative samples. |
| `time_fps.cpp`, `time_timer.cpp`, `time_fps.hpp`, `time_timer.hpp` | [Lifecycle matrix](time_timer_fps_lifecycle.md), [method-state cross-check](time_timer_fps_followup.md) and [operation failures and boundaries](time_timer_operation_followup.md). Existing bodies cover rate validation, timer updates and selected lifecycle outcomes. |
| `time_strftime.cpp`, `time_format.cpp`, `time_relative_format.cpp`, `time_interval.cpp`, `time_parse.cpp`, `time_format_internal.hpp` | [Parsing and formatting](time_format_parse_followup.md), [allocation paths](time_formatter_allocation.md) and [display boundaries](time_display_boundary_followup.md). The interval, strftime, RFC3339/duration, relative display and parse tests provide success and rejection evidence. |
| `time_relative.cpp` | [Calendar and duration arithmetic](time_arithmetic_followup.md). The existing relative-time bodies cover representative arithmetic and conversion results. |
| `time_timezone.cpp` | [Timezone wrappers](time_timezone_followup.md), with existing timezone and offset parse bodies. Wrapper publication failures and native conversion failures are distinct. |
| `time_trace.cpp` | [Trace session and serialization](time_trace_followup.md). Three existing bodies assert basic emission, open-event close rejection and JSON escaping. |
| `time.hpp` | The public declarations tie the clock, owner, formatter, sleep, benchmark and trace families to the inventories above. |

## Fixes and fixture work

- The Windows seconds-sleep path can forward the infinite-wait sentinel for a finite input. Specify the sleeper seam and confirm both the public seconds wrapper and direct millisecond boundary before executing the regression. Timer's independent chunking already avoids this sentinel and has its own scripted case.
- The legacy wall formatter can publish text after local calendar conversion fails. Its fixture must fail the local conversion directly, and the implementation needs a status path while preserving the public void `time_local` interface.
- Six trace stdio failures remain individually listed pending a scoped seam. Event flush failure needs an explicit publication and retry contract. Allocation cases need an exact CMA attempt and cleanup check, with the private session buffers released before ending any backend that allocated them.
- Async saturation and event-loop outcomes require a controlled clock and result. Keep compatibility-wrapper tests separate from publication and wrapper-specific failures, and restore hooks before assertions or teardown.

## Count reconciliation

- Earlier Time slices contribute 156 accepted cases, including 42 lifecycle.
- This review adds 72 cases, including four lifecycle. The sources are 21 Timer/FPS, six wall-clock, 13 trace, 21 sleep/benchmark, and 11 display/interval cases.
- **228 accepted cases overall, 46 lifecycle and 182 ordinary.** The current hybrid backlog excludes held cases. They remain documented by operation.
