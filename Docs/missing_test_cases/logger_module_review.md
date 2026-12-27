# Logger broader source and test review

[Logger workers draft registrations](logger_worker_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger files draft registrations](logger_file_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger remote sinks draft registrations](logger_remote_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger dispatch draft registrations](logger_dispatch_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger contention draft registrations](logger_contention_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger formatting draft registrations](logger_format_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger lifetime failures draft registrations](logger_lifetime_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger instance locks draft registrations](logger_instance_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger record mutexes draft registrations](logger_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger transitions draft registrations](logger_transition_drafts.md) are awaiting compilation and execution. The original audit follows.

[Logger arguments draft registrations](logger_argument_drafts.md) are awaiting compilation and execution. The original audit follows.

The broader review is complete. Logger has 319 independently specified missing cases, including 187 lifecycle and ownership cases and 132 ordinary cases. All 319 planned cases now have registrations. The [earlier lifecycle batch](lifecycle_implementation_batch_2000.md) covers 87. The 232 linked drafts and four existing-body corrections (LOG-L09, LOG-FMT-S01, LOG-FILE-S01 and LOGS-S01) await compilation and execution.

| Slice | Added cases | Lifecycle and ownership | Ordinary |
|---|---:|---:|---:|
| [Public receiver lifecycle](logger_receiver_lifecycle_followup.md) | 94 | 94 | 0 |
| [Copy, move and context ownership](logger_lifecycle_argument_followup.md) | 9 | 9 | 0 |
| [Internal lifecycle-class arguments](logger_format_argument_followup.md) | 36 | 36 | 0 |
| [Initialized instance locks and rollback](logger_instance_lock_followup.md) | 33 | 3 | 30 |
| [Record mutex helpers](logger_mutex_helpers_followup.md) | 40 | 15 | 25 |
| [Formatting, context and redaction](logger_formatting_followup.md) | 24 | 0 | 24 |
| [Registration and JSON dispatch](logger_sink_dispatch_followup.md) | 16 | 0 | 16 |
| [File configuration and rotation](logger_file_followup.md) | 24 | 5 | 19 |
| [Remote sink configuration](logger_remote_sink_followup.md) | 12 | 7 | 5 |
| [Workers, queue and health](logger_workers_followup.md) | 9 | 3 | 6 |
| [Contention and syslog wrapper](logger_syslog_contention_followup.md) | 6 | 0 | 6 |
| **Broader review additions** | **303** | **172** | **131** |

The earlier [focused Logger inventory](logger.md) accounts for 16 cases, including 15 lifecycle and one ordinary. LOG-A02 describes the already counted LOG-L07. The two historical grouped missing rows retired earlier yield a cumulative Logger delta of +317. The existing LOG-L09 body correction and three new body corrections are tracked separately.

## Source and fixture findings

- Ordinary instance methods need their U/D guard before they enter the shared runtime. Copy and move must reject an uninitialized source before the self fast path. Transport and logging output tests use local sinks or scoped adapters. [Receiver lifecycle](logger_receiver_lifecycle_followup.md)
- The formatter, redactor and dispatch helpers take lifecycle-class parameters. Some can skip validation on an early path or perform work before encountering an operand guard. Explicit construction of an output or scratch buffer has a separate role. [Argument cases](logger_format_argument_followup.md)
- The rotating writer can leave the file descriptor invalid after a reopen failure and still report the earlier successful write. Verify the archive remains readable and the sink reports the failure. [File rotation](logger_file_followup.md)
- A queued message wrapper and its queue node are separate allocations. Use the exact fault ordinal so a full-queue return or an earlier formatting failure cannot satisfy the allocation test. [Queue cases](logger_workers_followup.md)

The global-registration lock failure during destruction, the context guard's inactive field-array initializer policy, and the difference between free and instance null async-metrics statuses remain contract holds.
