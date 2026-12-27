# `game_inventory` lifecycle case census

**Completed**  All 61 planned cases, 23 fixture repairs and 112 supplemental registrations passed on Windows. [Batch evidence](game_spatial_inventory_regression_batch.md)

The original audit counted one separately registered behavior for each operation and state. The tables below include the follow-up implementations. Supplemental registrations cover 22 transitions, 27 allocation and recovery checks, 30 revision limits and 33 transaction retries.

## State contract used

- Default state is uninitialized. Methods guarded by `errno_abort_if_uninitialised_or_destroyed` abort in both uninitialized and destroyed states.
- Both noninitialized states return `FT_ERR_INVALID_ARGUMENT` from `restore_snapshot` and `FT_ERR_INVALID_STATE` from `restore_revision` in the current implementation.
- `disable_thread_safety` and `is_thread_safe` are callable independent of lifecycle state; with no mutex they report success and false. `get_error` / `get_error_str` abort only in uninitialized state and are valid in destroyed state.
- Transfer calls have two independent owners. Use a valid operation setup so argument validation does not mask the tested state; test source and destination lifecycle failures separately.
- `get_items()` overloads are visible only with `LIBFT_TEST_BUILD`.

## Public operation-state census

Every public operational method/overload is listed once. `U` is the uninitialized-state behavior; `D` is the destroyed-state behavior. A specific ID denotes one runnable case, and each ID has exactly one method/state outcome. `COVERED` means a reviewed body asserts the behavior; `IMPLEMENTED` identifies new registrations and `REPAIRED` identifies corrected fixtures. All expected outcomes follow directly from the method body. Transfer directions are deliberately separate.

| Method / overload | U: direct assertion status | D: direct assertion status |
|---|---|---|
| `get_items()` mutable | REPAIRED — `test_game_inventory_get_items_uninitialised_aborts` | GI-D01 IMPLEMENTED `test_game_inventory_guard_get_items_destroyed` — abort; residual beyond GAME-L05–08 |
| `get_items() const` | REPAIRED — `test_game_inventory_get_items_const_uninitialised_aborts` | GAME-L06 IMPLEMENTED `test_game_inventory_guard_get_items_const_destroyed` — abort |
| `get_capacity()` | REPAIRED — `test_game_inventory_get_capacity_uninitialised_aborts` | GAME-L05 IMPLEMENTED `test_game_inventory_guard_get_capacity_destroyed` — abort |
| `resize(capacity)` | REPAIRED — `test_game_inventory_resize_uninitialised_aborts` | GAME-L08 IMPLEMENTED `test_game_inventory_guard_resize_destroyed` — abort |
| `get_used()` | REPAIRED — `test_game_inventory_get_used_uninitialised_aborts` | GI-D02 IMPLEMENTED `test_game_inventory_guard_get_used_destroyed` — abort |
| `set_used_slots(used)` | REPAIRED — `test_game_inventory_set_used_slots_uninitialised_aborts` | GI-D03 IMPLEMENTED `test_game_inventory_guard_set_used_slots_destroyed` — abort |
| `is_full()` | REPAIRED — `test_game_inventory_is_full_uninitialised_aborts` | GI-D04 IMPLEMENTED `test_game_inventory_guard_is_full_destroyed` — abort |
| `get_weight_limit()` | REPAIRED — `test_game_inventory_get_weight_limit_uninitialised_aborts` | GI-D05 IMPLEMENTED `test_game_inventory_guard_get_weight_limit_destroyed` — abort |
| `set_weight_limit(limit)` | REPAIRED — `test_game_inventory_set_weight_limit_uninitialised_aborts` | GI-D06 IMPLEMENTED `test_game_inventory_guard_set_weight_limit_destroyed` — abort |
| `get_current_weight()` | REPAIRED — `test_game_inventory_get_current_weight_uninitialised_aborts` | GI-D07 IMPLEMENTED `test_game_inventory_guard_get_current_weight_destroyed` — abort |
| `set_current_weight(weight)` | REPAIRED — `test_game_inventory_set_current_weight_uninitialised_aborts` | GI-D08 IMPLEMENTED `test_game_inventory_guard_set_current_weight_destroyed` — abort |
| `get_snapshot(items_out, revision_out)` | GI-U01 IMPLEMENTED `test_game_inventory_guard_snapshot_vector_fresh` — valid output args reach guarded overload and abort | GI-D09 IMPLEMENTED `test_game_inventory_guard_snapshot_vector_destroyed` — abort |
| `get_snapshot(snapshot_out)` | GI-U02 IMPLEMENTED `test_game_inventory_guard_get_snapshot_fresh` — abort | GI-D10 IMPLEMENTED `test_game_inventory_guard_get_snapshot_destroyed` — abort |
| `copy_item_at_revision(slot, revision, item_out)` | GI-U03 IMPLEMENTED `test_game_inventory_guard_copy_item_at_revision_fresh` — valid output args reach guard and abort | GI-D11 IMPLEMENTED `test_game_inventory_guard_copy_item_at_revision_destroyed` — abort |
| `restore_snapshot(snapshot)` | GI-U04 IMPLEMENTED `test_game_inventory_guard_restore_snapshot_fresh` — `FT_ERR_INVALID_ARGUMENT` | GI-D12 IMPLEMENTED `test_game_inventory_guard_restore_snapshot_destroyed` — `FT_ERR_INVALID_ARGUMENT` |
| `add_item(item)` | REPAIRED — `test_game_inventory_add_item_uninitialised_aborts` | GAME-L07 IMPLEMENTED `test_game_inventory_guard_add_item_destroyed` — abort before mutation |
| `add_item_revisioned(item, revision, slot_out)` | GI-U05 IMPLEMENTED `test_game_inventory_guard_add_item_revisioned_fresh` — with non-null output, abort | GI-D13 IMPLEMENTED `test_game_inventory_guard_add_item_revisioned_destroyed` — with non-null output, abort |
| `clear_items()` | GI-U06 IMPLEMENTED `test_game_inventory_guard_clear_items_fresh` — abort | GI-D14 IMPLEMENTED `test_game_inventory_guard_clear_items_destroyed` — abort |
| `remove_item(slot)` | REPAIRED — `test_game_inventory_remove_item_uninitialised_aborts` | GI-D15 IMPLEMENTED `test_game_inventory_guard_remove_item_destroyed` — abort |
| `remove_item_instance(slot, revision, id)` | GI-U07 IMPLEMENTED `test_game_inventory_guard_remove_item_instance_fresh` — abort | GI-D16 IMPLEMENTED `test_game_inventory_guard_remove_item_instance_destroyed` — abort |
| `get_revision(revision_out)` | GI-U08 IMPLEMENTED `test_game_inventory_guard_get_revision_fresh` — non-null output; abort | GI-D17 IMPLEMENTED `test_game_inventory_guard_get_revision_destroyed` — non-null output; abort |
| `restore_revision(revision)` | GI-U09 IMPLEMENTED `test_game_inventory_guard_restore_revision_fresh` — `FT_ERR_INVALID_STATE` | GI-D18 IMPLEMENTED `test_game_inventory_guard_restore_revision_destroyed` — `FT_ERR_INVALID_STATE` |
| `transfer_to(destination, slot, quantity, source_rev, destination_rev)` legacy: source uninitialized | GI-U10 IMPLEMENTED `test_game_inventory_guard_transfer_legacy_source_fresh` — abort | GI-D19 IMPLEMENTED `test_game_inventory_guard_transfer_legacy_source_destroyed` — source destroyed abort |
| Same legacy overload: destination uninitialized | GI-U11 IMPLEMENTED `test_game_inventory_guard_transfer_legacy_destination_fresh` — abort | GI-D20 IMPLEMENTED `test_game_inventory_guard_transfer_legacy_destination_destroyed` — destination destroyed abort |
| `transfer_to(..., transaction_id, result_out)` overload: source uninitialized | GI-U12 IMPLEMENTED `test_game_inventory_guard_transfer_transaction_source_fresh` — abort with valid nonzero transaction ID/output | GI-D21 IMPLEMENTED `test_game_inventory_guard_transfer_transaction_source_destroyed` — source destroyed abort |
| Same transaction overload: destination uninitialized | GI-U13 IMPLEMENTED `test_game_inventory_guard_transfer_transaction_destination_fresh` — abort with valid nonzero transaction ID/output | GI-D22 IMPLEMENTED `test_game_inventory_guard_transfer_transaction_destination_destroyed` — destination destroyed abort |
| `transfer_to(..., scope_id, transaction_id, result_out)` overload: source uninitialized | GI-U14 IMPLEMENTED `test_game_inventory_guard_transfer_scoped_source_fresh` — abort with valid scope/ID/output | GI-D23 IMPLEMENTED `test_game_inventory_guard_transfer_scoped_source_destroyed` — source destroyed abort |
| Same scoped overload: destination uninitialized | GI-U15 IMPLEMENTED `test_game_inventory_guard_transfer_scoped_destination_fresh` — abort with valid scope/ID/output | GI-D24 IMPLEMENTED `test_game_inventory_guard_transfer_scoped_destination_destroyed` — destination destroyed abort |
| `remove_item_quantity(item_id, quantity, revision, scope, id, result_out)` | GI-U16 IMPLEMENTED `test_game_inventory_guard_remove_item_quantity_fresh` — abort with valid args | GI-D25 IMPLEMENTED `test_game_inventory_guard_remove_item_quantity_destroyed` — abort with valid args |
| `count_item(item_id)` | REPAIRED — `test_game_inventory_count_item_uninitialised_aborts` | GI-D26 IMPLEMENTED `test_game_inventory_guard_count_item_destroyed` — abort |
| `has_item(item_id)` | REPAIRED — `test_game_inventory_has_item_uninitialised_aborts` | GI-D27 IMPLEMENTED `test_game_inventory_guard_has_item_destroyed` — abort |
| `count_rarity(rarity)` | REPAIRED — `test_game_inventory_count_rarity_uninitialised_aborts` | GI-D28 IMPLEMENTED `test_game_inventory_guard_count_rarity_destroyed` — abort |
| `has_rarity(rarity)` | REPAIRED — `test_game_inventory_has_rarity_uninitialised_aborts` | GI-D29 IMPLEMENTED `test_game_inventory_guard_has_rarity_destroyed` — abort |
| `get_error()` | REPAIRED — `test_game_inventory_get_error_uninitialised_aborts` | GI-D30 IMPLEMENTED `test_game_inventory_guard_get_error_destroyed` — valid destroyed-state diagnostic query |
| `get_error_str()` | REPAIRED — `test_game_inventory_get_error_str_uninitialised_aborts` | GI-D31 IMPLEMENTED `test_game_inventory_guard_get_error_str_destroyed` — valid destroyed-state diagnostic query |
| `enable_thread_safety()` | GI-U17 IMPLEMENTED `test_game_inventory_guard_enable_thread_safety_fresh` — abort | GI-D32 IMPLEMENTED `test_game_inventory_guard_enable_thread_safety_destroyed` — abort |
| `disable_thread_safety()` | GI-U18 IMPLEMENTED `test_game_inventory_guard_disable_thread_safety_fresh` — idempotent success with no mutex | GI-D33 IMPLEMENTED `test_game_inventory_guard_disable_thread_safety_destroyed` — idempotent success after destroy has removed mutex |
| `is_thread_safe()` | GI-U19 IMPLEMENTED `test_game_inventory_guard_is_thread_safe_fresh` — false with no mutex | GI-D34 IMPLEMENTED `test_game_inventory_guard_is_thread_safe_destroyed` — false after destroy |
| `lock(lock_acquired)` | GI-U20 IMPLEMENTED `test_game_inventory_guard_lock_fresh` — abort | GI-D35 IMPLEMENTED `test_game_inventory_guard_lock_destroyed` — abort |
| `unlock(lock_acquired)` | GI-U21 IMPLEMENTED `test_game_inventory_guard_unlock_fresh` — abort | GI-D36 IMPLEMENTED `test_game_inventory_guard_unlock_destroyed` — abort |

### Count for the operational census

All 61 planned registrations passed. The [21 fresh cases](../../Test/Test/test_game_inventory_fresh_operations.cpp) complement 19 repaired fixtures. The [40 destroyed cases](../../Test/Test/test_game_inventory_destroyed_operations.cpp) include 36 residual cases and four historical IDs. Four more fixture repairs cover lifecycle transitions. [Fixture details](game_inventory_fixture_review.md).

## Lifecycle and source/destination transitions

These public methods are not duplicates of the operational-state census. Cases below compare direct test bodies and the authoritative lifecycle contract. State pairs that differ must be separate FT_TEST behaviors.

| Method / state pair | Status | Evidence or precise remaining assertion |
|---|---|---|
| `initialize()` on default object succeeds and initializes default fields | COVERED | `test_game_inventory_initialize_default_values` asserts success and field values. |
| `initialize(capacity, weight_limit)` on default object succeeds with configured values | COVERED | `test_game_inventory_initialize_with_values`. |
| `initialize()` on initialized object aborts | REPAIRED | `test_game_inventory_initialize_twice_aborts`. |
| `initialize(capacity, weight_limit)` on initialized object aborts | IMPLEMENTED | `test_game_inventory_transition_configure_active_into_active` |
| `initialize(const game_inventory&)`: uninitialized source, uninitialized destination aborts | REPAIRED | `test_game_inventory_copy_initialize_uninitialised_aborts`. |
| `initialize(const game_inventory&)`: uninitialized source, initialized destination aborts before replacing destination | IMPLEMENTED | `test_game_inventory_transition_copy_fresh_into_active` |
| `initialize(const game_inventory&)`: initialized source to uninitialized destination succeeds | IMPLEMENTED | `test_game_inventory_transition_copy_active_into_fresh` |
| `initialize(const game_inventory&)`: initialized source replaces initialized destination | IMPLEMENTED | `test_game_inventory_transition_copy_active_into_active` |
| `initialize(const game_inventory&)`: initialized source initializes destroyed destination | COVERED | Same copy allocation/retry test directly retries after asserting destination state is `FT_CLASS_STATE_DESTROYED`. |
| `initialize(const game_inventory&)`: destroyed source propagates destroyed state to uninitialized destination | IMPLEMENTED | `test_game_inventory_transition_copy_destroyed_into_fresh` |
| `initialize(const game_inventory&)`: destroyed source propagates to destroyed destination | IMPLEMENTED | `test_game_inventory_transition_copy_destroyed_into_destroyed` |
| `initialize(const game_inventory&)`: destroyed source replaces initialized destination and leaves destination destroyed | IMPLEMENTED | `test_game_inventory_transition_copy_destroyed_into_active` |
| `initialize(const game_inventory&)`: self-copy succeeds as no-op | IMPLEMENTED | `test_game_inventory_transition_copy_self_into_active` |
| `initialize(game_inventory&&)`: uninitialized source, uninitialized destination aborts | REPAIRED | `test_game_inventory_move_initialize_uninitialised_aborts`. |
| `initialize(game_inventory&&)`: uninitialized source, initialized destination aborts without transfer | IMPLEMENTED | `test_game_inventory_transition_rvalue_fresh_into_active` |
| `initialize(game_inventory&&)`: initialized source to uninitialized destination succeeds | IMPLEMENTED | `test_game_inventory_transition_rvalue_active_into_fresh` |
| `initialize(game_inventory&&)`: initialized source replaces initialized destination | IMPLEMENTED | `test_game_inventory_transition_rvalue_active_into_active` |
| `initialize(game_inventory&&)`: initialized source into destroyed destination | IMPLEMENTED | `test_game_inventory_transition_rvalue_active_into_destroyed` |
| `initialize(game_inventory&&)`: destroyed source propagates destroyed state to uninitialized destination | IMPLEMENTED | `test_game_inventory_transition_rvalue_destroyed_into_fresh` |
| `initialize(game_inventory&&)`: destroyed source propagates to destroyed destination | IMPLEMENTED | `test_game_inventory_transition_rvalue_destroyed_into_destroyed` |
| `initialize(game_inventory&&)`: destroyed source replaces initialized destination, leaving destination destroyed | IMPLEMENTED | `test_game_inventory_transition_rvalue_destroyed_into_active` |
| `initialize(game_inventory&&)`: self-rvalue initialize succeeds as no-op | IMPLEMENTED | `test_game_inventory_transition_rvalue_self_into_active` |
| `move(source)`: uninitialized source, uninitialized destination aborts | REPAIRED | `test_game_inventory_move_uninitialised_aborts`. |
| `move(source)`: uninitialized source, initialized destination aborts before destination teardown | IMPLEMENTED | `test_game_inventory_transition_move_fresh_into_active` |
| `move(source)`: initialized source to initialized destination succeeds; source can be reused | COVERED | `test_game_inventory_move_transfers_slots_without_allocating` moves into an initialized destination, checks data, and reinitializes source. |
| `move(source)`: initialized source to uninitialized destination succeeds | IMPLEMENTED | `test_game_inventory_transition_move_active_into_fresh` |
| `move(source)`: initialized source to destroyed destination succeeds | COVERED | `test_game_inventory_move_leaves_source_on_map_lock_failure` explicitly observes destroyed destination after injected failure, then successful retry. |
| `move(source)`: destroyed source to uninitialized destination | IMPLEMENTED | `test_game_inventory_transition_move_destroyed_into_fresh` |
| `move(source)`: destroyed source to destroyed destination | IMPLEMENTED | `test_game_inventory_transition_move_destroyed_into_destroyed` |
| `move(source)`: destroyed source replaces initialized destination and leaves it destroyed | IMPLEMENTED | `test_game_inventory_transition_move_destroyed_into_active` |
| `move(source)`: self-move is success/no-op | IMPLEMENTED | `test_game_inventory_transition_move_self_into_active` |
| `destroy()` on uninitialized object returns success | COVERED | `test_game_inventory_destroy_uninitialised_returns_invalid_state` asserts `FT_ERR_SUCCESS` despite the legacy name. |
| `destroy()` on initialized object returns success | COVERED | Lifecycle and transaction bodies assert successful cleanup. |
| `destroy()` after prior destroy returns success | COVERED | `test_game_inventory_destroy_twice_is_safe`. |
| Destructor on uninitialized/destroyed object completes silently | COVERED | `test_game_inventory_destroy_uninitialised_returns_invalid_state` also uses the no-abort destructor helper; lifecycle tests destroy initialized objects and scope cleanup follows. |

The [22 transition tests](../../Test/Test/test_game_inventory_transition_outcomes.cpp) include a first-attempt copy from an initialized source to a fresh destination.

## Failure-injection and failure-site evidence

The [27 failure tests](../../Test/Test/test_game_inventory_failure_recovery.cpp) cover the seven previously provisional groups and five revisioned insertion failures. Each insertion failure preserves the original inventory, revision and output slot before retry.

| Failure behavior | Status | Body-level evidence / limitation |
|---|---|---|
| Copy initialize slot/map allocation failure leaves destination destroyed, preserves source, and retry succeeds | COVERED | `test_game_inventory_copy_reports_slot_allocation_failure_and_can_retry`; uses `cma_set_alloc_limit`, asserts `FT_ERR_NO_MEMORY`, source storage identity/contents, destination destroyed state, then successful retry. |
| Move map-lock failure preserves source and leaves destination destroyed; retry succeeds | COVERED | `test_game_inventory_move_leaves_source_on_map_lock_failure`; explicit mutex-lock error injection, source slot pointer/data checks, then successful retry. |
| Move with allocation prohibited transfers existing slots without allocation | COVERED | `test_game_inventory_move_transfers_slots_without_allocating`; `cma_set_alloc_limit(1U)` and successful ownership transfer assertions. |
| `remove_item_instance` map-lock failure preserves inventory totals and permits retry | COVERED | `test_game_inventory_slot_erasure_preserves_totals_on_lock_failure`; lock override and allocation-limit retry. |
| `remove_item_quantity` removal-plan allocation failure is atomic and request result is cached | COVERED | `test_game_inventory_quantity_remove_plan_failure_is_atomic_and_cached`; allocation limit, `FT_ERR_NO_MEMORY`, unchanged quantity/revision, cached replay, new ID retry. |
| Quantity removal of insufficient inventory does not debit items | COVERED | `test_game_inventory_quantity_remove_failure_does_not_partially_debit`; semantic `FT_ERR_NOT_FOUND`, not injected failure. |
| Initialization map allocation failure on each site and clean retry | IMPLEMENTED | Default and configured map allocation, destroyed state and successful retry. |
| `enable_thread_safety()` mutex allocation/initialization failure and retry | IMPLEMENTED | Wrapper allocation and native mutex initialization with retry. |
| Snapshot allocation failure at vector reserve/item capture preserves caller output | IMPLEMENTED | Snapshot vector growth preserves the prior snapshot. A separate lock failure preserves the revision and items. |
| `copy_item_at_revision` allocation/handle initialization failure preserves output state | IMPLEMENTED | Handle storage and handle mutex failures leave the output null. |
| `restore_snapshot` staged item/map allocation failure preserves live snapshot | IMPLEMENTED | Staging map, replacement item, control block and backup map failures preserve the previous inventory. |
| Transfer staging/cache allocation failure preserves both inventories and retries | IMPLEMENTED | Both staging maps, both cloned items and their control blocks, split item and control block, and cache insertion. |
| Quantity request-cache allocation failure leaves output/state correct | IMPLEMENTED | Request insertion failure preserves the result, quantity and revision. The same request succeeds on retry. |

## Reconciliation with existing IDs and residual MC01

- `GAME-L05a`, `GAME-L06a`, `GAME-L07a`, and `GAME-L08a` replace the four corresponding historical entries one-for-one. The operation-state table uses the historical IDs for lineage. The [fixture review](game_inventory_fixture_review.md#four-missing-registrations) gives the individual setup and expected outcomes. Mutable `get_items` stays separate as GI-D01.
- GAME-MC01 accounts for 36 new destroyed-state cases, GI-D01 through GI-D36. The grouped entry adds no further case.
- The 22 transition cases and 27 failure cases are supplemental and excluded from the 61 planned inventory registrations.

## Revision limits and replay

The [revision limit tests](../../Test/Test/test_game_inventory_revision_limits.cpp) cover the final increment, no-op setters, lock failures, exhausted revisions, non-mutating reads, cleanup and busy teardown. At the maximum revision, mutations report FT_ERR_OUT_OF_RANGE. Destruction releases owned storage and reports the exhausted revision without wrapping it.

The [33 replay tests](../../Test/Test/test_game_inventory_request_replay.cpp) vary one request parameter at a time after a success or a cached failure. They also cover full-width keys and the difference between restoring a snapshot, which retains the request history, and restoring a persisted revision, which resets it.

## Original source inventory

Public declaration source: `Libft/Modules/Game/game_inventory.hpp`; behavior source: `Libft/Modules/Game/game_inventory.cpp`. Test bodies inspected: `test_game_inventory_core.cpp`, `test_game_inventory_lifecycle.cpp`, `test_game_inventory_lifecycle_additional.cpp`, `test_game_inventory_lifecycle_uninitialised.cpp`, `test_game_inventory_lifecycle_uninitialised_remaining.cpp`, `test_game_inventory_transaction.cpp`, and `test_game_uninitialized_destroy_behavior.cpp` (inventory body).
