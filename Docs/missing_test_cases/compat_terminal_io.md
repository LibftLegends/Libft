# Compatebility terminal and write adapters

See [implementation and verification results](compat_terminal_batch.md) for the current status of this original plan.

This review adds **30 ordinary MISSING cases** and **two existing-body corrections**, with no historical MISSING retirements. The [terminal adapter](../../Modules/Compatebility/Compatebility_readline.cpp) and [write adapter](../../Modules/Compatebility/Compatebility_write.cpp) were matched to the ReadLine and System_utils callers and test bodies.

Use an isolated child or scoped native-call shim for raw-mode state. Assert the native operation and argument used at each failure site, then clean up the fixture even if the status differs from the expectation. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Raw mode

The [Windows real-console test](../../Test/Test/test_readline_raw_mode.cpp) verifies the mode bits, repeated enable without taking ownership again, and successful restoration after a failed state initialization. It exits successfully without exercising the console when its opt-in variable is absent. **CTI-S01** adds explicit executed-versus-skipped reporting and checks both console mode queries before testing their results.

| ID | Test and assertion |
|---|---|
| CTI-01 | Disable raw mode from a fresh inactive state. Assert success and no native mode calls. |
| CTI-02 | Enable raw mode on a usable fixture without an activation output. Assert the native mode change and verify the mode can subsequently be restored. |
| CTI-03 | On Windows, return an invalid standard-input handle and set the native invalid-handle error. Assert success with activation false and no console mode query. |
| CTI-04 | On Windows, return an invalid standard-input handle and a distinct mapped error. Assert that error and activation false. |
| CTI-05 | On Windows, let handle lookup succeed, then fail the native mode query with invalid-handle. Assert success without activation or a mode change. |
| CTI-06 | On Windows, let handle lookup succeed, then fail the mode query with a distinct mapped error. Assert the exact error, activation false, and no mode change. |
| CTI-07 | On Windows, let the mode query succeed, then fail applying the requested mode with invalid-handle. Assert success without activation. |
| CTI-08 | On Windows, fail applying the requested mode with a distinct mapped error after a successful query. Assert the exact error and activation false. |
| CTI-09 | On Windows, activate raw mode, then fail handle lookup during disable. Assert the mapped error and that a second disable retries restoration using the saved original mode. |
| CTI-10 | On Windows, activate raw mode, then fail setting the original mode during disable. Assert the mapped error and that a second disable retries with the same original bits. |
| CTI-11 | Return non-TTY from POSIX `isatty`. Assert success without activation and no terminal attribute call. |
| CTI-12 | On POSIX, identify a TTY, then fail `tcgetattr` with a known errno. Assert the mapped error, activation false, and no attribute change. |
| CTI-13 | On POSIX, return valid original attributes, then fail the first `tcsetattr`. Assert mapped error, activation false, and no restore requirement. |
| CTI-14 | Run successful POSIX enable followed by disable with known mode flags and control characters. Assert enable only clears echo and canonical mode and disable restores the original attributes. |
| CTI-15 | On POSIX, fail restoration after a successful enable. Assert the mapped error and that a second disable retries with the unchanged original attributes. |
| CTI-16 | On POSIX, enable twice while already active. Assert the second call reports no new activation and does not query or overwrite the saved attributes. |

Both backends keep raw-mode state globally and re-read standard input during disable, so restoration assumes the input target has stayed the same. ReadLine also calls disable on session cleanup even if its own initialization did not activate raw mode. Confirm the ownership contract for nested sessions and input replacement before specifying those regression assertions. Keep [ReadLine RDL-P01](readline.md) for the separate integration gap where a key read fails after a session has changed terminal mode.

## Terminal width

The [current width body](../../Test/Test/test_readline_terminal_width.cpp) computes its expected value by calling the same adapter the public width function uses. **CTI-S02** makes the ReadLine fallback assertion deterministic by forcing a native width-query failure and verifying that ReadLine publishes 80 columns. Null validation at the ReadLine entry point already has an assertion.

| ID | Test and assertion |
|---|---|
| CTI-17 | Pass null output directly to the compatibility width adapter. Assert invalid argument and no native query. |
| CTI-18 | Feed Windows screen buffer info with nonzero left coordinate and a buffer width larger than the visible window. Assert the inclusive visible width. |
| CTI-19 | Fail Windows standard-output handle lookup with a known error. Assert the mapped error, zero output, and no screen info call. |
| CTI-20 | Let Windows handle lookup succeed and fail the screen info query with zero last error. Assert terminated status and zero output. |
| CTI-21 | Feed a known POSIX column count at successful `ioctl`. Assert the request selects terminal window sizing on standard output and returns that count. |
| CTI-22 | Fail POSIX `ioctl` with a known nonzero errno. Assert the mapped error and zero output. |
| CTI-23 | Script a successful width query that reports zero columns. Assert the public ReadLine width adapter uses the default. |

## System_utils write adapter

`cmp_su_write` is compiled into the module and declared internally. A source search found no callers or registered bodies for it. It currently uses `su_write` and reconstructs Libft status from ambient errno. The [System_utils implementation](../../Modules/System_utils/System_utils_file_io.cpp) already exposes `su_write_with_error`, which returns the status directly. The first three rejection cases below should preserve that explicit status. The current adapter reports generic I/O for preflight failures that leave errno at zero.

| ID | Test and assertion |
|---|---|
| CTI-24 | Pass a null buffer with nonzero count. Assert invalid argument, zero output count, and no native write. |
| CTI-25 | Pass a count above the signed 64-bit transfer limit with a non-null placeholder buffer. Assert out-of-range and zero output count without entering a write. |
| CTI-26 | Pass a negative descriptor with a valid one-byte buffer. Assert invalid argument, zero output count, and no native write. This differs from a nonnegative descriptor that the OS reports as closed. |
| CTI-27 | Force native write failure for a valid fixture descriptor. Assert the mapped terminal status and that the caller's prior output count is cleared. |
| CTI-28 | Script a successful write through the adapter. Assert its exact byte count and status. |
| CTI-29 | Omit the optional output count on a successful write. Assert success and that the destination received the requested bytes. |
| CTI-30 | Call with zero bytes and null buffer. Assert success, zero output count, and no native write. |

The prior System_utils tests cover retry and zero-progress behavior through `su_write_with_error`; these rows cover the additional adapter's status and count contract. [System_utils file I/O review](system_utils_file_io.md)
