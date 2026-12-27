# File watcher worker results

All 11 planned worker cases are implemented. The first Windows run passed 7/11. FWW-01, FWW-L01, FWW-L02 and FWW-09 failed before the [watcher fixes](../../Modules/File/file_watch.cpp). The corrected runner passed 77/77 Windows watcher and Config checks and 67/67 watcher checks on Ubuntu. All 11 new cases passed three additional runs per platform. The changed sources and Config consumer also passed production syntax checks on both platforms.

The unfiltered Windows suite passed **18,150/18,150** (build/regression_20261219/worker_batch_all_complete.log) with 1,399 linked test objects. This verifies the 11 worker regressions alongside all older tests.

## Failure and cleanup checks

- The startup tests track allocations from worker launch, stop real thread creation at the PThread boundary, and verify resource release, lock depth and retry. A failed shared ownership allocation now returns FT_ERR_NO_MEMORY and closes the backend. Non-joinable starts clear callbacks and path data.
- The copy and move fixtures simulate an error after releasing the inactive destination. Initialization now returns that error before creating a new context or modifying the source.
- Event fixtures supply one controlled event and then stop. The unnamed event check clears the original path during callback execution to verify that the callback owns a valid snapshot for its duration.
- The stop tests count requests and joins. A failed lock after joining now leaves cleanup pending. A later stop completes cleanup without joining twice. This is distinct from a concurrent stop while another thread is still joining.

The [native watcher inventory](compat_file_watch.md) remains separate.

## Case index

| Plan | Test |
| --- | --- |
| [FWW-01](file_watch_worker_failures.md) | [test_file_watch_worker_control_block](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-02](file_watch_worker_failures.md) | [test_file_watch_worker_callable](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-03](file_watch_worker_failures.md) | [test_file_watch_worker_capsule](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-04](file_watch_worker_failures.md) | [test_file_watch_worker_native_create](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-05](file_watch_worker_failures.md) | [test_file_watch_worker_named](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-06](file_watch_worker_failures.md) | [test_file_watch_worker_snapshot](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-07](file_watch_worker_failures.md) | [test_file_watch_worker_legacy](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-08](file_watch_worker_failures.md) | [test_file_watch_worker_initial_lock](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-09](file_watch_worker_failures.md) | [test_file_watch_worker_joined_cleanup](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-L01](file_watch_worker_failures.md) | [test_file_watch_worker_copy_cleanup](../../Test/Test/test_file_watch_worker.cpp) |
| [FWW-L02](file_watch_worker_failures.md) | [test_file_watch_worker_move_cleanup](../../Test/Test/test_file_watch_worker.cpp) |
