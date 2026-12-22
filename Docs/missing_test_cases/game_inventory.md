# `game_inventory` lifecycle case census

Read-only case census for the public `game_inventory` surface in `Libft/Modules/Game/game_inventory.hpp/.cpp` and direct test bodies in the `test_game_inventory*.cpp` files plus `test_game_uninitialized_destroy_behavior.cpp`. No source, test, or build files were edited or run. The review unit is one independently runnable FT_TEST behavior for one public method/overload and one relevant lifecycle state or transition. Separate methods and overloads get separate cases; multiple assertions in a case may verify one outcome.

## State contract used

- Default state is uninitialized. Methods guarded by `errno_abort_if_uninitialised_or_destroyed` abort in both uninitialized and destroyed states.
- Both noninitialized states return `FT_ERR_INVALID_ARGUMENT` from `restore_snapshot` and `FT_ERR_INVALID_STATE` from `restore_revision` in the current implementation.
- `disable_thread_safety` and `is_thread_safe` are callable independent of lifecycle state; with no mutex they report success and false. `get_error` / `get_error_str` abort only in uninitialized state and are valid in destroyed state.
- Transfer calls have two independent owners. Use a valid operation setup so argument validation does not mask the tested state; test source and destination lifecycle failures separately.
- `get_items()` overloads are visible only with `LIBFT_TEST_BUILD`.

## Public operation-state census

Every public operational method/overload is listed once. `U` is the uninitialized-state behavior; `D` is the destroyed-state behavior. A specific ID denotes one runnable case, and each ID has exactly one method/state outcome. `COVERED` means a reviewed body asserts the behavior; `MISSING` means no equivalent direct assertion was found. All expected outcomes follow directly from the method body. Transfer directions are deliberately separate.

| Method / overload | U: direct assertion status | D: direct assertion status |
|---|---|---|
| `get_items()` mutable | FIXTURE REPAIR — `test_game_inventory_get_items_uninitialised_aborts` | GI-D01 MISSING — abort; residual beyond GAME-L05–08 |
| `get_items() const` | FIXTURE REPAIR — `test_game_inventory_get_items_const_uninitialised_aborts` | GAME-L06 MISSING — abort |
| `get_capacity()` | FIXTURE REPAIR — `test_game_inventory_get_capacity_uninitialised_aborts` | GAME-L05 MISSING — abort |
| `resize(capacity)` | FIXTURE REPAIR — `test_game_inventory_resize_uninitialised_aborts` | GAME-L08 MISSING — abort |
| `get_used()` | FIXTURE REPAIR — `test_game_inventory_get_used_uninitialised_aborts` | GI-D02 MISSING — abort |
| `set_used_slots(used)` | FIXTURE REPAIR — `test_game_inventory_set_used_slots_uninitialised_aborts` | GI-D03 MISSING — abort |
| `is_full()` | FIXTURE REPAIR — `test_game_inventory_is_full_uninitialised_aborts` | GI-D04 MISSING — abort |
| `get_weight_limit()` | FIXTURE REPAIR — `test_game_inventory_get_weight_limit_uninitialised_aborts` | GI-D05 MISSING — abort |
| `set_weight_limit(limit)` | FIXTURE REPAIR — `test_game_inventory_set_weight_limit_uninitialised_aborts` | GI-D06 MISSING — abort |
| `get_current_weight()` | FIXTURE REPAIR — `test_game_inventory_get_current_weight_uninitialised_aborts` | GI-D07 MISSING — abort |
| `set_current_weight(weight)` | FIXTURE REPAIR — `test_game_inventory_set_current_weight_uninitialised_aborts` | GI-D08 MISSING — abort |
| `get_snapshot(items_out, revision_out)` | GI-U01 MISSING — valid output args reach guarded overload and abort | GI-D09 MISSING — abort |
| `get_snapshot(snapshot_out)` | GI-U02 MISSING — abort | GI-D10 MISSING — abort |
| `copy_item_at_revision(slot, revision, item_out)` | GI-U03 MISSING — valid output args reach guard and abort | GI-D11 MISSING — abort |
| `restore_snapshot(snapshot)` | GI-U04 MISSING — `FT_ERR_INVALID_ARGUMENT` | GI-D12 MISSING — `FT_ERR_INVALID_ARGUMENT` |
| `add_item(item)` | FIXTURE REPAIR — `test_game_inventory_add_item_uninitialised_aborts` | GAME-L07 MISSING — abort before mutation |
| `add_item_revisioned(item, revision, slot_out)` | GI-U05 MISSING — with non-null output, abort | GI-D13 MISSING — with non-null output, abort |
| `clear_items()` | GI-U06 MISSING — abort | GI-D14 MISSING — abort |
| `remove_item(slot)` | FIXTURE REPAIR — `test_game_inventory_remove_item_uninitialised_aborts` | GI-D15 MISSING — abort |
| `remove_item_instance(slot, revision, id)` | GI-U07 MISSING — abort | GI-D16 MISSING — abort |
| `get_revision(revision_out)` | GI-U08 MISSING — non-null output; abort | GI-D17 MISSING — non-null output; abort |
| `restore_revision(revision)` | GI-U09 MISSING — `FT_ERR_INVALID_STATE` | GI-D18 MISSING — `FT_ERR_INVALID_STATE` |
| `transfer_to(destination, slot, quantity, source_rev, destination_rev)` legacy: source uninitialized | GI-U10 MISSING — abort | GI-D19 MISSING — source destroyed abort |
| Same legacy overload: destination uninitialized | GI-U11 MISSING — abort | GI-D20 MISSING — destination destroyed abort |
| `transfer_to(..., transaction_id, result_out)` overload: source uninitialized | GI-U12 MISSING — abort with valid nonzero transaction ID/output | GI-D21 MISSING — source destroyed abort |
| Same transaction overload: destination uninitialized | GI-U13 MISSING — abort with valid nonzero transaction ID/output | GI-D22 MISSING — destination destroyed abort |
| `transfer_to(..., scope_id, transaction_id, result_out)` overload: source uninitialized | GI-U14 MISSING — abort with valid scope/ID/output | GI-D23 MISSING — source destroyed abort |
| Same scoped overload: destination uninitialized | GI-U15 MISSING — abort with valid scope/ID/output | GI-D24 MISSING — destination destroyed abort |
| `remove_item_quantity(item_id, quantity, revision, scope, id, result_out)` | GI-U16 MISSING — abort with valid args | GI-D25 MISSING — abort with valid args |
| `count_item(item_id)` | FIXTURE REPAIR — `test_game_inventory_count_item_uninitialised_aborts` | GI-D26 MISSING — abort |
| `has_item(item_id)` | FIXTURE REPAIR — `test_game_inventory_has_item_uninitialised_aborts` | GI-D27 MISSING — abort |
| `count_rarity(rarity)` | FIXTURE REPAIR — `test_game_inventory_count_rarity_uninitialised_aborts` | GI-D28 MISSING — abort |
| `has_rarity(rarity)` | FIXTURE REPAIR — `test_game_inventory_has_rarity_uninitialised_aborts` | GI-D29 MISSING — abort |
| `get_error()` | FIXTURE REPAIR — `test_game_inventory_get_error_uninitialised_aborts` | GI-D30 MISSING — valid destroyed-state diagnostic query |
| `get_error_str()` | FIXTURE REPAIR — `test_game_inventory_get_error_str_uninitialised_aborts` | GI-D31 MISSING — valid destroyed-state diagnostic query |
| `enable_thread_safety()` | GI-U17 MISSING — abort | GI-D32 MISSING — abort |
| `disable_thread_safety()` | GI-U18 MISSING — idempotent success with no mutex | GI-D33 MISSING — idempotent success after destroy has removed mutex |
| `is_thread_safe()` | GI-U19 MISSING — false with no mutex | GI-D34 MISSING — false after destroy |
| `lock(lock_acquired)` | GI-U20 MISSING — abort | GI-D35 MISSING — abort |
| `unlock(lock_acquired)` | GI-U21 MISSING — abort | GI-D36 MISSING — abort |

### Count for the operational census

- Uninitialized: **21 MISSING, 19 existing fixture repairs**.
- Destroyed: **36 residual MISSING + 4 pre-existing MISSING cases** (`GAME-L05`–`GAME-L08`) = **40 MISSING**.
- Combined method/state rows: **61 MISSING, 19 existing fixture repairs**. This count excludes lifecycle transition/move rows below and any normal initialized functional behavior.
- The source establishes the listed return or abort behavior. Several abort cases require process isolation before they can be run on native Windows. See the [fixture review](game_inventory_fixture_review.md). For `restore_snapshot`/`restore_revision`, use valid non-lifecycle arguments so the observed return is attributable to state.

## Lifecycle and source/destination transitions

These public methods are not duplicates of the operational-state census. Cases below compare direct test bodies and the authoritative lifecycle contract. State pairs that differ must be separate FT_TEST behaviors.

| Method / state pair | Status | Evidence or precise remaining assertion |
|---|---|---|
| `initialize()` on default object succeeds and initializes default fields | COVERED | `test_game_inventory_initialize_default_values` asserts success and field values. |
| `initialize(capacity, weight_limit)` on default object succeeds with configured values | COVERED | `test_game_inventory_initialize_with_values`. |
| `initialize()` on initialized object aborts | FIXTURE REPAIR | `test_game_inventory_initialize_twice_aborts`. |
| `initialize(capacity, weight_limit)` on initialized object aborts | MISSING | The configured overload delegates to `initialize()`, but no test invokes this overload a second time. |
| `initialize(const game_inventory&)`: uninitialized source, uninitialized destination aborts | FIXTURE REPAIR | `test_game_inventory_copy_initialize_uninitialised_aborts`. |
| `initialize(const game_inventory&)`: uninitialized source, initialized destination aborts before replacing destination | MISSING | Existing helper exercises only a default destination. |
| `initialize(const game_inventory&)`: initialized source to uninitialized destination succeeds | MISSING | The focused copy test injects failure on its first call and retries only after destination is destroyed; no clean initial-destination success assertion found. |
| `initialize(const game_inventory&)`: initialized source replaces initialized destination | MISSING | No direct replacement test found. |
| `initialize(const game_inventory&)`: initialized source initializes destroyed destination | COVERED | Same copy allocation/retry test directly retries after asserting destination state is `FT_CLASS_STATE_DESTROYED`. |
| `initialize(const game_inventory&)`: destroyed source propagates destroyed state to uninitialized destination | MISSING | Source state handling allows destroyed source; no direct test. |
| `initialize(const game_inventory&)`: destroyed source propagates to destroyed destination | MISSING | No direct test. |
| `initialize(const game_inventory&)`: destroyed source replaces initialized destination and leaves destination destroyed | MISSING | No direct test. |
| `initialize(const game_inventory&)`: self-copy succeeds as no-op | MISSING | No direct self-copy call/assertion found. |
| `initialize(game_inventory&&)`: uninitialized source, uninitialized destination aborts | FIXTURE REPAIR | `test_game_inventory_move_initialize_uninitialised_aborts`. |
| `initialize(game_inventory&&)`: uninitialized source, initialized destination aborts without transfer | MISSING | No live-destination source-misuse test. |
| `initialize(game_inventory&&)`: initialized source to uninitialized destination succeeds | MISSING | No successful call through this overload; successful transfer tests call `move()` directly. |
| `initialize(game_inventory&&)`: initialized source replaces initialized destination | MISSING | Successful direct `move()` exists, but overload behavior must be invoked itself. |
| `initialize(game_inventory&&)`: initialized source into destroyed destination | MISSING | No successful direct call through this overload. |
| `initialize(game_inventory&&)`: destroyed source propagates destroyed state to uninitialized destination | MISSING | No direct test. |
| `initialize(game_inventory&&)`: destroyed source propagates to destroyed destination | MISSING | No direct test. |
| `initialize(game_inventory&&)`: destroyed source replaces initialized destination, leaving destination destroyed | MISSING | No direct test. |
| `initialize(game_inventory&&)`: self-rvalue initialize succeeds as no-op | MISSING | No self-initialize call/assertion found. |
| `move(source)`: uninitialized source, uninitialized destination aborts | FIXTURE REPAIR | `test_game_inventory_move_uninitialised_aborts`. |
| `move(source)`: uninitialized source, initialized destination aborts before destination teardown | MISSING | Existing test exercises only default destination. |
| `move(source)`: initialized source to initialized destination succeeds; source can be reused | COVERED | `test_game_inventory_move_transfers_slots_without_allocating` moves into an initialized destination, checks data, and reinitializes source. |
| `move(source)`: initialized source to uninitialized destination succeeds | MISSING | Lock-failure test attempts this state but forces failure; its later successful retry is into destroyed destination. |
| `move(source)`: initialized source to destroyed destination succeeds | COVERED | `test_game_inventory_move_leaves_source_on_map_lock_failure` explicitly observes destroyed destination after injected failure, then successful retry. |
| `move(source)`: destroyed source to uninitialized destination | MISSING | Contract permits destroyed-source propagation; no direct case. |
| `move(source)`: destroyed source to destroyed destination | MISSING | No direct case. |
| `move(source)`: destroyed source replaces initialized destination and leaves it destroyed | MISSING | No direct case. |
| `move(source)`: self-move is success/no-op | MISSING | No direct self-move case found. |
| `destroy()` on uninitialized object returns success | COVERED | `test_game_inventory_destroy_uninitialised_returns_invalid_state` asserts `FT_ERR_SUCCESS` despite the legacy name. |
| `destroy()` on initialized object returns success | COVERED | Lifecycle and transaction bodies assert successful cleanup. |
| `destroy()` after prior destroy returns success | COVERED | `test_game_inventory_destroy_twice_is_safe`. |
| Destructor on uninitialized/destroyed object completes silently | COVERED | `test_game_inventory_destroy_uninitialised_returns_invalid_state` also uses the no-abort destructor helper; lifecycle tests destroy initialized objects and scope cleanup follows. |

The copy-initialize clean-success row is MISSING: the allocation-failure test's direct body begins with injected allocation failure, then retries after the destination is destroyed. It establishes recovery/reuse and the destroyed-destination row, not a clean first-attempt copy from an uninitialized destination.

## Failure-injection and failure-site evidence

| Failure behavior | Status | Body-level evidence / limitation |
|---|---|---|
| Copy initialize slot/map allocation failure leaves destination destroyed, preserves source, and retry succeeds | COVERED | `test_game_inventory_copy_reports_slot_allocation_failure_and_can_retry`; uses `cma_set_alloc_limit`, asserts `FT_ERR_NO_MEMORY`, source storage identity/contents, destination destroyed state, then successful retry. |
| Move map-lock failure preserves source and leaves destination destroyed; retry succeeds | COVERED | `test_game_inventory_move_leaves_source_on_map_lock_failure`; explicit mutex-lock error injection, source slot pointer/data checks, then successful retry. |
| Move with allocation prohibited transfers existing slots without allocation | COVERED | `test_game_inventory_move_transfers_slots_without_allocating`; `cma_set_alloc_limit(1U)` and successful ownership transfer assertions. |
| `remove_item_instance` map-lock failure preserves inventory totals and permits retry | COVERED | `test_game_inventory_slot_erasure_preserves_totals_on_lock_failure`; lock override and allocation-limit retry. |
| `remove_item_quantity` removal-plan allocation failure is atomic and request result is cached | COVERED | `test_game_inventory_quantity_remove_plan_failure_is_atomic_and_cached`; allocation limit, `FT_ERR_NO_MEMORY`, unchanged quantity/revision, cached replay, new ID retry. |
| Quantity removal of insufficient inventory does not debit items | COVERED | `test_game_inventory_quantity_remove_failure_does_not_partially_debit`; semantic `FT_ERR_NOT_FOUND`, not injected failure. |
| Initialization map allocation failure on each site and clean retry | PROVISIONAL | Source has fallible `_items.destroy()/initialize()` paths, but no direct allocation-failure injection for ordinary `initialize()` was found in the focused inventory test bodies. |
| `enable_thread_safety()` mutex allocation/initialization failure and retry | PROVISIONAL | Source allocates a mutex with `new (nothrow)` then initializes it; inspected focused tests cover enable/disable success and lock operation failures, not mutex allocation failure. |
| Snapshot allocation failure at vector reserve/item capture preserves caller output | PROVISIONAL | `get_snapshot` stages then commits output and has `bad_alloc` sites; focused snapshot tests cover coherent values and modifier-lock failure, not inventory snapshot allocation injection. |
| `copy_item_at_revision` allocation/handle initialization failure preserves output state | PROVISIONAL | Source allocates a returned handle and cleans it up on failure; no focused failure-injection body found. |
| `restore_snapshot` staged item/map allocation failure preserves live snapshot | PROVISIONAL | Source stages new inventory and retains rollback backup; snapshot tests verify invalid/corrupt transactional behavior, but no direct allocation-failure injection at this API was found. |
| Transfer staging/cache allocation failure preserves both inventories and retries | PROVISIONAL | Transfer tests cover semantic rollback, stale revisions, replayed failures, and cache capacity; no deterministic allocation failure for the transfer staging maps/cache was found in the inspected bodies. |
| Quantity request-cache allocation failure leaves output/state correct | PROVISIONAL | Source catches `std::bad_alloc` during cache insertion, while focused allocation injection targets the removal plan after cache insertion. No cache-emplace allocation failure assertion found. |

## Reconciliation with existing IDs and residual MC01

- `GAME-L05a`, `GAME-L06a`, `GAME-L07a`, and `GAME-L08a` replace the four corresponding historical entries one-for-one. The operation-state table uses the historical IDs for lineage. The [fixture review](game_inventory_fixture_review.md#four-missing-registrations) gives the individual setup and expected outcomes. Mutable `get_items` stays separate as GI-D01.
- `GAME-MC01` should resolve to **36 new destroyed-state cases** (`GI-D01`–`GI-D36`) beyond L05–L08, each separately runnable. Do not retain the old grouped MC01 as one counted test.
- Broader public lifecycle transitions above are also individually classified, but are outside the narrow MC01 residual total. `MISSING` and `PROVISIONAL` transition/failure cases remain distinct from the 36 MC01 cases.

## Test/source inventory checked

Public declaration source: `Libft/Modules/Game/game_inventory.hpp`; behavior source: `Libft/Modules/Game/game_inventory.cpp`. Test bodies inspected: `test_game_inventory_core.cpp`, `test_game_inventory_lifecycle.cpp`, `test_game_inventory_lifecycle_additional.cpp`, `test_game_inventory_lifecycle_uninitialised.cpp`, `test_game_inventory_lifecycle_uninitialised_remaining.cpp`, `test_game_inventory_transaction.cpp`, and `test_game_uninitialized_destroy_behavior.cpp` (inventory body). No tests/builds were run.
