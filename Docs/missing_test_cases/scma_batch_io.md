# SCMA batch I/O and accessor/proxy supplement

**Implemented and passed on Linux, 2026-12-18** — SCMA-BIO-07–10, 13–14 and 16R. [Tests and results](../review_checkpoint.md#scma-test-progress). The original audit follows.

The [batch and leak review](scma_batch_and_leak_closure.md) adds direct multi-request cases. The [accessor and proxy follow-up](scma_accessor_proxy_followup.md) records the current dispositions for the earlier provisional ACC rows below.

Scope: atomic, independently runnable `FT_TEST` scenarios for the public SCMA batch read/write functions and exact accessor/proxy cases left open by the existing ledger. Static production/body audit only; native Windows inclusion is assessed from source. No source, test, or build files changed and no tests/builds run.

## Contract and source anchors

- `Modules/SCMA/scma_io.cpp`: `scma_write_batch` and `scma_read_batch` lock once, reject a null request array only when count is nonzero, validate every request before the transfer loop, then `memmove` the bytes. Both validators check handle first, buffer pointer second, then offset and length against `scma_block::size` (logical allocation size), not heap capacity. Therefore null buffers fail even for zero-byte requests; offset exactly equal to size with zero bytes is valid.
- `Modules/SCMA/README.md`: batches run under one allocator lock; write batches are fully validated before modifying any bytes. `SCMA.hpp` routes scalar `scma_read`/`scma_write` through one-item batches.
- `Libft/AGENTS.md` proxy rule (around lines 124–128): classes explicitly named `proxy` are exempt from lifecycle/thread-safety ownership machinery, and proxy operations should remain lightweight; underlying accessor operations report failures. `_last_error` must be set on each public accessor operation exit (SCMA Error Handling Rules).
- Security-relevant boundary: reads/writes must remain within the specific handle's logical extent even when adjacent heap capacity exists; batch writes must not partially commit when any request is invalid.

## Batch I/O atomic cases

Each row is one target behavior for one independent runnable `FT_TEST`. When equivalent read and write behaviors are listed separately, exercise each public entry point and assert its own result/data effects.

| ID | Independent target assertion | Status | Existing evidence / alias |
|---|---|---|---|
| SCMA-BIO-01 | `scma_write_batch(nullptr, nonzero_count)` returns invalid pointer. | MISSING (alias SCMA-51b) | Existing allocator row is a global missing-case alias; no direct FT_TEST body. |
| SCMA-BIO-02 | `scma_read_batch(nullptr, nonzero_count)` returns invalid pointer. | MISSING (alias SCMA-51a) | Existing allocator row is a global missing-case alias; no direct FT_TEST body. |
| SCMA-BIO-03 | `scma_write_batch(nullptr, 0)` succeeds. | MISSING (alias SCMA-51d) | Existing allocator row is a global missing-case alias; no direct FT_TEST body. |
| SCMA-BIO-04 | `scma_read_batch(nullptr, 0)` succeeds. | MISSING (alias SCMA-51c) | Existing allocator row is a global missing-case alias; no direct FT_TEST body. |
| SCMA-BIO-05 | Write request with invalid/stale handle returns invalid handle. | COVERED (scalar alias); order policy unresolved | Existing scalar invalid-handle assertion cited by allocator ledger. Exact invalid-handle versus null-pointer precedence is source-defined (handle first) but no dedicated precedence test; hold precedence-only scenario as policy-strengthening, not a new return-code case. |
| SCMA-BIO-06 | Read request with invalid/stale handle returns invalid handle. | MISSING (alias SCMA-50b) | Existing global allocator row SCMA-50b is pending global QA and calls out no invalid-handle read assertion. |
| SCMA-BIO-07 | Valid write handle with null source and zero size fails invalid pointer. | MISSING | Validator requires pointer before range/size handling. |
| SCMA-BIO-08 | Valid read handle with null destination and zero size fails invalid pointer. | MISSING | Same validator ordering, separate entry point. |
| SCMA-BIO-09 | Write request offset greater than logical block size returns out of range. | MISSING | No exact branch body found. |
| SCMA-BIO-10 | Read request offset greater than logical block size returns out of range. | MISSING | No exact branch body found. |
| SCMA-BIO-11 | Write batch validates every request before changing any bytes. | COVERED | `test_scma_memory.cpp:test_scma_batch_write_prevalidation_is_atomic`; a valid first request plus out-of-range second request returns out of range and the first block remains unchanged. |
| SCMA-BIO-12 | Read request size exceeding remaining logical extent returns out of range. | COVERED (return code; strengthen destination assertion) | `test_scma_memory.cpp:test_scma_read_bounds_checks` calls one-request `scma_read` and checks out-of-range; it does not assert destination preservation. Strengthen that existing body for unchanged destination. |
| SCMA-BIO-13 | Valid zero-size write at offset equal to logical size succeeds and changes no bytes. | MISSING | Source admits this with non-null source; no direct body found. |
| SCMA-BIO-14 | Valid zero-size read at offset equal to logical size succeeds and leaves destination unchanged. | MISSING | Separate public entry point; no direct body found. |
| SCMA-BIO-15W | Exact-end nonzero `scma_write_batch` succeeds. | COVERED | Existing `test_scma_batch_write_prevalidation_is_atomic` writes `sizeof(int32_t)` bytes at offset zero into an exactly sized block. |
| SCMA-BIO-15R | Exact-end nonzero `scma_read_batch` succeeds. | COVERED | Same body reads `sizeof(int32_t)` bytes at offset zero from an exactly sized block. |
| SCMA-BIO-16W | Write range that fits heap capacity but exceeds the request handle's smaller logical block size fails out of range. | COVERED | Same failed second write in `test_scma_batch_write_prevalidation_is_atomic`: offset 4 + size 4 exceeds the 4-byte block while heap capacity is 128 bytes. |
| SCMA-BIO-16R | Read range that fits heap capacity but exceeds the request handle's smaller logical block size fails out of range. | MISSING | `test_scma_read_bounds_checks` has only one block and no spare heap capacity; it covers the generic range error, not the capacity-versus-logical-size security boundary. |
| SCMA-BIO-17 | A batch with two valid requests applies both writes. | COVERED | Same `test_scma_batch_write_prevalidation_is_atomic` body changes the second offset, succeeds, then verifies both values by batch read. Alias existing aggregate `ACC`/allocator matrix is not additional coverage. |
| SCMA-BIO-18 | A valid two-request batch read fills both destinations from their corresponding handles. | COVERED | Same body; assertions verify both returned values. |

**Batch list: 20 atomic rows; 8 covered behaviors and 12 missing aliases/cases.** BIO-01–04 are aliases SCMA-51b/a/d/c and remain globally missing. BIO-05 has scalar invalid-handle coverage; exact error-precedence strengthening is unresolved. BIO-06 aliases SCMA-50b and remains globally missing. BIO-12 return-code behavior is covered through the scalar wrapper; strengthen its existing body to assert unchanged destination. BIO-16R spare-capacity boundary is missing. SCMA-50a is a separate missing multi-request read atomicity case and remains independently countable. The combined existing `test_scma_batch_write_prevalidation_is_atomic` already covers BIO-11, BIO-15W/R, BIO-16W, BIO-17 and BIO-18; do not add registrations for these behaviors.

## Accessor/proxy reconciliation

The existing [allocator ledger](allocators.md) ACC-14–ACC-31 remains the compatibility alias for prior broad accessor/proxy inventory. Do not add its counts to this supplement. The lifecycle-only [accessor ledger](scma_accessor.md) SACC-L01–L45 remains separately authoritative for lifecycle/state behavior; its seven confirmed MISSING and three DRAFTED cases are outside this supplement.

Cross-prefix exact-body audit found these direct proxy behaviors already covered:

- Mutable proxy valid arrow write-back at scope exit: `test_scma_proxy_valid_arrow_writes_back_on_scope_end` (ACC-20).
- Invalid mutable assignment is a no-op on backing storage: `test_scma_proxy_invalid_assignment_is_noop` (ACC-31).
- Invalid proxy error and accessor error propagation; one proxy failure does not block a later valid operation; proxy instances hold independent errors: named tests in `test_scma_accessor_proxy_chain_errors.cpp` (ACC-22/23/24 aliases).
- Invalid const index/arrow paths: named const proxy tests (ACC-26).
- Shared-handle observer behavior: `test_scma_accessor_shared_handle_binding_semantics` proves two initialized accessors bound to one handle observe writes through either accessor (ACC-14/16). This is same-allocator aliasing, not independent snapshot ownership.

The following remain **PROVISIONAL**, not confirmed missing, because ACC-27–ACC-30 lack a sufficiently exact full method/contract audit in the existing ledger: valid const-proxy reads/conversion; proxy copy/move constructor parent/index/error behavior; individual `read_struct`/`write_struct`/`read_at`/`write_at` failure mappings; mutable proxy destructor write-back failure propagation. Proxy copies and moves are not accessor lifecycle rows; they remain within proxy semantics. No external observer/ownership object exists in this API: accessors are non-owning handle bindings and proxies retain a parent accessor pointer, so tests must not imply that destroying one accessor frees the handle or that proxy owns it.

## Count aliases and exclusions

- Keep `ACC-14–ACC-31` as aliases only; this supplement adds no second count for already-covered proxy or accessor behavior.
- Keep `SACC-L01–L45` lifecycle/state totals separate.
- Unique net new independent cases beyond existing allocator IDs: BIO-07/08 (zero-size null buffers), BIO-09/10 (offset greater than logical size), BIO-13/14 (valid zero-size at logical end), and BIO-16R (spare-capacity logical-size boundary): **7 new cases**. Existing missing IDs to retain without re-adding to global counts: BIO-01–04 alias SCMA-51b/a/d/c, BIO-06 alias SCMA-50b, and SCMA-50a (multi-request read atomicity). Strengthening only: add unchanged-destination assertion to existing `test_scma_read_bounds_checks` for BIO-12; optional validation-precedence assertion for BIO-05. The prior allocator ledger also flagged const/successful proxy behavior; preserve proxy rows as provisional where evidence is incomplete.
- Native Windows: these are source-level deterministic conditions and require no platform-specific expectation split. No Windows run is claimed.







