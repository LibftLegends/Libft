# Command regression results

All **28 planned additions** and **three existing corrections** are in [test_command.cpp](../../Test/Test/test_command.cpp). CMD-ST-02 refines CMD-03 and has no separate registration. CMD-C05 resolves the prior CMD-10 question.

## Verification

The full Windows suite including legacy tests passed **17,068/17,068** in `command_all_complete.log`.

The native Windows run passed **38/43** before the fixes and **43/43** afterward. The original implementation failed CMD-C04, CMD-C05, CMD-ST-05, CMD-ST-06 and CMD-ST-10. The production source passed a syntax-only compilation without test-build access. Logs are `command_first.log` and `command_after.log` in `build/regression_20261219`.

Initialization rejects overlapping histories before altering the old bindings. Adjacent spans remain legal. Execute snapshots a borrowed descriptor before callbacks and history shifts. A missing destination capacity returns FT_ERR_FULL before any callback. Failed callbacks preserve the history entry and leave rollback of external callback side effects to the caller.

## Case index

| ID | Change | Registration |
| --- | --- | --- |
| CMD-01 | Added | [`test_command_stack_initialize_null_stack`](../../Test/Test/test_command.cpp#L391) |
| CMD-03 | Added | [`test_command_stack_invalid_rebind_keeps_both_histories`](../../Test/Test/test_command.cpp#L407) |
| CMD-04 | Added | [`test_command_stack_clear_null`](../../Test/Test/test_command.cpp#L438) |
| CMD-05a | Added | [`test_command_stack_can_undo_null`](../../Test/Test/test_command.cpp#L445) |
| CMD-05b | Added | [`test_command_stack_can_redo_null`](../../Test/Test/test_command.cpp#L452) |
| CMD-05c | Added | [`test_command_stack_undo_count_null`](../../Test/Test/test_command.cpp#L459) |
| CMD-05d | Added | [`test_command_stack_redo_count_null`](../../Test/Test/test_command.cpp#L466) |
| CMD-05e | Added | [`test_command_stack_peek_undo_null`](../../Test/Test/test_command.cpp#L473) |
| CMD-05f | Added | [`test_command_stack_peek_redo_null`](../../Test/Test/test_command.cpp#L480) |
| CMD-C01 | Added | [`test_command_stack_execute_failure_preserves_redo_history`](../../Test/Test/test_command.cpp#L858) |
| CMD-C02 | Corrected | [`test_command_stack_undo_failure_restores_undo_entry`](../../Test/Test/test_command.cpp#L294) |
| CMD-C03 | Corrected | [`test_command_stack_redo_failure_restores_redo_entry`](../../Test/Test/test_command.cpp#L366) |
| CMD-C04 | Corrected | [`test_command_stack_execute_reports_full_when_no_undo_capacity`](../../Test/Test/test_command.cpp#L346) |
| CMD-C05 | Added | [`test_command_stack_undo_with_no_redo_capacity_preserves_undo_entry`](../../Test/Test/test_command.cpp#L883) |
| CMD-C06 | Added | [`test_command_stack_can_redo_preserves_top`](../../Test/Test/test_command.cpp#L902) |
| CMD-O01 | Added | [`test_command_stack_execute_rejects_null_action_without_mutation`](../../Test/Test/test_command.cpp#L770) |
| CMD-O02 | Added | [`test_command_stack_execute_rejects_missing_execute_callback`](../../Test/Test/test_command.cpp#L798) |
| CMD-O03 | Added | [`test_command_stack_execute_rejects_missing_undo_callback`](../../Test/Test/test_command.cpp#L828) |
| CMD-S01 | Added | [`test_command_stack_null_stack_execute`](../../Test/Test/test_command.cpp#L487) |
| CMD-S02 | Added | [`test_command_stack_null_stack_undo`](../../Test/Test/test_command.cpp#L499) |
| CMD-S03 | Added | [`test_command_stack_null_stack_redo`](../../Test/Test/test_command.cpp#L506) |
| CMD-ST-01 | Added | [`test_command_stack_rebind_replaces_arrays`](../../Test/Test/test_command.cpp#L513) |
| CMD-ST-03 | Added | [`test_command_stack_null_storage_zero_capacities`](../../Test/Test/test_command.cpp#L546) |
| CMD-ST-04 | Added | [`test_command_stack_initialize_undo_only`](../../Test/Test/test_command.cpp#L560) |
| CMD-ST-05 | Added | [`test_command_stack_same_storage`](../../Test/Test/test_command.cpp#L577) |
| CMD-ST-06 | Added | [`test_command_stack_overlapping_ranges`](../../Test/Test/test_command.cpp#L609) |
| CMD-ST-07 | Added | [`test_command_stack_adjacent_ranges`](../../Test/Test/test_command.cpp#L641) |
| CMD-ST-08 | Added | [`test_command_stack_clear_both_then_reuse`](../../Test/Test/test_command.cpp#L664) |
| CMD-ST-09 | Added | [`test_command_stack_clear_empty_retains_storage`](../../Test/Test/test_command.cpp#L698) |
| CMD-ST-10 | Added | [`test_command_stack_execute_borrowed_oldest_at_capacity`](../../Test/Test/test_command.cpp#L717) |
| CMD-ST-11 | Added | [`test_command_stack_execute_borrowed_redo`](../../Test/Test/test_command.cpp#L745) |
