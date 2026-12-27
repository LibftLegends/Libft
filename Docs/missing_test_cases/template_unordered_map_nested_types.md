# Unordered map iterators and mapped proxies

[Template unordered map iterators and proxy draft registrations](template_unordered_nested_drafts.md) are awaiting compilation and execution. The original audit follows.

The [third implementation batch](lifecycle_implementation_batch_2000.md#template_unordered_map_nested_types-44) lists 44 additional Windows-tested cases from this inventory. Consult it before selecting open cases. Separate diagnostic and isolation checks remain open where specified.

Each ID denotes one test registration. In tables with two IDs, register the mutable and const iterator cases separately. U is default-constructed, I is initialized and D is explicitly destroyed. Use live table entries throughout normal iterator operations, and keep the backing table unchanged until the borrower has been discarded.

## Iterator lifecycle

| Mutable ID | Const ID | Independent test case |
|---|---|---|
| UMI-L01 | UCI-L01 | Call the data/occupancy `initialize` overload on I. Require the abort for this overload. |
| UMI-L02 | UCI-L02 | Call `initialize(const&)` on I with a distinct I source. Require the already-initialized abort. |
| UMI-L03 | UCI-L03 | Call `initialize(const&)` on U using a distinct U source. Require the invalid-source abort. |
| UMI-L04 | UCI-L04 | Call `initialize(const&)` on U with a D source. Verify D propagates to the destination. |
| UMI-L05 | UCI-L05 | Call `initialize(rvalue)` on U using a distinct U source. Require the invalid-source abort. |
| UMI-L06 | UCI-L06 | Call `initialize(rvalue)` on U with a D source. Verify D propagates to the destination. |
| UMI-L07 | UCI-L07 | Move from a distinct U source into I. Require the abort identifying the source guard. |
| UMI-L08 | UCI-L08 | Move from I into U. Verify transfer and that the destination becomes usable under the lifecycle contract. |
| UMI-L09 | UCI-L09 | Move from I into D. Verify the destination becomes usable and the source becomes D. |
| UMI-L10 | UCI-L10 | Move from I into a distinct I iterator at a different position. Verify the position transfers and the source becomes D. |
| UMI-L11 | UCI-L11 | Self-move on I. Verify success and unchanged position and state. |
| UMI-L12 | UCI-L12 | Move from D into I. Verify the destination becomes D. |
| UMI-L13 | UCI-L13 | Query `get_error()` on U. Require the abort from the diagnostic method. |
| UMI-L14 | UCI-L14 | Query `get_error()` on D after a live peer of the same specialization sets OUT_OF_RANGE. Verify the D query reads that error. |
| UMI-L15 | UCI-L15 | Dereference U. Require the lifecycle abort. |
| UMI-L16 | UCI-L16 | Dereference D. Require the lifecycle abort. |
| UMI-L17 | UCI-L17 | Call the arrow operator on U. Require the lifecycle abort. |
| UMI-L18 | UCI-L18 | Call the arrow operator on D. Require the lifecycle abort. |
| UMI-L19 | UCI-L19 | Increment U. Require the lifecycle abort. |
| UMI-L20 | UCI-L20 | Increment D. Require the lifecycle abort. |
| UMI-L21 | UCI-L21 | Compare U on the left with I on the right using equality. |
| UMI-L22 | UCI-L22 | Compare D on the left with I on the right using equality. |
| UMI-L23 | UCI-L23 | Compare I on the left with U on the right using equality. |
| UMI-L24 | UCI-L24 | Compare I on the left with D on the right using equality. |
| UMI-L25 | UCI-L25 | Compare U on the left with I on the right using inequality. |
| UMI-L26 | UCI-L26 | Compare D on the left with I on the right using inequality. |
| UMI-L27 | UCI-L27 | Compare I on the left with U on the right using inequality. |
| UMI-L28 | UCI-L28 | Compare I on the left with D on the right using inequality. |
| UMI-L29 | UCI-L29 | Destroy an I iterator at scope exit after a peer sets OUT_OF_RANGE. Verify the iterator's destructor preserves the shared diagnostic. |

L21–L28 require the corresponding operand's lifecycle abort. For U/D source propagation and move postconditions, verify the state through a separate observable lifecycle check. For D cases, use the diagnostic or a guarded operation rather than reading a cleared backing pointer.

Both iterator types lack source validation in the copy/move initialize overloads. Their explicit `move` rejects a fresh destination, omits the self-move guard, and never assigns the destination lifecycle state. These conflict with the lifecycle rules for U destination, D destination, self-move and D-source propagation. Mutable dereference also has a weaker D guard than const dereference and mutable arrow. The listed regressions describe the required behavior after source alignment.

## Iterator results and fallback branches

| Mutable ID | Const ID | Independent test case |
|---|---|---|
| UMI-O01 | UCI-O01 | Increment from one live slot across a hole to the next occupied slot. Verify the position and mapped value. |
| UMI-O02 | UCI-O02 | Increment the last live slot and verify the resulting iterator equals the end. |
| UMI-O03 | UCI-O03 | Increment the end of a nonempty stable table and verify it remains at the end, as implemented. |
| UMI-O04 | UCI-O04 | Compare two initialized endpoints from different simultaneously live maps. Verify equality is false even with equal capacity and index. |
| UMI-O05 | UCI-O05 | Dereference an iterator initialized with null data and non-null occupancy. Verify INVALID_POINTER. |
| UMI-O06 | UCI-O06 | Dereference an iterator initialized with data and null occupancy. Verify the separate INVALID_POINTER branch. |
| UMI-O07 | UCI-O07 | Call arrow on an iterator initialized with null data and non-null occupancy. Verify INVALID_POINTER. |
| UMI-O08 | UCI-O08 | Call arrow on an iterator initialized with data and null occupancy. Verify the separate INVALID_POINTER branch. |
| — | UCI-O09 | Call arrow on an occupied const iterator. Verify the association and address through the const pointer. |

The null-input fallback tests use the public raw-storage initializer with real counterpart storage that stays alive. Do not write to a fallback object. The NOT_FOUND branch for an unoccupied slot cannot be reached through the stable-table iterator setup because initialization and increment skip holes. Keep stale iterator behavior outside the valid-use test schedule.

## Mapped proxy

| ID | Independent test case |
|---|---|
| UMP-O01 | Dereference a valid proxy, update the referenced value and verify the map reads the update. |
| UMP-O02 | Convert a default invalid proxy to a scalar and verify the value-initialized result and original proxy diagnostic. |
| UMP-O03 | With a map-bound invalid proxy returned by a deterministic insertion failure, call arrow and verify INVALID_STATE reaches both proxy and parent. |
| UMP-O04 | With a map-bound invalid proxy, call dereference and verify INVALID_STATE reaches both proxy and parent. |
| UMP-O05 | With a map-bound invalid proxy, assign a value. Verify INVALID_STATE reaches both proxy and parent and the requested key remains absent. |
| UMP-O06 | Convert a map-bound invalid proxy to a scalar without first calling `is_valid()`. Verify the value-initialized result and preserved original failure. |

The current `is_valid()` query clears the parent's diagnostic even when returning false. Resolve this against the proxy error-propagation contract before adding a stable expected behavior. Prior map-level cases own the insertion and acquisition failures themselves. These proxy cases exercise the subsequent operators.

## Existing evidence and fixture corrections

- The iterator test file has a move-initialize-on-I abort for each type. Both pass a temporary from `begin()`, so they provide no evidence for the raw or copy initializer's duplicate-initialize guard. Verify child setup completes before arming the intended abort and assert the guard's diagnostic where the runner supports it.
- The same file reaches successful copy/move initialize from a live source into D, end dereference and arrow errors, and explicit initialized destruction. Its uninitialized- and double-destroy tests check only absence of SIGABRT. Strengthen four existing bodies to assert SUCCESS directly for the respective destroy call, separately per iterator and state.
- The mutable erase regression exercises successful mutable arrow and comparisons. The proxy test file already checks default invalid arrow/dereference, assignment, valid arrow, and conversion of a valid proxy. Its default invalid dereference test writes into the static fallback, which is shared within the specialization. For new cases validate the diagnostic without modifying that fallback.
- Use a constructed object for every lifecycle case. The current generic Windows signal helper catches SIGABRT in-process and discards diagnostic text. Native Windows verification of the actual abort and operation diagnostic belongs in the shared child-fixture work.
