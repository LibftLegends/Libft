# File watcher and copy regressions

The new tests cover 48 File watcher cases, 11 File copy cases and five Compatebility destination preparation cases. All 64 registrations are distinct. The [worker failure follow-up](file_watch_worker_failures.md) and [native watcher checks](compat_file_watch.md) are separate inventories.

The focused Windows runner passed 88/88 with read and write tests included. The Ubuntu runner passed 75/75 with native Linux directories, pipes and file events. It linked the current File and I/O sources with the existing support archive. Windows compilation without test hooks also passed for the changed System_utils source.

The unfiltered Windows suite passed **18,139/18,139** (build/regression_20261219/watch_batch_all_complete.log) with 1,398 linked test objects. This verifies the 64 additional watcher and copy registrations alongside all older tests. Five asynchronous watcher tests also passed three repeated runs each on Windows and Ubuntu.

## Fixture behavior

Copy failures use a thread-local read hook and the existing write hook. Successful transfers go through the native descriptor functions. The tests verify byte counts, request offsets and persisted prefixes, including an embedded zero. Denying the first allocation on Windows would fail path conversion. The scratch test selects the 379-byte request, checks allocation cleanup and verifies creation of an empty destination.

The watcher tests exercise inactive copy and move, lifecycle aborts, allocation rollback, lock failures, callback reentry and shutdown. Lock failures use the thread-local override for the selected mutex. Worker callback state outlives the watcher. Startup allocation tests arm the controller at the path and launch checkpoints.

The [copy test](../../Test/Test/test_file_copy.cpp) now requires hard-link creation to succeed before alias coverage can pass (FCP-S01). The [existing watcher tests](../../Test/Test/test_file_watch.cpp) now check context allocation rollback, debounce and thread-safety reset, and callback context lifetime (WATCH-OWN-S01, S20 and S21). These changes receive no extra registration credit.

## Case index

| Plan | Test |
| --- | --- |
| [FCP-01](file_copy_public_failures.md) | [test_file_copy_contract_missing_source](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-02](file_copy_public_failures.md) | [test_file_copy_contract_missing_parent](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-03](file_copy_public_failures.md) | [test_file_copy_contract_empty_source](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-04](file_copy_public_failures.md) | [test_file_copy_contract_caller_scratch](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-05](file_copy_public_failures.md) | [test_file_copy_contract_first_read](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-06](file_copy_public_failures.md) | [test_file_copy_contract_second_read](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-07](file_copy_public_failures.md) | [test_file_copy_contract_first_write](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-08](file_copy_public_failures.md) | [test_file_copy_contract_after_short_write](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-09](file_copy_public_failures.md) | [test_file_copy_contract_zero_write](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-10](file_copy_public_failures.md) | [test_file_copy_contract_short_recovery](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-11](file_copy_public_failures.md) | [test_file_copy_contract_scratch_denied](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-C01](file_copy_public_failures.md) | [test_file_copy_contract_prepare_regular](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-C02](file_copy_public_failures.md) | [test_file_copy_contract_prepare_identity](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-C03](file_copy_public_failures.md) | [test_file_copy_contract_prepare_pipe_output](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-C04](file_copy_public_failures.md) | [test_file_copy_contract_prepare_pipe_input](../../Test/Test/test_file_copy_contracts.cpp) |
| [FCP-C05](file_copy_public_failures.md) | [test_file_copy_contract_prepare_readonly](../../Test/Test/test_file_copy_contracts.cpp) |
| [WATCH-OWN-M01](file_watch_owner.md) | [test_file_watch_owner_double_init](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M02](file_watch_owner.md) | [test_file_watch_owner_copy](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M03](file_watch_owner.md) | [test_file_watch_owner_self_copy](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M04](file_watch_owner.md) | [test_file_watch_owner_copy_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M05](file_watch_owner.md) | [test_file_watch_owner_copy_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M06](file_watch_owner.md) | [test_file_watch_owner_rvalue](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M07](file_watch_owner.md) | [test_file_watch_owner_self_rvalue](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M08](file_watch_owner.md) | [test_file_watch_owner_rvalue_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M09](file_watch_owner.md) | [test_file_watch_owner_move](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M10](file_watch_owner.md) | [test_file_watch_owner_self_move](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M11](file_watch_owner.md) | [test_file_watch_owner_mutex_storage](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M12](file_watch_owner.md) | [test_file_watch_owner_mutex_native](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M13](file_watch_owner.md) | [test_file_watch_owner_safety_default](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M14](file_watch_owner.md) | [test_file_watch_owner_disable](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M15](file_watch_owner.md) | [test_file_watch_owner_disable_twice](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M16](file_watch_owner.md) | [test_file_watch_owner_safety_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M17](file_watch_owner.md) | [test_file_watch_owner_safety_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M18](file_watch_owner.md) | [test_file_watch_owner_enable_thread_safety_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M19](file_watch_owner.md) | [test_file_watch_owner_enable_thread_safety_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M20](file_watch_owner.md) | [test_file_watch_owner_disable_thread_safety_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M21](file_watch_owner.md) | [test_file_watch_owner_disable_thread_safety_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M22](file_watch_owner.md) | [test_file_watch_owner_set_debounce_milliseconds_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M23](file_watch_owner.md) | [test_file_watch_owner_set_debounce_milliseconds_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M24](file_watch_owner.md) | [test_file_watch_owner_get_debounce_milliseconds_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M25](file_watch_owner.md) | [test_file_watch_owner_get_debounce_milliseconds_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M26](file_watch_owner.md) | [test_file_watch_owner_stop_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M27](file_watch_owner.md) | [test_file_watch_owner_stop_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M28](file_watch_owner.md) | [test_file_watch_owner_destroy_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M29](file_watch_owner.md) | [test_file_watch_owner_legacy_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M31](file_watch_owner.md) | [test_file_watch_owner_legacy_null](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M32](file_watch_owner.md) | [test_file_watch_owner_typed_null](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M33](file_watch_owner.md) | [test_file_watch_owner_missing_retry](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M34](file_watch_owner.md) | [test_file_watch_owner_replace_active](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M35](file_watch_owner.md) | [test_file_watch_owner_launch_retry](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M36](file_watch_owner.md) | [test_file_watch_owner_typed_null_path](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M37](file_watch_owner.md) | [test_file_watch_owner_path_retry](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M38](file_watch_owner.md) | [test_file_watch_owner_start_lock](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M40](file_watch_owner.md) | [test_file_watch_owner_set_lock](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M41](file_watch_owner.md) | [test_file_watch_owner_get_lock](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M42](file_watch_owner.md) | [test_file_watch_owner_move_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M43](file_watch_owner.md) | [test_file_watch_owner_rvalue_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M44](file_watch_owner.md) | [test_file_watch_owner_move_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M45](file_watch_owner.md) | [test_file_watch_owner_worker_legacy](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M46](file_watch_owner.md) | [test_file_watch_owner_worker_destroy](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M47](file_watch_owner.md) | [test_file_watch_owner_typed_fresh](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M48](file_watch_owner.md) | [test_file_watch_owner_typed_destroyed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M49](file_watch_owner.md) | [test_file_watch_owner_worker_typed](../../Test/Test/test_file_watch_contracts.cpp) |
| [WATCH-OWN-M50](file_watch_owner.md) | [test_file_watch_owner_destroy_active](../../Test/Test/test_file_watch_contracts.cpp) |
