# GetNextLine native mutex allocation case

[29 stream cases](get_next_line_stream_batch.md) passed on Windows and Linux, including FND-10h1 and FND-10h2. Earlier findings below describe the audit baseline.

This supplement resolves `FND-10h2` from `missing_test_case_count.md` and the main GetNextLine audit. It is one additional independently runnable GNL test case; `FND-10h1` (outer CMA-backed nothrow wrapper allocation) is already counted separately. No source, test, tracker, or build files were edited or run.

## Finding

| ID | Distinct site | Expected GNL assertions | Existing evidence | Status |
|---|---|---|---|---|
| FND-10h2 | `gnl_stream::enable_thread_safety()` successfully allocates its wrapper, then `pt_recursive_mutex::initialize()` fails its separate native `std::malloc(sizeof(std::mutex))`. | Returns exact `FT_ERR_NO_MEMORY`; stream remains initialized and reports `is_thread_safe()==FT_FALSE`; its configured callback/source remains usable; CMA live-allocation slots return to their pre-call baseline after wrapper deletion; retry enable succeeds and reports true; destroy returns CMA slots to baseline. | `pt_recursive_mutex_fail_native_allocation_for_test` is a one-shot thread-local test hook in `PThread/pthread_recursive_mutex.cpp:65`. `test_pthread_recursive_mutex_native_allocation_failure_allows_retry` proves the standalone mutex failure and retry, but no body calls `gnl_stream::enable_thread_safety()` under this hook. `test_gnl_stream_enable_thread_safety` does not exist. | MISSING, +1 |

## Why this is a distinct case from FND-10h1

`gnl_stream::enable_thread_safety()` first uses `new (std::nothrow) pt_recursive_mutex()`. In this workspace, the global nothrow `operator new` routes through `cma_malloc` (`CMA/cma_global_overloads.cpp`), which is the outer-wrapper allocation site already tracked by FND-10h1. After wrapper creation, the method calls `pt_recursive_mutex::initialize()`. That method allocates native mutex storage using `std::malloc` and has its own one-shot failure hook. The nested native allocation is not controlled by the outer CMA size limit, so its cleanup and retry path needs one additional GNL test.

On nested failure, `pt_recursive_mutex::initialize()` returns `FT_ERR_NO_MEMORY` and marks that mutex object destroyed. `gnl_stream::enable_thread_safety()` then deletes the wrapper and returns the same error without storing it in `_mutex`. The stream's own state and configured source should remain intact.

## Independent test setup and resource assertions

Use a normal typed `gnl_stream` local object. Initialize it and configure a callback before enabling the CMA failure controller. Begin the controller and record `controller.allocation_slots` after setup as the live-slot baseline. Then set `pt_recursive_mutex_fail_native_allocation_for_test = true`, call `enable_thread_safety()`, and immediately capture both the exact returned error and `hook_consumed = !pt_recursive_mutex_fail_native_allocation_for_test`. Only after capturing both values, unconditionally clear the hook for recovery; make assertions against the captured values:

1. The captured error is exactly `FT_ERR_NO_MEMORY`.
2. The captured `hook_consumed` value is true. Do not check the hook after clearing it: that would pass even if the native allocation site was never reached.
3. `stream.is_thread_safe()` remains false.
4. A callback read still succeeds, proving GNL remains initialized with its prior source.
5. The CMA live-slot count equals the recorded baseline. The wrapper was allocated by CMA and then deleted; native storage was never allocated.
6. A second `enable_thread_safety()` succeeds and `is_thread_safe()` becomes true.
7. `stream.destroy()` succeeds and the CMA live-slot count returns to baseline.
8. The CMA controller can end with no GNL wrapper allocations left outstanding.

The `test_cma_failure_controller` provides allocation-slot tracking and exact call-index injection; here the native thread-local hook is the deterministic failure trigger, while slot equality proves the outer wrapper cleanup. No broad allocation sweep is needed, and no raw-storage fixture is needed for `gnl_stream`.

## Existing lock-failure body cleanup note

`test_gnl_stream_read_lock_failure` and `test_gnl_stream_destroy_lock_failure` in `test_get_next_line_stream_lock_failure.cpp` assert while their process-wide lock-failure override is still active. If an assertion returns early on an unexpected result, the override can leak into later tests. This is a setup/cleanup strengthening ticket for the existing bodies, not another independently registered behavior and not part of the 36-case count. Capture the operation result, restore the override unconditionally, then assert. Windows' abort helper uses in-process `siglongjmp` recovery, so generic subprocess wording does not describe that platform path.

## Reconciled count

The main `get_next_line.md` ledger now counts **36 confirmed missing cases**: 29 lifecycle/state and 7 read/error cases. `FND-10h2` is counted once in that total. The C API supplement's separate `M=10, P=19, C=5` subtotal is unchanged; do not add `FND-10h2` to the C API subtotal. `FND-10h1` remains a separate already-counted missing case.
