# Observability metric exporters and scheduler bridge behavior

**All cases on this page passed.** See the [Observability results](observability_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The [game implementation](../../Modules/Observability/observability_game_metrics.cpp), [networking implementation](../../Modules/Observability/observability_networking_metrics.cpp) and [scheduler bridge](../../Modules/Observability/observability_task_scheduler_bridge.cpp) establish the behavior below. Existing metric bodies cover valid defaults, supplied error details, callback reentrancy and stress reconfiguration. Existing scheduler bodies cover null exporter, terminal-without-start, concurrent initialization, completed spans and cancellation. The counter, trace, histogram and bridge fault cases have separate ledgers.

Use bounded synthetic samples and local callbacks. No networking case contacts a remote system. Keep callback storage alive and release/join coordinated threads even if an assertion fails. For bridge timing, use explicit synthetic monotonic timestamps and valid generated trace IDs; assert the exact exported fields. All public sample, label and output structs are plain records. Export functions take pointers or callbacks with their own lifetime contracts.

| ID | Independent behavior | Expected outcome |
|---|---|---|
| OBS-GM-I01a | Game event label is null | Install a valid counting exporter and pass null event_name with all other required strings present. Expect zero callback invocations. |
| OBS-GM-I01b | Game entity label is null | Pass null entity with otherwise valid sample. Expect zero callback invocations. |
| OBS-GM-I01c | Game attribute label is null | Pass null attribute with otherwise valid sample. Expect zero callback invocations. |
| OBS-GM-I01d | Game unit is null | Pass null unit with otherwise valid sample. Expect zero callback invocations. |
| OBS-GM-I02 | Game failure normalizes code before default tag | Record a valid unsuccessful sample with success code and no explicit tag. Expect FT_ERR_INTERNAL and its error text, currently inconsistent because tag defaulting executes first. |
| OBS-GM-I03 | Game failure preserves an explicit tag | Use the same unsuccessful sample with a distinct explicit diagnostic tag. Expect FT_ERR_INTERNAL and the same caller-supplied tag. |
| OBS-GM-L01 | Game safety enable is observable | Start after shutdown, call enable, then check true from is_thread_safe and no exporter created by this flag change. |
| OBS-GM-L02 | Game disables safety flag without unregistering | Install an exporter then disable the flag. Require false from the safety query and a valid later sample still reaches the installed callback. |
| OBS-GM-L03 | Game shutdown clears safety state | Start with an active exporter. Require shutdown succeeds, reports false for the safety flag and suppresses a later sample. |
| OBS-GM-L04 | Game shutdown during a captured callback | With one blocked local callback, require shutdown completes before releasing that callback, no later event reaches it, and the original emitter can finish. |
| OBS-NM-I01 | Networking failure normalizes code before default tag | Record an unsuccessful sample with success code and no tag through an initialized local exporter. Require successful recording and an exported FT_ERR_INTERNAL with its matching error text. |
| OBS-NM-I02 | Networking failure preserves an explicit tag | Use a distinct supplied tag on the same error-code normalization case. Require the exact tag retained. |
| OBS-NM-I03 | Disabled networking record returns status | Disable the service and record a valid synthetic local sample. Require FT_ERR_INVALID_STATE and no exporter invocation. The existing suppression body ignores this return. |
| OBS-NM-I04 | Enabled networking record before exporter installation | Disable then re-enable the service without an exporter. Record a valid sample and require FT_ERR_SUCCESS with no export. |
| OBS-NM-L01 | Networking initialize while disabled | Disable, then attempt to install a valid local exporter. Require FT_ERR_INVALID_STATE and inactive state. |
| OBS-NM-L02 | Networking shutdown while disabled | Disable before shutdown. Require FT_ERR_INVALID_STATE and inactive state. |
| OBS-NM-L03 | Networking activity follows registration | Enable the service without an exporter and assert inactive; install a callback and require active state. |
| OBS-NM-L04 | Networking repeated enable keeps active exporter | Initialize an exporter, call enable again and require the original callback receives a subsequent valid sample. |
| OBS-NM-L05 | Networking shutdown keeps service enabled for reinitialization | Install and shut down an exporter, then install a new one without toggling safety again. Verify active state and delivery only to the new callback. |
| OBS-NM-L06 | Networking disable during captured callback | With one captured callback blocked, require disable completes before release, a subsequent call reports disabled status and the original callback may finish. |
| OBS-BR-I01 | Replace exporter while bridge is active | Install exporter A, replace with B, emit one ordinary terminal event. Require no call to A and one call to B. |
| OBS-BR-I02 | Bridge exporter shuts down reentrantly | Have a local exporter call shutdown for its own terminal event. Require successful return and a later terminal event yields no callback. |
| OBS-BR-I03 | Repeated bridge shutdown without active registration | Call inactive shutdown twice. Require exact success both times and no trace registration. |
| OBS-BR-I04 | Bridge reinitialization after shutdown | Install, shut down, and initialize again before one terminal event. Require one export through the new registration. |
| OBS-BR-I05 | Bridge loses no pending span on exporter replacement | Submit and start a small synthetic span before changing exporter. Finish after replacement and require exact queue/execution/total times on the replacement callback. |
| OBS-BR-I06 | Bridge clears pending spans on shutdown | Submit an event, shut down, reinitialize and emit the outstanding span's terminal event. Require zero default prior durations because the earlier state was cleared. |
| OBS-BR-I07 | Bridge supports overlapping exporter invocations | Block one local callback, emit a second terminal event on a different coordinated thread and require the second enters before releasing the first. |
| OBS-BR-O01 | Bridge started-only span | Provide exact synthetic start and finish timestamps. Require execution duration matches their difference and the two unavailable durations remain zero. |
| OBS-BR-O02 | Bridge submitted-only span | Provide exact synthetic submit and finish timestamps with no start. Require total duration matches their difference and the other durations remain zero. |
| OBS-BR-O03 | Bridge retains timer metadata | Emit a timer-marked nonterminal event and an unmarked terminal event for one trace ID. Require true timer flag in the exported span. |

**OBS-BR-S01.** Strengthen `test_observability_bridge_async_span` by using known monotonically increasing fixture timestamps and asserting exact durations and terminal queue/worker metrics. Its current wall-clock sleeps and nonnegative checks permit incorrect zero or loosely related durations.

**Count.** 30 additional cases, including 17 lifecycle cases (OBS-GM-L01–04, OBS-NM-L01–06 and OBS-BR-I01–07) and 13 ordinary cases. One existing bridge body needs strengthening. Game and networking code currently assigns the default tag before normalizing the error code. Runtime verification and that ordering correction are pending.

