# Command module test-case census

[All 28 planned additions and three existing corrections verified](command_implementation_batch.md). The original review below records the planning baseline.

The broader review is complete for the [public API](../../Modules/Command/command.hpp) and the [15 registered bodies](../../Test/Test/test_command.cpp). The [storage follow-up](command_storage_followup.md) adds 10 cases, and the [operation follow-up](command_operations_followup.md) adds six, for **28 accepted cases** across the module. Three existing bodies need corrections or stronger assertions.

The stack borrows its arrays and does not allocate. The operation tests require destination capacity to be checked before invoking a callback, so returning FT_ERR_FULL leaves both the model and history unchanged. Distinct storage and action-alias tests cover recording the same descriptor that ran. Native Windows execution remains pending.

Source/body census. This sheet accepts twelve distinct cases: nine initialization/reset/query cases and three ordinary null-stack operation cases. The module is a caller-storage C-style stack (`command_stack`), not an owning lifecycle class. “Lifecycle” follows the existing baseline's setup/reset grouping; it does not imply heap ownership or an object destructor.

## Evidence inspected

- `Modules/Command/command.hpp` public declarations and `Modules/Command/command_stack.cpp` implementations.
- `Test/Test/test_command.cpp` complete registered test bodies.
- Historical rows in `Docs/missing_test_case_count.md` (CMD-01..CMD-11) and the Command entry in `Docs/missing_test_scope_matrix.md`.

## Existing coverage

| Case | Status | Evidence |
|---|---|---|
| Initialize valid caller storage and reset both counts | COVERED | `test_command_stack_initialize_sets_empty_state` |
| Initialize with positive undo capacity and null undo storage | COVERED | `test_command_stack_initialize_rejects_null_storage_with_capacity` |
| Execute success, undo success, redo success, and new execute clearing redo history | COVERED | `test_command_stack_execute_pushes_undo_entry`, `test_command_stack_undo_moves_entry_to_redo`, `test_command_stack_redo_moves_entry_to_undo`, `test_command_stack_execute_clears_redo_history` |
| Full undo history drops oldest while preserving remaining order | COVERED | `test_command_stack_capacity_drops_oldest_undo_entry`, `test_command_stack_overflow_keeps_remaining_actions_in_order` |
| Empty undo/redo | COVERED | `test_command_stack_undo_empty_returns_empty`, `test_command_stack_redo_empty_returns_empty` |
| Execute callback error does not record; undo/redo callback errors restore popped entry | COVERED | `test_command_stack_execute_failure_is_not_recorded`, `test_command_stack_undo_failure_restores_undo_entry`, `test_command_stack_redo_failure_restores_redo_entry` |
| Missing callbacks rejected; no undo capacity reports full after callback | COVERED | `test_command_stack_execute_rejects_missing_callbacks`, `test_command_stack_execute_reports_full_when_no_undo_capacity` |

## Lifecycle / state reset cases

| Proposed case | Status | Source-backed expectation and evidence |
|---|---|---|
| CMD-01: initialize with null `stack` | ACCEPTED-MISSING | `command_stack_initialize` returns `FT_ERR_INVALID_POINTER` before touching caller arrays. No test passes a null stack. |
| CMD-03: positive redo capacity with null redo storage | ACCEPTED-MISSING | The second disjunct in `command_stack_initialize` rejects this with `FT_ERR_INVALID_POINTER`; assert undo/redo storage and counts are not mutated. Existing CMD-02 only exercises the undo side. |
| CMD-04: clear null stack | ACCEPTED-MISSING | `command_stack_clear` returns immediately for null; assert call completes. No matching body. |
| Reinitialize an already-used stack | MISSING candidate, not yet accepted | Initialization resets both counts to zero and rebinds arrays. No test establishes whether reset/rebind is intended API use; confirm contract before accepting. |

## Ordinary null-argument and operation guards

| Proposed case | Status | Source-backed expectation and evidence |
|---|---|---|
| CMD-05a: `can_undo(nullptr)` is false | ACCEPTED-MISSING | Direct null guard in `command_stack_can_undo`; no assertion. |
| CMD-05b: `can_redo(nullptr)` is false | ACCEPTED-MISSING | Direct null guard in `command_stack_can_redo`; no assertion. |
| CMD-05c: `undo_count(nullptr)` is zero | ACCEPTED-MISSING | Direct null guard in `command_stack_undo_count`; no assertion. |
| CMD-05d: `redo_count(nullptr)` is zero | ACCEPTED-MISSING | Direct null guard in `command_stack_redo_count`; no assertion. |
| CMD-05e: `peek_undo(nullptr)` is null | ACCEPTED-MISSING | Direct null guard in `command_stack_peek_undo`; no assertion. |
| CMD-05f: `peek_redo(nullptr)` is null | ACCEPTED-MISSING | Direct null guard in `command_stack_peek_redo`; no assertion. |
| CMD-S01: `execute(nullptr, valid_action)` | ACCEPTED-MISSING | Returns `FT_ERR_INVALID_POINTER` before invoking the valid action callback or mutating history. No test covers a null stack with a valid action. |
| CMD-S02: `undo(nullptr)` | ACCEPTED-MISSING | Returns `FT_ERR_INVALID_POINTER`; no callback can run. No body covers a null stack. |
| CMD-S03: `redo(nullptr)` | ACCEPTED-MISSING | Returns `FT_ERR_INVALID_POINTER`; no callback can run. No body covers a null stack. |
| CMD-06/07/08/09/11 and empty/capacity outcomes listed above | COVERED | Do not re-register. |

## Split and retirement ledger

- Accepted cases: CMD-01, CMD-03, CMD-04, CMD-05a..f, and CMD-S01..S03 = **12 MISSING** (9 setup/query and 3 ordinary operations).
- Retire exactly four historical MISSING parents: **CMD-01**, **CMD-03**, **CMD-04**, and grouped **CMD-05**. The first three are replaced one-for-one; CMD-05 is replaced by six children. Net change: **+8 overall, +5 lifecycle/setup** (historical four lifecycle rows replaced by nine).
- CMD-02 and CMD-06..09/CMD-11 are already covered; CMD-10 (undo succeeds with zero redo capacity) remains provisional in the historical ledger. Callback has already undone state before the push returns `FT_ERR_FULL`, so do not prescribe rollback/history semantics until the API contract resolves it.
- `test_command_stack_execute_rejects_missing_callbacks` sets both execute and undo callbacks null. A distinct execute-null/valid-undo assertion may be useful later; it is not included in this twelve-case count.

## Holds

- Do not add tests requiring behavior from an uninitialized `command_stack`: it is a plain struct with no initialized marker, and source has no such guard contract.
- Do not assert rollback for a successful callback followed by a full destination stack (CMD-10); implementation and contract currently leave the action applied while the history transfer fails.
- No changes to sources, tests, builds, or global count/rollup were made; these accepted local cases and parent retirements have not been integrated into the global rollup.
