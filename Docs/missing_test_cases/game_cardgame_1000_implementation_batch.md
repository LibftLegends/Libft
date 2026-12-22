# Game and CardGame regression batch

Windows MinGW passed **1,000/1,000 new tests** and **5,057/5,057 combined tests**. The batch adds 998 registrations in 21 new files and two in an existing engine test file. Corrections to older tests are excluded.

## Game

The [Game tracker](game_module_review.md) credits 598 cases. The original review count remains 1,425. Four of the other 827 rows specify public methods that do not exist. Each test has a checklist ID or row number above its registration.

| Checklist | Completed rows | Added |
|---|---|---:|
| [effect skill lifecycle](game_effect_skill_lifecycle_followup.md) | GES-01–81, 84 and 87–116 | 112 |
| [quest achievement](game_quest_achievement_followup.md) | QAG-01–13 and 15–61 | 60 |
| [item lifecycle](game_item_lifecycle_followup.md) | GILF-01–17 | 17 |
| [progress reputation experience](game_progress_reputation_experience_followup.md) | GAME-PRE-001–047, 058–116 and 126–135 | 116 |
| [crafting equipment](game_crafting_equipment_followup.md) | Rows 71–151 and 155–166 | 93 |
| [world spatial](game_world_spatial_followup.md) | GSP-001–118 | 118 |
| [economy atomic](game_economy_atomic_followup.md) | GEA-001–053 | 53 |
| [content economy components](game_content_economy_components_followup.md) | Rows 1–29 | 29 |
| **Total** | | **598** |

- Quest setters now reject inactive source strings and reward vectors before locking. The two destroyed-string regressions failed before the fix. QAG-22 records a safe false result from the mutex query after destruction, correcting the older abort expectation.
- Seven recipe book operations guard inactive receivers before writing outputs. Invalid initial event input leaves the book destroyed and reusable. These changes address 15 failing tests.
- The catalog now checks its state before enabling thread safety. A* and Dijkstra check their owner before using arguments. Three pathfinding fixtures now initialize their other operands. Two older catalog checks now require the guard.
- The expanded run exposed an uninitialized local pathfinder in world route planning. The world now initializes it and propagates the actual search result. The existing route test covers a blocked cell as well as a successful route.

## CardGame

The [CardGame tracker](cardgame_module_review.md) now records all 990 planned cases as implemented.

| Source | New registrations | Evidence |
|---|---:|---|
| [Transfer guards](../../Test/Test/test_card_game_engine_transfer_guards.cpp) | 2 | CARDGAME-L04a and CG-LIFE-01 cover repeated default destruction and populated self-move. |
| [Mulligans](../../Test/Test/test_card_game_engine_mulligan_subsets.cpp) | 128 | Every subset of a six-card hand with zero or five reserve cards. Checks physical IDs, order, random state and opponent isolation. |
| [Combat](../../Test/Test/test_card_game_engine_combat_profiles.cpp) | 128 | Eight attacker profiles by eight defenders under ordered and simultaneous resolution. Checks survivors and modifier ownership after board compaction. |
| [Deck sequences](../../Test/Test/test_card_game_engine_deck_sequences.cpp) | 144 | Every ordered pair of 12 operations. Checks the live state, replica, stale delta rejection and subsequent automatic ID allocation. |
| **Total** | **402** | The 400 gameplay combinations extend the original audit. |

The [replay](../../Test/Test/test_card_game_replay_guards.cpp) and [collection](../../Test/Test/test_card_game_collection_engine_boundaries.cpp) repeated destroy tests now check the missing counts for CARDGAME-L13a and CARDGAME-L14a. These are existing registrations.

Before the delta fix, 137 of 144 operation pairs produced a different replica hash. Applying a delta advanced the automatic ID cursor past explicit card IDs. The replica now preserves the source cursor. Normal allocation still checks for occupied IDs.

## Game test files

- [test_game_buff_effect_contract.cpp](../../Test/Test/test_game_buff_effect_contract.cpp)
- [test_game_debuff_effect_contract.cpp](../../Test/Test/test_game_debuff_effect_contract.cpp)
- [test_game_skill_effect_contract.cpp](../../Test/Test/test_game_skill_effect_contract.cpp)
- [test_game_resistance_effect_contract.cpp](../../Test/Test/test_game_resistance_effect_contract.cpp)
- [test_game_quest_objective_contract.cpp](../../Test/Test/test_game_quest_objective_contract.cpp)
- [test_game_achievement_objective_contract.cpp](../../Test/Test/test_game_achievement_objective_contract.cpp)
- [test_game_goal_objective_contract.cpp](../../Test/Test/test_game_goal_objective_contract.cpp)
- [test_game_progress_tracker_progress_contract.cpp](../../Test/Test/test_game_progress_tracker_progress_contract.cpp)
- [test_game_reputation_progress_contract.cpp](../../Test/Test/test_game_reputation_progress_contract.cpp)
- [test_game_experience_table_progress_contract.cpp](../../Test/Test/test_game_experience_table_progress_contract.cpp)
- [test_game_crafting_craft_contract.cpp](../../Test/Test/test_game_crafting_craft_contract.cpp)
- [test_game_upgrade_craft_contract.cpp](../../Test/Test/test_game_upgrade_craft_contract.cpp)
- [test_game_recipe_book_craft_contract.cpp](../../Test/Test/test_game_recipe_book_craft_contract.cpp)
- [test_game_world_registry_receiver_matrix.cpp](../../Test/Test/test_game_world_registry_receiver_matrix.cpp)
- [test_game_pathfinding_receiver_matrix.cpp](../../Test/Test/test_game_pathfinding_receiver_matrix.cpp)
- [test_game_economy_table_receiver_matrix.cpp](../../Test/Test/test_game_economy_table_receiver_matrix.cpp)
- [test_game_data_catalog_receiver_matrix.cpp](../../Test/Test/test_game_data_catalog_receiver_matrix.cpp)
- [test_game_item_transfer_contract.cpp](../../Test/Test/test_game_item_transfer_contract.cpp)

## Verification scope

The combined filter was `test_game_,test_card_game_,test_scripting_,test_cma_failure_controller_`. The first combined run reported a voxel file reopen failure and stopped at world route planning. After the route fix, the complete selection passed with TMP and TEMP under the Libft build directory. The file reopen failure did not recur and its cause is unconfirmed. The six changed production files passed strict syntax checks without test flags.

The Windows abort fixture checks signals in process. It cannot confirm diagnostic text or child-process isolation. These runs cover the named filters only.
