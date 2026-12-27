# CMA test-build leak API audit

**Isolated Windows and Linux cases**  The three additional cases in [test_cma_leak_tracking.cpp](../../Test/Test/test_cma_leak_tracking.cpp) passed a standalone Windows fixture probe and both focused CMA runs (164/164 on Windows and 164/164 on Ubuntu WSL). The Linux run rebuilt all CMA sources and tests against the local test archive. The table below records the original dispositions.

| ID | Registration | Precondition checked in the child process |
|---|---|---|
| CMA-LEAK-07 | test_cma_leak_empty_entries | No unignored live blocks before querying zero capacity with a null buffer |
| CMA-LEAK-18 | test_cma_leak_untrack_freed_block | Freed block still present between live neighbors before and after untracking |
| CMA-LEAK-19 | test_cma_leak_track_freed_block | Same metadata checks before and after tracking |

**Implementation update, 2026-12-18** — CMA-LEAK-01–06, 08–17 and 20–21 passed on Linux. The five small-arena cases also passed. CMA-LEAK-07, 18 and 19 were originally held for fixture verification. [Case mapping and verification](../review_checkpoint.md#cma-test-progress). The original audit follows.

The [native failure and leak follow-up](cma_native_failures_and_leak_scope.md#test-build-leak-helpers) specifies five additional small-arena cases. For the page-backed fixtures below, allocate above the small-arena cutoff to exercise the existing `page_list` traversal. This document's subtotal describes its original 18-case slice.

Scope: atomic inventory of CMA leak inspection and tracking helpers. These declarations and implementations exist only under `LIBFT_TEST_BUILD` (`CMA.hpp:67-85`, `cma_debug.cpp:188-421`), so these candidates are supplemental and excluded from the production allocator denominator. Native Windows source/body review only; no tests/builds run and no production or test code changed.

## Whole-tree body search and route notes

Searched all `Libft` C++ sources for `cma_get_leak_summary`, `cma_get_leak_entries`, `cma_report_leaks`, `cma_track_leak`, and `cma_untrack_leak`. No FT_TEST body asserts any helper's return value or output. The only test-tree references are setup calls in `Test/Test/test_get_next_line_stream_lock_failure.cpp:89,91`; production-module calls in API, networking, readline, observability, and GetNextLine files mark long-lived allocations ignored, without testing the helper contract. Those setup calls are not coverage.

The CMA helpers take `cma_lock_allocator`, enumerate the arena's `page_list`, and inspect/change `Block::leak_ignored`. They do not allocate through `cma_malloc`, do not dispatch custom backend hooks, and have no allocation-failure branch to inject. Backend allocation failure caps therefore cannot reach or validate these helpers. A backend-owned allocation is outside the arena page list and is not a suitable `cma_track_leak`/`cma_untrack_leak` fixture. Their independent failure seam is allocator mutex acquisition; generic CMA lock tests do not cover the helper-specific early returns or output preservation. `cma_report_leaks` writes with `printf`; a body should use an established stdout-capture fixture and restore stdout before asserting.

For deterministic mutex failure, first enable CMA thread safety without holding a CMA operation or arena lock. Then reset `g_cma_last_arena_mutex_error_for_test`, set `pt_recursive_mutex_lock_override_error_code` to `FT_ERR_SYS_MUTEX_LOCK_FAILED` only around the target helper, capture the marker, and restore the override before cleanup/assertions. `pthread_recursive_lock_mutex.cpp:28-33` confirms the override returns before native lock acquisition; `cma_allocator_lock.cpp:462-471` stores the observed error and maps allocator lock failure to `FT_ERR_INVALID_STATE`. These leak helpers then map that failure to `FT_ERR_SYS_MUTEX_LOCK_FAILED` (`cma_debug.cpp:218,264,317,386,407`). Do not call under a previously held arena operation: the recursive owner path can bypass the injected override. The existing pattern in `test_cma_mutex_failure.cpp:40-50` confirms setup, marker, and restoration order, but does not exercise leak helpers.

For summary and entry assertions, take a before snapshot, allocate only controlled arena fixtures, and compare deltas or the fixture pointer set. Do not assert absolute arena counts: unrelated test-runner allocations may already be live or change during a test. Leak-entry counts include all unignored blocks in the shared arena. In particular, the zero-leak `capacity == 0` success path is not a safe shared-runner case absent isolated deterministic arena state; hold it rather than assuming unrelated runner allocations are ignored.

## Atomic candidate ledger

| Proposed ID | Independently runnable behavior | Status and source/body evidence |
|---|---|---|
| CMA-LEAK-01 | `cma_get_leak_summary` partitions known live allocations into live and ignored block/byte totals. | MISSING. `cma_debug.cpp:209-248`; no direct test body. Use controlled allocations, call untrack on one, assert each field, then free fixtures. |
| CMA-LEAK-02 | Null summary output returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Pointer guard at `cma_debug.cpp:216-217`, before lock. No assertion found. |
| CMA-LEAK-03 | Summary lock failure returns `FT_ERR_SYS_MUTEX_LOCK_FAILED` and leaves sentinel output fields unchanged. | MISSING. Lock check precedes local summary calculation and output assignment (`cma_debug.cpp:218-248`). A targeted CMA arena-mutex failure override must be enabled only around this call; generic subsystem lock failures are not equivalent. |
| CMA-LEAK-04 | `cma_get_leak_entries` returns each unignored live block's pointer and requested size, excluding ignored blocks. | MISSING. Count/fill loops at `cma_debug.cpp:251-307`; no direct assertion found. |
| CMA-LEAK-05 | Null `entry_count` returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. First argument guard at `cma_debug.cpp:259`. |
| CMA-LEAK-06 | Null `entries` with positive capacity returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Distinct guard at `cma_debug.cpp:261-262`. |
| CMA-LEAK-07 | Valid null `entries` and zero capacity succeeds with zero unignored leaks and writes count zero. | HOLD. Source path at `cma_debug.cpp:263-289`, but the shared test runner may retain unignored allocations; no safe deterministic zero-leak arena fixture was identified. |
| CMA-LEAK-08 | Capacity smaller than unignored leak count returns `FT_ERR_INVALID_OPERATION` and writes the required count before returning. | MISSING. `*entry_count` is assigned before capacity comparison (`cma_debug.cpp:286-290`). Keep required-count postcondition in the same case. |
| CMA-LEAK-09 | Entries lock failure returns `FT_ERR_SYS_MUTEX_LOCK_FAILED` without changing the caller's count or entry buffer. | MISSING. Lock failure at `cma_debug.cpp:264-265`, before count assignment or buffer writes. Requires helper-specific CMA mutex override. |
| CMA-LEAK-10 | `cma_report_leaks` emits the summary and only unignored live entries. | MISSING. Filtering and print format at `cma_debug.cpp:310-375`; no direct body found. Capture stdout, assert summary and known included/excluded pointer records, restore stdout before assertions. |
| CMA-LEAK-11 | Report lock failure returns `FT_ERR_SYS_MUTEX_LOCK_FAILED` and emits no report. | MISSING. Lock check precedes all `printf` calls (`cma_debug.cpp:317-318`). Requires exact CMA lock override and stdout capture. |
| CMA-LEAK-12 | `cma_untrack_leak(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Null guard at `cma_debug.cpp:384-385`. |
| CMA-LEAK-13 | `cma_track_leak(nullptr)` returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Separate public entry point and null guard at `cma_debug.cpp:405-406`. |
| CMA-LEAK-14 | `cma_untrack_leak` on a live arena-owned allocation succeeds and changes it to ignored. | MISSING. Mutation at `cma_debug.cpp:389-396`; verify via summary/listing in same test if desired. |
| CMA-LEAK-15 | `cma_track_leak` on an ignored live arena-owned allocation succeeds and restores it to listed/live totals. | MISSING. Mutation at `cma_debug.cpp:410-417`; verify via summary/listing in same test if desired. |
| CMA-LEAK-16 | `cma_untrack_leak` on a non-owned pointer returns `FT_ERR_INVALID_HANDLE`. | MISSING. Lookup/invalid-or-free guard at `cma_debug.cpp:390-394`; no direct test. Use a valid stack object address, not a fabricated dereferenceable fixture. |
| CMA-LEAK-17 | `cma_track_leak` on a non-owned pointer returns `FT_ERR_INVALID_HANDLE`. | MISSING. Separate public method and guard at `cma_debug.cpp:411-415`; no direct test. |
| CMA-LEAK-18 | `cma_untrack_leak` on a freed arena block returns `FT_ERR_INVALID_HANDLE`. | PROVISIONAL. The free-state guard is distinct from no block found (`cma_debug.cpp:390-394`), but `cma_free` may coalesce/reuse metadata; a stable safe fixture needs proof before counting. |
| CMA-LEAK-19 | `cma_track_leak` on a freed arena block returns `FT_ERR_INVALID_HANDLE`. | PROVISIONAL. Separate public method/free-state guard (`cma_debug.cpp:411-415`); same unresolved stable-fixture concern. |
| CMA-LEAK-20 | Summary lock failure is returned by `cma_untrack_leak` without changing ignored status. | MISSING. `cma_debug.cpp:386-396`; targeted lock override must be installed after allocation/setup and restored before postcondition queries. |
| CMA-LEAK-21 | Summary lock failure is returned by `cma_track_leak` without changing ignored status. | MISSING. `cma_debug.cpp:407-417`; distinct API entry and same failure-isolation requirement. |

Separate test-support inventory only: **18 missing cases, 2 provisional cases, and 1 held case**. The production API count is unchanged. No allocator backend fault cap is applicable to these paths; setup must not mistake a backend cap failure for helper coverage.
