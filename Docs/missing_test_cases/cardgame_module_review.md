# CardGame regression test tracker

**990 of 990 planned cases implemented.** The six follow-up checklists account for 985 cases. Five earlier lifecycle cases appear below. All seven planned corrections to existing tests were made.

| Scope | Planned | Implemented | Partial | Missing |
|---|---:|---:|---:|---:|
| Lifecycle and ownership | 707 | 707 | 0 | 0 |
| Ordinary regressions | 283 | 283 | 0 | 0 |
| **Total** | **990** | **990** | **0** | **0** |

## Earlier lifecycle cases

| Case | Status | Evidence |
|---|---|---|
| [CARDGAME-L04a](dumb_cardgame_followup.md) | IMPLEMENTED | [Default destroy](../../Test/Test/test_card_game_engine_transfer_guards.cpp) checks two successful calls, an uninitialized move-source guard and subsequent initialization. |
| [CG-LIFE-01](cardgame.md) | IMPLEMENTED | [Live self-move](../../Test/Test/test_card_game_engine_transfer_guards.cpp) preserves the hash and draws the original physical card. |
| [CARDGAME-L12a](dumb_cardgame_followup.md) | IMPLEMENTED | [Resolution stack](../../Test/Test/test_card_game_resolution_stack_boundaries.cpp) checks both returns, destroyed state and released storage in `test_card_game_resolution_stack_destroy_twice`. |
| [CARDGAME-L13a](dumb_cardgame_followup.md) | IMPLEMENTED | [Replay](../../Test/Test/test_card_game_replay_guards.cpp) checks both returns, destroyed state and released storage. It also checks zero for `_event_count` in `test_card_game_replay_destroy_twice`. |
| [CARDGAME-L14a](dumb_cardgame_followup.md) | IMPLEMENTED | [Collection](../../Test/Test/test_card_game_collection_engine_boundaries.cpp) checks both returns and destroyed state. It also checks zero for `_set_entry_count` and `_product_count` after the second destroy in `test_card_game_collection_engine_destroy_twice`. |

## Completed follow-up checklists

| Checklist | Implemented | Lifecycle or ownership | Existing tests corrected | Batch evidence |
|---|---:|---:|---:|---|
| [Engine](cardgame_engine_guard_followup.md) | 247 | 247 | 0 | [Guards and moves](cardgame_engine_guard_implementation_batch.md) |
| [Operation buffer and host-intent snapshot](cardgame_engine_buffer_followup.md) | 53 | 49 | 2 | [Buffer](cardgame_buffer_implementation_batch.md) |
| [Format, collection, deck codec and RNG](cardgame_format_collection_followup.md) | 104 | 45 | 1 | [Format and collection](cardgame_format_collection_implementation_batch.md) |
| [Zones, usage, resources and allowances](cardgame_zones_resources_followup.md) | 225 | 216 | 1 | [Zones and ledgers](cardgame_zones_resources_implementation_batch.md) |
| [Replay, choices, resolution and scripting](cardgame_replay_resolution_followup.md) | 342 | 133 | 2 | [Replay](cardgame_replay_implementation_batch.md), [choices and resolution](cardgame_resolution_choice_implementation_batch.md), [script bridge](cardgame_script_bridge_implementation_batch.md) |
| [Snapshot allocation and publication](cardgame_snapshot_fault_followup.md) | 14 | 12 | 1 | [Snapshot and delta](cardgame_snapshot_implementation_batch.md) |
| **Total** | **985** | **702** | **7** | [Existing test names](review_existing_modifications_game_voxel.md#cardgame-7) |

The counts track the original checklist rows. Batch notes identify the test files and document overlapping checks. The seven corrections, extra controls, [159 command history tests](cardgame_engine_guard_implementation_batch.md#command-history-compatibility) and [200 field and retry tests](cardgame_command_fields_implementation_batch.md) do not reduce the outstanding count again. The historical groups CARDGAME-L12 through L14 have separate receiver checks and teardown cases. Count each teardown only in the earlier lifecycle table.

## Verification

The [first 1,000-test batch](game_cardgame_1000_implementation_batch.md) added two planned tests and 400 additional gameplay cases. Two existing tests gained the missing count checks. The [second 1,000-test batch](game_cardgame_second_1000_implementation_batch.md) added 800 supplemental tests for payments, choices, draws and shuffles. The Windows MinGW run passed 6,057 tests across Game, CardGame, scripting and the CMA failure controller. This checkout contains 2,820 CardGame registrations. A passing run measures registered tests only. The Windows signal fixture checks aborts in process and does not verify diagnostic text or native child-process isolation.
