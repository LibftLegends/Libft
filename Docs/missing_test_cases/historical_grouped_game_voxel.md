# Historical grouped lineage: Game, CardGame, Voxel, Debug

Read-only reconciliation note for historical `MISSING` IDs in [`missing_test_case_count.md`](../missing_test_case_count.md), including the eight secondary additions listed there. Compared the main ledger/secondary table, `missing_test_atomic_census.md`, and the focused Game inventory, Game world-delta, CardGame, Voxel configuration, and Debug notes. No tracker, source, test, or build files were changed.

## Game

### Historical MISSING IDs

| Old ID | Kind | Current lineage/disposition |
|---|---|---|
| GAME-L05 | Lifecycle | Destroyed `game_inventory::get_capacity()` guard. Replaced one-for-one by GAME-L05a. See the [inventory fixture review](game_inventory_fixture_review.md). |
| GAME-L06 | Lifecycle | Destroyed const `game_inventory::get_items()` guard. Replaced one-for-one by GAME-L06a. See the [inventory fixture review](game_inventory_fixture_review.md). |
| GAME-L07 | Lifecycle | Destroyed `game_inventory::add_item()` guard/mutation avoidance. Replaced one-for-one by GAME-L07a. See the [inventory fixture review](game_inventory_fixture_review.md). |
| GAME-L08 | Lifecycle | Destroyed `game_inventory::resize()` guard. Replaced one-for-one by GAME-L08a. See the [inventory fixture review](game_inventory_fixture_review.md). |
| GAME-O05 | Ordinary | Exact `restore_snapshot` capacity and capacity+1 bounds remain PROVISIONAL in the main ledger and atomic game/network baseline (`GAME-O05a/b`). Keep parent provisional; do not promote or retire. |
| GAME-L11 | Secondary lifecycle addition | `game_world_delta_history` destroy/reuse/state behaviors. Replaced by `GAME-L11-a`–`GAME-L11-h` and the world-delta slice; that focused note has 55 MISSING + 2 COVERED atomic cases replacing these three old MISSING parents. |
| GAME-L12 | Secondary lifecycle addition | `game_world_delta_interest_set` lifecycle. Replaced in the same world-delta slice by its atomic cases. |
| GAME-L13 | Secondary lifecycle addition | `game_world_delta_channel` lifecycle. Replaced in the same world-delta slice by its atomic cases. |

**Verified lineage:** GAME-L11–L13 retire as a set: 55 MISSING + 2 COVERED replace 3 MISSING parents, a +52 MISSING net change. The two covered results are not extra new cases. GAME-L05–08 are replaced by four individual inventory guards. `game_inventory.md` contains 61 accepted operation/state cases, and `GAME-O05` remains provisional. The Game world-delta accepted slice is distinct from the separate `CG-LIFE-01` CardGame self-move case.

## CardGame

### Historical MISSING IDs

| Old ID | Kind | Current lineage/disposition |
|---|---|---|
| CARDGAME-L04 | Lifecycle | Default engine destroy no-op. Latest approved intake accepts one destroy-idempotence case, `CARDGAME-L04a` (both calls in one default U→U setup), replacing this parent 1:1. Retire this parent only. |
| CARDGAME-L12 | Lifecycle | Resolution-stack lifecycle. Accept `CARDGAME-L12a` repeated-destroy behavior, but keep the grouped parent open because post-destroy `push`/`pop_next` scopes are held on the lifecycle guard contract. |
| CARDGAME-L13 | Lifecycle | Replay lifecycle. Accept `CARDGAME-L13a` repeated destroy with state/storage-clear observations, but keep the parent open because post-destroy `get_event`/`append` scopes are held on the lifecycle guard contract. |
| CARDGAME-L14 | Lifecycle | Collection-engine lifecycle. Accept `CARDGAME-L14a` repeated destroy with state/count observations, but keep the parent open because post-destroy `get_collection` is held on the lifecycle guard contract. |

The former CardGame atomic expansion (`CARDGAME-L04a/b`, L12a–c, L13a–c, L14a/b) is superseded by `dumb_cardgame_followup.md`: L04a/b are one same-state no-op case, and the five post-destroy method cases are HOLDs, not accepted MISSING cases. The exact current source return codes for those guarded methods must not be encoded as expected results absent a documented exception. L12/L13/L14 parents remain open.

**Verified lineage:** 4 accepted destroy cases represent the four old parents, but only L04 is retired. L12–L14 each gain one accepted child while their parent remains open: **+3 lifecycle MISSING net**. `CG-LIFE-01` is a separate new CardGame self-move case; it has no old grouped parent alias and is outside this replacement arithmetic.

## Voxel

### Historical MISSING IDs

| Old ID | Kind | Current lineage/disposition |
|---|---|---|
| VX-L13 | Lifecycle | The 16-case config/context slice and [96 standalone nested lifecycle cases](voxel_nested_config_lifecycle.md) specify supported transitions. Retain the parent for outstanding lifecycle contract and failure scope. |
| VX-O06 | Ordinary | Replaced by VX-R01–04 for same-name reuse, built-in ID, upper-bound ID, and released-slot rejection. See [registry audit](voxel_registration_and_placement.md). |
| VX-O07 | Ordinary | VX-R05–09 specify root validation, open failures and asset-buffer allocation failure. Retain the native read failure remainder until a deterministic read fixture is established. |
| VX-O08 | Ordinary | Replaced by VX-T01–08. The individual cases cover chunk boundaries and the sequential partial-write behavior. |

VX-O09/O10 were provisional in the historical snapshot. The registry and placement review replaces two ordinary entries, gives VX-O07 a narrower unresolved read scope, and adds 17 individual cases. VX-L13 remains open for unresolved lifecycle and failure paths. The 16 configuration/context cases and 96 standalone nested lifecycle cases are included in the accepted total.

## Debug

### Historical MISSING IDs

| Old ID | Kind | Current lineage/disposition |
|---|---|---|
| DB-O04 | Ordinary | Crash-trace enable/disable/getter transitions. Replaced by DB-Q01–Q04. |
| DB-O05 | Ordinary | Null and zero-capacity symbolization arguments. Replaced by DB-Q05–Q09; the one-byte truncation outcomes are separately represented by DB-Q10/Q11. |
| DB-O06 | Ordinary | Independent truncation plus unknown address. DB-Q10/Q11 replace the stable independent truncation scope; unknown-address semantics are DB-P01 (PROVISIONAL). |
| DB-O07 | Ordinary | Trace null/empty and concurrent toggle. Both outcomes remain DB-P03/P04 (PROVISIONAL); do not count as MISSING children. |

DB-O01–O03 were COVERED in the old ledger, not MISSING: DB-O01 remains covered by the direct success body; DB-O02's direct Debug credit narrows to joint buffer reuse/truncation because the concurrent body calls Compatebility only; DB-O03's apparent ordering coverage also calls Compatebility only and is retired as false Debug coverage. DB-O08 remains PROVISIONAL as DB-P02.

**Verified lineage:** DB-O04–O07 are replaced by 13 stable MISSING cases DB-Q01–Q13 and three provisional outcomes DB-P01/P03/P04, yielding **+9 ordinary MISSING net** (DB-O08 stays provisional). The existing joint-short-buffer test remains COVERED; it is not one of the 13 new cases. This matches the Debug sidecar and accepted-intake row.

## Count boundaries

This note records lineage only. It adds no global total and does not change `missing_test_case_count.md` or `missing_test_atomic_census.md`. Explicit replacements with supported deltas are Game world delta (+52), CardGame (+3 lifecycle), and Debug (+9 ordinary). Voxel has an unresolved parent/expansion mismatch, so its historical MISSING count remains unreconciled and unretired here.
