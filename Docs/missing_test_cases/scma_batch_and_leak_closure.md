# SCMA batch I/O and leak-helper review

**Implemented and passed on Linux, 2026-12-18** — SCB-O01–12, SCB-T01–07 and SCMA-LH-13. [Tests and results](../review_checkpoint.md#scma-test-progress). The original audit follows.

This pass adds 12 production-path cases and one existing-body correction. The separate test-build leak inventory now contains 22 cases, including eight admitted by this pass. No historical MISSING parent is retired.

## Production batch I/O

| ID | Independent test case |
|---|---|
| SCB-O01 | Submit a write batch with a valid first request and a stale second handle. Verify INVALID_HANDLE and that neither live block's payload changes. The existing atomic rejection test targets a range error. |
| SCB-O02 | Submit a read batch with a valid first request and a stale second handle. Verify INVALID_HANDLE and both destination sentinels unchanged. SCMA-50a covers later range rejection. |
| SCB-O03 | Submit a write batch with a valid first request and a null source on the second valid handle. Verify INVALID_POINTER and both original payloads unchanged. |
| SCB-O04 | Submit a read batch with a valid first request and null destination on the second valid handle. Verify INVALID_POINTER and unchanged first destination. |
| SCB-O05 | Write two overlapping spans of the same handle using independent live source buffers. Verify the requests commit in array order and preserve bytes outside the combined range. |
| SCB-O06 | Read two valid spans into overlapping regions of one independent caller-owned destination buffer. Verify copy order and preservation outside the combined output span. |
| SCB-O07 | Call the write batch with a non-null request array and count zero. Use a valid first request that would modify the block if processed. Verify SUCCESS and unchanged payload. The older case uses a null array. |
| SCB-O08 | Call the read batch with a non-null request array and count zero. Verify SUCCESS and that a valid first request's destination is untouched. |
| SCB-O09 | Use a positive nonzero offset in a batch write whose length ends exactly at the logical block boundary. Verify success, exact written suffix, and unchanged prefix. Existing exact-fit evidence starts at offset zero. |
| SCB-O10 | Use a positive nonzero offset and length in a batch read ending exactly at the logical boundary. Verify success, exact returned suffix, and untouched destination sentinels. |
| SCB-O11 | Inject allocator mutex failure for an otherwise valid multi-request write batch. Verify the exact failure and neither handle has changed after restoring normal locking. The existing lock test goes through a one-item scalar wrapper. |
| SCB-O12 | Inject allocator mutex failure for a valid multi-request read batch. Verify the exact failure and both outputs are unchanged after restoring normal locking. |

Use distinct initial values and replacement values. For stale-handle cases, establish that the handle was once live, reuse its index and confirm that the replacement is still valid. Keep request descriptors and unrelated buffers live and unchanged throughout the call. The transfer loops reread descriptor contents and discard the result of revalidation. The public contract needs to clarify array stability and descriptor/output separation, or the implementation needs to preserve its validation results defensively.

The existing `test_scma_batch_write_prevalidation_is_atomic` checks only the first block after rejection. Add a readback of the second block before the successful retry to ensure neither was modified. Earlier SCMA-BIO-12 already owns the separate read-bounds sentinel correction.

## Test-build leak helpers

The [low-level review](scma_low_level_residuals.md#test-build-only-leak-inspection-api) lists 14 existing missing test-support cases. Keep those IDs. A freshly initialized SCMA heap has no allocated handles until explicitly allocated, so its zero-entry case can use fixture-owned state without touching the process-wide CMA allocator. No direct registered leak-helper assertions were found in the SCMA tests.

| ID | Independent test case |
|---|---|
| SCMA-LH-13 | Capture `scma_report_leaks()` with one known included and one known ignored block. Check the exact summary fields and only the unignored handle record. The report writes to stdout and can use the existing descriptor capture design. |
| SCB-T01 | Force the allocator lock to fail on `scma_get_leak_summary` with a live runtime. Verify SYS_MUTEX_LOCK_FAILED and all output fields retain distinct sentinels. |
| SCB-T02 | Force lock failure on `scma_get_leak_entries` with a valid output array and count. Verify the error, unchanged count and unchanged array. |
| SCB-T03 | Force lock failure on `scma_report_leaks`. Verify the error and zero report bytes. |
| SCB-T04 | Force lock failure when untracking a known included live handle. Verify the error and that it remains included after restoring normal locking. |
| SCB-T05 | Force lock failure when tracking a known ignored live handle. Verify the error and that it stays ignored after restoring normal locking. |
| SCB-T06 | Keep a replacement live at the index of a stale handle. Attempt to untrack the stale handle. Verify INVALID_HANDLE and that the replacement remains included. |
| SCB-T07 | Keep an ignored replacement live at the index of a stale handle. Attempt to track the stale handle. Verify INVALID_HANDLE and that the replacement stays ignored. |

For lock-failure fixtures, use live handles, enabled native synchronization and no operation already held by the test caller. Set the override only around the target call. For report tests, capture stdout, then restore and flush the appropriate streams before assertions. Normalize CRLF for record comparisons and check only the stable fields of the report. Stack-trace contents vary by toolchain and are not part of the assertion.

## Public header review index

| Public surface | Reviewed evidence |
|---|---|
| Runtime lifecycle, handles, native synchronization and transition boundaries | [Allocator ledger](allocators.md#scma), [runtime lifecycle follow-up](scma_runtime_lifecycle_followup.md), and [low-level review](scma_low_level_residuals.md) |
| Allocation, size, freeing, resize, compaction, and secure wipe | [Allocator ledger](allocators.md#scma), [tail-free and coalescing evidence](scma_low_level_residuals.md#tail-free-and-coalescing-regressions), and [runtime follow-up](scma_runtime_lifecycle_followup.md) |
| Scalar and batch read/write | [Earlier batch audit](scma_batch_io.md) and the cases above |
| Stats, debug dump, and five test-build leak helpers | [Low-level review](scma_low_level_residuals.md) and the test-support cases above |
| Typed accessor and both proxy classes | [Accessor lifecycle](scma_accessor.md) and [accessor/proxy follow-up](scma_accessor_proxy_followup.md) |

Native validation and implementation remain pending. The accessor return-status questions, lifecycle contract discrepancies and exact allocation seams remain assigned to the corresponding rows rather than inferred from existing test names.
