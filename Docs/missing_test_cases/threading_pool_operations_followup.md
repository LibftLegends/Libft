# Thread pool operation and worker failure follow-up

[Threading pool worker handoffs draft registrations](threading_pool_workers_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading pool resource failures draft registrations](threading_pool_failures_drafts.md) are awaiting compilation and execution. The original audit follows.

[Threading pool lifecycle and moves draft registrations](threading_pool_lifecycle_drafts.md) are awaiting compilation and execution. The original audit follows.

Static Windows-workspace audit of ordinary `ft_thread_pool` submit/wait/destroy operations and its private initialization/worker paths. Reconciled `thread_pool.hpp`, `threading_thread_pool.cpp`, the actual registered bodies in `test_thread_pool.cpp` and `test_template_thread_pool_thread_safety.cpp`, and [thread_pool_lifecycle.md](thread_pool_lifecycle.md). Each new row below is one independently runnable `FT_TEST` with a deterministic target. No source, tests, builds, or rollups were changed or run. `ft_thread` lifecycle cases are excluded.

## Existing coverage reconciliation

The direct pool sources have **9 registered `FT_TEST` bodies**. They cover normal work, cancellation, move execution, worker-side submission, callable-wrapper CMA failure/retry, worker-storage-retry assertion, cleanup-before-wait-return, and safety locking. Existing TP-G03/04/10/11, TP-G17–25 and TP-G30/31 remain in the lifecycle ledger and are not duplicated here. Queue-full rejection/recovery remains TP-G10; this sheet does not add another capacity case.

The `test_thread_pool_resets_error_status` callable-allocation failure is specifically `ft_function`'s callable-object allocation: its captured lambda is larger than one byte and `cma_set_alloc_limit(1)` denies it before `ft_queue::enqueue` allocates a node. A distinct enqueue-node allocation failure is proposed below.

**Existing evidence correction, no new registration:** `test_threading_pool_can_retry_after_worker_storage_allocation_fails` constructs the pool for 32 workers but sets the allocation cap to 1. In `initialize()`, the first CMA-backed request is `new (std::nothrow) pt_recursive_mutex()` for `_work_mutex`; that request fails before `_workers.reserve(32)` and before any worker is constructed. The existing body proves early initialization rollback and successful retry, but does not prove worker-vector reserve failure. The exact vector-reserve target is isolated in TPO-W02 below; the old name/comment should not be used as evidence for that target without adding the record assertions described here.

## Incremental cases

| ID | Exact fixture, seam, and call | Expected result |
| --- | --- | --- |
| TPO-W01 | Construct `ft_thread_pool pool(0U, 0U)` so successful setup creates no workers. Set `pt_recursive_mutex_fail_native_allocation_for_test = true`, then call `pool.initialize()`. Copy/reset the one-shot flag state before later work. | The flag is consumed; `initialize()` returns `FT_ERR_NO_MEMORY`, `pool.get_error()` reports `FT_ERR_NO_MEMORY`, and a later `initialize()` succeeds, proving the failed work-mutex setup left the pool retryable. This targets the native storage inside the pool's first `_work_mutex`, separately from TP-G31's optional thread-safety mutex failure and separately from CMA allocation of the outer mutex object. |
| TPO-W02 | Construct `ft_thread_pool pool(32U, 0U)`. Clear `g_cma_malloc_failure_for_test`, set `cma_set_alloc_limit(sizeof(pt_recursive_mutex))`, and call `pool.initialize()`. Snapshot the failure record immediately; reset the limit before assertions or retry. | Initialization returns `FT_ERR_NO_MEMORY`; the record is `{size = 32U * sizeof(ft_thread), allocation_limit = sizeof(pt_recursive_mutex), error = FT_ERR_NO_MEMORY, phase = "allocation limit"}`. The cap admits the first outer work-mutex object, whose native backing uses `std::malloc`, and rejects the later `ft_vector<ft_thread>::reserve(32)` request. No worker was started. Retrying with `pool.initialize(1U, 0U)`, submitting one task, waiting, and destroying all succeed. This is the exact worker-storage allocation checkpoint absent from the current cap-1 body. |
| TPO-Q01 | Initialize a one-worker pool. Use a captureless lambda (`sizeof(lambda) == 1`) that increments a static atomic counter. Clear the CMA failure record, set allocation limit to 1, call `pool.submit(lambda)`, snapshot the record, then reset the limit. | The callable's one-byte `ft_function` allocation succeeds, then the first `ft_queue<ft_function<void()>>::QueueNode` allocation fails; `pool.get_error()` is `FT_ERR_NO_MEMORY`, the call record size is `sizeof(ft_function<void()>) + sizeof(void*)`, limit is 1, and the task counter remains zero. After resetting the cap, resubmit, wait and destroy; the counter becomes one. This isolates queue-node failure from the already-tested callable-wrapper allocation failure. |
| TPO-O01 | Initialize `ft_thread_pool pool(0U, 0U)`. Set `pt_recursive_mutex_lock_override_error_code` to `FT_ERR_IO`, call `pool.submit([] {})`, then immediately restore the override before querying diagnostics or cleanup. | The work-mutex lock is attempted exactly once and `pool.get_error()` is `FT_ERR_IO`; the callable is not queued or run. Destroy succeeds after the override is reset. A zero-worker pool ensures the worker cannot consume the global lock override first. |
| TPO-O02 | Initialize a zero-worker pool, set the recursive-mutex lock override to `FT_ERR_IO`, call `pool.wait()`, then restore the override before reading the error. Call `wait()` once more with no override. | The first void call exits from its work-mutex lock failure and records `FT_ERR_IO`; the second idle wait returns normally and resets the diagnostic to `FT_ERR_SUCCESS`. No worker thread races to consume the seam. |
| TPO-O03 | Initialize a zero-worker pool. Set the recursive-mutex lock override to `FT_ERR_IO`, call `pool.destroy()` once, and restore the override immediately after return. | `stop_workers()` makes exactly one failing work-mutex lock attempt, still sets the stop flag/wakes waiters, and `destroy()` completes cleanup while returning the original `FT_ERR_IO`. A fresh `initialize()` then succeeds. This checks first-error propagation and cleanup after the only deterministic stop-lock failure branch. |

## Native worker startup and cleanup contract

Use the [thread owner's native startup seam](threading_thread_start_and_transfer.md) to select the calling pool and worker index. Capture each accepted worker's actual join before removing the failure. The scheduler has its own caller-side rollback and needs independently targeted assertions.

| ID | Independent case and expected result |
|---|---|
| TH-G03 | Launch one pool worker successfully, then deny the second native create with a recoverable error. Require one joined worker, destroyed pool state, no owned pool resources and a clean retry. Count the historical provisional row once here. |
| TPO-W03 | Deny the first pool worker's native create after work mutex, task storage and worker-vector reserve succeed. Require destroyed state, cleanup of all three prepared owners and no worker join attempted. |
| TPO-W04 | Park the worker at its first empty-queue atomic wait. Inject FT_ERR_IO only there. Require the caller's next wait to expose FT_ERR_IO and explicit destroy to finish its cleanup. The current worker silently exits without publishing a failure. |
| TPO-W05 | Allow one accepted task to finish and retire its callable, then fail only that worker's next work-mutex acquisition. Verify an idle waiter can observe the worker failure and outstanding bookkeeping is resolved. The current early return leaves the active count incremented. |
| TPO-W06 | With one running gated worker, induce a recoverable failure only for the calling thread's idle wait on the current idle epoch. Require the exact reported error and subsequently release the worker, verify a second wait succeeds and destroy normally. |
| TP-G19a | Pre-cancel a valid token and submit against a live U pool object. Require receiver abort before the pre-cancelled no-op. |
| TP-G19b | Pre-cancel a valid token and submit against a live D pool object. Require receiver abort before the pre-cancelled no-op. |
| TP-G26 | Enable pool safety and explicitly destroy. Observe the optional mutex released before worker stop, then initialize again and verify safety starts disabled. |
| TP-G27 | Move a D source into an I destination with a real safety mutex. Require release of the destination mutex before propagating D, verified before either object's destructor can hide the ownership error. |
| TP-G28 | Move an unsynchronized I source into a safety-enabled I destination. Verify the old mutex was released and the destination reports unsynchronized. |
| TP-G29 | Call the configured initializer with distinct sizes on I. Require the duplicate-initialize abort at entry. Use a child observation seam to distinguish any change of the preexisting configuration before abort; keep expected termination independent of whether the native harness can inspect parent memory afterward. |
| TPO-L01 | Self-move a U pool. Require source-state abort before the self-identity success branch. |
| TPO-L02 | With a real optional safety mutex, perform cleanup and report a failure from that exact step. Require explicit destroy to continue joining prepared workers and release task, worker and work-mutex ownership while returning the first error. |

TP-G19a/b and TP-G26–29 were separately recorded contract questions in the [original pool audit](thread_pool_lifecycle.md). Apply the shared lifecycle rule to those exact operations. TPO-W04/05 require a deterministic worker-local seam because a process-global wait or lock override can hit the caller instead of the worker. A worker fault must be reported through the owner and allow waiting and destruction to finish. Do not reproduce an unbounded wait in a test.

## Counts

- New independent cases: **19** (13 lifecycle or ownership cases and six ordinary cases). The six original entries here count TPO-W01, TPO-W02 and TPO-O03 as lifecycle, and TPO-Q01 and TPO-O01/02 as ordinary. The native worker startup and cleanup contract table adds ten lifecycle or ownership cases and three ordinary fault cases.
- Existing-body evidence correction: **1**, not a new registration (the cap-1 initialization retry test fails at outer work-mutex allocation, not worker-vector reserve).
- Existing direct pool tests inspected: **9**. The preexisting 42 pool lifecycle test-change count remains the baseline, before these additional cases.
