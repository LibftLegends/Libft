# Observability broader source and test review

**All cases on this page passed.** See the [Observability results](observability_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The broader review is complete. Observability has 87 independently specified missing cases, including 31 lifecycle and 56 ordinary cases. One existing body needs strengthening. No public call takes a lifecycle-class argument. The histogram and metric APIs use caller-owned records and scoped callbacks.

| Slice | New cases | Lifecycle | Ordinary |
|---|---:|---:|---:|
| [Core counters, contexts and hooks](observability_core_followup.md) | 20 | 5 | 15 |
| [Histogram boundaries and export](observability_histogram_followup.md) | 25 | 0 | 25 |
| [Bridge failure stages](observability_bridge_failures.md) | 10 | 8 | 2 |
| [Metric exporters and bridge behavior](observability_broader_followup.md) | 30 | 17 | 13 |
| **Broader review additions** | **85** | **30** | **55** |

The earlier [Observability census](observability.md) provides one ordinary counter-argument case and one lifecycle reset case. OBS-L7 and OBS-O2 are resolved into individual hook and borrowed-field cases. Including the earlier retirement of OBS-L6 gives a cumulative delta of +84.

## Source and fixture findings

- Normalize the failure code before assigning a default error tag in both metric exporters. An explicit caller tag remains unchanged. This way an unsuccessful sample with a success input code exports a consistent internal error and matching default tag. [Metric exporter cases](observability_broader_followup.md)
- JSON histogram number output needs a locale-independent decimal point. The native fixture must establish a comma-decimal numeric locale before checking the bytes. [Histogram cases](observability_histogram_followup.md)
- Bridge setup acquires a mutex before span-map storage. Later initialization failure currently leaves that earlier resource initialized. Use a fresh child per once-initializer fault and verify the exact failed request and cleanup. The once-initializer retry policy remains open. [Bridge failures](observability_bridge_failures.md)

Implementation of the regressions and native Windows verification are pending.
