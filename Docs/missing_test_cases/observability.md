# Observability test census (Windows)

**All cases on this page passed.** See the [Observability results](observability_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

Initial static reconciliation of the historical Observability rows and accepted atomic cases against source and real `FT_TEST` bodies, 2026-12-07. No code, tests, or builds were changed or run.

The [broader review](observability_module_review.md) supersedes this note's historical holds and rollup.

## Accepted cases

| ID | Independent test setup | Evidence and expected assertions |
|---|---|---|
| OBS-01 | Call `observability_get_counters(FT_OBSERVABILITY_MODULE_FILE, ft_nullptr)`. | Explicit null-output guard returns `FT_ERR_INVALID_ARGUMENT` before module lookup or dereference. Existing file, parser, and networking counter bodies query into valid output structs; none exercises this guard. This is one shared API case, not one per module. |
| OBS-L6 | Record counters in two modules, reset one after activity, then query both. | One independently runnable test proves the reset contract: all target-module counters become zero while the other module retains its counts. Existing counter test bodies reset only before recording; none asserts this post-activity state. Keep target-cleared and other-module-preserved assertions together in this one reset/isolation test. |

## Historical grouped MISSING reconciliation

| Historical ID | Result |
|---|---|
| OBS-L6 | Replace with one case, OBS-L6 above. Reset and module isolation are assertions for the same reset operation/contract, not two cases. |
| OBS-L7 | Keep as held historical MISSING. Replacement/clear during in-flight emit remains unresolved; do not retire or count an accepted test here. |
| OBS-O2 | Keep as held historical MISSING. Empty/null optional borrowed-field behavior remains unresolved; do not retire or count an accepted test here. |

## Existing coverage and alias retirement

- OBS-L1: `test_observability_file_counters_and_trace_hook` resets before use and asserts file counter values.
- OBS-L2: `test_observability_networking_socket_counter` asserts exact networking counts after reset.
- OBS-L3: `test_observability_parser_memory_source_counter` asserts parser operation/byte counts after reset.
- OBS-L4: `test_observability_file_counters_and_trace_hook` installs, observes, and clears the trace hook; it does not assert post-clear non-delivery.
- OBS-L5: `test_observability_error_context_set_and_clear` checks populated then cleared context values.
- OBS-O1: `test_observability_error_context_rejects_invalid_arguments` covers null context/module/operation.
- Histogram tests cover valid recording/export, invalid bucket bounds, inclusive duplicate buckets, NaN rejection, infinity handling, and long escaped JSON labels.
- Networking and game exporter bodies cover null exporter rejection, defaults, error details, and reconfiguration/concurrency paths; scheduler bridge bodies cover null exporter, terminal-without-start, concurrent initialization, completed spans, and cancellation.
- Logger emission/metrics and Config file-watcher integration are owned by their respective inventories. Shared runtime counter behavior is counted once, not repeated under metric aliases.

Observability has **2 accepted MISSING cases** (OBS-01 and OBS-L6). OBS-L6 replaces its historical parent one-for-one; OBS-L7 and OBS-O2 remain held MISSING. Net change: **+1 MISSING**. The shared rollup is unchanged.
