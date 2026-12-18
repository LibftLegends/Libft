# System_utils test runner and module review

The [build manifest](../../mk/modules/System_utils.mk) classifies [the runner](../../Modules/System_utils/test_system_utils_runner.cpp) as test-only. Its behavior affects whether a passing run proves the intended case ran and whether later cases start with clean fixture state. These 20 proposed checks are separate from the 136 accepted production-path cases. The existing `test_system_utils_test_runner_capacity_grows` checks successful growth and stable registration count.

## Test-support cases

Use an isolated helper process with a small, deliberately registered test set, its own working directory and environment, captured output, and a parent deadline. Keep ordinary Windows CRT errors and allocation limits scoped to the target call. The registry uses CRT `realloc`; a CMA limit cannot prove this allocation failed. For injected native failures, record the operation and its arguments, then assert that the case reached that exact call.

| ID | Operation | Fixture and assertions |
|---|---|---|
| SUR-01 | Include filter | Set `FT_TEST_NAME_FILTER` to two distinct substrings separated by a comma and space. Confirm exactly the corresponding sentinel bodies execute. |
| SUR-02 | Exclude filter precedence | Include two named cases and exclude one of them via `FT_TEST_SKIP_NAME_FILTER`. Confirm the excluded body never executes and the final count is one. |
| SUR-03 | Zero selected | Set a filter that matches no fixture body. Verify the nonzero runner result and the `0/0 tests passed` summary. |
| SUR-04 | Sort order | Register cases deliberately out of order across two modules. Compare the execution sequence with module order followed by name order within a module. |
| SUR-05 | Hidden success output | Set `FT_TEST_HIDE_SUCCESSES` to an enabled value with stdout captured. Verify a passing body yields a successful summary and omits the per-case success line. |
| SUR-06 | Current-test trace | Set `FT_TEST_TRACE_CURRENT_TEST` and execute two cases. Verify the trace ends with the second case's selected ordinal, module, and name. |
| SUR-07 | Standard exception reporting | Run a body that throws a standard exception carrying a distinctive message. Verify the failure log includes its module, name and message, and the runner returns failure. |
| SUR-08 | Unknown exception reporting | Run a body that throws a non-standard exception. Verify the log identifies the case and records the unknown exception branch. |
| SUR-09 | Registry growth failure | Inject failure into the registry's next CRT `realloc` during explicit reserve. Verify `FT_ERR_NO_MEMORY`, unchanged count and capacity, and successful retry with all existing names still runnable. |
| SUR-10 | Log directory creation failure | Place a regular file at `tmp/build_logs` in the helper's working directory. Verify setup reports the directory error and no fixture body starts. |
| SUR-11 | Null-device open failure | Inject an error on the open of the compatibility null-device path. Verify setup fails, saved descriptors close, and the fixture body does not start. On Windows, also verify the socket runtime acquisition is balanced. |
| SUR-12 | Windows socket setup failure | Inject failure at the socket-runtime acquire call while runner setup is active. Verify the null-device open is never attempted, saved descriptors close, and the runner reports failure. |
| SUR-13 | Standard descriptor restoration | Have one body replace stdout, then have the following body write a distinct marker with diagnostic output enabled. Verify the marker reaches the original captured stdout. |
| SUR-14 | Partial suppression failure | With suppression enabled, inject a failure at the stderr `dup2` after the stdout redirect succeeds. Verify stdout is restored and the case is reported failed without executing the body. |
| SUR-15 | Restoration failure | Inject a failure at the post-body stdout restore call after a successful body. Verify the restore diagnostic and failing runner result. Capture the failure log independently of stdout. |
| SUR-16 | CMA reset after a failing body | Set a small CMA limit in the first body and fail the case. Verify a request above that limit succeeds in the next body. Capture the failure and following success separately. |
| SUR-17 | Watchdog expiry | With diagnostics enabled, run one body blocked on a fixture event. Verify the watchdog identifies that case and terminates the child. Require the watcher diagnostic and platform-specific termination evidence. |
| SUR-18 | Completed case clears watchdog deadline | Make one case finish well before expiry, then give a second case a later deadline. Use a controllable wait seam to advance past the first deadline while the second case is active. Verify the first deadline cannot terminate the second case. |
| SUR-19 | Idle watchdog joins at shutdown | Synchronize the watcher immediately before its idle wait. Request shutdown and verify the child exits before the parent deadline. Keep this deterministic with a barrier at the wait transition. |
| SUR-20 | Filtered run cleans initialized runtimes | In the helper, initialize one test runtime before a zero-selected run. Observe that its suite cleanup callback executes exactly once and that the runner still returns the zero-selected failure status. |

Two source findings need attention when these cases are implemented. The watchdog sets its stop flag and notifies without holding the mutex that guards entry into the idle wait. A notification can arrive between checking the flag and waiting, leaving the destructor blocked in `join`. The zero-selected return skips `cleanup_test_runtimes`; SUR-20 checks the outcome when there is actual state to release. Timeout diagnostics currently use stderr and can be swallowed by output suppression. SUR-17 enables diagnostic output to isolate expiry from that reporting behavior. A later reporting-policy decision can establish whether a separate suppressed-output regression is needed.

## Module review cross-reference

The source names below match the 20 entries in the System_utils build manifest. The production cases and their evidence live in the linked inventories.

| Build sources | Case and source evidence |
|---|---|
| `System_utils_file_open.cpp`, `System_utils_file_io.cpp` | [Descriptor I/O](system_utils_file_io.md) |
| `System_utils_file_stream.cpp` | [Stream failures](system_utils_stream_tracer.md), [descriptor stream lifecycle and boundaries](system_utils_stream_boundaries.md) |
| `System_utils_file_utils.cpp` | [File-copy and permissions](system_utils_file_copy_followup.md) |
| `System_utils_env.cpp`, `System_utils_home.cpp` | [Process and environment](system_utils_process_env.md), [environment restore](system_utils_environment_followup.md) |
| `System_utils_sysinfo.cpp` | [Native system queries and public caller evidence](compat_system_queries.md) |
| `System_utils_assert.cpp`, `System_utils_abort.cpp` | [Signal and assertion follow-up](system_utils_service_followup.md), [native Windows abort evidence](errno_native_windows.md) |
| `System_utils_sigabrt.cpp`, `System_utils_sigfpe.cpp`, `System_utils_sigill.cpp`, `System_utils_sigint.cpp`, `System_utils_sigsegv.cpp`, `System_utils_sigterm.cpp` | [Process and signal wrappers](system_utils_process_env.md) |
| `System_utils_service.cpp` | [Process and signal setup](system_utils_process_env.md), [service detachment and rollback](system_utils_service_followup.md) |
| `System_utils_health.cpp`, `System_utils_locale.cpp` | [Health and locale](system_utils_health_locale.md) |
| `System_utils_resource_tracer.cpp` | [Tracer insertion and snapshot failures](system_utils_stream_tracer.md) |
| `test_system_utils_runner.cpp` | [Test-support cases](#test-support-cases) |

Pending production work includes implementing the inventory cases, settling live-descriptor I/O failure and IO-M26, defining native close ownership after failure, and verifying the fixtures on native Windows. This review adds no production cases and records no runtime results.
