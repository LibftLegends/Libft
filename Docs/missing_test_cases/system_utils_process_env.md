# System_utils process, signal, and environment audit

[Verified cases and platform coverage](system_utils_implementation_batch.md) are recorded separately from this original audit.

Native Windows source-only audit. This sheet supplements [`system_utils_file_io.md`](system_utils_file_io.md) and does not repeat its 39 descriptor/file-I/O scenarios. I read `Libft/AGENTS.md` System_utils compatibility exceptions, [`system_utils.hpp`](../../Modules/System_utils/system_utils.hpp), the module README, selected implementations, and `FT_TEST` bodies. No source/tests/builds were changed or run. The root graph includes `Test/Test/*.cpp` by wildcard in [`global_test_graph.mk`](../../mk/global_test_graph.mk); that is source inclusion only, not evidence that the suite has built or run natively.

## Environment and home-directory helpers

| ID | Public behavior | Body/source evidence | Status |
|---|---|---|---|
| SU-PE-01 | `su_environment_snapshot_dispose(nullptr)` is a no-op | [`System_utils_env.cpp`](../../Modules/System_utils/System_utils_env.cpp) returns before dereference when snapshot is null. `test_system_utils_env_sandbox.cpp` and `test_system_utils_additional_coverage_2.cpp` dispose initialized snapshots, but no null-dispose body exists. | **MISSING**: one direct null no-op assertion. |
| SU-PE-02 | On POSIX, `su_get_home_directory()` returns the value of a controlled `HOME` entry | [`Compatebility_system.cpp`](../../Modules/Compatebility/Compatebility_system.cpp) returns `su_getenv("HOME")`. `test_system_utils_additional_coverage.cpp::test_su_get_home_directory_returns_value` accepts null or merely nonempty. The POSIX helper in `test_basic_extra_libft.cpp` compares with HOME but is a plain `int` helper, not an `FT_TEST` registration. | **MISSING**: an isolated FT_TEST that sets/restores HOME and asserts the exact value. |
| SU-PE-03 | Windows fallback returns null when its single `cma_malloc` for HOMEDRIVE+HOMEPATH fails | [`Compatebility_system.cpp`](../../Modules/Compatebility/Compatebility_system.cpp) joins the fallback path with one CMA allocation. [`test_system_utils_home.cpp`](../../Test/Test/test_system_utils_home.cpp) covers missing drive/path and successful fallback, but no allocation-failure case. | **MISSING**: isolate the fallback with USERPROFILE absent, both fallback variables present, then set `cma_set_alloc_limit(1)` before the helper call, restore the limit to zero, and assert null. The CMA tests establish that limit 1 fails the next request. |
| SU-PE-S01 | `su_putenv` successful mutation is observable by `su_getenv` | [`test_system_utils_env.cpp::test_su_putenv_success_clears_error`](../../Test/Test/test_system_utils_env.cpp) asserts success but does not query the installed value. Source delegates to `cmp_putenv`. | **STRENGTHEN-EXISTING**: assert the stored `KEY=VALUE`; no new registration. Null and forced-failure cases are already asserted in that file. |

`su_getenv`, `su_setenv`, and `su_unsetenv` have direct registered tests for null/empty/invalid names, success, missing values, overwrite enabled/disabled, and deterministic compatibility-hook failures. Snapshot capture/restore tests cover null and uninitialized inputs, allocation-failed recapture preserving prior entries, duplicate-key resolution, invalid counted entries, restore retry after native failure, round-trip restoration, and sandbox end/disposal. `su_environment_enable_thread_safety` success is asserted; the README and source show synchronization is always performed, while `su_environment_disable_thread_safety` is a no-op.

## Process and signal entry points

The existing [`test_system_utils_abort.cpp`](../../Test/Test/test_system_utils_abort.cpp) tests only thread-local abort-reason storage/consume/overwrite. No direct test calls `su_abort`, `su_sigabrt`, or `su_assert`; the planned ERR-O-01 `ft_exit` child fixture will exercise `su_exit` as its exact tail-call implementation. The existing cross-platform `test_expect_sigabrt_signal` helper in [`test_internal.hpp`](../../Test/test_internal.hpp) can contain direct aborting calls: POSIX uses a child process; Windows installs a temporary SIGABRT handler and `siglongjmp`s back. Therefore the following termination checks have an available isolation mechanism without touching a live external process.

| ID | Public behavior | Body/source evidence | Status |
|---|---|---|---|
| SU-PE-04 | `su_abort()` terminates through SIGABRT | [`System_utils_abort.cpp`](../../Modules/System_utils/System_utils_abort.cpp) raises SIGABRT and then aborts. No test calls it directly. | **MISSING**: invoke through `test_expect_sigabrt_signal`. |
| SU-PE-05 | `su_sigabrt()` delegates to abort termination | [`System_utils_sigabrt.cpp`](../../Modules/System_utils/System_utils_sigabrt.cpp) directly calls `su_abort`; no test calls this wrapper. | **MISSING**: invoke this endpoint through the abort helper. Keep separate from SU-PE-04 because it is a distinct public entry point. |
| SU-PE-06 | `su_assert(FT_TRUE, ...)` returns without aborting | [`System_utils_assert.cpp`](../../Modules/System_utils/System_utils_assert.cpp) has a true-condition early return; no direct test call found. | **MISSING**: direct non-aborting assertion. |
| SU-PE-07 | `su_assert(FT_FALSE, message)` aborts | Same source formats/records the message, sets thread-local abort reason, then calls `su_abort`; no direct test call found. | **MISSING**: invoke through `test_expect_sigabrt_signal`. |
| alias ERR-O-01 | `su_exit(exit_code)` terminates using the requested process status | [`System_utils_abort.cpp`](../../Modules/System_utils/System_utils_abort.cpp) implements `su_exit` via `std::_Exit`; [`errno_exit.cpp`](../../Modules/Errno/errno_exit.cpp) calls that exact implementation from `ft_exit`. | **ALIAS**: the planned ERR-O-01 shared child fixture will cover this call path; no separate System_utils registration. |
| SU-PE-08 | `su_sigfpe()` raises SIGFPE | [`System_utils_sigfpe.cpp`](../../Modules/System_utils/System_utils_sigfpe.cpp) calls `std::raise(SIGFPE)`; no direct call/test body found. | **MISSING**: install a temporary software-signal handler, call wrapper, assert the observed signal, restore handler. |
| SU-PE-09 | `su_sigill()` raises SIGILL | [`System_utils_sigill.cpp`](../../Modules/System_utils/System_utils_sigill.cpp) calls `std::raise(SIGILL)`; no direct call/test body found. | **MISSING**: isolated handler assertion. |
| SU-PE-10 | `su_sigint()` raises SIGINT | [`System_utils_sigint.cpp`](../../Modules/System_utils/System_utils_sigint.cpp) calls `std::raise(SIGINT)`; no direct call/test body found. | **MISSING**: isolated handler assertion. |
| SU-PE-11 | `su_sigsegv()` raises SIGSEGV | [`System_utils_sigsegv.cpp`](../../Modules/System_utils/System_utils_sigsegv.cpp) calls `std::raise(SIGSEGV)`; no direct call/test body found. | **MISSING**: isolated handler assertion for this software-raised signal, distinct from a memory fault. |
| SU-PE-12 | `su_sigterm()` raises SIGTERM | [`System_utils_sigterm.cpp`](../../Modules/System_utils/System_utils_sigterm.cpp) calls `std::raise(SIGTERM)`. `test_system_utils_service.cpp` tests service dispatch using `std::raise(SIGTERM)` rather than the public wrapper. | **MISSING**: direct wrapper call under a temporary handler. |

`su_service_install_signal_handlers` has registered null-handler rejection and callback dispatch tests in [`test_system_utils_service.cpp`](../../Test/Test/test_system_utils_service.cpp). That file also verifies clearing restores the previous SIGTERM disposition. The dispatch test itself raises SIGTERM through `std::raise`, so it does not cover `su_sigterm`; it is not double-counted above.

## Service daemonization branches

[`System_utils_service.cpp`](../../Modules/System_utils/System_utils_service.cpp) is covered only by `test_su_service_daemonize_creates_pid_file`, which enables `su_service_force_no_fork(true)` and validates a successfully written PID. The test hook prevents process detachment, making local branch tests possible without starting a daemon.

| ID | Single uncovered branch/result | Evidence | Status |
|---|---|---|---|
| SU-PE-13 | Null `pid_file_path` skips PID-file creation and returns success | `su_service_write_pid_file` explicitly treats a null path as success; no registered test calls `su_service_daemonize` with null PID path. | **MISSING**: no-fork, current directory, null PID path, no redirection. |
| SU-PE-14 | Invalid working directory fails before PID file work | `cmp_service_set_working_directory` returns `-1` for a nonexistent directory; no daemonize failure test exists. | **MISSING**: no-fork call with a unique nonexistent path and null PID path; assert `-1`. |
| SU-PE-15 | PID-file open failure is surfaced as daemonize failure | `su_service_write_pid_file` opens the supplied path and returns `-1` on failure; current registered test covers successful open/write only. | **MISSING**: no-fork call using a nonexistent parent path, with working directory `.` and redirection false; assert `-1`. |

The `su_service_daemonize` real detach path (POSIX double-fork / Windows console release) is not tested: its sole direct test forces the no-fork path. Treat real detach as an unsupported test seam for this census because it changes process/session state; do not infer coverage from a no-fork success. Redirection failure is also excluded because `freopen` can irreversibly alter the test runner’s standard streams and has no injection hook. Native Windows console-control delivery itself is not established by a test that calls `std::raise(SIGTERM)`.

The [service setup follow-up](system_utils_service_followup.md) specifies scoped shim cases for redirection, PID write and close, and native detach decisions without changing the runner process.

## Sleep scope and other seams

`system_utils.hpp` declares no sleep API. `pt_thread_sleep` belongs to `PThread/pthread.hpp`; the sleep calls used to pace descriptor retry loops are part of the existing [`system_utils_file_io.md`](system_utils_file_io.md) retry rows. No System_utils sleep registration is added.

`su_exit(int32_t)` calls `std::_Exit(exit_code)`. Its exit-status outcome is counted under ERR-O-01 because `ft_exit` calls this exact wrapper after diagnostics; this supplement adds no second registration. The child-process fixture plan and diagnostic assertions are recorded in [`errno_native_windows.md`](errno_native_windows.md). `su_abort` production diagnostics are compiled out under `LIBFT_TEST_BUILD`, so the normal test target cannot prove the production stderr diagnostic contract.

The module README describes `su_get_home_directory()` as returning an allocated path, but the platform source returns the borrowed CRT `getenv` pointer when `HOME` (POSIX) or `USERPROFILE` (Windows) exists; only the Windows HOMEDRIVE+HOMEPATH fallback allocates. This contract/source mismatch is recorded separately and excluded from count until ownership is resolved. No test should free the direct environment-pointer branches based on the README alone.

Harness and cleanup detail: for `su_assert(FT_FALSE, message)`, the Windows abort helper returns by `longjmp` after `su_abort` has stored the abort reason. The follow-up assertion should call `su_internal_take_abort_reason()` outside the callback, verify the expected message, and consume/clear that thread-local value before returning. POSIX child-process cleanup is handled by the existing helper. For the controlled POSIX HOME test, copy the prior environment value before replacing it and restore/unset it before later assertions; the returned HOME pointer is borrowed and must not be freed.

Service failure tests should force the test-only no-fork path, keep standard-stream redirection false, and restore the prior hook and effective working directory before any assertion can exit the test. Remove temporary files before making final assertions.

## Count delta

This supplement adds **15 net-new missing registrations**: SU-PE-01..15. SU-PE-S01 is one strengthen-existing task. SU-PE-01..03 cover environment/home helpers, SU-PE-04..12 cover process/signal helpers, and SU-PE-13..15 cover daemonization. The `su_exit` status is an alias of ERR-O-01 rather than an additional case. Production abort diagnostics, real detachment, stream-redirection failure, and the home-directory ownership mismatch remain unsupported/provisional. The prior 39 IO scenarios are unchanged and not duplicated.


