# Errno native Windows residual review

**Linux verification, 2026-12-18** — ERR-O-01 and ERR-O-03b/c/d passed. [Tests and execution details](../review_checkpoint.md#errno-test-progress). Windows remains pending. Earlier missing counts below describe the original audit.

Static source/build-graph review only. No tests, builds, or child processes were run. This supplement preserves the accepted **ERR-O-01** outcome check as a separate case and splits the `ft_exit` diagnostic branch coverage into independent outcomes.

## Native test source inclusion and stderr failure fixture

- [`mk/global_test_graph.mk`](../../mk/global_test_graph.mk) discovers `Test/Test/*.cpp` with a wildcard. Its optional exclusion list removes `test_template.cpp` and, when OpenSSL is unavailable, four TLS/encryption files. `test_errno.cpp` is not excluded, so it is included in the declared global test source set for Windows and other targets.
- The Windows branch selects `libft_tests.exe` and Windows link libraries, but this proves source inclusion only. Static review cannot prove the file compiles for a particular compiler/runtime or that the resulting test executable ran on native Windows.
- [`test_errno.cpp`](../../Test/Test/test_errno.cpp) unconditionally includes `<unistd.h>` and calls `pipe`, `dup`, `dup2`, `close`, and `read`. It conditionally includes `winsock2.h`/`windows.h` but does not use native Win32 handles in the failure case. The repo’s Windows Make graph uses GNU Make/GCC-style flags; MinGW supplies the POSIX-shaped descriptor APIs. An MSVC-only toolchain would not satisfy this source as written.
- `test_errno_perror_reports_write_failure_on_read_only_stderr` flushes and clears `stderr`, creates a pipe, duplicates its read descriptor onto CRT descriptor 2 with `dup2`, calls `ft_perror`, checks `ferror(stderr)` and `FT_ERR_SYSTEM`, restores descriptor 2, clears stream error, and closes descriptors.
- Errno output uses `std::fwrite(..., stderr)` then `fflush`/`ferror` in [`errno_internal.cpp`](../../Modules/Errno/errno_internal.cpp). On the MinGW/UCRT descriptor route, descriptor 2 is a CRT descriptor attached to a pipe read handle; writing to that read-only handle should fail through the CRT, making the test fixture a plausible native Windows failure injection. This is a source-level expectation only. There is no evidence here of a successful Windows compile/run, and the fixture does not test a failure specifically at `fflush` after successful writes.

## `ft_exit` source branches

[`errno_exit.cpp`](../../Modules/Errno/errno_exit.cpp) snapshots the CRT `errno`, initializes `error_code` to success, maps nonzero errno with `cmp_map_system_error_to_ft`, calls `ft_perror` when `error_msg != nullptr || error_code != FT_ERR_SUCCESS`, then calls `su_exit(exit_code)`. [`System_utils_abort.cpp`](../../Modules/System_utils/System_utils_abort.cpp) implements `su_exit` using `std::_Exit`, so the diagnostic helper flushes before process termination.

For errno-only cases, the Windows mapping table contains `{EINVAL, FT_ERR_INVALID_OPERATION}` in [`Compatebility_system.cpp`](../../Modules/Compatebility/Compatebility_system.cpp). `cmp_translate_windows_error` builds the 0–255 lookup table from that mapping list and checks the translated slot before calling the system-error fallback; EINVAL (22) has no earlier mapping collision in the reviewed table. Tests should compare the diagnostic suffix to `ft_strerror(FT_ERR_INVALID_OPERATION)` computed under the same runtime. `stderr` text mode may translate LF to CRLF, so normalize line endings before comparing output.

| ID | Child setup | Expected stderr | Status |
|---|---|---|---|
| ERR-O-01 | Call `ft_exit(nullptr, 37)` with `errno=0` | Empty stderr and child exit status exactly 37 | Existing accepted MISSING registration: assert exit status. **ERR-O-03a is an alias assertion on this same registration** for suppressed diagnostics; it is not an incremental count item. |
| ERR-O-03b | Call `ft_exit("message only", 37)` with `errno=0` | `message only` plus one platform newline (`\n` or `\r\n`) | MISSING behavior; registration is pending a child fixture that captures stderr and verifies nonzero exit status. |
| ERR-O-03c | Set `errno=EINVAL`; call `ft_exit(nullptr, 37)` | `ft_strerror(FT_ERR_INVALID_OPERATION)` plus one platform newline | MISSING behavior; registration is pending a child fixture that captures stderr and verifies nonzero exit status. |
| ERR-O-03d | Set `errno=EINVAL`; call `ft_exit("context", 37)` | `context: ` + mapped error text + one platform newline | MISSING behavior; registration is pending a child fixture that captures stderr and verifies nonzero exit status. |

## Feasible native Windows test harness outline

The existing test runner selects cases using `FT_TEST_NAME_FILTER` in [`test_system_utils_runner.cpp`](../../Modules/System_utils/test_system_utils_runner.cpp). The earlier claim that [`test_cma_scma_secure_wipe.cpp`](../../Test/Test/test_cma_scma_secure_wipe.cpp) uses `CreateProcess` was incorrect: it calls `GetModuleFileNameA` to find the test binary's path, then invokes a shell command through `std::system`. That test generates and compiles a standalone helper, redirects both stdout and stderr to `secure_wipe_runtime.err`, and treats only a zero `system()` result as success. It does not provide a reusable `CreateProcess` fixture, separately captured stderr, or expected nonzero child exit-code assertions. A repository search of `Libft/Test` and `Libft/Modules` found no `CreateProcess` call.

A reliable Windows registration for these `ft_exit` cases therefore still needs a child runner with independent stderr capture and exact status observation (for example, a small `CreateProcess`-based fixture). An adapted `std::system` command/file-redirection route is a possible alternative only after its Windows exit-status decoding and output-file handling are proven; the existing secure-wipe runner does not supply that proof. The non-Windows test helper uses `fork`/`waitpid`; the Windows `test_expect_sigabrt_signal` helper is in-process and cannot observe `_Exit`.

Classify the cases independently:

- **ERR-O-03b — MISSING, child-runner pending.** It needs `errno=0`, nonnull message output, platform-newline normalization, and requested status 37.
- **ERR-O-03c — MISSING, child-runner pending.** It needs `errno=EINVAL`, null-message mapped text, newline normalization, and requested status 37.
- **ERR-O-03d — MISSING, child-runner pending.** It needs `errno=EINVAL`, nonnull prefix plus mapped text, newline normalization, and requested status 37.

Each is a distinct `ft_exit` branch/output behavior and remains a separate countable coverage gap. None is currently ready as a self-contained runnable FT_TEST with the inspected shared runner. ERR-O-01 remains the accepted separate exit-status MISSING registration; ERR-O-03a is its suppression assertion alias, not a separate registration.

`test_internal.hpp` provides fork/wait subprocess helpers only on non-Windows, while its Windows `test_expect_sigabrt_signal` helper catches aborts in-process. Neither is an `ft_exit` process helper. A native child runner is additional test infrastructure; no current generic Windows process primitive in `Libft/Test` or `Libft/Modules` has been verified for capturing stderr and distinguishing the requested nonzero status.

## Count and evidence boundary

- New independent diagnostic missing IDs: **ERR-O-03b, ERR-O-03c, ERR-O-03d** (3), all MISSING with child-runner readiness pending. ERR-O-03a is a same-fixture alias for ERR-O-01 stderr suppression and is excluded from the incremental count.
- Existing accepted **ERR-O-01** remains the separate exit-status outcome; strengthen its shared child registration with the ERR-O-03a empty-stderr assertion. ERR-O-03a adds no count.
- Source inclusion: verified from wildcard and exclusion graph. Native Windows compilation and execution: not verified.
- Existing perror read-only-pipe case: source fixture is compatible with a MinGW/UCRT descriptor explanation, but it does not establish a native Windows run or fflush-only failure. No count is added for that uncertainty.


