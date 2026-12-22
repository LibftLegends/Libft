# CardGame zones, usage limits, and resources follow-up

**Implementation status**  225 of 225 cases implemented. Existing test corrections completed 1/1. See [zones resources](cardgame_zones_resources_implementation_batch.md) and the [CardGame tracker](cardgame_module_review.md). The original audit describes the code before these changes.

Native Windows source and test-body audit for `card_game_zone_store`, `card_game_ordered_zone`, `card_game_usage_limit_ledger`, `card_game_resource_ledger`, and `card_game_allowance_ledger`. Reconciled the current [CardGame ledger](cardgame.md), historical `CARDGAME-L06`, `CARDGAME-L08`–`L11` entries in `missing_test_case_count.md`, the [CardGame lifecycle follow-up](dumb_cardgame_followup.md), declarations/implementations, and exact matching test bodies. No tests/builds were run; no source, test, or rollup files were changed.

## Independent cases

Each row is one separately runnable case for one method, state transition, argument, or ordinary fault. Initialize receiver/support objects unless the row explicitly probes U or D. State cases should run with valid ordinary arguments, and argument/fault cases should keep receivers initialized.

| Owner | Scope | Original suggested FT_TEST | Independent setup and assertion | Original audit evidence | Status |
|---|---|---|---|---|---|
| `card_game_zone_store` | initialize twice | `test_card_game_zone_store_initialize_twice_reports_already_initialized` | Initialize once; call initialize again; require lifecycle abort before replacing the registered zone/entry. | Source returns already-initialized without resetting state; no direct second-init assertion. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | destroy twice | `test_card_game_zone_store_destroy_is_idempotent` | Initialize, register one zone and insert one entry; destroy twice; assert both success and no second release. | `card_game_zone_store::destroy` returns success for non-I state and clears definitions. Existing `test_card_game_zone_store.cpp` destroys only once. **MISSING; CARDGAME-L10 child.** | IMPLEMENTED |
| `card_game_zone_store` | reinitialize after destroy | `test_card_game_zone_store_reinitializes_after_destroy` | Populate, destroy, initialize again, register the same ID and insert one entry; assert the fresh state works. | Source resets definition count and nested zone storage. No matching transition body. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | self-move | `test_card_game_zone_store_self_move_preserves_entries` | Populate one configured zone, call `store.move(store)`, then verify definition and entry remain accessible. | Source has an explicit self alias success branch. Existing `test_card_game_zone_store_moves_instances_atomically` moves between distinct objects. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | move from U source | `test_card_game_zone_store_move_from_uninitialised_source_aborts` | Active destination; default-constructed source; valid child abort fixture around `destination.move(source)`. | Shared lifecycle contract requires U source misuse to abort. Current `move` returns `FT_ERR_INVALID_STATE`; no module exception found. **MISSING contract regression.** | IMPLEMENTED |
| `card_game_zone_store` | move from D source | `test_card_game_zone_store_move_from_destroyed_source_propagates_destroyed` | Initialize and destroy source; initialize/populate destination; move; assert source and destination finish D, and return success. | Shared lifecycle contract allows D source and requires D destination. Current source rejects non-I source with `FT_ERR_INVALID_STATE`. **MISSING contract regression; D-source exception tracked separately below.** | IMPLEMENTED |
| `card_game_zone_store` | move into D destination | `test_card_game_zone_store_move_into_destroyed_destination` | Populate initialized source; initialize then destroy destination; move; assert destination receives source zone/entry and source becomes D. | D is a supported destination state under the shared copy/move contract. Existing move test uses an initialized but empty destination. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | replace populated initialized destination | `test_card_game_zone_store_move_replaces_populated_destination` | Populate distinct source and destination with different zone/entry IDs; move; assert only source data is present at destination and source is D. | Current move destroys/reinitializes destination, but `test_card_game_zone_store_moves_instances_atomically` starts the initialized destination empty. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | `get_zone` success | `test_card_game_zone_store_get_zone_returns_definition` | Register one zone; assert exact definition fields are copied. | `get_zone` delegates to `find_definition`; no direct call appears in `test_card_game_zone_store.cpp`. **MISSING.** | IMPLEMENTED |
| `card_game_zone_store` | same-zone `move_instance` | `test_card_game_zone_store_move_instance_within_same_zone_rejected` | Insert two entries; attempt to move one from a zone back to itself; assert `FT_ERR_INVALID_ARGUMENT` and unchanged order/count. | Source rejects same physical zone before mutation; no direct same-zone assertion in the focused body. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | initialize twice | `test_card_game_ordered_zone_initialize_twice_aborts` | Initialize once; run a second initialize through the native abort fixture. | Source calls the lifecycle abort helper for state I; no direct double-init test. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | destroy twice | `test_card_game_ordered_zone_destroy_is_idempotent` | Initialize and populate; destroy twice; assert success with inactive storage and no second release. | Source makes non-I destroy a success no-op. Existing focused tests destroy once. **MISSING; CARDGAME-L06 child.** | IMPLEMENTED |
| `card_game_ordered_zone` | reinitialize after destroy | `test_card_game_ordered_zone_reinitializes_after_destroy` | Populate, destroy, initialize with a different capacity/duplicate policy, insert entries; assert fresh configuration and order. | Source accepts state D in initialize and resets count. No direct transition body. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | self-move | `test_card_game_ordered_zone_self_move_preserves_order` | Initialize with entries, call `zone.move(zone)`, then assert capacity, count and each entry are unchanged. | Explicit self-move branch; existing wrap test moves to another object. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | move from U source | `test_card_game_ordered_zone_move_from_uninitialised_source_aborts` | Active destination and U source; run through native child abort fixture. | Shared lifecycle contract requires U source misuse to abort; source currently returns `FT_ERR_INVALID_STATE`. **MISSING contract regression.** | IMPLEMENTED |
| `card_game_ordered_zone` | move from D source | `test_card_game_ordered_zone_move_from_destroyed_source_propagates_destroyed` | Destroy the source, then move it into an initialized destination; assert the contract-required D propagation result. | Source currently rejects D with `FT_ERR_INVALID_STATE`; no module exception found. **MISSING contract regression; D-source exception tracked separately below.** | IMPLEMENTED |
| `card_game_ordered_zone` | move into D destination | `test_card_game_ordered_zone_move_into_destroyed_destination` | Populate source; initialize then destroy destination; move and assert entries/capacity transfer and source becomes D. | Shared copy/move contract permits D destination. No direct D destination fixture. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | replace populated initialized destination | `test_card_game_ordered_zone_move_replaces_populated_destination` | Populate source and destination differently; move; assert destination equals source's old contents and source is D. | Existing wrap test transfers to a U destination only. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | zero capacity argument | `test_card_game_ordered_zone_rejects_zero_capacity_without_state_change` | On a U receiver, call `initialize(0U, FT_FALSE)`; assert invalid argument and still-U fields; then initialize validly. | Source rejects zero before committing state. No direct invalid-init body. **MISSING.** | IMPLEMENTED |
| `card_game_ordered_zone` | capacity above maximum | `test_card_game_ordered_zone_rejects_capacity_above_maximum` | On a U receiver, call initialize with `FT_CARD_GAME_MAX_CARDS + 1U`; assert invalid argument and still-U fields. | Independent upper-bound argument from zero-capacity rejection. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | initialize twice | `test_card_game_usage_limits_initialize_twice_preserves_existing_limit` | Initialize and register a limit; call initialize again; require lifecycle abort before replacing storage. | Source rejects state I before allocation. No matching lifecycle test. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | destroy twice | `test_card_game_usage_limits_destroy_is_idempotent` | Register and consume one limit; destroy twice; assert success with no subsequent storage change. | Destroy resets storage/count/next ID; focused usage tests destroy only once. **MISSING; CARDGAME-L11 child.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | reinitialize after destroy | `test_card_game_usage_limits_reinitializes_after_destroy` | Register a limit, destroy, initialize, then assert empty size and that first registered ID restarts at 1. | Source allocates fresh limit table and resets sequential ID state. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | allocation failure and retry | `test_card_game_usage_limits_initialize_failure_ends_destroyed_and_retries` | Use the established CMA failure controller to fail the initializer allocation; assert `FT_ERR_NO_MEMORY`, D state, reset injection, then successful initialize and size zero. | Initializer has one allocation; no matching failure/retry fixture in `test_card_game_usage_limits.cpp` or snapshot failure tests. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | self-move | `test_card_game_usage_limits_self_move_preserves_limit` | Register and consume one limit; call `ledger.move(ledger)`; assert record and used count remain unchanged. | Explicit self branch; no usage-ledger move body found in focused tests. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | move from U source | `test_card_game_usage_limits_move_from_uninitialised_source_aborts` | Active destination plus default-constructed source; native child fixture around move. | Shared lifecycle contract requires U source misuse to abort; source currently returns `FT_ERR_INVALID_STATE`. **MISSING contract regression.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | move from D source | `test_card_game_usage_limits_move_from_destroyed_source_propagates_destroyed` | Initialize and destroy source; move into active destination; assert D propagation per lifecycle contract. | Current method rejects D with `FT_ERR_INVALID_STATE`. **MISSING contract regression; D-source exception tracked separately below.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | move into D destination | `test_card_game_usage_limits_move_into_destroyed_destination` | Active populated source; initialize then destroy destination; move and verify limit record/usage and moved-from source state. | No direct move state body. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | replace populated initialized destination | `test_card_game_usage_limits_move_replaces_populated_destination` | Populate source and destination with distinct limit keys/usage; move; assert destination now has only source records and source is D. | No direct usage-ledger move test. **MISSING.** | IMPLEMENTED |
| `card_game_usage_limit_ledger` | zero consume amount | `test_card_game_usage_limits_consume_zero_preserves_usage` | Register a limit; call `consume(id, 0U, current_epoch)`; assert invalid argument and unchanged `used_uses`. | `find_consumable` rejects zero before mutation. No direct zero-amount call. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | initialize twice | `test_card_game_resources_initialize_twice_preserves_existing_pool` | Initialize and add units; call initialize again; require lifecycle abort before clearing or replacing storage. | Source rejects state I before clearing counters. No direct assertion. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | destroy twice | `test_card_game_resources_destroy_is_idempotent` | Populate pool/units; destroy twice; assert success with no subsequent resource releases. | Source clears both counts on every destroy. Existing resource bodies destroy once. **MISSING; CARDGAME-L08 child.** | IMPLEMENTED |
| `card_game_resource_ledger` | reinitialize after destroy | `test_card_game_resources_reinitializes_after_destroy` | Populate, destroy, initialize, then assert empty counts and first unit ID restarts at 1. | Source supports reinitialization and resets IDs. No explicit transition test. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | self-move | `test_card_game_resources_self_move_preserves_pool_and_units` | Populate and lock resources; self-move; assert pool/unit snapshot unchanged. | Explicit self branch; resource snapshot tests move only between distinct objects. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | move from U source | `test_card_game_resources_move_from_uninitialised_source_aborts` | Active destination, default source, native child fixture. | Shared lifecycle contract requires U-source misuse abort; current source returns `FT_ERR_INVALID_STATE`. **MISSING contract regression.** | IMPLEMENTED |
| `card_game_resource_ledger` | move from D source | `test_card_game_resources_move_from_destroyed_source_propagates_destroyed` | Destroy source and move into active destination; assert D propagation under the shared lifecycle contract. | Current source rejects D with `FT_ERR_INVALID_STATE`. **MISSING contract regression; D-source exception tracked separately below.** | IMPLEMENTED |
| `card_game_resource_ledger` | move into D destination | `test_card_game_resources_move_into_destroyed_destination` | Populate active source; initialize/destroy destination; move and compare pools/units, then assert source is D. | Existing unsorted snapshot test moves to a U destination only. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | replace populated initialized destination | `test_card_game_resources_move_replaces_populated_destination` | Give source and destination different pools/units; move; assert destination has exactly source data. | Current resource move destroys destination, but no body verifies replacement of old live values. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | lower maximum below live base amount | `test_card_game_resources_set_maximum_rejects_below_non_temporary_total` | Register pool, add non-temporary units, attempt a maximum below their amount; assert invalid argument and original maximum/current totals remain. | `set_maximum` enforces `current - temporary`; no direct `set_maximum` assertion found. **MISSING.** | IMPLEMENTED |
| `card_game_resource_ledger` | zero scheduled unlock epoch | `test_card_game_resources_lock_until_zero_epoch_rejected` | Pool with unlocked units; call `lock_units_until(..., unlock_epoch=0U)`; assert invalid argument and unchanged pool/unit lock fields. | Explicit precondition in `lock_units_until`; no zero-epoch assertion in focused resource tests. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | initialize twice | `test_card_game_allowances_initialize_twice_preserves_existing_allowance` | Initialize and grant one allowance; call initialize again; require lifecycle abort before replacing allowance storage. | Source rejects state I before resetting counts. No direct lifecycle assertion. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | destroy twice | `test_card_game_allowances_destroy_is_idempotent` | Register predicate and grant an allowance; destroy twice; assert success and no second resource release. | Source clears allowance and predicate counts on every destroy. No direct destroy call in focused allowance bodies. **MISSING; CARDGAME-L09 child.** | IMPLEMENTED |
| `card_game_allowance_ledger` | reinitialize after destroy | `test_card_game_allowances_reinitialize_after_destroy` | Register predicate/grant, destroy, initialize, and assert empty state plus successful fresh predicate/grant. | Source permits D reinitialization; no direct lifecycle transition body. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | self-move | `test_card_game_allowances_self_move_preserves_allowance` | Grant and consume an allowance; self-move; assert the consumed count and eligibility remain unchanged. | Explicit self branch; no allowance move test found. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | move from U source | `test_card_game_allowances_move_from_uninitialised_source_aborts` | Active destination plus U source; native child fixture around move. | Shared lifecycle contract requires U-source misuse abort; current source returns `FT_ERR_INVALID_STATE`. **MISSING contract regression.** | IMPLEMENTED |
| `card_game_allowance_ledger` | move from D source | `test_card_game_allowances_move_from_destroyed_source_propagates_destroyed` | Destroy source then move into active destination; assert D propagation under the shared contract. | Current source rejects D with `FT_ERR_INVALID_STATE`. **MISSING contract regression; D-source exception tracked separately below.** | IMPLEMENTED |
| `card_game_allowance_ledger` | move into D destination | `test_card_game_allowances_move_into_destroyed_destination` | Grant on active source; initialize/destroy destination; move and verify allowance/predicate behavior transfers and source is D. | No direct move test. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | replace populated initialized destination | `test_card_game_allowances_move_replaces_populated_destination` | Populate source and destination with separate predicate IDs/allowances; move; assert destination contains only source state. | No direct allowance move test. **MISSING.** | IMPLEMENTED |
| `card_game_allowance_ledger` | unknown predicate argument | `test_card_game_allowances_grant_unknown_predicate_preserves_output` | Register no predicate; pass a nonzero unknown predicate ID and sentinel `allowance_id`; assert `FT_ERR_NOT_FOUND`, unchanged output, and zero count. | Source rejects unknown predicate before publication. Existing tests use registered predicates for grant; no direct unknown-predicate call. **MISSING.** | IMPLEMENTED |

## Copy/move D-state cases

There are no copy constructors, copy initialization methods, or copy APIs on the five scoped lifecycle classes; snapshot clone functions are value-record helpers, not object copies. The ten move-state rows above keep destroyed states separate:

- **Destroyed source (5 cases):** the shared lifecycle contract says a D source may propagate D to the destination. Each scoped `move` implementation currently rejects any non-I source with `FT_ERR_INVALID_STATE`. No CardGame README exception was found. These five MISSING cases explicitly expose that contract mismatch; do not silently treat `FT_ERR_INVALID_STATE` as accepted behavior.
- **Destroyed destination (5 cases):** an I source may be moved into a D destination. These are separate MISSING cases and expect transfer plus D moved-from source.
- **Uninitialized source (5 cases):** shared contract says this is lifecycle misuse; current methods return `FT_ERR_INVALID_STATE` rather than abort. Counted separately from D propagation.
- **Initialized destination replacement (5 cases):** these require old destination data to be observable before the transfer, then absent afterward. The existing zone-store transfer body initializes an empty destination and does not establish replacement semantics.

No assertions are proposed for reading destroyed object contents; check state only through safe test-visible lifecycle fields where exposed, or through documented no-op results.

## Existing-body correction

| Existing test | Correction | Why | Status |
|---|---|---|---|
| `test_card_game_resources_scheduled_lock_unlocks_without_expiry` in `test_card_game_resources.cpp` | After `refresh(3U)`, fetch the pool again before asserting `locked_amount == 2U`. | The current assertion reads a stale local `pool` value fetched before `refresh(3U)`, so it does not prove that the ledger retained the scheduled lock before its unlock epoch. This is one existing-body correction. | CORRECTED |

## Evidence already covered; excluded from the count

- `test_card_game_zone_store_restores_unsorted_snapshots_transactionally` exercises snapshot capture, unsorted entry IDs, successful application, fallback under the allocation limit, duplicate IDs rejected without changing the store, and snapshot release. `test_card_game_zone_snapshot_failures_preserve_destination` in `test_card_game_snapshot_transaction.cpp` covers allocation failure for both capture and clone while preserving outputs.
- `test_card_game_usage_limits_restore_keeps_order_and_reuses_storage` covers nonsequential IDs, epoch mismatch, valid consumption, duplicate snapshot IDs, invalid records, and preservation of old records. `test_card_game_usage_limit_snapshot_failures_preserve_destination` covers capture/clone allocation failure.
- `test_card_game_resources_snapshot_preserves_unsorted_records`, `...snapshot_rejects_next_unit_collision`, `...snapshot_failures_preserve_destination`, and `...snapshot_restores_units_and_pools` cover unsorted unit/pool records, next-ID collision, transactionality, and allocation failure. Existing payment tests cover overdraw/duplicate entries, insufficient funds with output preservation, shared-unit cost components, and atomic spending.
- Focused zone tests cover owner-scoped storage, type mask, duplicate instance, capacity, top/bottom/index operations, empty top pop, destination-full move rollback, and deterministic ordered-zone shuffle. Resource/allowance bodies cover temporal use, predicates/context, expired allowance compaction, scheduled lock split/expiry, temporary expiry, and multi-component/alternative costs.
## Additional receiver cases

CardGame has no documented status-return exemption for these ordinary operations. A valid initialized sibling fixture supplies command values, configured small zones, snapshots, hashes, local predicates and sentinel outputs as appropriate. In the child, exercise the named public operation on the sole inactive receiver. Static snapshot manipulation uses plain record inputs and has no receiver lifecycle.

| ID | Owner and method | Fixture | Required result | Status |
|---|---|---|---|---|
| CGZR-001 | `card_game_zone_store::get_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-002 | `card_game_zone_store::get_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-003 | `card_game_zone_store::apply_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-004 | `card_game_zone_store::apply_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-005 | `card_game_zone_store::append_state_hash` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-006 | `card_game_zone_store::append_state_hash` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-007 | `card_game_zone_store::matches_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-008 | `card_game_zone_store::matches_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-009 | `card_game_zone_store::register_zone` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-010 | `card_game_zone_store::register_zone` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-011 | `card_game_zone_store::get_zone` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-012 | `card_game_zone_store::get_zone` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-013 | `card_game_zone_store::insert_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-014 | `card_game_zone_store::insert_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-015 | `card_game_zone_store::insert_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-016 | `card_game_zone_store::insert_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-017 | `card_game_zone_store::insert_at` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-018 | `card_game_zone_store::insert_at` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-019 | `card_game_zone_store::peek_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-020 | `card_game_zone_store::peek_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-021 | `card_game_zone_store::pop_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-022 | `card_game_zone_store::pop_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-023 | `card_game_zone_store::peek_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-024 | `card_game_zone_store::peek_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-025 | `card_game_zone_store::pop_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-026 | `card_game_zone_store::pop_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-027 | `card_game_zone_store::remove` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-028 | `card_game_zone_store::remove` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-029 | `card_game_zone_store::move_instance` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-030 | `card_game_zone_store::move_instance` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-031 | `card_game_zone_store::inspect` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-032 | `card_game_zone_store::inspect` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-033 | `card_game_zone_store::contains` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-034 | `card_game_zone_store::contains` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-035 | `card_game_zone_store::shuffle` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-036 | `card_game_zone_store::shuffle` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-037 | `card_game_zone_store::size` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-038 | `card_game_zone_store::size` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-039 | `card_game_zone_store::destroy` | fresh receiver U | Require successful no-op preserving U. | IMPLEMENTED |
| CGZR-040 | `card_game_ordered_zone::clear` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-041 | `card_game_ordered_zone::clear` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-042 | `card_game_ordered_zone::push_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-043 | `card_game_ordered_zone::push_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-044 | `card_game_ordered_zone::push_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-045 | `card_game_ordered_zone::push_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-046 | `card_game_ordered_zone::insert_at` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-047 | `card_game_ordered_zone::insert_at` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-048 | `card_game_ordered_zone::push_top_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-049 | `card_game_ordered_zone::push_top_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-050 | `card_game_ordered_zone::push_bottom_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-051 | `card_game_ordered_zone::push_bottom_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-052 | `card_game_ordered_zone::insert_entry_at` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-053 | `card_game_ordered_zone::insert_entry_at` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-054 | `card_game_ordered_zone::peek_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-055 | `card_game_ordered_zone::peek_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-056 | `card_game_ordered_zone::peek_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-057 | `card_game_ordered_zone::peek_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-058 | `card_game_ordered_zone::pop_top` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-059 | `card_game_ordered_zone::pop_top` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-060 | `card_game_ordered_zone::pop_bottom` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-061 | `card_game_ordered_zone::pop_bottom` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-062 | `card_game_ordered_zone::remove_instance` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-063 | `card_game_ordered_zone::remove_instance` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-064 | `card_game_ordered_zone::get` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-065 | `card_game_ordered_zone::get` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-066 | `card_game_ordered_zone::pop_top_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-067 | `card_game_ordered_zone::pop_top_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-068 | `card_game_ordered_zone::pop_bottom_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-069 | `card_game_ordered_zone::pop_bottom_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-070 | `card_game_ordered_zone::remove_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-071 | `card_game_ordered_zone::remove_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-072 | `card_game_ordered_zone::get_entry` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-073 | `card_game_ordered_zone::get_entry` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-074 | `card_game_ordered_zone::contains_instance` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-075 | `card_game_ordered_zone::contains_instance` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-076 | `card_game_ordered_zone::shuffle` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-077 | `card_game_ordered_zone::shuffle` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-078 | `card_game_ordered_zone::size` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-079 | `card_game_ordered_zone::size` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-080 | `card_game_ordered_zone::capacity` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-081 | `card_game_ordered_zone::capacity` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-082 | `card_game_ordered_zone::destroy` | fresh receiver U | Require successful no-op preserving U. | IMPLEMENTED |
| CGZR-083 | `card_game_usage_limit_ledger::get_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-084 | `card_game_usage_limit_ledger::get_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-085 | `card_game_usage_limit_ledger::apply_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-086 | `card_game_usage_limit_ledger::apply_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-087 | `card_game_usage_limit_ledger::append_state_hash` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-088 | `card_game_usage_limit_ledger::append_state_hash` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-089 | `card_game_usage_limit_ledger::matches_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-090 | `card_game_usage_limit_ledger::matches_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-091 | `card_game_usage_limit_ledger::register_limit` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-092 | `card_game_usage_limit_ledger::register_limit` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-093 | `card_game_usage_limit_ledger::get` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-094 | `card_game_usage_limit_ledger::get` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-095 | `card_game_usage_limit_ledger::can_consume` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-096 | `card_game_usage_limit_ledger::can_consume` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-097 | `card_game_usage_limit_ledger::consume` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-098 | `card_game_usage_limit_ledger::consume` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-099 | `card_game_usage_limit_ledger::reset_epoch` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-100 | `card_game_usage_limit_ledger::reset_epoch` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-101 | `card_game_usage_limit_ledger::size` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-102 | `card_game_usage_limit_ledger::size` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-103 | `card_game_usage_limit_ledger::destroy` | fresh receiver U | Require successful no-op preserving U. | IMPLEMENTED |
| CGZR-104 | `card_game_resource_ledger::get_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-105 | `card_game_resource_ledger::get_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-106 | `card_game_resource_ledger::apply_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-107 | `card_game_resource_ledger::apply_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-108 | `card_game_resource_ledger::append_state_hash` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-109 | `card_game_resource_ledger::append_state_hash` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-110 | `card_game_resource_ledger::matches_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-111 | `card_game_resource_ledger::matches_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-112 | `card_game_resource_ledger::register_pool` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-113 | `card_game_resource_ledger::register_pool` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-114 | `card_game_resource_ledger::get_pool` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-115 | `card_game_resource_ledger::get_pool` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-116 | `card_game_resource_ledger::get_unit` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-117 | `card_game_resource_ledger::get_unit` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-118 | `card_game_resource_ledger::set_maximum` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-119 | `card_game_resource_ledger::set_maximum` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-120 | `card_game_resource_ledger::add_units` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-121 | `card_game_resource_ledger::add_units` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-122 | `card_game_resource_ledger::lock_units` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-123 | `card_game_resource_ledger::lock_units` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-124 | `card_game_resource_ledger::lock_units_until` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-125 | `card_game_resource_ledger::lock_units_until` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-126 | `card_game_resource_ledger::refresh` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-127 | `card_game_resource_ledger::refresh` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-128 | `card_game_resource_ledger::create_payment_plan` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-129 | `card_game_resource_ledger::create_payment_plan` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-130 | `card_game_resource_ledger::spend` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-131 | `card_game_resource_ledger::spend` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-132 | `card_game_resource_ledger::create_cost_plan` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-133 | `card_game_resource_ledger::create_cost_plan` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-134 | `card_game_resource_ledger::spend_cost` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-135 | `card_game_resource_ledger::spend_cost` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-136 | `card_game_resource_ledger::pool_count` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-137 | `card_game_resource_ledger::pool_count` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-138 | `card_game_resource_ledger::unit_count` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-139 | `card_game_resource_ledger::unit_count` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-140 | `card_game_resource_ledger::destroy` | fresh receiver U | Require successful no-op preserving U. | IMPLEMENTED |
| CGZR-141 | `card_game_allowance_ledger::get_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-142 | `card_game_allowance_ledger::get_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-143 | `card_game_allowance_ledger::apply_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-144 | `card_game_allowance_ledger::apply_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-145 | `card_game_allowance_ledger::append_state_hash` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-146 | `card_game_allowance_ledger::append_state_hash` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-147 | `card_game_allowance_ledger::matches_snapshot` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-148 | `card_game_allowance_ledger::matches_snapshot` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-149 | `card_game_allowance_ledger::register_predicate` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-150 | `card_game_allowance_ledger::register_predicate` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-151 | `card_game_allowance_ledger::grant` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-152 | `card_game_allowance_ledger::grant` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-153 | `card_game_allowance_ledger::get` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-154 | `card_game_allowance_ledger::get` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-155 | `card_game_allowance_ledger::count_eligible` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-156 | `card_game_allowance_ledger::count_eligible` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-157 | `card_game_allowance_ledger::consume` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-158 | `card_game_allowance_ledger::consume` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-159 | `card_game_allowance_ledger::consume_first` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-160 | `card_game_allowance_ledger::consume_first` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-161 | `card_game_allowance_ledger::reset_epoch` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-162 | `card_game_allowance_ledger::reset_epoch` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-163 | `card_game_allowance_ledger::size` | receiver U | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-164 | `card_game_allowance_ledger::size` | receiver D | Require native child lifecycle abort before the usual operation or result publication. | IMPLEMENTED |
| CGZR-165 | `card_game_allowance_ledger::destroy` | fresh receiver U | Require successful no-op preserving U. | IMPLEMENTED |
| CGZR-166 | `card_game_zone_store::move` | destroyed source, destination U | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-167 | `card_game_zone_store::move` | destroyed source, destination D | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-168 | `card_game_ordered_zone::move` | destroyed source, destination U | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-169 | `card_game_ordered_zone::move` | destroyed source, destination D | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-170 | `card_game_usage_limit_ledger::move` | destroyed source, destination U | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-171 | `card_game_usage_limit_ledger::move` | destroyed source, destination D | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-172 | `card_game_resource_ledger::move` | destroyed source, destination U | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-173 | `card_game_resource_ledger::move` | destroyed source, destination D | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-174 | `card_game_allowance_ledger::move` | destroyed source, destination U | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-175 | `card_game_allowance_ledger::move` | destroyed source, destination D | Require D propagation and no published resources. Existing rows cover D source into active destination. | IMPLEMENTED |
| CGZR-176 | `card_game_zone_store::get_zone` | missing configured ID | Use a control with a known zone and query a different ID. Require FT_ERR_NOT_FOUND and unchanged output sentinel. | IMPLEMENTED |

**Original audit count.** 225 missing cases, including 216 lifecycle or ownership cases and 9 ordinary regression cases. The stale resource-pool observation is one existing-body correction. Resolve CARDGAME-L06/L08–L11 through the direct receiver and destroy cases here.
