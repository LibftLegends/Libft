# CMA native allocation failures and test-build leak coverage

**Implementation update, 2026-12-18** — All 14 production cases (CNP-L01–02 and CNP-O01–12) and five test-support cases (CNP-T01–05) passed on Linux with metadata protection enabled. [Case mapping and verification](../review_checkpoint.md#cma-test-progress). The original audit follows.

This closes the CMA source and test-body review for its public header. It adds 14 production-path cases (two control-state and 12 ordinary) to the prior 51. The separate test-build leak inventory contains 23 missing cases (18 existing proposals and five additions here), two provisional cases and one held case. Test-support counts stay separate from the production-path count.

## Production-path cases

| ID | Independent test case |
|---|---|
| CNP-L01 | Start with allocator thread safety disabled. Fail the outer native `std::malloc` request for the allocator mutex wrapper via public enable. Verify NO_MEMORY, no published mutex, cleared transition and successful retry. CMT-L01 fails the distinct native allocation inside recursive-mutex initialization. |
| CNP-L02 | With a valid replacement hook table ready and allocator synchronization enabled, fail the metadata write-enable step of `cma_set_backend()`. Verify INVALID_STATE and no new hook table published. Exercise this with no existing live backend-owned blocks, so backend replacement policy does not enter the test. |
| CNP-O01 | Force a new page in the default `cma_malloc()` route, and fail its native payload allocation. Verify null, the `page creation` record, unchanged counts, and successful retry once the hook is removed. |
| CNP-O02 | Permit the native page payload but fail allocation of its `Page` descriptor via `cma_malloc()`. Verify null, the descriptor-site hit, release of the temporary native payload, and no new published page. |
| CNP-O03 | Permit the page payload and descriptor, then fail allocation of its first `Block` metadata in the default allocator. Verify both temporaries are released and no page or block is published. |
| CNP-O04 | Force default `cma_realloc()` to acquire a new page for a live allocation. Fail native payload allocation. Verify the function returns null and preserves the original pointer's ownership, size and seeded payload. |
| CNP-O05 | Force default `cma_aligned_alloc()` to use a new page for a valid aligned request. Fail native page payload allocation. Verify null and unchanged accounting, then disable injection and verify the same request succeeds with the required alignment. |
| CNP-O06 | With metadata protection enabled and a known chunk outside a write guard, fail the native write-enable call while reaching `cma_malloc()`'s page-backed path. Verify null, the `metadata guard` record, unchanged counters and the operation released before retry. |
| CNP-O07 | Fail the native write-enable call during `cma_realloc()` for a live page-backed block. Verify null, exact stage arrival and unchanged original data and ownership. |
| CNP-O08 | Fail the native write-enable call in `cma_aligned_alloc()` after the request passes size/alignment validation and skips the small arena. Verify null, exact stage arrival and unchanged accounting. |
| CNP-O09 | Fail the native write-enable call in `cma_checked_free()` for a live page-backed block. Verify INVALID_STATE and unchanged ownership and contents before an ordinary cleanup. |
| CNP-O10 | Call `cma_bzero_and_free()` on a live small-arena allocation with a seeded pattern. Verify the small-arena branch records the full tracked wipe size before release. The existing marker test uses the page-backed route. |
| CNP-O11 | Call `cma_bzero_and_free(nullptr)` with a clean wipe marker. Verify no wipe is recorded and accounting remains unchanged. |
| CNP-O12 | Request zero bytes with valid alignment in `cma_aligned_alloc()` on the default route. Verify a minimally usable aligned allocation and free it through CMA. Existing zero-size allocation coverage is for `cma_malloc()`. |

### Native seam design and reachability

- The custom failure controller routes around the default allocator. It cannot reach native page creation, metadata write-enable, or the `std::malloc` wrapper allocation in `cma_allocator_lock.cpp`. CNP cases describe missing tests pending narrowly scoped test-build seams at their actual calls. They do not carry a claim of an existing hook or verified runtime failure.
- The default `create_page()` sequence in `cma_utils.cpp` acquires payload, descriptor, then metadata, and publishes only after all three succeed. CNP-O01 accepts the former CMA-05 root outcome, and CNP-O06 accepts the former CMA-07 metadata guard outcome. Both were provisional and excluded from the prior total. Use isolated state or verify no suitable existing free block before arming page injection. Seed ordinary bounded requests that bypass the small arena and force the heap branch where needed. A huge request and a returned null are insufficient evidence.
- Since allocation, descriptor and metadata failures return the same public pointer result, capture the intended hook consumption and allocation/release evidence separately. A one-shot site-specific failure avoids intercepting allocations from the test harness, tracing, or cleanup. Use only a normal native build with metadata protection enabled for write-enable tests. Before arming, establish a chunk and exit a successful guard so the next call reaches the native write-enable attempt. Do not rely on leaving real pages in an invalid state to manufacture a failure.
- CNP-O10 checks wipe extent and release without reading freed storage. Verify byte clearing only at a pre-release observation point if the test expands beyond the existing marker. Successful cap checks, exact alignment guard inputs and custom backend failures keep their existing IDs.

## Test-build leak helpers

The [18 earlier leak cases](cma_leak_api_audit.md#atomic-candidate-ledger) remain distinct. The latest whole-tree search found the five CMA leak functions defined in `cma_debug.cpp`, with no registered body asserting their results. For the existing page-backed leak fixtures use a size strictly above `CMA_SMALL_ARENA_MAX_ALLOCATION` and take the baseline after setting up capture and temporary storage. The existing ledger's use of “arena” denotes the default allocator; its intended fixtures must use page-backed storage for the current leak code paths.

The leak code currently walks `page_list` only. Small live default-arena allocations are tracked for allocation size and release but do not appear in those pages. The [CMA README](../../Modules/CMA/README.md) describes the leak APIs in terms of live allocations without omitting small-arena allocations. These five tests preserve that public test-build behavior as an explicit review target.

| ID | Independent test case |
|---|---|
| CNP-T01 | Allocate an unignored small-arena block and verify the leak summary shows one additional live block and its tracked bytes. |
| CNP-T02 | List live entries with a verified-capacity buffer and assert the small block's address and tracked size appear. |
| CNP-T03 | Untrack a live small block and verify it becomes ignored while remaining a live allocation available to the caller. |
| CNP-T04 | Track an already ignored small block and verify it returns to the live entry list. |
| CNP-T05 | Capture a report containing a small live allocation and verify the record matches its address and tracked size. |

The zero-live query and freed-page-block cases from the earlier ledger still need stable isolated fixtures. Do not reset the shared allocator during ordinary registered tests. Custom backend leak ownership remains a separate contract question. Keep the existing backend-replacement and concurrency holds open while implementation and native testing are pending.

## Public header review index

| Public declarations in `CMA.hpp` | Evidence |
|---|---|
| Backend install, clear and status | [Backend audit](cma_backend_state_audit.md), [transitions](cma_transition_and_dispatch.md), and native metadata failure above |
| Malloc, realloc, aligned allocation, ordinary free, checked free, secure free and string-array free | [Allocator ledger](allocators.md#cma), [dispatch](cma_transition_and_dispatch.md), [string-array cleanup](cma_free_double_audit.md), and native failures above |
| Three size queries, allocation cap and logging, basic and extended statistics | [Allocator ledger](allocators.md#cma) and [dispatch](cma_transition_and_dispatch.md) |
| Ordinary, timed and try thread-safety setters and current mode | [Allocator ledger](allocators.md#cma), [transitions](cma_transition_and_dispatch.md), and the native setup cases above |
| Five test-build leak functions | [Leak API review](cma_leak_api_audit.md) and the small-arena supplement above |
