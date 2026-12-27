# Storage KV owner and transaction test-case ledger

[Storage mutex setup draft registrations](storage_mutex_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage replication and counter transactions draft registrations](storage_listeners_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage persistence boundaries draft registrations](storage_persistence_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage transaction inputs draft registrations](storage_transaction_inputs_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage store transitions draft registrations](storage_store_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

[Storage entry transitions draft registrations](storage_entry_transitions_drafts.md) are awaiting compilation and execution. The original audit follows.

Count-only source-to-test audit of `kv_store_entry`, `kv_store`, their transaction APIs, and persistence failure behavior. This expands and corrects the grouped Storage rows STO-L5/L6 and STO-O1–O5 in `tmp/libft_perf_review/missing-tests-count-services.md`. It also carries the two earlier standalone `kv_store_entry` gaps from `missing-tests-count-detail-services.md`, then expands them where copy/move source state or public method differs.

No source or test files were changed. No builds, tests, or WSL commands were run. Review was read-only on the native Windows workspace.

## Counting policy

One independently runnable `FT_TEST` covers one public method/state/failure-site behavior. Multiple assertions may prove one result, rollback, and recovery. Do not count a covered behavior again just because it had a broad grouped parent ID. `MISSING` means a concrete contract/path exists and no matching body assertion was found. `PROVISIONAL` means an expected policy or deterministic seam remains unresolved. `COVERED` is excluded from new-case totals. `STRENGTHEN` means an existing failure test could assert one additional postcondition without creating a separate failure scenario.

This ledger preserves the original 46-case baseline. The [broader Storage review](storage_module_review.md) adds the full public operation guard and fault inventories and retires grouped STO-T3d/f. The resulting accepted total is 275.

## Public owners and lifecycle

### `kv_store` owner

Sources: `Libft/Modules/Storage/kv_store.hpp`, `storage_kv_store_constructor.cpp`, `storage_kv_store_operations.cpp`, and Storage README. The owner has explicit uninitialized/initialized/destroyed states, owns storage/worker/mutex resources, and supports copy initialization, move initialization, explicit move, destroy, and reuse.

| ID | Status | One-test behavior | Body evidence / reason |
|---|---|---|---|
| STO-L5a | MISSING | `destroy()` on a fresh `kv_store` succeeds and leaves state uninitialized. | No direct fresh-destroy assertion found. Other explicit destroys follow initialization. |
| STO-L5b | MISSING | Destroy an initialized store, then call `destroy()` again; both calls succeed and destroyed state remains stable. | No repeated-destroy body found. |
| STO-L5c | COVERED | Destroy a live store, reinitialize the same object, then read its stored value. | `test_storage_kv_store_backend_switch_preserves_location_on_parse_error` explicitly destroys at line 232, initializes the same object from `fresh`, reads `retained`, and destroys it again. This corrects the old grouped STO-L5 omission. |
| STO-L9 | MISSING | `initialize()` twice on an initialized store triggers the lifecycle abort. | `storage_kv_store_constructor.cpp` has the already-initialized guard; no matching store death test surfaced in any `test_storage_kv_store*.cpp` body. |
| STO-L10 | MISSING | Copy initialize with a distinct uninitialized store as source triggers lifecycle abort. | `initialize(const kv_store&)` checks `other`'s state; no matching body found. Test must use two objects; self-copy returns success before the guard. |
| STO-L11 | MISSING | Move initialize with a distinct uninitialized source triggers lifecycle abort. | `move()` checks `other`'s state; no matching body found. Test must use two objects; self-move returns success before the guard. |
| STO-L12 | MISSING | `initialize(self)` on a live store succeeds without losing live values/configuration. | Self-source fast path exists; no matching body. |
| STO-L13 | MISSING | `move(self)` on a live store succeeds without losing live values/configuration. | Self-source fast path exists; no matching body. |
| STO-L14 | MISSING | Copy initialize from a destroyed source propagates destroyed destination state. | Source-state branch exists; no matching body found. |
| STO-L15 | MISSING | Move initialize from a destroyed source propagates destroyed state to destination. | Source-state branch exists; no matching body found. |
| STO-L16 | MISSING | Copy initialize into an already initialized destination replaces its contents/configuration and leaves source unchanged. | `test_storage_kv_store_copy_preserves_unflushed_data_and_backend` copies only into a fresh destination. Move replacement is covered separately. |
| STO-L17 | STRENGTHEN | On injected allocation failure in move, assert destination destroyed state in addition to source preservation and retry usability. | `test_storage_kv_store_failed_move_keeps_source_usable` uses `cma_set_alloc_limit(1)`, checks `FT_ERR_NO_MEMORY`, retained source value, and that destination can initialize; it does not assert destination state directly. Keep as an added assertion in that existing body. |

**Covered store lifecycle evidence:**

- `test_storage_kv_store_copy_preserves_unflushed_data_and_backend` proves live copy, backend/configuration/value copy, and mutation isolation. It enables source thread safety but does not check copy safety.
- `test_storage_kv_store_move_transfers_live_entries_and_backend` moves into an initialized destination, checks old destination data disappears, transferred entry/backend survives and flushes, then reinitializes the moved-from source and accesses the transferred backend data.
- `test_storage_kv_store_failed_move_keeps_source_usable` uses the real CMA allocation limit and proves the source value survives the failed move.
- `test_storage_kv_store_backend_switch_preserves_location_on_parse_error` also proves backend-switch rollback, later valid switch, same-object destroy/reinitialize, and data usability.

### `kv_store_entry` low-level owner

Source: `Libft/Modules/Storage/storage_kv_store_entry.cpp`. This class owns a value string, optional expiration metadata, lifecycle state, and optional recursive mutex. The four standalone bodies in `test_storage_kv_store_entry.cpp` cover default value/expiration, setters and input validation, expiration controls, and a CMA failure during replacement of the value. They do not call `destroy`, copy/move initialize, explicit `move`, or the entry's thread-safety helpers.

| ID | Status | One-test behavior | Body evidence / reason |
|---|---|---|---|
| STO-L7a | MISSING | Destroy an initialized entry, then initialize and reuse it with clean value/expiration state. | The four standalone entry test bodies never call `destroy()`. This is the earlier STO-L7 behavior. |
| STO-L7b | MISSING | `destroy()` on a fresh uninitialized entry returns success and leaves it uninitialized. | No standalone fresh-destroy assertion. |
| STO-L7c | MISSING | Repeated destroy after initialized entry destruction returns success and stays destroyed. | No standalone repeated-destroy assertion. |
| STO-L8a | MISSING | Copy initialize a live entry into an initialized destination; destination gets value/expiration while source remains unchanged. | No standalone entry copy initialization; expand the earlier grouped STO-L8 ownership case. |
| STO-L8b | MISSING | Move initialize a live entry into an initialized destination; destination takes the source value/expiration ownership, the old destination is replaced, and the moved-from source becomes destroyed and can be reinitialized. | The README documents entry move initialization as part of the lifecycle API; no standalone move-initialization or explicit `move` assertion exists. This row covers ownership/replacement only. Whether the source mutex policy is transferred remains provisional in STO-E-P2. |
| STO-L8c | MISSING | Copy initialize from a distinct uninitialized entry triggers lifecycle abort. | Source guard exists; test `kv_store_entry` source/destination must be separate. |
| STO-L8d | MISSING | Move initialize / explicit `move` from a distinct uninitialized entry triggers lifecycle abort. | Source guard exists; no standalone assertion. |
| STO-L8e | MISSING | Copy initialize from destroyed entry propagates destroyed destination state. | Source-state propagation branch exists; no standalone assertion. |
| STO-L8f | MISSING | Move initialize from destroyed entry propagates destroyed state to destination. | Source-state branch exists; no standalone assertion. |
| STO-L8g | MISSING | Live self-copy initialization is a no-op success and preserves value/expiration. | Self-source fast path exists; no standalone assertion. |
| STO-L8h | MISSING | Live self-move is a no-op success and preserves value/expiration/mutex. | Self-source fast path exists; no standalone assertion. |
| STO-L8i | MISSING | `initialize()` on an already initialized entry triggers lifecycle abort. | Explicit guard exists; no standalone death test. |
| STO-L8j | MISSING | Enable thread safety on an initialized entry and assert `is_thread_safe()` becomes true. | No direct standalone call to entry `enable_thread_safety()` or `is_thread_safe()` was found; store-level safety tests do not exercise this entry API. |
| STO-L8k | MISSING | Disable thread safety on an initialized, safety-enabled entry and assert `is_thread_safe()` becomes false. | No direct standalone call to entry `disable_thread_safety()` or `is_thread_safe()` was found; store-level disable tests cover a different owner. |

**Provisional entry policy/failure cases:**

| ID | Candidate | Why not in MISSING subtotal |
|---|---|---|
| STO-E-P1 | Whether copy initialization should copy the source entry mutex/safety-enabled state. | Source copies value/expiration and deliberately does not copy `_mutex`; module contract does not state copy safety policy. |
| STO-E-P2 | Whether move initialization must transfer source safety mutex or reset both sides. | Implementation transfers `_mutex`; no explicit documented policy or body assertion. |

**Confirmed entry mutex setup failures:**

| ID | Status | One-test behavior | Exact allocation/failure site |
|---|---|---|---|
| STO-E-P3a | MISSING | `kv_store_entry::enable_thread_safety` allocation of the recursive-mutex object fails; report `FT_ERR_NO_MEMORY`, leave the entry not thread-safe, and succeed after retry. | `new (std::nothrow)` in `storage_kv_store_entry.cpp:149–161` resolves to the project global overload in `CMA/cma_global_overloads.cpp:16–22`, which calls `cma_malloc`. Set the allocation limit after entry initialization; cap 1 rejects the object allocation. Unlike the prior provisional premise, this is a deterministic CMA site. |
| STO-E-P3b | MISSING | Recursive-mutex `initialize()` fails after object allocation; report `FT_ERR_NO_MEMORY`, discard the candidate, leave the entry not thread-safe, and succeed after retry. | `pt_recursive_mutex_fail_native_allocation_for_test` is an exact thread-local fixture in `PThread/pthread_internal.hpp`; `pthread_recursive_mutex.cpp:48–70` consumes it in `pt_recursive_mutex::initialize`. `kv_store_entry::enable_thread_safety` deletes the failed candidate and does not publish `_mutex`. Existing `test_pthread_mutex_allocation_failure.cpp` demonstrates the fixture at the mutex layer, but no entry-specific body does. |

## Store initialization failure recovery

The path-based `kv_store::initialize` calls `initialize_members`, reads/parses the JSON source, applies loaded entries, and calls `destroy()` on any failure. A failed initialization should end destroyed and permit later initialization, per lifecycle rules. No test body checks same-object retry after an initialization-time file failure.

| ID | Status | One-test behavior | Evidence / seam |
|---|---|---|---|
| STO-I1 | MISSING | Initialize from a missing/unopenable file; assert failure/destroyed state, then initialize same object from a valid JSON file and use it. | Ordinary missing-file path deterministically makes `json_read_from_file` return null; current `test_kv_store_wrong_key_fails_to_decrypt` covers wrong key, not file-open retry. |
| STO-I2 | MISSING | Initialize from malformed JSON; assert failure/destroyed state, then initialize same object from valid JSON and use it. | Corrupt JSON fixture is used for `set_backend` rollback in `test_storage_kv_store_backend_switch_preserves_location_on_parse_error`, not for `initialize()` failure/retry. |
| STO-I3 | STRENGTHEN | After `test_kv_store_wrong_key_fails_to_decrypt` gets the wrong-key error, retry the same object with the correct key and verify the value. | Existing body proves failure status only; `initialize()` failure path destroys the object, and the lifecycle contract permits reinitialization. Add to that failure body if wanted; not a new failure-site case. |

The wrong-key test and malformed-file test are distinct because one fails during decryption and the other during parse/open. Do not count the existing wrong-key return-code assertion as covering failed-initialize cleanup/retry.

## Transaction behavior

### Existing transaction evidence

| Behavior | Current body evidence | Status |
|---|---|---|
| Multi-operation batch commit, delete+set ordering, persisted result and TTL metadata | `test_kv_store_transactional_batch_commit` | COVERED |
| Batch semantic rollback when a later delete is missing | `test_kv_store_transactional_batch_rolls_back_on_error` verifies the earlier set was not published. | COVERED |
| Structural batch validation and allocation failure preserve source map and values | `test_storage_kv_store_structural_batch_failure_preserves_original_entries` | COVERED |
| Staged replacement allocation failure preserves every old value and metrics | `test_storage_kv_store_update_batch_commits_only_after_all_values_are_staged`, `test_storage_kv_store_single_update_preserves_data_when_staging_fails` | COVERED |
| Large-delete allocation failure leaves every entry intact; single delete needs no allocation | `test_storage_kv_store_large_delete_batch_allocation_failure_leaves_every_entry_intact`, `test_storage_kv_store_single_delete_batch_preserves_survivors_without_allocating` | COVERED |
| Conditional delete: compare mismatch, null expected, live/expired values, allocation rollback and notification only after commit | All three bodies in `test_storage_kv_store_conditional_delete.cpp` | COVERED |
| Insert-if-absent: takes ownership on success, duplicate preserves existing record, allocation/listener failure can retry | Both bodies in `test_storage_kv_store_insert_if_absent.cpp` | COVERED |
| Replication listener snapshot allocation failure after committed write; callback error stops later listeners while commit remains visible | `test_storage_kv_store_replication_dispatches_large_listener_snapshots_in_order` verifies 9-listener order, CMA failure after commit, and callback error at listener 3 with committed value still present. | COVERED for single `kv_set` transaction. |
| Listener reads committed value and unregisters itself during notification; duplicate registration is rejected | `test_storage_kv_store_replication_tracks_only_operation_listeners` | COVERED for this read/unregister callback reentrancy behavior. |
| Replicated delete staging allocation failure does not delete data or notify; retry commits and notifies | `test_storage_kv_store_delete_stages_notification_only_for_operation_listeners` | COVERED |
| Incrementing counters when absent and when present; canonical counter strings and trailing listener batch commit | `test_application_auth_service_failed_login_counters_commit_together` calls `application_auth_service::record_login_failure`, which reaches `_credential_store.kv_apply_incrementing(operations, 2)` (`application_auth_service.cpp:846`). After deleting both counters, concurrent calls prove missing values start at zero and end at 96; the subsequent failed login increments existing counters to 97. Its replication callback asserts all four SET operations in order, including both incremented counters and trailing last-IP/timestamp operations. The same body checks malformed and overflow failure do not publish partial counter/IP updates. | COVERED through the cross-prefix consumer path; no direct `kv_apply_incrementing` call exists in the Storage test tree. |

### Confirmed public transaction gaps

| ID | Status | One-test behavior | Evidence / reason |
|---|---|---|---|
| STO-T2 | MISSING | `kv_apply_incrementing` rejects duplicate leading counter keys and leaves store/operation values unchanged. | Source explicitly rejects duplicate keys; no test body found. |
| STO-T1a | COVERED | `kv_apply_incrementing` increments a missing leading counter from zero and exposes its stored decimal value. | `test_application_auth_service_failed_login_counters_commit_together` reaches the method through `record_login_failure`; after both keys are deleted, two concurrent callers complete 96 calls each and getters assert total and consecutive counts are 96. |
| STO-T1b | COVERED | `kv_apply_incrementing` increments existing leading counters and emits canonical decimal values. | The same body reaches counters at 96, then a later failed login callback asserts the operation values are exactly `"97"` for both. The preexisting invalid-string and `INT64_MAX` calls also assert no partial update to count/IP. |
| STO-T1c | COVERED | Incrementing transaction includes trailing operations in the published batch. | The same body’s listener inspects exactly four ordered SET operations, including total, consecutive count, last failed IP, and timestamp. This is cross-prefix integration evidence; the public method itself still has no direct Storage test. |
| STO-T3a | MISSING | `counter_count > operations.size()` returns `FT_ERR_INVALID_ARGUMENT` before changing the store or input operations. | Direct guard at `storage_kv_store_operations.cpp:2546–2550`; no cross-prefix assertion supplies an out-of-range counter count. |
| STO-T3b | MISSING | A lock failure while `operations.size()` reads a thread-safe operation vector makes `kv_apply_incrementing` return `FT_ERR_INVALID_ARGUMENT` before key/value processing. | Do not use a prior `push_back` error: `ft_vector::size()` resets the vector error to success on a successful read. Instead prepare/push a valid SET, call `operations.enable_thread_safety()`, set `pt_recursive_mutex_lock_override_error_code` to a non-success value, call `kv_apply_incrementing`, then immediately reset the global override before any assertions. `size()` records the injected lock error and returns 0; the method's subsequent `operations.get_error()` sees that error. Assert invalid-argument result and unchanged store/record after reset. No current body exercises this method seam. |
| STO-T3c | MISSING | A non-SET operation in the leading counter range returns `FT_ERR_INVALID_ARGUMENT` without mutation. | `storage_kv_store_operations.cpp:2556–2558` tests the counter operation type; no direct or consumer test targets this malformed operation shape. |
| STO-T3d | SUPERSEDED | A destroyed/uninitialized leading counter key returns `FT_ERR_INVALID_ARGUMENT` without mutation. | Distinct `!counter._key.is_initialised()` branch at `storage_kv_store_operations.cpp:2556–2558`; construct a valid SET record, push it into the vector, then destroy its embedded key. This avoids copying/moving a fresh embedded `ft_string` through vector operations, which has its own lifecycle checks. No matching body. |
| STO-T3e | MISSING | An initialized but empty leading counter key returns `FT_ERR_INVALID_ARGUMENT` without mutation. | Distinct `counter._key.empty()` branch at `storage_kv_store_operations.cpp:2556–2558`; no matching body. |
| STO-T3f | SUPERSEDED | A destroyed/uninitialized leading counter value returns `FT_ERR_INVALID_ARGUMENT` without mutation. | Distinct `!counter._value.is_initialised()` branch at `storage_kv_store_operations.cpp:2556–2558`; prepare and push a valid SET record, then destroy its value before invocation. This avoids invalid fresh-string copy/move during vector insertion. No matching body. |
| STO-T4 | MISSING | A deterministic CMA failure while formatting one counter value leaves its stored value and metrics unchanged; retry recomputes and commits one increment. | Use exactly one existing counter, no TTL, and no replication listeners. Value `9999999999999999` increments to 17 digits. Fully prepare the operation and its initialized working string as `"x"` before the cap; its scratch capacity is 2. Then set CMA limit 16. `storage_kv_stage_increment` assigns before store mutation (`storage_kv_store_operations.cpp:2230–2258`); `ft_string::assign_buffer` grows to capacity 34 plus terminator (35-byte `cma_realloc`) (`cpp_class_string_methods.cpp:205–229`), exceeding the cap. The exact branch returns `FT_ERR_NO_MEMORY`; reset the cap before assertions/retry, then verify stored value/metrics stayed unchanged and retry commits the 17-digit value. General `kv_apply` staging tests do not cover this incrementing-specific path. |
| STO-T5a | MISSING | `kv_delete_unreplicated_keys_by_suffix` with `prefix_count == 0` returns success without changing matching entries, regardless of null prefix pointer/empty suffix. | Source returns success before validating pointer or suffix at `storage_kv_store_operations.cpp:1835–1837`; no matching body. Keep this as one preflight branch rather than counting input combinations. |
| STO-T5b | MISSING | With positive prefix count, a null prefixes pointer returns `FT_ERR_INVALID_ARGUMENT` without deleting entries. | Distinct `prefixes == ft_nullptr` validation at `storage_kv_store_operations.cpp:1837`; no matching body. Use a valid nonempty suffix and count 1. |
| STO-T5c | MISSING | With positive prefix count and nonnull prefixes, an empty suffix returns `FT_ERR_INVALID_ARGUMENT` without deleting entries. | Distinct `suffix.empty()` validation at `storage_kv_store_operations.cpp:1837`; no matching body. |
| STO-T5d | MISSING | A valid suffix-delete request returns `FT_ERR_INVALID_OPERATION` and preserves entries if acquiring the enabled store mutex fails. | `lock_store` returns the mutex error; the public method normalizes it to `FT_ERR_INVALID_OPERATION` before prune/erase. Enable thread safety, set the exact recursive-mutex lock override only around the call, then reset it before assertions. No matching suffix-delete body. |
| STO-T5e | MISSING | `kv_delete_unreplicated_keys_by_suffix` deletes exactly entries matching one supplied prefix and suffix and preserves nonmatches. | Source performs suffix and exact prefix-length/content checks at `storage_kv_store_operations.cpp:1857–1876`; no matching body under any prefix. Assert surviving near-miss prefix/suffix entries and resulting delete metrics in this single success behavior. |
| STO-T6 | MISSING | With operation listeners registered, `kv_delete_unreplicated_keys_by_suffix` returns `FT_ERR_UNSUPPORTED_TYPE` before changing entries. | README documents this early refusal; no direct test body. |
| STO-T7a | MISSING | Direct `ship_replication_snapshot(callback, context)` delivers the current snapshot contents and returns success when the callback succeeds. | `dispatch_snapshot_to_sink` exports the snapshot and invokes the callback; `ship_replication_snapshot` is a public lifecycle-guarded wrapper at `storage_kv_store_operations.cpp:303–306`. `test_storage_kv_store_replication_tracks_only_operation_listeners` covers registration with `ship_initial_snapshot=FT_TRUE`, but its callback ignores snapshot contents and it never calls the direct method. |
| STO-T7b | MISSING | Direct `ship_replication_snapshot` maps a non-success callback result to `FT_ERR_INVALID_OPERATION` and leaves store contents unchanged. | `dispatch_snapshot_to_sink` explicitly normalizes callback errors at `storage_kv_store_operations.cpp:103–105`; no snapshot callback error body was found. Operation-listener callback failures test a different API. |
| STO-T7c | MISSING | Direct `ship_replication_snapshot(nullptr, context)` returns `FT_ERR_INVALID_ARGUMENT` without calling a callback or changing the store. | `dispatch_snapshot_to_sink` has an explicit null-callback guard at `storage_kv_store_operations.cpp:93`; no direct test asserts it. |

**Provisional transaction contract:**

| ID | Candidate | Why provisional |
|---|---|---|
| STO-T-P1 | `kv_apply` with an operation listener whose callback fails after a multi-operation batch: exact committed state, callback stopping, and returned code. | A single `kv_set` callback failure is covered; behavior for a batched operation vector is not specified separately in README/source comments. |
| STO-T-P2 | Callback that reenters with a nested mutation or snapshot shipping during batch notification. | Self-unregister and read-after-commit are covered, but nested mutation ordering/deadlock/recursive notification contract is not stated. |
| STO-T-P3 | Initial-snapshot callback failure during `register_replication_sink`: whether the newly inserted sink remains registered, is rolled back, or can be retried after callback failure. | Source appends the sink and releases the replication lock before dispatch; on callback error it returns without removing the sink (`storage_kv_store_operations.cpp:231–244`). The cleanup/retry contract is undocumented. Direct `ship_replication_snapshot` callback error is separately countable as STO-T7b. |

## Persistence and failure-site audit

The audit separates native/file paths and their actual seams. Do not infer a file-write failure from a JSON writer, sync, rename, SQLite trigger, or CMA allocation test.

| ID | Failure target or behavior | Matching body / actual seam | Status |
|---|---|---|---|
| STO-O1a | JSON `kv_flush` writer/open-target error propagation | `test_kv_store_flush_propagates_json_writer_errno` deletes the target parent directory before `kv_flush` and asserts `FT_ERR_INVALID_OPERATION`. This tests temp/target creation failure, not a short write. | COVERED |
| STO-O1b | Memory-mapped durable file sync failure; previous snapshot remains intact | `test_storage_kv_store_mapped_flush_preserves_snapshot_on_sync_failure` calls `cmp_test_set_file_sync_failure(FT_ERR_IO)` around `kv_flush`; reader sees old value and wide expiration afterward. This is the documented compatibility-layer file-sync seam. | COVERED |
| STO-O1c | JSON atomic replacement failure; old snapshot remains intact | `test_storage_kv_store_json_flushes_preserve_snapshot_on_rename_failure` calls `cmp_set_force_cross_device_move(1)` and asserts error plus old data. | COVERED |
| STO-O1d | JSON-lines atomic replacement failure; old snapshot remains intact | Same FT_TEST uses the same forced-move seam on the JSON-lines backend and reloads the old value. | COVERED |
| STO-O1e | SQLite row insert failure rolls back the full snapshot | `test_storage_kv_store_sqlite_preserves_snapshot_when_insert_fails` creates a SQLite trigger that rejects key `reject`; `kv_flush` errors and reloaded DB retains original rows without the new one. This is a deterministic SQLite trigger seam, not a native I/O error. | COVERED |
| STO-O1f | JSON-writer/source format round trips, including escaped fields, legacy pretty format, wide TTL and encryption metadata | `test_storage_kv_store_formats.cpp`, `test_storage_kv_store_snapshots.cpp`, and SQLite/encryption tests | COVERED |
| STO-P1 | CMA allocation failure during snapshot staging in `kv_flush` leaves the previous on-disk snapshot intact and retry can persist the current in-memory values. | With nine in-memory entries, `export_snapshot_locked` must grow `ft_vector<kv_store_snapshot_entry>` beyond its inline capacity of eight. After store setup, set CMA limit to 1; `out_entries.reserve(count)` requests heap storage at `storage_kv_store_operations.cpp:1951–1964` and `vector.hpp:1324–1332`, before JSON serialization or `file_replace_stream`. The allocation fails deterministically; `kv_flush` maps export failure to `FT_ERR_INVALID_OPERATION` at `operations.cpp:1892–1900`, leaving the on-disk snapshot unchanged. Reset the limit, retry flush, and assert all nine values persist. Existing tests use allocation limits for other storage paths but none invokes `kv_flush` at this reserve site. | MISSING |
| STO-P2 | Negative/short native write during JSON or JSON-lines temporary-file serialization preserves the previous snapshot and returns the documented error. | `file_write_all_to_descriptor` calls `cmp_write`; no cross-platform test hook for `cmp_write` failure was found. `System_utils::su_set_write_syscall_hook` is a different API and does not intercept this path. | PROVISIONAL: needs a compatibility-layer write hook or a portable deterministic failure fixture. |
| STO-P3 | Failure of native file metadata/open during `set_backend` leaves previous location/backend/data active, then a later valid switch works. | Existing `test_storage_kv_store_backend_switch_preserves_location_on_parse_error` covers corrupt JSON parse failure and valid recovery, not `cmp_file_get_type`/open failure. No portable native failure seam was found for this stage. | PROVISIONAL |
| STO-P4 | Native close or parent-directory sync failure after successful file replacement preserves a clear old-or-new snapshot contract. | `file_replace_stream` handles close and durable directory sync, but only file sync is currently injected; parent-directory sync/close failure seam not found. | PROVISIONAL |

`cmp_set_force_cross_device_move` makes the atomic replacement/move failure path deterministic in the matching test; it is not evidence that arbitrary write failures are injected. `cmp_test_set_file_sync_failure` only targets sync. The SQLite trigger only targets SQLite insertion. CMA tests only prove memory-allocation failures at the exact operations in their bodies.

## Corrected grouped-lineage status

| Earlier ID | Revised status and lineage |
|---|---|
| STO-L5 | Split into STO-L5a fresh destroy (MISSING), STO-L5b repeated destroyed destroy (MISSING), and STO-L5c destroy/reinitialize (COVERED by `test_storage_kv_store_backend_switch_preserves_location_on_parse_error`). |
| STO-L6 | Split copy and move safety propagation into STO-L6a/b, both PROVISIONAL until policy is documented. |
| STO-L7 / STO-L8 | Expanded to standalone `kv_store_entry` cases STO-L7a–c and STO-L8a–k; STO-L8b counts move-replacement ownership only, with mutex transfer/reset policy isolated as provisional STO-E-P2. These remain distinct from store-level lifecycle. |
| STO-E-P3 | The old grouped mutex-setup uncertainty is replaced by two deterministic MISSING cases: STO-E-P3a (`new (nothrow)` object allocation through CMA) and STO-E-P3b (the exact thread-local native-allocation failure fixture consumed by `pt_recursive_mutex::initialize`). |
| STO-T1 | Split into STO-T1a (missing counter starts at zero), STO-T1b (existing counter increments to canonical decimal), and STO-T1c (trailing operations publish in the same batch); all three are COVERED by the cross-prefix failed-login counter integration body. |
| STO-T3 | Split the broad malformed-input parent into STO-T3a–f, separately covering count bound, pre-existing vector error, wrong operation type, uninitialized key, empty key, and uninitialized value. STO-T3d/f were replaced by four independent lifecycle-abort cases in [the argument checklist](storage_argument_followup.md). |
| STO-T7 | Split direct snapshot shipping into STO-T7a success/content, STO-T7b callback-error mapping, and STO-T7c null callback; all remain MISSING because registration-time initial snapshot coverage does not call the direct API or assert its payload/error behavior. |
| STO-T5 | Split suffix deletion into STO-T5a zero-count early success, STO-T5b null prefixes, STO-T5c empty suffix, STO-T5d enabled-store mutex acquisition failure, and STO-T5e exact-match deletion. No body match was found for this API. STO-T6 remains the separate listener-registration unsupported-type branch. |
| STO-O1 | Split exact JSON target/open, memory-mapped sync, JSON replace, JSON-lines replace, SQLite trigger, and round-trip evidence. All listed sites are covered; missing `kv_flush` staging allocation is STO-P1. |
| STO-O2 | COVERED; parse-error rollback and later valid backend switch are explicit in `test_storage_kv_store_backend_switch_preserves_location_on_parse_error`. |
| STO-O3 | Narrowed: corrupt-backend parse rollback/recovery is covered by STO-O2. Unreadable native open/type failure remains provisional (STO-P3). Initialization missing/corrupt-file retry cases are separate STO-I1/I2. |
| STO-O4 | Promoted to COVERED: explicit zero TTL expiry is in `test_kv_store_expired_entries_are_evicted` (`kv_compare_and_swap(..., 0)` then miss); omitted/negative TTL no-expiration is in `test_storage_kv_store_prunes_when_next_expiration_is_due`; one-second expiration at exact time boundary is in `test_storage_kv_store_conditional_delete_handles_expired_aliases` using `time_set_clock_now_hook`. |
| STO-O5 | Narrowed: single-set callback failure/commit and read/unregister callback behavior are COVERED by replication tests. Multi-operation callback failure/reentrancy remains provisional STO-T-P1/P2. |

## Count summary

- **Original baseline: 46 missing cases.** Store lifecycle 10 (STO-L5a/b, STO-L9–L16); entry lifecycle 14 (STO-L7a–c, STO-L8a–k); entry mutex setup failures 2 (STO-E-P3a/b); initialization failure/retry 2 (STO-I1/I2); direct transaction APIs 17 (STO-T2, STO-T3a–f, STO-T4, STO-T5a–e, STO-T6, STO-T7a–c); and CMA snapshot-staging failure 1 (STO-P1). STO-T5a–e expand the former single suffix-delete behavior to five cases; STO-T1a–c are covered and excluded. These are distinct method/state/failure-site cases with no duplicate behavior counted.
- **PROVISIONAL: 10 cases.** Store copy/move safety policy 2 (STO-L6a/b); entry copy/move safety policy 2 (STO-E-P1/P2); multi-operation/snapshot callback semantics 3 (STO-T-P1–P3); native write failure 1 (STO-P2); native backend metadata/open failure 1 (STO-P3); and close/directory-sync failure 1 (STO-P4).
- **STRENGTHEN: 2 existing bodies.** Store move failure should assert destination state; wrong-key initialization failure should assert same-object retry.
- Covered rows above are excluded from these totals.

The subtotal counts only the individually enumerated provisional rows above.

## Unresolved or excluded scope

1. `kv_store_operation` and `kv_store_snapshot_entry` are value records with `initialize`/`destroy`, but standalone lifecycle ownership expectations are unclear. Their transaction/snapshot use is already exercised. Do not count missing standalone lifecycle tests until the project sets that policy.
2. Storage method guard coverage for every public read/write API in uninitialized and destroyed state is not counted; a representative guard-versus-full method matrix policy is not established.
3. Copy/move thread-safety preservation is not specified. Source currently copies config/data without copying store mutexes; move calls source destroy and also does not transfer the store-level mutex. Keep STO-L6a/b and entry equivalents provisional until policy is chosen.
4. Store `destroy()` has an early return if `disable_thread_safety()` fails while `_background_wake` remains non-null, skipping data/string cleanup and state transition. The branch is source-visible, but no deterministic stop/join failure seam or required retry contract was established. Keep as a code-path concern, not a test count.
5. The transaction APIs `kv_apply_incrementing`, `kv_delete_unreplicated_keys_by_suffix`, and direct `ship_replication_snapshot` have no direct body matches in the Storage test tree; their semantics above are concrete from public README/source. Recheck all alternate prefixes before adding tests.
6. `kv_flush` JSON/JSON-lines use `file_replace_stream(..., FT_FALSE)` and compatibility `cmp_write`; they have no exposed explicit flush call. Do not count a “flush method failure” as a separate backend site.

## Cross-prefix files and evidence reviewed

- Low-level lifecycle: `test_storage_kv_store_entry.cpp`, `test_storage_kv_store_lifecycle.cpp`, `test_storage_kv_store_snapshots.cpp`, `test_storage_kv_store_contains.cpp`, `test_storage_kv_store_background_compaction.cpp`.
- Transaction/batch/replication: `test_storage_kv_store.cpp`, `test_storage_kv_store_batch.cpp`, `test_storage_kv_store_conditional_delete.cpp`, `test_storage_kv_store_insert_if_absent.cpp`, `test_storage_kv_store_replication.cpp`.
- Persistence/encryption/backends: `test_storage_kv_store_formats.cpp`, `test_storage_kv_store_sqlite.cpp`, `test_storage_kv_store_encryption.cpp`, `test_storage_kv_store_block_cipher_metadata.cpp`, `test_storage_kv_store_expiration_schedule.cpp`.
- Failure seams and paths: `Libft/Modules/Compatebility/compatebility_internal.hpp`, `Compatebility_file_ops.cpp`, `Compatebility_storage_memory_mapped.cpp`, `Libft/Modules/File/file_read_write.cpp`, `file_security.cpp`, `Libft/Modules/Storage/storage_kv_store_constructor.cpp`, `storage_kv_store_entry.cpp`, `storage_kv_store_operations.cpp`.
- The [mapped storage adapter review](compat_mapped_storage_io.md) owns the direct mapping, view flush, and unmap cases. The Storage tests here retain ownership of snapshot publication and preservation.
