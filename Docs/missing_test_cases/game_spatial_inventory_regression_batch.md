# Game regression results

**Final Windows result**  All 16,136 registered tests passed in the unfiltered MinGW run on 2026-12-20. The previous Windows suite had 14,836 registrations. Full runs include the older tests. The [registration audit](#windows-registration-audit) explains the difference between source and executable totals.

| Scope | Cases |
|---|---:|
| Planned Game cases added in this batch | 766 |
| Supplemental registrations added in this batch | 534 |
| **Net additions** | **1,300** |
| Earlier planned cases across two batches | 655 |
| **Game plan completed** | **1,421 of 1,425** |

The four remaining [resistance cases](game_effect_skill_lifecycle_followup.md) are GES-82, GES-83, GES-85 and GES-86. The public API lacks the required lock and unlock methods.

The [lifecycle contract](../../AGENTS.md#L143) requires a prepared output for a value update. Economy fetch operations preserve the destination mutex. Callers must initialize the output before fetching, including after destruction. Explicit [copy and move initialization](../../AGENTS.md#L172) have separate destination rules.

## Initial spatial, inventory and item tests

The first 360 new registrations passed in a Windows MinGW selection of 3,581 tests including both pathfinding thread tests. The [Game tracker](game_module_review.md) credits 108 original cases from that group. The other 252 expand coverage beyond the checklist.

| Source | New | Original scope | Verification |
|---|---:|---|---|
| [World and registry](../../Test/Test/test_game_world_registry_spatial_operands.cpp) | 23 | [GSP-119 to 139 and 154 to 155](game_world_spatial_followup.md) | Destroyed diagnostics, inactive inputs, preservation of live regions and reinitialization of copy destinations |
| [Pathfinding operands](../../Test/Test/test_game_pathfinding_spatial_operands.cpp) | 14 | [GSP-140 to 153](game_world_spatial_followup.md) | Inactive listener, graph, grid and output vectors. Sentinel values detect mutation before abort. |
| [Dynamic routes](../../Test/Test/test_game_pathfinding_route_edits.cpp) | 192 | Supplemental | Every intermediate obstacle layout on a 3 by 3 plane and a 2 by 2 by 2 cube. Each case checks initial A*, toggles every intermediate cell with a listener, restores without notification and compares paths with breadth-first search. |
| [Inventory revisions](../../Test/Test/test_game_inventory_revision_wire.cpp) | 67 | [GIP-01 to 07](game_item_inventory_persistence_followup.md) and 60 supplemental | Legacy and malformed saves, exact unsigned limits, decimal writer, powers of ten, zero padding and invalid characters at twenty positions |
| [Items and modifiers](../../Test/Test/test_game_item_operand_guards.cpp) | 64 | [GILA-01 to 64](game_item_lifecycle_followup.md) | Destroyed owners, inactive modifier inputs, copied outputs, fresh instance IDs, mutex allocation and retry |

## Fixes and existing tests

- The initial spatial run passed 22 of 37. The fixes check region arguments before changing existing data, validate search inputs before clearing output and check the listener before toggling an obstacle. All 37 passed after the fixes.
- The initial item run failed 52 of 64. Item and modifier access now checks lifecycle state before using data or locking. The 44 existing item fixtures include 36 corrected expectations and eight object overloads with live supporting arguments. The [existing registration tracker](../review_checkpoint_existing_registrations.md) lists the updated names.
- The [voxel storage test](../../Test/Test/test_game_voxel_region.cpp) uses a replacement that exceeds the original path buffer even with a long temporary directory. It restores the allocation limit before assertions and retries the same assignment.
- The [pathfinding thread tests](../../Test/Test/test_pathfinding_thread_safety.cpp) signal timed-out workers to stop and wait for them before releasing shared state. The original timeout still fails the test.

The Windows lifecycle fixture observes abort signals in process. Exact diagnostic wording and native child-process isolation remain unverified. The selected run is separate from the unfiltered library run.

## Behavior, dialogue, hooks and scripting

All 104 [GBED cases](game_behavior_events_dialogue_followup.md) passed in the combined 6,653-test run. This brings the session total to 464 registrations, including 212 planned Game cases.

| Source | IDs | New | Checks |
|---|---|---:|---|
| [Registration and events](../../Test/Test/test_game_behavior_contract_registration.cpp) | 01 to 17 | 17 | Lookup destinations, inactive sources, event handles and pointees, unchanged scheduling telemetry |
| [Hook arguments](../../Test/Test/test_game_hooks_contract_operands.cpp) | 18 to 44 | 27 | Callback suppression, metadata fields and clearing stale diagnostics after an unmatched invocation |
| [Script arguments](../../Test/Test/test_game_script_bridge_contract_operands.cpp) | 45 to 76 | 32 | Execution, callback registration, context state and variables |
| [Profile and dialogue values](../../Test/Test/test_game_dialogue_contract_operands.cpp) | 77 to 104 | 28 | Active supporting inputs, rejected strings and collections, preservation of existing identifiers |

The configured dialogue line initializer requires an active receiver, so the existing retrieval test keeps its initial setup. Other fixtures now prepare live vectors, empty handles and callback arguments. Two older inventory tests now initialize their heavy items. Five older template registrations were restored by migrating the shared-pointer setup, initializing containers and checking errors at the operation that produced them.

The unfiltered Windows build passed 15,241 tests at the 405-test checkpoint. This includes the original registered tests and all test source files in the local MinGW build. Conditional registrations depend on platform and enabled features.

## Runtime arguments and item transfers

The 76 [runtime cases](game_runtime_argument_followup.md) brought planned coverage to 943 of 1,425. Another 78 tests exercise ownership transitions and reuse. This brings the session to 618 new tests, including 288 planned cases.

| Source | Scope | New |
|---|---|---:|
| [State and runtime](../../Test/Test/test_game_state_runtime_inputs.cpp) | GAME-RARG-01 to 48 | 48 |
| [World snapshots](../../Test/Test/test_game_world_snapshot_operands.cpp) | GAME-RARG-49 to 76 | 28 |
| [State transitions](../../Test/Test/test_game_runtime_state_transitions.cpp) | Reuse and transfer across ten types | 30 |
| [Item and modifier transfers](../../Test/Test/test_game_item_transfer_reuse.cpp) | Transfer methods, mutexes and source reuse | 48 |

Initially 52 of the 76 input tests failed. Twelve loads cleared queued events before rejecting an inactive character or inventory. Runtime entry points now inspect operand lifecycle states before touching live data. Read-only state accessors support these checks. Two existing add_character fixtures now prepare a valid argument. Reinitializing a moved-from item exposed live nested modifiers. The transfer paths now retire nested objects and release mutexes during cleanup.

The preceding unfiltered Windows run passed 15,300 tests. The forced rebuild and unfiltered run with the runtime additions passed 15,454 tests. Windows abort checks verify the signal and observable state. They do not compare diagnostic text.

## Economy, runtime owners and world transfers

The combined Game, CardGame and related selection passed 6,912 tests. This group adds 99 tests and brings the session to 717 new registrations, including 379 planned cases.

| Source | Scope | New |
|---|---|---:|
| [Economy guards](../../Test/Test/test_game_economy_guard_arguments.cpp) | GEA-054 to 095 except the four map allocation cases | 38 |
| [Economy failure recovery](../../Test/Test/test_game_economy_failure_recovery.cpp) | GEA-078, 081, 084, 087 and 096 to 099 | 8 |
| [World acquisition](../../Test/Test/test_game_world_acquisition_cleanup.cpp) | GAME-CORE-W27 and GWO-01 to 24 and 27 | 26 |
| [World transfer](../../Test/Test/test_game_world_transfer_locks.cpp) | GWO-25 and 26 plus the eight remaining component locks | 10 |
| [Core transfers](../../Test/Test/test_game_core_owner_transfers.cpp) | GAME-CORE-S01 to S10, T01 to T04 and C01 to C03 | 17 |

A forced lock error exposed late argument checks in catalog and economy operations. Both now validate inputs before acquiring the owner lock. An inactive economy table retains its state on destroy. Two old catalog fixtures already required the expected signal. The renamed economy cleanup test now checks the state too.

All 25 world allocation failures released their allocations. Originally all ten component lock failures incorrectly reported a successful move. The corrected transfer retains the source until every reference is ready. A failed move releases only staged references and permits a retry. Constructing another world also preserves an existing sibling diagnostic.

## Earlier economy tests and progression failures

The first unfiltered run after the economy changes stopped in test_economy_table_initialize_copy. The [lifecycle contract](../../AGENTS.md#L143) requires initialization before a value update. Vendor fetch uses copy_values and preserves the existing mutex. It now requires an active destination like the other three fetch methods. Legacy tests prepare each output including after destroy. The old lifecycle transition fixture now initializes the table before calling get_error. The focused run passed 557 checks including the older economy and vendor tests.

All 29 remaining [progression cases](game_progress_reputation_experience_followup.md) and five fixture corrections passed in the 7,141-test combined selection. Splitting existing registrations added five independent tests. The session total is 751 new registrations, including 408 planned cases.

| Source | GAME-PRE IDs | New |
|---|---|---:|
| [Progress lifecycle](../../Test/Test/test_game_progress_failure_lifecycle.cpp) | 048, 049, 054 to 057, 117, 118, 124, 125, 140, 141 and 143 to 145 | 15 |
| [Progress storage](../../Test/Test/test_game_progress_failure_storage.cpp) | 050 to 053 and 119 to 123 | 9 |
| [Experience growth](../../Test/Test/test_game_progress_failure_thresholds.cpp) | 136 to 139 and 142 | 5 |
| [Tracker busy operations](../../Test/Test/test_game_progress_tracker_copy.cpp), [experience busy operations](../../Test/Test/test_game_experience_table_lifecycle.cpp) and [reputation copy](../../Test/Test/test_game_reputation_copy_move_errno.cpp) | Additional registrations from separating existing paths | 5 |

A failed tracker initialization now ends in destroyed state. An active lock rejects disable before teardown begins so its caller can still unlock. The three constructors preserve sibling errors. Reallocation tests allocate the original threshold buffer through the same backend that injects the failure. The quest copy fault permits both target maps and the nested achievement goals allocation before denying quest storage.

## Voxel bridge

The preceding unfiltered Windows run passed 15,587 tests, including earlier economy cases. The new [voxel cases](game_voxel_bridge_followup.md) bring the session total to 828 new registrations and 485 planned cases.

| Source | Scope | New |
|---|---|---:|
| [Chunk and region](../../Test/Test/test_game_voxel_chunk_receiver_guards.cpp) | GVB-01 to 46, 55 and 56 | 48 |
| [Sections and buffers](../../Test/Test/test_game_voxel_section_buffer_guards.cpp) | GVB-47 to 54 and 57 to 77 | 29 |

Previously a bad input buffer could erase live section data before the buffer operation aborted. A read-only byte buffer state accessor lets the public entry points reject inactive buffers before acquiring locks or modifying storage. Section queries and serializers check their receivers. The two corrected [destroyed chunk cases](../../Test/Test/test_game_voxel_chunk_destroyed_state.cpp) distinguish reading a destroyed chunk from restoring one.

The combined selection passed 7,478 tests from the project Test directory. An earlier temporary working directory lacked assets for twelve voxel cases. All twelve passed with the normal asset paths.

## Crafting, equipment and recipe books

The unfiltered Windows run passed 15,800 tests. This includes 964 additions in this session, 621 from the original Game audit. The [crafting checklist](game_crafting_equipment_followup.md) now records all 229 cases and the existing receiver correction.

| Source | Scope | New |
|---|---|---:|
| [Overload receivers](../../Test/Test/test_game_crafting_overload_receivers.cpp) | Rows 1 to 39 | 39 |
| [Ingredient receivers](../../Test/Test/test_game_crafting_ingredient_receivers.cpp) | Rows 41 to 70 | 30 |
| [Tag errors](../../Test/Test/test_game_crafting_tag_failures.cpp) | Rows 152 to 154 | 3 |
| [Recipe arguments](../../Test/Test/test_game_crafting_recipe_arguments.cpp) | GCA-01 to 28 | 28 |
| [Transaction arguments](../../Test/Test/test_game_crafting_transaction_arguments.cpp) | GCA-29 to 64 | 36 |

Commit operations now reject inactive owners before they consume prepared work. Queries check their operands before clearing caller data. Ingredient access, equipment, recipe registration and book operations enforce their lifecycle checks. Both existing craft_item abort tests use live input and result objects. Older null-item tests now initialize empty handles, query fixtures initialize their missing-group vectors, and the large invalid equipment slot is beyond EQUIP_OFF_HAND. Slot 3 is a valid leg slot.

## Checkpoint save and restore

The [checkpoint checklist](game_snapshot_fault_followup.md) covers 29 new cases. The [producer tests](../../Test/Test/test_game_character_checkpoint_failures.cpp) cover GSNP-01 through 14 and GSNP-29. The [restore tests](../../Test/Test/test_game_checkpoint_restore_failures.cpp) cover GSNP-15 through 28. After fixes, the combined selection passed all 7,383 tests.

Character saves require an initialized output string. World buffer saves can reinitialize a destroyed output under the owned-buffer contract. The producer validates operands before allocating scratch space. Three test-only selectors simulate allocation exceptions at the initial reserve, skill insertion and subsequent reserve. The allocator controller denies actual output growth.

Inventory and quest loading now handle item allocation failures and report a failed reward insertion. The quest loader stages rewards before replacing them. Inventory teardown releases its item map. The tests check state and recovery at the selected failure sites.

## World delta and inventory

| Source | New | Coverage |
|---|---:|---|
| [World delta](../../Test/Test/test_game_world_delta_owner_states.cpp) | 55 | All remaining [history, batch and channel rows](../missing_test_atomic_census.md#game-world-delta-lifecycle-atomic-reconciliation) |
| [Fresh inventory](../../Test/Test/test_game_inventory_fresh_operations.cpp) | 21 | GI-U01 through GI-U21 |
| [Destroyed inventory](../../Test/Test/test_game_inventory_destroyed_operations.cpp) | 40 | GI-D01 through GI-D36 and GAME-L05 through GAME-L08 |
| [Inventory transitions](../../Test/Test/test_game_inventory_transition_outcomes.cpp) | 22 | Supplemental copy, move, initialization and self-operation checks |
| [Inventory recovery](../../Test/Test/test_game_inventory_failure_recovery.cpp) | 27 | Supplemental allocation, lock, rollback and retry checks |

All 70 selected delta tests and all 361 selected inventory tests passed. The [inventory census](game_inventory.md) records each operation and the [fixture review](game_inventory_fixture_review.md) records 23 corrections and one rename. The Windows guard tests check the abort signal with caller-owned live objects. They do not verify diagnostic text.

Inventory guards now precede staging and preserve caller output on invalid transfers. A failed initialization leaves the inventory destroyed and reusable. Revisioned insertion handles allocation failures when cloning the original items or adding the new one. The five insertion failure cases verify the old quantity, revision and output slot, then retry with the same revision.

## Economy lookups and inventory boundaries

The clean Windows rebuild compiled 1,969 source files and passed 15,994 tests before this final group. The next 142 supplemental registrations bring the net increase to 1,300. The unfiltered run passed 16,129 tests before the last seven cache tests were added. All 999 tests in the combined economy and inventory selection passed.

| Source | New | Coverage |
|---|---:|---|
| [Lookup recovery](../../Test/Test/test_game_economy_table_lookup_recovery.cpp) | 22 | Missing keys, lock failures, retry and reuse of initialized outputs across records |
| [Price locks](../../Test/Test/test_game_price_definition_lock_failures.cpp) | 14 | Reads, writes, copy, move, rvalue initialization and registration |
| [Price diagnostics](../../Test/Test/test_game_price_definition_diagnostics.cpp) | 6 | Sibling lifetime and error propagation through explicit transfers |
| [Record mutexes](../../Test/Test/test_game_economy_record_mutex_recovery.cpp) | 37 | Busy teardown, transfer, wrapper and native allocation failure, diagnostics and retry |
| [Revision limits](../../Test/Test/test_game_inventory_revision_limits.cpp) | 30 | Last increment, exhaustion, unchanged values, reads, cleanup and retry |
| [Request replay](../../Test/Test/test_game_inventory_request_replay.cpp) | 33 | Cache capacity, teardown, early lock failures, parameter conflicts, high bits of IDs, successful and failed requests across restore |

The first price and lookup run exposed 22 failures. Price records now read and write under their optional mutex and registration captures a single coherent record. Copy and move propagate the source diagnostic. Construction and destruction preserve earlier thread-local errors. Record owners reject teardown while a caller holds their mutex so the caller can unlock and retry.

Five inventory limit cases failed initially. Four setters now report revision exhaustion without modifying their fields. Destruction still frees storage and the mutex at the maximum revision and reports the failed increment. A live lock rejects teardown before cleanup starts.

## Windows registration audit

All 1,286 test source files in `Test/Test` appear in the link inputs. The scan found 16,255 textual `FT_TEST` occurrences there. Comparing each file with its object showed 123 source entries without a matching registration and three additional registrations from the [stream lock failure macro](../../Test/Test/test_get_next_line_stream_lock_failure.cpp). Platform and feature guards include POSIX-only tests and tests requiring OpenSSL. The 123 unmatched entries include the literal macro placeholder. The object files contain 16,135 registration functions in that directory. The [runner](../../Test/main.cpp) adds a Windows cleanup test. No test name filters were set for full runs.

The branch had 8,373 source declarations in 1,013 files at `3b8e9271`. It had 14,955 in 1,245 files after the two earlier regression commits at `6bc92bed`. All of those files are still present. The linked binary contains every added registration. There are 1,350 new source names and 50 replaced entries. Those replacements comprise 48 renames and two combined tests split into separate cases. The net increase is 1,300. Repeated historical names count once per registered body. The added names have no collisions.

The 38 modified implementation files passed production syntax checks with the test-only access flag disabled. The branch was built and run with MinGW on Windows. The tests use the project Test directory for fixtures, with successful test output hidden.

After the unfiltered run, both pathfinding thread tests passed three additional runs. A separate Game, CardGame, voxel and related selection passed all 7,950 tests. The 999-test economy and inventory selection passed three more runs from the project Test directory. These repeats add no registrations.
