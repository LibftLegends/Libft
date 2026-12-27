# Observability histogram boundary and export cases

**All cases on this page passed.** See the [Observability results](observability_batch.md) for individual tests, platform coverage and fixes. The original findings and missing counts below describe the pre-fix baseline.

The [histogram implementation](../../Modules/Observability/observability_histogram.cpp), [declarations](../../Modules/Observability/observability_histogram.hpp) and [registered histogram test bodies](../../Test/Test/test_observability_parser_counters.cpp) establish the branches below. Existing tests assert cumulative bucket behavior, duplicate inclusive bounds, positive infinity, rejection of NaN, reset after activity and long escaped JSON labels.

Use small caller-owned bucket arrays with a stable lifetime, and validate output before discarding the fixture. The histogram is a simple aggregate holding borrowed pointers. Its APIs specify null and count validation through error returns. JSON label export uses the lifetime of each synchronous callback chunk.

| ID | Independent case | Exact outcome |
|---|---|---|
| OBS-HG-01 | Initialize with null histogram | Pass a valid bucket array. Require FT_ERR_INVALID_ARGUMENT and unchanged bucket counters. |
| OBS-HG-02 | Initialize with null buckets | Pass a seeded histogram and a positive bucket count. Require FT_ERR_INVALID_ARGUMENT and unchanged output fields. |
| OBS-HG-03 | Initialize with zero buckets | Pass a minimally sized valid bucket array and a zero count. Require FT_ERR_INVALID_ARGUMENT and preserved histogram and bucket fields. |
| OBS-HG-04 | Reject decreasing bounds without partial replacement | First bind a valid histogram, then try another array containing decreasing finite bounds. Require invalid argument, the existing histogram binding and counters retained, and proposed buckets unchanged. |
| OBS-HG-05 | Initialize clears preseeded bucket counters | Pass a valid bounded array with nonzero existing counters and require they all become zero with a zero total and sum. |
| OBS-HG-06 | Rebind a populated histogram | Bind a different valid sorted array after recording once. Require new binding with reset counts while the old caller-owned array retains its prior counts. |
| OBS-HG-07 | Clear with null histogram | Call the void reset with null and require normal return. |
| OBS-HG-08 | Clear with null bucket storage | Use a plain zero-bucket aggregate with a null bucket pointer and seeded sum/count. Require normal return and no mutation of those fields. |
| OBS-HG-09 | Record with null histogram | Pass a finite value to the null histogram guard. Require FT_ERR_INVALID_ARGUMENT. |
| OBS-HG-10 | Record with null bucket storage | Use a zero-initialized aggregate whose buckets remain null. Require FT_ERR_INVALID_ARGUMENT and unchanged sum/count. |
| OBS-HG-11 | Record with zero bucket count | Use an aggregate with a real bucket pointer and zero bucket count. Require FT_ERR_INVALID_ARGUMENT and unchanged backing bucket and totals. |
| OBS-HG-12 | Record negative infinity | Use bounded finite sorted upper bounds. Require every cumulative bucket to count the record, total count one and negative-infinite sum. |
| OBS-HG-13 | Record after populated clear | Record, clear and record another finite value. Require the exact new cumulative buckets and no contribution from the previous observation. |
| OBS-HG-14 | Text export null histogram | Pass a counting exporter and null histogram. Require FT_ERR_INVALID_ARGUMENT with no emitted chunks. |
| OBS-HG-15 | Text export null buckets | Pass a plain aggregate with null bucket storage and a counting exporter. Require FT_ERR_INVALID_ARGUMENT without output. |
| OBS-HG-16 | Text export zero bucket count | Provide a real bucket pointer with zero count and a counting exporter. Require FT_ERR_INVALID_ARGUMENT without output. |
| OBS-HG-17 | Text export null exporter | Use a valid initialized histogram and null callback. Require FT_ERR_INVALID_ARGUMENT. |
| OBS-HG-18 | JSON export null histogram | Pass a counting exporter and null histogram. Require FT_ERR_INVALID_ARGUMENT with no emitted chunks. |
| OBS-HG-19 | JSON export null buckets | Pass a plain aggregate with null bucket storage and a counting exporter. Require FT_ERR_INVALID_ARGUMENT without output. |
| OBS-HG-20 | JSON export zero bucket count | Provide a real bucket pointer with zero count and a counting exporter. Require FT_ERR_INVALID_ARGUMENT without output. |
| OBS-HG-21 | JSON export null exporter | Use a valid initialized histogram and null callback. Require FT_ERR_INVALID_ARGUMENT. |
| OBS-HG-22 | Text export null name | Initialize a valid histogram with a null name and ordinary unit. Require an empty text name field. |
| OBS-HG-23 | Text export null unit | Initialize a valid named histogram with a null unit. Require an empty text unit field. |
| OBS-HG-24 | JSON export null name | Initialize a valid histogram with a null name and ordinary unit. Require an empty JSON name string. |
| OBS-HG-25 | Histogram export in a comma-decimal locale | Use two valid small floating-point values under a verified native Windows per-thread CRT numeric locale that formats fractional values with a comma. Require valid exported JSON with a decimal point in the sum and upper bound. Restore the thread locale after this case. |

**Count.** 25 additional ordinary cases. OBS-HG-25 requires a native test fixture that establishes the numeric locale before attempting the assertion. The JSON number formatter currently delegates to the same `snprintf` path as the text exporter, which depends on the active C locale. Native execution and the locale-independent JSON correction are pending.
