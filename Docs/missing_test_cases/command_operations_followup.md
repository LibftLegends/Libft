# Command Stack Operations Follow-up

[All 28 planned additions and three existing corrections verified](command_implementation_batch.md). The original review below records the planning baseline.

Scope: ordinary `command_stack` operations, callback failures, storage allocation behavior, and history consistency. Lifecycle/setup and typed ownership cases remain with the separate parent inventory. This is source-only: no tests, builds, implementation, existing inventory, or rollup were changed.

## Evidence reviewed

- `Modules/Command/command.hpp` and `Modules/Command/command_stack.cpp`.
- Registered `Test/Test/test_command.cpp` (`mk/test/test_groups.mk` registers this file).
- `Docs/missing_test_cases/command.md` and `Libft/AGENTS.md`.

There are 15 registered Command FT_TEST bodies. Current tests cover successful execute/undo/redo, redo clearing after successful execute, bounded undo history and order, empty undo/redo, execute callback failure, undo callback failure, redo callback failure, rejection when both callbacks are missing, and execute with zero undo capacity.

## Confirmed missing rows

Each row below represents one independent missing outcome and one exact future `FT_TEST` body.

| ID | Status | Exact future `FT_TEST` spec | Evidence |
|---|---|---|---|
| CMD-O01 | MISSING | `FT_TEST(test_command_stack_execute_rejects_null_action_without_mutation)`: initialize a stack with capacity, call `command_stack_execute(&stack, ft_nullptr)`, assert `FT_ERR_INVALID_ARGUMENT`, zero callback calls, and unchanged undo/redo counts and top entries. | `command_stack_execute` rejects null action through `command_action_is_valid`; current invalid-callback test passes a non-null action. |
| CMD-O02 | MISSING | `FT_TEST(test_command_stack_execute_rejects_missing_execute_callback)`: use a non-null action with null `execute` and valid `undo`; assert `FT_ERR_INVALID_ARGUMENT`, no callback call, and unchanged history. | Current `test_command_stack_execute_rejects_missing_callbacks` sets both callbacks null, so it does not isolate the execute callback validation branch. |
| CMD-O03 | MISSING | `FT_TEST(test_command_stack_execute_rejects_missing_undo_callback)`: use a non-null action with valid `execute` and null `undo`; assert `FT_ERR_INVALID_ARGUMENT`, execute is not called, and history/model remain unchanged. | Same grouped-invalid-callback body does not isolate the undo callback validation branch or prove execute is skipped. |
| CMD-O04 | RECONCILED | The populated clear and empty peek assertions are in [CMD-ST-08](command_storage_followup.md). | The same clear operation does not require another registration. |
| CMD-C01 | MISSING | `FT_TEST(test_command_stack_execute_failure_preserves_redo_history)`: execute and undo a valid action to create redo history, configure a second action's execute callback to return an error, call execute, then assert the error is propagated, the first action remains the redo top, and undo/redo counts are unchanged. | Existing execute-failure body begins with empty history; `redo_count` is cleared only after the new action is successfully pushed. |
| CMD-C02 | STRENGTHEN | In the existing undo-failure body, assert the model value is unchanged, `peek_undo` identifies the same action and context, and redo remains empty. | The existing body exercises the exact callback error and verifies counts. |
| CMD-C03 | STRENGTHEN | In the existing redo-failure body, assert the model value is unchanged, `peek_redo` identifies the same action and context, and undo remains empty. | The existing body exercises the exact callback error and verifies counts. |
| CMD-C04 | CORRECT | In `test_command_stack_execute_reports_full_when_no_undo_capacity`, require `FT_ERR_FULL`, zero callback calls, unchanged model value and both histories empty. | The current body expects the action to execute despite reporting that the history could not record it. |
| CMD-C05 | MISSING | `FT_TEST(test_command_stack_undo_with_no_redo_capacity_preserves_undo_entry)`: initialize with one undo slot and zero redo capacity; execute an action successfully; call undo and assert `FT_ERR_FULL`, the undo callback was not called, the model value is unchanged from after execute, undo count remains one with the same action/context at `peek_undo`, and redo count remains zero. | `command_stack_undo` currently pops and invokes the callback before the destination push returns `FT_ERR_FULL`, losing the history entry. Parent direction resolves this as a preflight capacity failure. |
| CMD-C06 | MISSING | Execute and undo one ordinary valid action, then call `command_stack_can_redo`. Require true and unchanged redo entry. | Existing bodies query counts or peeks after undo, and only check `can_redo` when the stack starts empty. |

## Allocator and capacity audit

The Command stack performs **no allocation**: storage is caller-provided arrays, and the implementation calls no allocator. Confirmed missing allocator tests: **0**. Do not add allocator-failure rows for this module. Zero-capacity history destinations are operation failures, not allocation failures. CMD-C04 corrects an existing test body whose current expectation allows a successful callback with no undo record; CMD-C05 specifies the corresponding undo-side preflight and history preservation.

## History consistency contract

The existing `command.md` described zero-capacity redo during undo as provisional CMD-10. Parent direction resolves it: the operation should return `FT_ERR_FULL` before invoking the undo callback and leave the undo entry and model intact; this resolved case is specified by CMD-C05.

Callbacks that report failure after partially changing external state are likewise outside the stack's rollback guarantee: the stack can restore the action record but cannot reverse arbitrary callback side effects. Proposed failure tests use callbacks that return before changing the model.

## Count

**Count.** Six ordinary missing cases and three existing bodies to strengthen or correct. CMD-C05 resolves the prior CMD-10 hold. Clear and storage cases are in the [storage follow-up](command_storage_followup.md).
