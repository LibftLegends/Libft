# Storage entry state guards and value records

[Storage records and entry arguments draft registrations](storage_records_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#storage_entry_guard_followup-29) lists 29 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Source-only companion inventory. I checked Libft/AGENTS.md's authoritative lifecycle contract, kv_store_entry's public methods and actual guards, ft_string initialization/assignment state handling, the four direct entry FT_TEST bodies, and the public copy/move/destroy methods on kv_store_operation and kv_store_snapshot_entry. This file is separate from storage_entry_followup.md and does not edit it. Journal/backend I/O and store-level operations are excluded.

## Entry receiver states: methods with actual state guards

The table covers each public kv_store_entry method/overload that calls errno_abort_if_uninitialised_or_destroyed. Each U row is one test with a fresh receiver; each D row initializes then destroys the receiver before the call. Use ordinary valid non-null arguments where applicable so the receiver guard is the first relevant condition. Each row is a separate abort assertion/body. The current four entry bodies call these methods only on initialized entries.

| ID | Receiver | Method | One independently runnable test |
|---|---|---|---|
| STO-G-U01 | U | enable_thread_safety | test_kv_store_entry_enable_thread_safety_aborts_when_uninitialized |
| STO-G-D01 | D | enable_thread_safety | test_kv_store_entry_enable_thread_safety_aborts_when_destroyed |
| STO-G-U02 | U | set_value(const ft_string &) | test_kv_store_entry_set_string_aborts_when_uninitialized |
| STO-G-D02 | D | set_value(const ft_string &) | test_kv_store_entry_set_string_aborts_when_destroyed |
| STO-G-U03 | U | set_value(const char *) | test_kv_store_entry_set_c_string_aborts_when_uninitialized |
| STO-G-D03 | D | set_value(const char *) | test_kv_store_entry_set_c_string_aborts_when_destroyed |
| STO-G-U04 | U | copy_value | test_kv_store_entry_copy_value_aborts_when_uninitialized |
| STO-G-D04 | D | copy_value | test_kv_store_entry_copy_value_aborts_when_destroyed |
| STO-G-U05 | U | get_value_pointer | test_kv_store_entry_get_value_pointer_aborts_when_uninitialized |
| STO-G-D05 | D | get_value_pointer | test_kv_store_entry_get_value_pointer_aborts_when_destroyed |
| STO-G-U06 | U | configure_expiration | test_kv_store_entry_configure_expiration_aborts_when_uninitialized |
| STO-G-D06 | D | configure_expiration | test_kv_store_entry_configure_expiration_aborts_when_destroyed |
| STO-G-U07 | U | has_expiration | test_kv_store_entry_has_expiration_aborts_when_uninitialized |
| STO-G-D07 | D | has_expiration | test_kv_store_entry_has_expiration_aborts_when_destroyed |
| STO-G-U08 | U | get_expiration | test_kv_store_entry_get_expiration_aborts_when_uninitialized |
| STO-G-D08 | D | get_expiration | test_kv_store_entry_get_expiration_aborts_when_destroyed |
| STO-G-U09 | U | is_expired | test_kv_store_entry_is_expired_aborts_when_uninitialized |
| STO-G-D09 | D | is_expired | test_kv_store_entry_is_expired_aborts_when_destroyed |

These 18 expected aborts follow AGENTS' rule that an operation requiring state 2 uses the common lifecycle guard. They are distinct public methods and receiver states. Existing tests use all of these paths only after initialize. Use an abort assertion that actually observes su_abort; do not infer coverage from a neighboring operation or from method names.

The current source leaves `disable_thread_safety()` unguarded. Match the explicit public lifecycle guard on `kv_store::disable_thread_safety()`. The `is_thread_safe()` query reports mutex presence across states.

| ID | Status | Test case |
|---|---|---|
| STO-G-Q01 | MISSING | Call entry `disable_thread_safety()` on a fresh receiver and assert lifecycle abort. |
| STO-G-Q02 | MISSING | Call entry `disable_thread_safety()` on an explicitly destroyed receiver and assert lifecycle abort. |
| STO-G-Q03 | MISSING | Query `is_thread_safe()` on a fresh entry and assert false and unchanged uninitialized state. |
| STO-G-Q04 | MISSING | Enable thread safety, destroy the entry, and query `is_thread_safe()`. Assert false and unchanged destroyed state. |

initialize() permits U and D receivers and has a distinct already-initialized abort; ordinary fresh initialize and reinitialize-after-destroy are covered by/proposed in storage_entry_followup.md. Copy/move initialization source-state cases are likewise reconciled there. The AGENTS contract additionally permits either U or D destination for a live copy/move source; those destination-state paths have no direct entry test yet:

| ID | Status | Destination state / one test body | Expected result |
|---|---|---|---|
| STO-G-C01 | MISSING | test_kv_store_entry_copy_initialize_into_uninitialized_destination: initialized source to fresh destination | Success; destination gets source value and expiration; source unchanged. |
| STO-G-C02 | MISSING | test_kv_store_entry_copy_initialize_into_destroyed_destination: initialized source to destroyed destination | Success; destination becomes initialized with source value/expiration; source unchanged. |
| STO-G-M01 | MISSING | test_kv_store_entry_move_initialize_into_uninitialized_destination: initialized source to fresh destination | Success; destination receives source value/expiration; source becomes destroyed and reusable. |
| STO-G-M02 | MISSING | test_kv_store_entry_move_initialize_into_destroyed_destination: initialized source to destroyed destination | Success with the same transfer/source postconditions. |
| STO-G-X01 | MISSING | test_kv_store_entry_explicit_move_into_uninitialized_destination: initialized source, call destination.move(source) on fresh destination | Success; destination receives source value/expiration; source becomes destroyed and reusable. |
| STO-G-X02 | MISSING | test_kv_store_entry_explicit_move_into_destroyed_destination: initialized source, call destination.move(source) on destroyed destination | Success with the same transfer/source postconditions. |

The separate entry follow-up specifies initialized-destination replacement cases, source U aborts and source D propagation. These six cases complete the AGENTS destination U/D cases without changing the source-state expectations.

## ft_string argument and output states

| ID | Status | One test body and exact assertion | Source/body evidence |
|---|---|---|---|
| STO-G-S01 | MISSING | test_kv_store_entry_set_string_rejects_uninitialized_source: initialized entry with an existing value; pass a default-constructed, uninitialized ft_string to set_value(const ft_string &); assert lifecycle abort. | ft_string::initialize(const ft_string &) lifecycle-aborts on an uninitialized source. No entry test passes an uninitialized source string. This is distinct from the entry receiver U/D guard rows. |
| STO-G-S02 | MISSING | Call `set_value(const ft_string &)` with an explicitly destroyed string and an initialized entry. Require lifecycle abort before replacing the stored value. | The ordinary setter delegates to an initializer that allows destroyed-source propagation, so it can leave an initialized entry with a destroyed backing value. Validate the argument at the setter boundary. |
| STO-G-S03 | COVERED | copy_value into a default-constructed/uninitialized destination ft_string succeeds and fills it with the entry value. | test_kv_store_entry_defaults_without_expiration calls copy_value on a default-constructed destination, then checks the copied value is empty. The successful path auto-initializes destination via ft_string::operator= / initialize(const ft_string &); do not add another U-destination success case. |
| STO-G-S04 | MISSING | test_kv_store_entry_copy_value_reinitializes_destroyed_destination: destroy a destination ft_string, then copy_value into it; assert success and exact entry value in the now-initialized destination. | Assignment from an initialized source string calls initialize(other), which accepts a destroyed destination. No direct destroyed-output case exists. This complements, and does not duplicate, the already-covered uninitialized-destination path. |

The existing direct entry setter test covers the initialized ft_string source path and null const-char-pointer rejection. The first entry follow-up's value-preservation row covers replacing through each setter overload while expiration is configured.

## Value-record methods

README documents initialize, move initialization, and destroy for both kv_store_operation and kv_store_snapshot_entry. They are value records, not lifecycle classes with their own _initialised_state; these cases check ordinary field copy/transfer/cleanup. Existing batch and snapshot tests construct records and use vectors/builders, but do not directly call these record methods and assert their complete postconditions.

| ID | Status | One test body and exact assertion |
|---|---|---|
| STO-VR01 | MISSING | test_kv_store_operation_copy_initialize_copies_all_fields: initialize a source set operation through kv_store_init_set_operation, copy-initialize a fresh destination, then assert type, initialized key/value contents, _has_value, _has_ttl, and _ttl_seconds match; verify source fields unchanged. |
| STO-VR02 | MISSING | test_kv_store_operation_move_initialize_transfers_fields: prepare a source set operation, move-initialize a fresh destination, then assert destination fields match the former source, source key/value strings are no longer initialized, and source _has_value/_has_ttl are false with _ttl_seconds == -1. |
| STO-VR03 | MISSING | test_kv_store_operation_destroy_clears_fields: prepare a set operation, call destroy, then assert key/value strings are destroyed, type reset to SET, flags false, and TTL -1. |
| STO-VR04 | MISSING | test_kv_store_snapshot_entry_copy_initialize_copies_fields: manually initialize source key/value and set expiration metadata; copy-initialize a fresh destination; assert exact key/value/metadata and unchanged source. |
| STO-VR05 | MISSING | test_kv_store_snapshot_entry_move_initialize_transfers_fields: prepare source key/value and metadata, move-initialize a fresh destination; assert destination fields match former source, source strings are no longer initialized, and source expiration flag/timestamp reset to false/0. |
| STO-VR06 | MISSING | test_kv_store_snapshot_entry_destroy_clears_fields: prepare initialized key/value and nondefault expiration metadata, call destroy, then assert both strings are destroyed and expiration metadata is false/0. |

These six cases use ordinary successfully initialized records and the README-exposed methods. No test is proposed for self-move of the structs, partially initialized source fields, or custom field-state combinations: those value-record contracts are not stated in the README and would require a policy decision.

## Count

**Count.** 37 additional cases, including 31 lifecycle cases and six ordinary record cases. A fresh copy output is covered by an existing body. Use the [native lifecycle child fixture](errno_diagnostic_cases.md) for all abort assertions.


