# SCMA low-level residual audit

**Implemented and passed on Linux, 2026-12-18** — SCMA-52U, 53, 54a/b, 59a–d and SCMA-LH-01–11, 12a–c and 13. [Tests and results](../review_checkpoint.md#scma-test-progress). The original audit follows.

The [batch and leak review](scma_batch_and_leak_closure.md#test-build-leak-helpers) admits the report-output fixture and seven more test-support cases. The test-only subtotal below describes the earlier slice.

Scope: source/body audit of SCMA-53/54/59 proposal rows, stats and leak helpers, and tail-free/coalescing memory invariants. This supplements the allocator ledger; it does not replace or count its existing IDs. Native Windows source-only review; no tests/builds run and no production/test code changed.

## Public diagnostics and transition proposals

| Existing ID | Production behavior and exact body audit | Disposition |
|---|---|---|
| SCMA-52 | `scma_get_stats` checks lock, initialized state, then output pointer; fills block count, used size, and heap capacity on success. Direct calls found in allocation-failure, stress, and lock-failure test bodies. | COVERED success and lock error. Existing lock-failure body passes all-zero output and checks only return code; strengthen it to sentinel values and verify no mutation after mutex override cleanup. |
| SCMA-53 | Null output is rejected with `FT_ERR_INVALID_ARGUMENT` only after successful mutex lock and initialized-state check. Whole-tree test-call search found no null-output assertion. | MISSING; canonical allocator-ledger ID SCMA-53. |
| SCMA-52U | `scma_get_stats(&sentinel)` while runtime is offline returns `FT_ERR_NOT_INITIALISED`; source returns before writing output. No uninitialized stats call found. | MISSING; canonical supplement ID, counted with the four SCMA-59 transition cases. Use non-null sentinel and assert unchanged fields. Keep distinct from SCMA-53, because null pointer is checked after lifecycle state. |
| SCMA-54a | `scma_debug_dump` while offline writes `[scma] not initialised` and returns after unlocking. No direct call found in test tree. | MISSING; canonical allocator-ledger ID. Use stdout capture fixture pattern from `test_printf_fprintf.cpp:227`; flush and restore stdout before assertions, then normalize CRLF to LF. |
| SCMA-54b | Online dump emits summary (`blocks`, `used`, `capacity`) and one record per block, including offset, size, `in_use`, and generation. No direct call found in test tree. | MISSING; canonical allocator-ledger ID. With `scma_initialize(64)` and one 8-byte allocation at offset 0: expect summary `blocks=1 used=8 capacity=64`, record `[0] offset=0 size=8 in_use=1 generation=<returned handle generation>`. Capture via `test_printf_fprintf.cpp:227` fixture pattern; flush and restore stdout before assertions, normalize CRLF to LF. |
| SCMA-59a | `scma_try_set_thread_safety(FT_TRUE)` delegates to zero-timeout enable. No direct call found in test tree. | MISSING; canonical allocator-ledger ID. Assert enabled state and non-null runtime mutex. |
| SCMA-59b | `scma_try_set_thread_safety(FT_FALSE)` delegates to zero-timeout disable. No direct call found. | MISSING; canonical allocator-ledger ID. Assert disabled state and null runtime mutex. |
| SCMA-59c | Same-thread held runtime mutex makes zero-timeout disable return `FT_ERR_THREAD_BUSY`; direct API delegates to `scma_disable_thread_safety_timed(0)`. Existing busy test uses the non-try method. | MISSING; canonical allocator-ledger ID. Assert state remains enabled, unlock, then disable for cleanup. |
| SCMA-59d | While another operation is active, zero-timeout try-disable takes transition then times out waiting for active count to reach zero. Existing positive-timeout tests call the timed API, not try-set. | MISSING; canonical allocator-ledger ID. `scma_mutex.cpp:262–276` sets a transition and returns timeout when the active count remains nonzero after the zero-duration deadline. Use a worker holding an SCMA active operation behind a bounded gate; release/join/restore safety state before asserting. |

Promoted production total: **8 missing cases**: lifecycle/mode (SCMA-52U and SCMA-59a–d) = 5; other diagnostics (SCMA-53 and SCMA-54a/b) = 3. Preserve SCMA-53/54/59 as canonical cross-ledger IDs; SCMA-52U is the additional canonical ID for offline stats. One existing strengthening remains separate: sentinel output preservation in the SCMA stats lock-failure body.

## Test-build-only leak inspection API

`SCMA.hpp` declares the leak structs and helpers only inside `#ifdef LIBFT_TEST_BUILD`; `scma_debug.cpp` defines summary, entry listing, report, track, and untrack there. These are test infrastructure, not production public API behaviors and must stay outside the production SCMA count. Whole-tree `Libft/Test` body search found no calls to these helpers. The existing SCMA-64 provisional row is therefore not coverage; split the helper inventory into independent test-build-only candidates:

| Proposed ID | Independently runnable behavior | Status / proof |
|---|---|---|
| SCMA-LH-01 | Leak summary reports unignored live block/byte totals separately from ignored totals. | MISSING. `scma_get_leak_summary` walks live blocks and partitions on `leak_ignored`. |
| SCMA-LH-02 | Null summary output returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Pointer guard is before lock and initialization checks. |
| SCMA-LH-03 | Leak entries return each unignored block's handle/generation, offset, and size; ignored blocks are excluded. | MISSING. Separate count and fill loops filter `leak_ignored == FT_FALSE`. |
| SCMA-LH-04 | Too-small entries capacity returns `FT_ERR_INVALID_OPERATION` and writes the required count. | MISSING. Required count is written before the capacity check. |
| SCMA-LH-05 | Null `entry_count` returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. First entries API validation. |
| SCMA-LH-06 | Null entries with positive capacity returns `FT_ERR_INVALID_ARGUMENT`. | MISSING. Separate pointer/capacity guard. |
| SCMA-LH-07 | Null entries with zero capacity succeeds when there are zero unignored leaks and writes count zero. | MISSING. Valid zero-output path; if leaks exist, capacity check instead returns invalid operation. |
| SCMA-LH-08 | `scma_untrack_leak(valid)` moves a live allocation into ignored summary totals and removes it from listed entries. | MISSING. The method sets the flag true after validating handle. |
| SCMA-LH-09 | `scma_track_leak(valid)` restores an ignored live allocation to normal summary/list totals. | MISSING. The method clears the flag after validating handle. |
| SCMA-LH-10 | `scma_untrack_leak(invalid)` returns `FT_ERR_INVALID_HANDLE`. | MISSING. Validator failure branch. |
| SCMA-LH-11 | `scma_track_leak(invalid)` returns `FT_ERR_INVALID_HANDLE`. | MISSING. Separate public helper and assertion. |
| SCMA-LH-12a | `scma_get_leak_summary` on offline runtime returns `FT_ERR_NOT_INITIALISED` for a non-null output. | MISSING. Independent runtime guard after pointer validation. |
| SCMA-LH-12b | `scma_get_leak_entries` on offline runtime returns `FT_ERR_NOT_INITIALISED` for valid empty-output arguments. | MISSING. Independent runtime guard after argument validation. |
| SCMA-LH-12c | `scma_report_leaks` on offline runtime returns `FT_ERR_NOT_INITIALISED`. | MISSING. Independent method guard. |
| SCMA-LH-13 | `scma_report_leaks` output includes summary and only unignored blocks. | PROVISIONAL. Source confirms text and filtering; no direct body found, and exact output capture contract/harness should be established before counting. |

These IDs are a test-only supplement, not additive to production denominator or SCMA-64 without global reconciliation. Mutex failure branches exist for the helpers through `scma_mutex_lock`, but no helper-specific failure body was found; do not infer coverage from generic lock tests. `scma_capture_leak_stack` is internal test instrumentation, not a public helper case.

## Tail-free and coalescing regressions

Both existing bodies were read in full. No novel regression case is justified from this audit.

- `test_scma_tail_free_after_reusing_interior_span` (`test_scma_memory.cpp`) frees and reuses an interior span, verifies the reused index becomes live tail, frees the old tail, checks used size contracts, verifies the replacement begins at the expected offset, and confirms a surviving block's payload. This is direct invariant coverage for tail free after interior reuse and does not rely on allocator capacity alone.
- `test_scma_tail_free_coalesces_beyond_previous_high_water` explicitly arranges a live tail ending before a coalesced free span, frees the middle block, asserts used size contracts to the survivor end and the free span covers the gap-plus-tail range, verifies the survivor payload, dirties the old tail bytes, then reallocates beyond the prior high-water point and checks the extension is zeroed. It also checks final empty used size. This is direct coverage for the reported regression and secure zero-extension behavior.
- Allocator ledger SCMA-21 and SCMA-28 already cite these bodies. Keep those IDs covered and do not add a duplicate tail/coalescing registration.

## Additive disposition

- Production API: **8 missing cases** (SCMA-52U, SCMA-53, SCMA-54a/b, SCMA-59a–d), grouped as 5 lifecycle/mode and 3 other diagnostics. SCMA-53/54/59 retain their allocator-ledger IDs.
- Test-build-only helpers: 14 MISSING candidate behaviors and 1 PROVISIONAL report-output behavior, explicitly excluded from production counts.
- Tail-free/coalescing: covered by two distinct existing registered bodies; no new cases.
- Strengthen existing only: give the SCMA stats lock-failure body nonzero sentinel fields and assert output preservation after resetting the lock override/cleanup.



