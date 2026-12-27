# Command stack caller-owned storage and rebinding

[All 28 planned additions and three existing corrections verified](command_implementation_batch.md). The original review below records the planning baseline.

The [Command stack](../../Modules/Command/command.hpp) binds caller-owned arrays and stores actions by value. These [public operations](../../Modules/Command/command_stack.cpp) have no heap ownership or class destructor. The [README](../../Modules/Command/README.md) describes explicit initialization, reset and borrowed action operations. The [registered bodies](../../Test/Test/test_command.cpp) already check basic initialization, full undo history and ordinary callback success and failure. This slice covers independent storage and reset behavior. Use real small command arrays and bounded state-only callbacks.

| ID | Independent case and expected result |
|---|---|
| CMD-ST-01 | Reinitialize an already-used stack with different distinct arrays. Require both counts zero and fresh actions written into the replacement storage. Old arrays stay caller-owned and unchanged by the rebind. |
| CMD-ST-02 | Attempt to rebind an already-used stack with invalid redo storage and positive redo capacity. Require FT_ERR_INVALID_POINTER, original bindings and counts retained, and the previous action still usable. This folds the unchanged-state postcondition into the existing accepted CMD-03 row. |
| CMD-ST-03 | Initialize with both capacities zero and both storage pointers null. Require success with zero counts and no available histories. |
| CMD-ST-04 | Initialize with a positive undo array and zero-capacity null redo storage. Require success. This case verifies the initializer precondition independently of the zero-redo undo outcome. |
| CMD-ST-05 | Supply the exact same writable array for both histories with both capacities positive. Require FT_ERR_INVALID_ARGUMENT and an existing stack left unchanged. Both histories need independent entries for reversible operations. |
| CMD-ST-06 | Supply two ranges with different starts that overlap within one small real array. Require the same ordinary rejection before modifying either range or an existing stack. |
| CMD-ST-07 | Supply adjacent nonoverlapping undo and redo spans in one real caller array. Require success and independent slots, proving a valid shared allocation is allowed when ranges do not overlap. |
| CMD-ST-08 | Fill both histories through normal execute and undo. Clear the stack and verify zero counts, empty peeks and no callback, then accept an ordinary new action using the retained arrays. |
| CMD-ST-09 | Clear an already empty initialized stack. Require unchanged bindings and capacity with zero counts. |
| CMD-ST-10 | Pass an action borrowed from an occupied caller undo slot to execute while that history is full. Verify the newest entry is exactly the action that was invoked, even though shifting history overwrites its original slot. Use two distinct local actions and assert both the executed context and newly stored descriptor. |
| CMD-ST-11 | Pass the analogous valid action from the redo history to execute. Require exact copied descriptor and clearing of redo only after successful operation. |

CMD-ST-02 replaces the fixture specification for CMD-03 without adding another registration. For aliasing an action in CMD-ST-10/11, snapshot its descriptor before mutating history so recording still identifies the callback and context that ran. The proposed overlap validation for CMD-ST-05/06 applies to history storage only. It preserves ordinary separate or adjacent caller buffers.

**Count.** 10 new missing cases (eight setup or reset, two ordinary operations). CMD-ST-02 is a count-neutral fixture refinement. Native Windows execution is pending.
