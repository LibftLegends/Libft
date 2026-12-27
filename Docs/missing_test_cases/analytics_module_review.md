# Analytics module review

[All 173 cases implemented and verified on Windows](analytics_implementation_batch.md). The original review below records the planning baseline.

The [public API](../../Modules/Analytics/analytics.hpp), [implementation](../../Modules/Analytics/analytics.cpp), and [instrumentation macros](../../Modules/Analytics/analytics_instrumentation.hpp) were compared with the [36 session and exporter cases](../../Test/Test/test_analytics.cpp) and [two accounting cases](../../Test/Test/test_analytics_accounting.cpp). The earlier [session audit](analytics.md) preserves the historical IDs. Each counted row specifies one independent test.

| Area | Checklist | Missing | Lifecycle |
|---|---|---:|---:|
| Session state transitions, configured bounds, output-open rollback | [Original session audit](analytics.md) | 11 | 6 |
| Session argument to in-memory exporters | [Exporter input lifecycle](analytics_lifecycle_argument_followup.md) | 6 | 6 |
| Receiver lifecycle, free-function session arguments and exporter output state | [Session lifecycle coverage](analytics_session_lifecycle_followup.md) | 64 | 64 |
| In-memory exporter validation and rollback | [Exporter states and allocation stages](analytics_exporter_followup.md) | 18 | 0 |
| Native stream and worker boundaries | [Stream and worker steps](analytics_exporter_io_followup.md) | 16 | 9 |
| Initialized session methods, configuration and instrumentation operations | [Session operations](analytics_session_operations_followup.md) | 48 | 0 |
| Enabled and disabled instrumentation macro forwarding | [Instrumentation configurations](analytics_instrumentation_followup.md) | 10 | 0 |
| **Total** | Broader source and test-body review | **173** | **85** |

- The in-memory exporters can bypass session validation entirely when there are no region entries to look up. They also discover a bad output state after staging text. Each typed argument needs an independent guard with all other arguments valid. [Exporter bodies](../../Modules/Analytics/analytics.cpp)
- An accepted one-buffer configuration has no spare producer slot. Explicit flush can report success and leave its frame queued, and worker shutdown can release the buffer without delivery. Both drain paths have separate regression targets. [Rotation and drain](../../Modules/Analytics/analytics.cpp)
- The exporter worker replaces a specific drain failure with FT_ERR_IO. The documented I/O cases distinguish the first failed allocation, the exact native stream and operation, and whether real cleanup still executes. [Worker and stream fault stages](analytics_exporter_io_followup.md)
- Runtime region installation can consume a prefix of the caller's region slots before failing. The two regression targets distinguish unchanged registration capacity from unchanged runtime admission. [Session operations](analytics_session_operations_followup.md)
- The output format enum has three declared values. The initializer can create a file for an unknown format and write records with neither supported file framing. Validate the enum before acquiring output resources. [Public file output configuration](../../Modules/Analytics/README.md)

AN-SO-03 accepts the exact upper buffer count previously held as AN-O1f. AN-IO-01–06, AN-IO-08–13 and AN-IO-16 specify the former provisional native operations AN-O2a–c at their distinct call sites. AN-IO-14 and AN-IO-15 record independent initialized-session startup outcomes. The original 11 accepted cases remain.

Twenty-two inactive-state diagnostic and sentinel query combinations, runtime shutdown idempotence, flow-token reuse across session generations, and concurrent lifecycle mutation remain held pending an explicit API contract. The session clock is covered separately because it can invoke a borrowed configuration callback after session destruction. Keep a live C++ object throughout every lifecycle case. Native Windows execution and the narrow stream and thread failure seams remain pending.
