# SCMA runtime lifecycle and allocation-site review

[SCMA runtime draft registrations](scma_runtime_drafts.md) are awaiting compilation and execution. The original audit follows.

This pass adds 15 independent runtime cases (11 lifecycle and four ordinary) and five corrections to existing bodies. No historical MISSING parent is retired. The [allocator ledger](allocators.md#scma), [low-level review](scma_low_level_residuals.md) and [batch I/O review](scma_batch_io.md) retain their earlier cases.

## Runtime lifecycle and synchronization

| ID | Independent test case |
|---|---|
| SCRT-L01 | Start offline with synchronization disabled. Force native recursive-mutex storage allocation failure while calling `scma_initialize()`. Verify the one-shot hook is consumed, NO_MEMORY is propagated, the heap remains offline, no runtime mutex is published and a retry initializes. The earlier initialization lock-failure test has a successfully created mutex. |
| SCRT-L02 | With a live runtime in explicitly caller-synchronized mode, force the native recursive-mutex storage allocation to fail during timed enable. Verify NO_MEMORY, unchanged disabled mode, no pending transition, and live handle contents untouched. |
| SCRT-L03 | From disabled mode with a worker holding a logical SCMA operation, request timed enable in another thread. Observe the pending transition, release the worker, then verify synchronization is enabled. The existing active-operation success test requests disable. |
| SCRT-L04 | Keep the worker's logical operation active until timed enable expires. Verify TIMEOUT, disabled mode and cleared pending marker, then release and join the worker. |
| SCRT-L05 | With another thread's transition pending, request a second transition. Verify THREAD_BUSY and verify that the first transition still completes after its blocker releases. |
| SCRT-L06 | In an isolated worker, take a SCMA operation and let the thread exit without an explicit unlock. Verify the pthread-key destructor drains the operation by completing a subsequent bounded mode switch. Use a fixture that cannot strand the shared runtime if cleanup fails. |
| SCRT-L07 | With a logical operation owned by the caller in disabled mode, request enable directly. Verify THREAD_BUSY, unchanged mode and balanced depth after explicit release. The existing same-thread check requests disable. |
| SCRT-L08 | Call `scma_mutex_close()` with no operation held. Verify SYS_MUTEX_UNLOCK_FAILED and zero depth. |
| SCRT-L09 | Call `scma_mutex_unlock()` with no operation held. Verify SYS_MUTEX_UNLOCK_FAILED and zero depth. |
| SCRT-L10 | Shut down a live runtime with a nonzero heap payload. Observe the heap immediately before its native release and verify the full tracked capacity was wiped. No assertion reads released storage. |
| SCRT-L11 | Shut down a live runtime with real block metadata. Observe the block table immediately before its native release and verify the full tracked table capacity was wiped. Verify observation at the actual shutdown stage. |

SCRT-L01/02 use the existing PThread one-shot native allocation flag. Establish disabled mode before arming so a cached runtime mutex cannot bypass the target. For SCRT-L03–07, use bounded waits, synchronized worker state and capture the outcome before restoring the initial mode. For SCRT-L10/11, add a test-build-only pre-release observation point at the two shutdown branches. The existing secure-wipe runtime helper erases still-live memory directly and cannot prove that shutdown did so.

## Ordinary cases

| ID | Independent test case |
|---|---|
| SCRT-O01 | Fill the current block table to capacity. Fail only the preferred growth allocation and let the exact-capacity fallback succeed. Verify the first attempt failed, the fallback allocation was reached, the new handle is usable and prior handles retain their bytes. The current SCMA site selector fails every matching attempt, so add a test-build-only first-attempt selector or a bounded one-shot counter. |
| SCRT-O02 | Seed a live SCMA block and request another block that needs heap growth within valid size bounds. Force the `grow_heap` site to fail, verify one failure observation, absence of a new live handle, unchanged prior size and bytes, and successful retry. The old late-allocate fixture rejects an unrepresentable request before heap growth. |
| SCRT-O03 | In caller-synchronized mode, allocate and round-trip data through public SCMA operations on one thread. Verify correct data, valid ownership and no installed native runtime mutex. The existing test covers just logical lock/unlock in this mode. |
| SCRT-O04 | Attempt positive-size resize of a known stale handle after index reuse. Verify INVALID_HANDLE and that the replacement handle's size and bytes stay unchanged. Existing zero-size and forced-lock-error tests reach earlier branches. |

## Existing-body corrections

| Registration | Required correction |
|---|---|
| `test_scma_shutdown_mutex_lock_failure` | Reset the lock override before querying runtime state. An offline query while the mutex is forced to fail returns false for a live runtime as well. Verify the runtime and a preexisting live block remain intact after the failed shutdown and then shut it down normally. |
| `test_scma_is_initialised_mutex_lock_failure` | Initialize a live runtime before arming the override. Verify it returns the failure sentinel during injection and reports initialized again after restoring normal locking. The existing body starts offline. |
| `test_scma_free_mutex_lock_failure` | Use a real live block, reset the hook before assertions, and verify unchanged handle validity and payload. The current invalid-handle fixture only verifies error precedence. |
| `test_scma_resize_mutex_lock_failure` | Use a real live block requiring positive growth. Verify unchanged size and payload after restoring normal locking. The current invalid-handle fixture only verifies error precedence. |
| `test_scma_handle_invalid_after_shutdown` | Call the validity query on the old handle while its index is occupied by the replacement. The current test checks the old handle only while the whole runtime is offline, then checks the two generation fields. |

SCMA-05 already records the existing initialization lock-failure correction. F-SCMA-06's earlier “covered” label only describes preservation on an invalid-size request; SCRT-O02 is the targeted heap-growth failure case. The dual block-table failure remains covered and is separate from success through the fallback.
