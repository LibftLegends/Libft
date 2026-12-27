# System_utils service setup and signal follow-up

[Verified cases and platform coverage](system_utils_implementation_batch.md#process-and-service-regressions) are recorded separately from this original audit.

This review adds **17 ordinary MISSING cases** and **one existing-body correction**, with no historical MISSING retirements. The [public service adapter](../../Modules/System_utils/System_utils_service.cpp), [assertion adapter](../../Modules/System_utils/System_utils_assert.cpp), and [platform service operations](../../Modules/Compatebility/Compatebility_service.cpp) were matched to the [service test bodies](../../Test/Test/test_system_utils_service.cpp), [original process inventory](system_utils_process_env.md), and [platform service inventory](compat_time_and_service.md). Direct software-signal wrappers and the basic abort cases remain assigned to SU-PE-04 through SU-PE-12.

Use narrowly scoped recording functions for detach, file writes, and standard-stream redirection. Run any fixture that changes process-wide signal dispositions or stream state in an isolated child. Do not fork a background service, release the test runner's console, or change the runner's standard streams. POSIX cases have source and test-body evidence only under the current Windows-only execution requirement.

## Public service setup

The existing daemonize body forces the no-fork branch and checks the written process ID. SU-PE-13 through SU-PE-15 retain ownership of null PID path, bad working directory, and PID file-open failure. The following cases exercise later operations or failures.

| ID | Test and assertion |
|---|---|
| SSD-01 | Let the no-fork branch and working-directory selection succeed, then fail reopening standard input. Assert no later stream or PID-file operation runs. |
| SSD-02 | Let standard-input redirection succeed, then fail reopening standard output. Assert standard error and the PID file are never attempted. |
| SSD-03 | Let the first two stream redirections succeed, then fail reopening standard error. Assert all intended earlier steps were reached and no PID file was opened. |
| SSD-04 | Let all redirection calls succeed. Assert input uses read mode, output and error use write mode, and PID-file creation follows the three calls. |
| SSD-05 | Open a fixture PID file and fail the write path. Assert daemonize fails and the acquired descriptor is closed exactly once. Use a scoped write fault so path and open failures cannot satisfy the case. |
| SSD-06 | Write the complete PID to a fixture file, then fail its close. Assert failure after the full write and no retry of close. The injected status must come from the selected close operation. |
| SSD-07 | Start with a longer existing fixture PID file. Assert the successful write replaces its complete contents with the decimal PID and a single platform-appropriate line ending, with no trailing old contents. |

**SSD-S01** restores the no-fork test flag before any assertion checks the daemonize result. The current successful PID body can leave the flag set after an early assertion failure.

Setup changes the working directory and standard streams before writing the PID file. A later failure leaves the earlier changes applied. PID file open also truncates the previous contents before it can establish successful writing and close. Confirm whether daemonize promises rollback or only reports the first failed step before specifying restoration tests for these cases.

## Native detachment decisions

Fake native outcomes and verify call order. For native errors, assert the public status and absence of post-detach work. The existing no-fork test does not run these branches.

| ID | Test and assertion |
|---|---|
| SSD-08 | On Windows, report no attached console through a native invalid-handle result. Assert setup may continue to the next service step. |
| SSD-09 | On Windows, fail console release with an error other than invalid handle. Assert failure before changing the directory or opening the PID file. |
| SSD-10 | On POSIX, fail the first fork call through a shim. Assert failure and no session creation. |
| SSD-11 | Return the POSIX parent branch from the first fork. Assert the positive parent status and no setup changes in that branch. |
| SSD-12 | Select the POSIX child branch, then fail session creation. Assert failure and no second fork attempt. |
| SSD-13 | Select the POSIX child branch and let session creation succeed, then fail the second fork. Assert failure before applying the daemon's file-creation mask. |
| SSD-14 | Select the POSIX final-child branch through a scripted second fork. Assert the creation-mask change precedes subsequent workspace and stream setup. |

The second-fork intermediate parent exits immediately. Exercise that branch only with an isolated exit-observing fixture. The existing abort and exit plans describe related process isolation but do not cover that detach branch.

## Signal rollback and assertion output

| ID | Test and assertion |
|---|---|
| SSD-15 | On POSIX where SIGHUP is supported, fail its installation after SIGINT and SIGTERM were installed. Assert those two dispositions are restored and no callback remains registered. |
| SSD-16 | On POSIX where SIGHUP is supported, install and clear the registration in a child with a known prior SIGHUP disposition. Assert the prior disposition is restored. |
| SSD-17 | Trigger the existing assertion failure path with a null message using the abort fixture. Observe the recorded sink text and assert it contains the documented default text. Keep the existing SU-PE-07 non-null abort case distinct. |

The Windows production abort's stderr and resource-trace behavior is compiled out of the usual test build. The separate production-build verification remains open under the [Errno native fixture review](errno_native_windows.md).
