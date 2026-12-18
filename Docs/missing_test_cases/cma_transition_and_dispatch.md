# CMA transition and backend dispatch follow-up

**Implementation update, 2026-12-18** — CMT-L01–06 and CMT-O01–12 passed on Linux. CMT-L06 runs separately via `make -j1 test-cma-thread-exit`. Both checked-free corrections are in place. [Case mapping and verification](../review_checkpoint.md#cma-test-progress). The original audit follows.

This pass adds 18 runtime cases comprising six allocator/control-state cases and 12 ordinary cases. Two existing checked-free bodies need stronger assertions. No historical MISSING parent is retired. The [allocator ledger](allocators.md) and [backend audit](cma_backend_state_audit.md) retain the previously accepted cases.

## Allocator and backend transitions

| ID | Independent test case |
|---|---|
| CMT-L01 | Start with thread safety disabled and no allocator operation active. Force native recursive-mutex storage allocation to fail during public timed enable. Verify the one-shot hook was consumed, NO_MEMORY is returned, the mode stays disabled, no transition stays pending, and a later unmodified enable succeeds. |
| CMT-L02 | From the same disabled starting state, pass valid backend hooks to `cma_set_backend()` and fail native recursive-mutex storage allocation during its prerequisite enable. Verify hook consumption, INITIALIZATION_FAILED, no backend publication and a disabled allocator mode. |
| CMT-L03 | From disabled mode with a worker holding an active allocator operation, call timed enable in another thread. Wait for the transition marker, then release the worker. Verify enable completes successfully and publishes enabled mode. Existing waiting-transition evidence targets disable. |
| CMT-L04 | From disabled mode keep a worker's allocator operation active until a timed enable expires. Verify TIMEOUT, disabled mode and cleared pending marker, then release and join the worker. |
| CMT-L05 | With another thread's disable transition confirmed pending, request a second transition. Verify THREAD_BUSY and that the first transition still completes once its worker releases the operation. |
| CMT-L06 | In a dedicated worker, acquire a CMA operation and exit the thread without an explicit unlock to exercise the internal pthread-key cleanup. Verify worker setup succeeded and a subsequent bounded mode transition completes. Keep failure handling isolated so a broken cleanup cannot leave the shared suite stuck. |

Use the one-shot `pt_recursive_mutex_fail_native_allocation_for_test` flag defined by PThread for CMT-L01/02. An active or already created mutex could bypass this branch. Disable and confirm quiescence first, construct hook storage before arming, then capture whether the flag was consumed before reset. These cases reach native mutex storage allocation, which is distinct from an outer wrapper allocation failure. CMA's outer wrapper uses `std::malloc` and remains without a precision injection seam.

For transition cases pre-create the synchronization resources, keep the target mode known, and avoid managed allocations while a transition is pending. Use explicitly synchronized worker state, a bounded wait, and cleanup before test assertions. CMT-L06 exercises allocator TLS teardown. A case that calls `cma_unlock_allocator()` before worker exit cannot cover it.

## Routing, bounds and failure cases

| ID | Independent test case |
|---|---|
| CMT-O01 | Install valid backend hooks without `aligned_allocate`. Use a valid alignment stricter than the backend's ordinary allocation guarantees. Assert any non-null result meets the requested alignment and is freed by its owner. The README promises aligned storage and leaves rejection versus supported fallback open. |
| CMT-O02 | Allocate in the default arena, record `cma_block_size()`, then install a backend whose ownership hook declines that pointer. Verify the original size is still reported. The current implementation returns zero whenever any backend is enabled, even for known arena storage. |
| CMT-O03 | With a live arena allocation and thread safety enabled, fail mutex acquisition during `cma_checked_free()`. Verify the outward lock failure, consumed override marker and that the allocation is still owned and its data unchanged before retry. |
| CMT-O04 | With a known live arena allocation, fail mutex acquisition during `cma_bzero_and_free()`. Verify the attempt reaches the arena mutex and preserves the allocation and payload. Restore the hook and wipe/free it during cleanup. |
| CMT-O05 | With backend hooks installed, call `cma_realloc(nullptr, n)` for a positive size. Verify exactly one allocation callback, the requested size and ownership of the result. CMA-10 covers the default route. |
| CMT-O06 | With a tracked backend pointer, call `cma_realloc(pointer, 0)`. Verify null result, exactly one deallocation and no realloc callback. CMA-11 covers the default route. |
| CMT-O07 | Arm an allocation cap and request a larger size via `cma_malloc()` while a counting backend is installed. Verify null, the allocation-limit marker, and zero allocate callbacks. |
| CMT-O08 | Arm an allocation cap after creating a live backend allocation. Request a larger size via `cma_realloc()`. Verify null, no realloc or deallocation callback, and original ownership and bytes intact. |
| CMT-O09 | Arm an allocation cap below a small valid aligned request with an aligned callback installed. Verify null and zero callback invocations. The existing aligned failure test permits the request and fails the callback itself. |
| CMT-O10 | Query a live default-arena pointer via `cma_checked_block_size()` while an installed backend declines ownership. Verify SUCCESS and the recorded size, and confirm the backend's size callback was never called. |
| CMT-O11 | Release a live default-arena pointer via `cma_checked_free()` while an installed backend declines ownership. Verify success, no backend deallocation callback, and the expected default-arena accounting change. |
| CMT-O12 | Clear an already disabled backend. Verify SUCCESS, disabled state and continued ability to allocate via the default path. |

Fixtures involving both allocators must create the arena allocation before installing the backend. Count distinct callbacks instead of inferring the selected owner from a successful return alone. Restore any mode, cap or backend before evaluating assertions, and check live ownership before a failure-controller sweep can hide a leak.

## Existing evidence corrections

- In `test_cma_core_checked_free_offset`, assert exact INVALID_ARGUMENT and verify the original allocation remains owned with its seeded bytes before freeing it once.
- In `test_cma_core_checked_free_invalid`, assert exact INVALID_ARGUMENT and no changes to allocator accounting around the stack-pointer rejection.
- The old CMA-38 description says the output is untouched on mutex failure. `cma_checked_block_size()` sets the output to zero before lock acquisition and the registered body explicitly asserts zero. This is a ledger correction, with no change to the test count.
- CMA-47's existing backend test checks reallocation ownership and size but omits payload preservation, as already recorded. Its restoration path also needs care because early returns can leave global hooks installed.

Backend replacement with live allocations, external hooks running concurrently, and metadata protection failure still need their own contract and seam review. CMT-O01 and CMT-O02 record the observable public behavior while leaving those separate questions open.
