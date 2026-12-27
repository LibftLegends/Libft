# Native file watcher checks

The [native adapter](../../Modules/Compatebility/Compatebility_file_watch.cpp) has 20 platform-gated tests. Sixteen ran on their target platforms. The other four passed a simulation and remain open for native verification. The [test call table](../../Modules/Compatebility/compatebility_file_watch_test_hooks.hpp) defaults to real native calls on each thread. Production builds call the OS directly. Both Windows and Linux production syntax checks passed.

| Platform | Cases | Evidence |
| --- | --- | --- |
| Windows | CFW-01 through CFW-09 | 86/86 focused checks with Config and owner coverage. Three further runs passed 9/9 each. |
| Linux under WSL | CFW-10 through CFW-16 | 74/74 focused checks including the watcher owner. Three further runs passed 7/7 each. |
| macOS and FreeBSD | CFW-17 through CFW-20 | 4/4 in an Ubuntu simulation only. Native compilation and execution remain unverified. |

The unfiltered Windows suite passed **18,165/18,165** (build/regression_20261219/native_watch_batch_all_complete.log) with 1,403 linked test objects. This verifies the nine Windows native watcher registrations alongside all older tests.

## Resource checks

The [shared fixture](../../Test/Test/test_cmp_watch_fixture.hpp) records acquisition, wait and release order and checks sentinel output on failed waits. The Windows tests open a directory and real events. Controlled completions verify the identity of the overlapped request through cancellation, drain and replacement. The Linux tests use real inotify notifications and eventfd wakeups. The poll hook bounds waits, injects interruptions and checks descriptor identity. Both backends verify that later cleanup errors cannot replace the original startup error.

The BSD simulation selected the kqueue branches in build-only copies and substituted an eventfd-backed queue descriptor and registration stub. This exercised the fixtures and adapter control flow without verifying native kqueue semantics. Run the platform-gated source on macOS or FreeBSD before adding these four to the verified count.

## Case index

| Plan | Test |
| --- | --- |
| [CFW-01](compat_file_watch.md) | [test_cmp_watch_win_fail_stop](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-02](compat_file_watch.md) | [test_cmp_watch_win_fail_read_event](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-03](compat_file_watch.md) | [test_cmp_watch_win_fail_issue](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-04](compat_file_watch.md) | [test_cmp_watch_win_pending](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-05](compat_file_watch.md) | [test_cmp_watch_win_stop_ready](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-06](compat_file_watch.md) | [test_cmp_watch_win_wait_error](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-07](compat_file_watch.md) | [test_cmp_watch_win_completion_error](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-08](compat_file_watch.md) | [test_cmp_watch_win_empty_read](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-09](compat_file_watch.md) | [test_cmp_watch_win_rearm_error](../../Test/Test/test_cmp_watch_windows.cpp) |
| [CFW-10](compat_file_watch.md) | [test_cmp_watch_linux_fail_wake](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-11](compat_file_watch.md) | [test_cmp_watch_linux_fail_registration](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-12](compat_file_watch.md) | [test_cmp_watch_linux_interrupt_poll](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-13](compat_file_watch.md) | [test_cmp_watch_linux_retry_read](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-14](compat_file_watch.md) | [test_cmp_watch_linux_terminal_read](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-15](compat_file_watch.md) | [test_cmp_watch_linux_simultaneous](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-16](compat_file_watch.md) | [test_cmp_watch_linux_interrupt_wake](../../Test/Test/test_cmp_watch_linux.cpp) |
| [CFW-17](compat_file_watch.md) | [test_cmp_watch_bsd_fail_queue](../../Test/Test/test_cmp_watch_bsd.cpp) |
| [CFW-18](compat_file_watch.md) | [test_cmp_watch_bsd_fail_subscription](../../Test/Test/test_cmp_watch_bsd.cpp) |
| [CFW-19](compat_file_watch.md) | [test_cmp_watch_bsd_retry_wait](../../Test/Test/test_cmp_watch_bsd.cpp) |
| [CFW-20](compat_file_watch.md) | [test_cmp_watch_bsd_stop_event](../../Test/Test/test_cmp_watch_bsd.cpp) |
