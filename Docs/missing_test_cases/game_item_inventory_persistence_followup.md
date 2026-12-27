# Game Item, Inventory, and Persistence Follow-up

**Implemented 7/7**  [Verification and source mapping](game_spatial_inventory_regression_batch.md) for GIP-01 through GIP-07. The inventory below describes the original gaps.
Bounded source/test-body inventory for Game item/inventory save and load paths. Ownership is limited to `game_item.{hpp,cpp}`, `game_inventory.{hpp,cpp}`, `game_save.cpp`, `game_load.cpp`, and item/inventory-related assertions in character snapshot/save-load code. Voxel and CardGame are excluded. Read `Libft/AGENTS.md`, `Modules/Game/README.md`, `Docs/missing_test_cases/game_inventory.md`, its fixture review, and the directly relevant test bodies. No tests/builds/code were changed or run.

## Existing coverage reconciled

- `game_inventory.md` is the authoritative extensive receiver/lifecycle census for `game_inventory`; its U/D method-state and lifecycle transition rows are not duplicated here.
- `test_game_uncovered_inventory_item_edges.cpp` covers ordinary item modifier operations, stack add/subtract, dimensions, modifier accessors, thread-safety round trip, destroy/reinitialize, and selected inventory boundaries/copy/move cases.
- `test_game_serialization_errors.cpp` covers inventory serialization allocation/field failure and retry, null stored item failure, serialize success, reordered/duplicate inventory fields, a maximum physical instance ID, partial inventory load on row failure, and failure-then-success error recovery.
- `test_game_persistence.cpp` covers a world persistence round trip, but does not directly assert the inventory revision field.
- `Modules/Game/README.md` specifies that inventory persistence preserves the revision through save/load and older snapshots without the optional revision remain readable.

## Missing independent cases

One row is one direct FT_TEST behavior. Use in-memory JSON groups, ordinary constructed values and deterministic allocator hooks; no filesystem or external service is needed for these cases.

| ID | Owner/entry point | Missing assertion | Source and existing-body evidence | Status |
|---|---|---|---|---|
| GIP-01 | `serialize_inventory` + `deserialize_inventory` | Save an inventory after multiple mutations, load it into a fresh inventory, and assert the restored revision equals the serialized source revision alongside item values. | Writer emits `revision`; reader calls `restore_revision`. Existing serialization error bodies do not assert this value and the reordered-field load test checks item identity/content only. README explicitly promises revision preservation. | IMPLEMENTED |
| GIP-02 | `deserialize_inventory` legacy input | Accept a valid inventory group with the optional `revision` field omitted and assert successful load and usable inventory contents. | Reader treats absent revision as success; README says older snapshots remain readable. Current inventory deserialization bodies use writer output containing `revision`. | IMPLEMENTED |
| GIP-03 | `deserialize_inventory` revision parser | Empty revision string returns `FT_ERR_INVALID_ARGUMENT`; assert loaded item fields remain as the current implementation's progress contract specifies. | Explicit empty-string parser branch. No body constructs an empty revision value. | IMPLEMENTED |
| GIP-04 | `deserialize_inventory` revision parser | A non-decimal revision (for example `12x`) returns `FT_ERR_INVALID_ARGUMENT`. | Explicit digit check; no matching body. Keep separate from numeric overflow because it has a distinct result code. | IMPLEMENTED |
| GIP-05 | `deserialize_inventory` revision parser | A decimal revision greater than `UINT64_MAX` returns `FT_ERR_OUT_OF_RANGE`. | Explicit checked multiply/add branch; no boundary test found. | IMPLEMENTED |
| GIP-06 | `deserialize_inventory` revision parser | `UINT64_MAX` parses successfully and is restored exactly. | Checked unsigned parser should accept the maximum; existing maximum-value test targets item instance ID, not inventory revision. | IMPLEMENTED |
| GIP-07 | `serialize_inventory` | Nonzero current inventory revision is emitted as a decimal JSON string with exact digits. | Writer uses `snprintf` with `FT_UINT64_DECIMAL_FORMAT`; current serialization tests verify item fields and allocation cleanup, not revision serialization. This complements the load round-trip but asserts the serialized representation independently. | IMPLEMENTED |

Follow-up count: **7 independent registrations**. GIP-01 and GIP-07 are separate representation/round-trip assertions; do not merge merely because one fixture could check both. GIP-03–GIP-06 are distinct parser outcomes and boundary behavior.

## Deliberate limits and source observations

- The loader destroys/reinitializes the destination before validating required fields, and restores serialized revision only after rows are loaded. The public README does not promise atomic rollback for `deserialize_inventory`; avoid adding a rollback guarantee to these cases. `restore_snapshot` is the documented staged replacement API for compensating rollback.
- Required-field omission (`capacity`, `weight_limit`, `current_weight`, `used_slots`, `item_count`) is handled by explicit error branches but is a broader malformed-save matrix. Add individual rows only if that parsing contract is in the caller's requested scope; do not fold them into one all-missing-fields test.
- No item/inventory raw lifecycle rows are added here because `game_inventory.md` already enumerates them and the focused edge test directly covers the listed ordinary item paths. This document does not modify that ledger or its rollup.
