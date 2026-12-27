# Thread waits and wakes

Of the [40 planned cases](compat_thread_wait.md), 39 have tests. The checkpoint credits 13 Windows and 10 Linux cases. The 16 condition-variable cases remain in the estimate until run on a native target using that backend. CWT-19 remains provisional. On Linux the timed futex returns timeout on interruption. The budget policy still needs confirmation.

The unfiltered Windows suite passed **18,375/18,375** (build/regression_20261219/native_wait_batch_all_complete.log) with 1,429 linked test objects. This verifies the 13 new Windows wait registrations alongside all older tests.

## Verification

- Windows passed 16/16 and Ubuntu under WSL passed 13/13, including the three existing public wait tests on each platform. The Windows tests use fresh child processes to isolate cached symbol resolution.
- A build-only copy selecting the non-Linux POSIX branch on Ubuntu passed 21/21 with real pthreads. It includes the 16 condition cases, two POSIX cases and three existing tests. The cancellation case uses a dedicated worker and checks cleanup and reuse after joining it.
- Both production adapters passed syntax checks with test hooks disabled. Named results are in build/regression_20261219/wait_windows_names.log, wait_linux_names.log and cmp_condition_sim.log.

## Strengthened tests

The existing integration tests use bounded acknowledgements before changing the atomic value. The observer runs after a native wake, after a polling sleep or under the condition mutex after registration. Each worker acknowledges only once. These corrections add no registrations.

| Case | Registration |
| --- | --- |
| CWT-S01 | [`test_pthread_wake_one_targets_the_requested_address`](../../Test/Test/test_pthread_thread_wait.cpp) |
| CWT-S02 | [`test_pthread_wake_all_releases_waiters_on_a_shared_address`](../../Test/Test/test_pthread_thread_wait.cpp) |

## New cases

| Plan | Regression | Coverage |
| --- | --- | --- |
| [CWT-01](compat_thread_wait.md) | [`test_cmp_wait_contract_null_wake_all`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-02](compat_thread_wait.md) | [`test_cmp_wait_contract_untimed_address`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-03](compat_thread_wait.md) | [`test_cmp_wait_contract_spurious_success`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-04](compat_thread_wait.md) | [`test_cmp_wait_contract_native_error`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-05](compat_thread_wait.md) | [`test_cmp_wait_contract_zero_error`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-06](compat_thread_wait.md) | [`test_cmp_wait_contract_final_timeout`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-07](compat_thread_wait.md) | [`test_cmp_wait_contract_timeout_value_change`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-08](compat_thread_wait.md) | [`test_cmp_wait_contract_finite_slices`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-09](compat_thread_wait.md) | [`test_cmp_wait_contract_missing_library`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-10](compat_thread_wait.md) | [`test_cmp_wait_contract_missing_symbol`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-11](compat_thread_wait.md) | [`test_cmp_wait_contract_polling_deadline`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-12](compat_thread_wait.md) | [`test_cmp_wait_contract_wake_one_address`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-13](compat_thread_wait.md) | [`test_cmp_wait_contract_wake_all_address`](../../Test/Test/test_cmp_wait_windows.cpp) | Windows |
| [CWT-14](compat_thread_wait.md) | [`test_cmp_wait_contract_untimed_value_race`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-15](compat_thread_wait.md) | [`test_cmp_wait_contract_untimed_interruption_retries`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-16](compat_thread_wait.md) | [`test_cmp_wait_contract_untimed_error`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-17](compat_thread_wait.md) | [`test_cmp_wait_contract_relative_deadline`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-18](compat_thread_wait.md) | [`test_cmp_wait_contract_timed_value_race`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-20](compat_thread_wait.md) | [`test_cmp_wait_contract_timed_error`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-21](compat_thread_wait.md) | [`test_cmp_wait_contract_wake_one_failure`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-22](compat_thread_wait.md) | [`test_cmp_wait_contract_wake_all_failure`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-23](compat_thread_wait.md) | [`test_cmp_wait_contract_clock_error`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-24](compat_thread_wait.md) | [`test_cmp_wait_contract_deadline_carry`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-25](compat_thread_wait.md) | [`test_cmp_wait_contract_deadline_overflow`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-26](compat_thread_wait.md) | [`test_cmp_wait_contract_lock_error`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-27](compat_thread_wait.md) | [`test_cmp_wait_contract_locked_recheck`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-28](compat_thread_wait.md) | [`test_cmp_wait_contract_inline_reuse`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-29](compat_thread_wait.md) | [`test_cmp_wait_contract_collision_allocation`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-30](compat_thread_wait.md) | [`test_cmp_wait_contract_collision_init`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-31](compat_thread_wait.md) | [`test_cmp_wait_contract_shared_lifetime`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-32](compat_thread_wait.md) | [`test_cmp_wait_contract_cancellation`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-33](compat_thread_wait.md) | [`test_cmp_wait_contract_timeout_cleanup`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-34](compat_thread_wait.md) | [`test_cmp_wait_contract_timeout_recheck`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-35](compat_thread_wait.md) | [`test_cmp_wait_contract_wait_failure`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-36](compat_thread_wait.md) | [`test_cmp_wait_contract_unused_address`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-37](compat_thread_wait.md) | [`test_cmp_wait_contract_signal_error`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-38](compat_thread_wait.md) | [`test_cmp_wait_contract_broadcast_error`](../../Test/Test/test_cmp_wait_condition.cpp) | Linux fallback build, native pending |
| [CWT-39](compat_thread_wait.md) | [`test_cmp_wait_contract_yield_errno`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
| [CWT-40](compat_thread_wait.md) | [`test_cmp_wait_contract_sleep_interruption`](../../Test/Test/test_cmp_wait_posix.cpp) | Ubuntu (WSL) |
