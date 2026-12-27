# Compatebility time and service wrappers

See [implementation and verification results](compat_time_service_batch.md) for the current status of this original plan.

This slice specifies **36 missing ordinary tests** (26 time, 10 service), one existing-body correction, and no lifecycle cases or historical MISSING retirements.

The source is [Compatebility_time.cpp](../../Modules/Compatebility/Compatebility_time.cpp), [Compatebility_service.cpp](../../Modules/Compatebility/Compatebility_service.cpp), and the PID helpers in [Compatebility_system.cpp](../../Modules/Compatebility/Compatebility_system.cpp).

## Time

Each row is one test. For a forced native result, assert that the designated call was reached and that its arguments match the expected inputs. Seed output with a sentinel when the implementation should leave it intact. Use a fresh child per distinct simulated performance-counter frequency because the scale is cached on first use. Stubbed calls exercise branch behavior. Native POSIX verification remains outstanding under the Windows-only execution instruction.

| ID | Test and assertion |
|---|---|
| CTM-01 | Pass a null input and live output to `cmp_localtime`. Assert invalid argument and unchanged output. |
| CTM-02 | Pass a valid timestamp and null output to `cmp_localtime`. Assert invalid argument. |
| CTM-03 | Pass a null input and live output to `cmp_gmtime`. Assert invalid argument and unchanged output. |
| CTM-04 | Pass a valid timestamp and null output to `cmp_gmtime`. Assert invalid argument. |
| CTM-05 | Make native local conversion return a known nonzero error. Assert the wrapper propagates its Libft mapping. |
| CTM-06 | Make native UTC conversion return a known nonzero error. Assert its Libft mapping. The existing Libft-level UTC override bypasses this branch. |
| CTM-07 | On the POSIX reentrant path, make local conversion return null with zero errno. Assert invalid argument. |
| CTM-08 | On the POSIX reentrant path, make UTC conversion return null with zero errno. Assert invalid argument. |
| CTM-09 | Call `cmp_time_get_time_of_day` with null output and assert invalid argument. |
| CTM-10 | Return a Windows FILETIME fixture of `116444736012345678` ticks. Assert `tv_sec == 1` and `tv_usec == 234567`. |
| CTM-11 | Return known seconds and microseconds from POSIX `gettimeofday`. Assert success and both values. |
| CTM-12 | Force POSIX `gettimeofday` to fail with nonzero errno. Assert the mapped error. |
| CTM-13 | Force POSIX `gettimeofday` to fail with zero errno. Assert `FT_ERR_IO`. |
| CTM-14 | Call `cmp_high_resolution_time` with null output and assert invalid argument. The Time wrapper rejects null before calling it. |
| CTM-15 | Force Windows counter query failure and assert mapped error with unchanged nanoseconds. |
| CTM-16 | Force successful Windows counter query followed by frequency query failure. Assert the frequency error and unchanged nanoseconds. |
| CTM-17 | Return zero Windows frequency from a successful query. Assert invalid operation and unchanged nanoseconds. |
| CTM-18 | Use Windows frequency 10,000,000 and ticks 123. Assert exact integer scaling to 12,300 nanoseconds. |
| CTM-19 | Use Windows frequency 3 and ticks 4. Assert fractional scaling truncates to 1,333,333,333 nanoseconds. |
| CTM-20 | Use Windows frequency 1 and ticks `INT64_MAX`. Assert out of range and unchanged output. |
| CTM-21 | On POSIX with RAW available, force RAW to fail with EINVAL and MONOTONIC to succeed. Assert the ordered IDs and exact scaled output. |
| CTM-22 | On POSIX with RAW available, force RAW to fail with a known non-EINVAL error. Assert mapped failure, unchanged output, and a single clock call. |
| CTM-23 | Return a POSIX clock value whose converted nanoseconds exceed `INT64_MAX`. Assert out of range and unchanged output. |
| CTM-24 | Call `cmp_active_clock_now_microseconds` with null output and assert invalid argument. |
| CTM-25 | Force a non-success status at the native clock call under `cmp_active_clock_now_microseconds`. Assert invalid operation and unchanged microseconds. |
| CTM-26 | Supply a successful clock reading of 1,999 nanoseconds. Assert the active-clock wrapper returns exactly one microsecond. |

[Time high-resolution tests](../../Test/Test/test_time_high_resolution.cpp) cover live-clock success and public null rejection. [Time active-clock tests](../../Test/Test/test_time_active_clock.cpp) exercise elapsed time through the owner. [Time parsing](../../Test/Test/test_time_parse.cpp) already verifies UTC override consumption and recovery. The [compatibility mutex tests](../../Test/Test/test_compatebility_mutex_failure.cpp) contain a source-gated localtime fallback lock-failure body. Execution of the shared-state calendar fallback remains a fixture question because the production and test translation units must select the same branch.

Follow up on the Windows wall-clock conversion before specifying a regression assertion for pre-Unix timestamps or seconds outside `tv_sec` range. The subtraction is unsigned and the seconds cast has no range check. The intended error and output contract for an unrepresentable result needs to be established. Additional boundary cases pending platform fixture review include negative performance-counter overflow, the POSIX lower nanoseconds limit, both RAW and MONOTONIC rejecting the clock ID, and the zero-errno fallback for a build without RAW.

## Service

Keep native signal and working-directory tests isolated in children. Compare captured signal state from ordinary test code after synchronous delivery. Use previous dispositions with harmless behavior and restore them before evaluating test results.

| ID | Test and assertion |
|---|---|
| CSV-01 | Pass a null working directory. Assert success and unchanged working directory. |
| CSV-02 | Pass an empty working directory. Assert success and unchanged working directory. |
| CSV-03 | Pass an absolute path to a different temporary directory. Assert the native working directory becomes that directory. The current daemonize test passes a dot. |
| CSV-04 | Call the PID formatter with a sufficient output buffer and null length output. Assert the complete newline-terminated PID string. |
| CSV-05 | Install a handler and raise SIGINT. Assert delivery as SIGINT. The existing dispatch body raises SIGTERM. |
| CSV-06 | Install with a non-null context and raise SIGTERM. Assert that the callback receives the original context. |
| CSV-07 | Clear an installed handler. Assert the old SIGINT disposition is restored. The existing restoration body checks SIGTERM. |
| CSV-08 | Replace a handler, then raise SIGTERM. Assert only the new registration is called. |
| CSV-09 | Inject failure when registering SIGTERM after SIGINT succeeds. Verify the registration attempt, failure status, and restoration of the original SIGINT disposition. |
| CSV-10 | On Windows, inject failure to register the console handler after both C dispositions are installed. Verify the failed console call and restoration of both previous dispositions. |

The PID line body already checks exact capacity, one-byte-short and one-byte capacities, null buffer, and zero capacity. **CSV-S01** strengthens its zero-capacity check by seeding and asserting an unchanged output byte and length sentinel. The existing [System_utils daemonize and signal tests](../../Test/Test/test_system_utils_service.cpp) independently compare the written PID with the native PID and reach the no-fork branch. Check missing-directory handling through [SU-PE-14](system_utils_process_env.md). Null-handler rejection and normal SIGTERM delivery also have existing wrapper bodies. The null-device path is used by a ReadLine test fixture, which supplies neither a path contract assertion nor coverage of daemon redirection.

The signal-registration rollback cases cover specific native calls and require a scoped interposition fixture. Historical COMP-G03a/b cover broader service setup and remain provisional. Real detach, native console-control events, SIGHUP setup and restoration, and native deregistration failures still need separate platform fixture review. The callback and context are separate mutable globals and the Windows console callback can read them during reconfiguration. Review the registration/dispatch synchronization contract before planning a concurrency regression.
