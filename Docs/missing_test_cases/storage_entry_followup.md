# Storage entry and value follow-up

[Storage entry transitions draft registrations](storage_entry_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

Source-only inventory of kv_store_entry lifecycle, in-memory value/expiration operations, its thread-safety helpers, and the directly relevant assertions in test_storage_kv_store_entry.cpp. I reconciled the entry rows in Docs/missing_test_cases/storage.md and the Storage README; Libft/AGENTS.md lifecycle rules apply to this owning class, and no Storage-specific exception was found. The scope excludes key-value journal/backend data I/O, persistence retries, batch/replication semantics, and database storage setup. No source, test, build, or rollup files were changed; no tests/builds were run.

## Accepted missing cases

Each row specifies one independently runnable FT_TEST body. The baseline cases retain their original IDs. New rows distinguish the public move wrapper from rvalue initialization and separate each setter's expiration behavior.

| ID | Status | One test body and exact assertion | Existing body / source basis |
|---|---|---|---|
| STO-EF01 | TRACKED (STO-L7a) | test_kv_store_entry_destroy_then_reinitialize_clears_value_and_expiration: initialize, set a value and expiration, destroy, reinitialize the same entry, then assert empty value, no expiration, timestamp 0. | No direct entry test calls destroy; source clears value and expiration and permits reinitialization. |
| STO-EF02 | TRACKED (STO-L7b) | test_kv_store_entry_destroy_from_uninitialized_is_noop: call destroy on a fresh entry; assert success and test-visible state remains uninitialized. | No fresh entry destroy assertion. Source explicitly returns success without changing the state. |
| STO-EF03 | TRACKED (STO-L7c) | test_kv_store_entry_destroy_twice_is_stable: initialize and destroy, then destroy again; assert both calls succeed and destroyed state remains stable. | No repeated entry destroy assertion. |
| STO-EF04 | TRACKED (STO-L8a) | test_kv_store_entry_copy_initialize_replaces_live_destination: initialize source and destination with different value/expiration, copy-initialize destination from source, then verify destination matches source and source remains unchanged. | No standalone entry copy initialization. Source destroys the live destination before copying source value and expiration. |
| STO-EF05 | TRACKED (STO-L8b) | test_kv_store_entry_move_initialize_replaces_live_destination: initialize source and destination with distinct value/expiration, move-initialize destination, then verify it owns source value/expiration, source is destroyed/cleared, and source can reinitialize. | No standalone entry move initialization. Assert value/expiration ownership only; source-mutex transfer policy is held below. |
| STO-EF06 | MISSING | test_kv_store_entry_explicit_move_transfers_live_value: prepare a live source and destination, call destination.move(source), then assert destination owns the prior source value/expiration and source is destroyed/cleared and reusable. | The README lists move; the standalone entry bodies do not call it. move forwards into rvalue initialize, but its public wrapper is not directly asserted. |
| STO-EF07 | TRACKED (STO-L8c) | test_kv_store_entry_copy_initialize_rejects_uninitialized_source: use distinct source/destination objects and require the documented lifecycle abort when source is uninitialized. | Source guard is explicit; no standalone death assertion. |
| STO-EF08 | TRACKED (STO-L8d) | test_kv_store_entry_move_initialize_rejects_uninitialized_source: use distinct objects and require the lifecycle abort when rvalue source is uninitialized. | Rvalue initializer has its own source guard; no standalone death assertion. |
| STO-EF09 | MISSING | test_kv_store_entry_explicit_move_rejects_uninitialized_source: call destination.move(source) with distinct objects and require the lifecycle abort. | No direct explicit-move death assertion. This exercises the public wrapper separately from direct rvalue initialization. |
| STO-EF10 | TRACKED (STO-L8e) | test_kv_store_entry_copy_initialize_propagates_destroyed_source: destroy a source, copy-initialize a fresh destination from it, and assert success plus destroyed destination state. | No standalone destroyed-source copy assertion; source has an explicit propagation branch. |
| STO-EF11 | TRACKED (STO-L8f) | test_kv_store_entry_move_initialize_propagates_destroyed_source: destroy a source, move-initialize a fresh destination from it, and assert success plus destroyed destination state. | No standalone destroyed-source move-initialization assertion. |
| STO-EF12 | MISSING | test_kv_store_entry_explicit_move_propagates_destroyed_source: destroy a source, call destination.move(source), and assert success plus destroyed destination state. | No direct explicit-move destroyed-source assertion. |
| STO-EF13 | TRACKED (STO-L8g) | test_kv_store_entry_self_copy_initialize_preserves_value_and_expiration: on a live entry, copy-initialize it from itself and assert success, original value, and expiration remain. | No standalone self-copy assertion; source returns success before destroying destination. |
| STO-EF14 | MISSING | test_kv_store_entry_self_move_initialize_preserves_value_and_expiration: on a live entry, rvalue-initialize it from itself and assert success and retained value/expiration. | No standalone self-rvalue-initialize assertion. |
| STO-EF15 | TRACKED (STO-L8h) | test_kv_store_entry_self_explicit_move_preserves_value_and_expiration: call entry.move(entry) and assert success and retained value/expiration. | No direct explicit self-move assertion. |
| STO-EF16 | TRACKED (STO-L8i) | test_kv_store_entry_initialize_twice_aborts: initialize one entry, then require a lifecycle abort on a second initialize(). | Source explicitly aborts on initialized state; no entry death assertion. |
| STO-EF17 | TRACKED (STO-L8j) | test_kv_store_entry_enable_thread_safety: initialize an entry, enable safety, assert success and is_thread_safe() == FT_TRUE. | No direct entry safety helper assertion; store-level mutex tests are a different owner. |
| STO-EF18 | TRACKED (STO-L8k) | test_kv_store_entry_disable_thread_safety: initialize, enable, disable, then assert success and is_thread_safe() == FT_FALSE. | No direct entry safety helper assertion. |
| STO-EF19 | MISSING | test_kv_store_entry_enable_thread_safety_is_idempotent: enable twice on one initialized entry; both calls succeed and safety remains enabled. | The implementation has an already-enabled success branch; no entry body checks it. |
| STO-EF20 | MISSING | Disable thread safety on an initialized entry that has never been enabled and verify success and false safety status. | No direct entry body checks this branch. |
| STO-EF21 | TRACKED (STO-E-P3a) | test_kv_store_entry_enable_thread_safety_object_allocation_failure: initialize the entry, set CMA allocation limit 1, enable safety, reset the limit before assertions, then assert FT_ERR_NO_MEMORY, safety remains disabled, and a retry succeeds. | new (std::nothrow) uses the project allocation overload; the exact site and fixture are identified by STO-E-P3a in storage.md. No entry-specific body exists. |
| STO-EF22 | TRACKED (STO-E-P3b) | test_kv_store_entry_enable_thread_safety_mutex_initialize_failure: initialize entry, arm pt_recursive_mutex_fail_native_allocation_for_test, enable safety, then assert the native allocation error, no attached mutex, and successful retry. | The exact failure hook reaches pt_recursive_mutex::initialize; entry deletes the failed candidate without publishing _mutex. This is STO-E-P3b in the existing ledger, with no entry-specific body. |
| STO-EF23 | MISSING | test_kv_store_entry_get_value_pointer_rejects_null_output: initialize an entry and assert get_value_pointer(nullptr) == FT_ERR_INVALID_ARGUMENT. | Existing entry tests only pass a valid output pointer. Source checks null after the lifecycle guard and before taking the mutex. |
| STO-EF24 | MISSING | test_kv_store_entry_set_empty_value: set a nonempty value to ""; assert success, copy_value is empty, and a non-null get_value_pointer points to a NUL byte. | Default-empty state is covered, but no standalone body sets an initialized entry to the empty value. This distinguishes a valid empty value from an unset/invalid pointer. |
| STO-EF25 | MISSING | test_kv_store_entry_copy_value_replaces_initialized_destination: set the entry to a value, initialize destination ft_string to a different value, call copy_value, then assert destination now contains the entry value and entry remains unchanged. | Existing default test copies only into a default-constructed destination; already-initialized destination replacement is not asserted. |
| STO-EF26 | MISSING | Set a value through the C-string setter after configuring expiration. Assert the existing flag and timestamp are preserved. | Existing setter tests do not configure expiration first. |
| STO-EF28 | MISSING | Enable thread safety, disable it successfully, then repeat disable and verify false safety status and success. | No direct entry body checks repeated disable after successful cleanup. |
| STO-EF29 | MISSING | Set a value through the lifecycle-string setter after configuring expiration. Assert the existing flag and timestamp are preserved. | Existing setter tests do not configure expiration first. |

**Count.** 12 additional cases, including seven lifecycle or thread-safety states and five ordinary value or metadata cases. The 16 TRACKED specs retain their original count in [the Storage baseline](storage.md).

## Strengthen existing failure body

| ID | Status | One added assertion | Existing body / source basis |
|---|---|---|---|
| STO-EF27 | STRENGTHEN | In test_kv_store_entry_failed_replacement_preserves_existing_value, configure expiration before the injected replacement failure, then also assert its flag/timestamp are unchanged afterward. | The existing body verifies only that the string value remains "original". commit_value changes expiration only after a successful value move and only when update_expiration is true. This is a postcondition strengthening of an existing allocation-failure scenario, not a separate failure case. |

The exact expiration boundary for an entry timestamp is covered through the initialized store path: test_storage_kv_store_prunes_when_next_expiration_is_due checks expiry at its scheduled time. test_storage_kv_store_entry_expiration_controls directly checks before/after, negative current-time rejection with expired == FT_FALSE, and disabling expiration; no extra boundary case is counted here.

## Held scope and value-record contracts

| ID | Status | Held question | Why not accepted as a test |
|---|---|---|---|
| STO-EH01 | HOLD | Does copy initialization copy the source entry's safety-enabled state? | Source copies value/expiration but does not copy _mutex; README has no copy safety policy. This is STO-E-P1. |
| STO-EH02 | HOLD | Must move initialization transfer the entry mutex, or should source and destination safety state be reset? | Source transfers _mutex to destination and clears source pointer, but README does not define this ownership policy. This is STO-E-P2. Rows EF05/EF06 therefore assert value/expiration transfer and source lifecycle only. |
| STO-EH03 | HOLD | How long is a pointer returned by get_value_pointer valid, especially across later mutation or concurrent access? | README says it returns a pointer to the stored C string but gives no lifetime rule. Source releases the entry mutex before returning. Do not write a concurrency or invalidation test until borrow scope is documented. |
| STO-EH04 | HOLD | Are kv_store_operation and kv_store_snapshot_entry public lifecycle owners whose initialize/destroy methods need standalone lifecycle tests, or value carriers managed by vectors/callers? | These public records contain ft_string members and have copy/move initialize and destroy functions, but the README does not define standalone ownership/reuse semantics. Transaction and snapshot bodies use them as value records; no extra lifecycle assertions are proposed without a contract. |
| STO-EH05 | HOLD | Are negative expiration timestamps accepted as ordinary absolute timestamps? | configure_expiration stores any timestamp and is_expired compares it directly; public docs do not state a valid timestamp range. No range test is proposed. |

## Existing ordinary-operation reconciliation

The four standalone entry bodies in test_storage_kv_store_entry.cpp cover default empty value/no expiration, successful const char * and ft_string setters, null C-string rejection without replacing the old value, before/after expiration checks and negative-current-time output clearing, plus allocation-failed replacement preserving the old value. test_storage_kv_store_contains.cpp separately proves an empty stored string is present and a missing key is absent. Existing store-level expiration tests prove equality-boundary pruning; they are cited as integration coverage, not as direct entry test bodies.

No focused test is proposed for key-value journal, backend, snapshot file, or other persistence I/O paths in this document. The broader store lifecycle, transaction, initialization, and persistence findings remain in Docs/missing_test_cases/storage.md.


