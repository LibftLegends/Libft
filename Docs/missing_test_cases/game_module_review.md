# Game broader review

**Implementation progress**  The [first batch](game_cardgame_1000_implementation_batch.md) covered 598 planned cases. The [second batch](game_cardgame_second_1000_implementation_batch.md) added 57, bringing the total to 655 of 1,425. Another 766 remain open and four require unavailable resistance APIs. The 143 additional graph tests are tracked separately. QAG-22 checks the safe thread-safety query after teardown. Three pathfinding fixture corrections are complete.

The following table preserves the original review scope. The progress column counts planned Game cases across both batches.

The Game baseline includes 55 world-delta cases and 61 inventory cases. Keep the 23 existing inventory fixture repairs in their [original checklist](game_inventory_fixture_review.md).

| Checklist | New cases | Lifecycle or ownership cases | Existing bodies to correct | Implemented |
|---|---:|---:|---:|---:|
| [Progress tracker, reputation and experience](game_progress_reputation_experience_followup.md) | 145 | 141 | 5 | 116 |
| [Quest, achievement and goal](game_quest_achievement_followup.md) | 60 | 60 | 0 | 60 |
| [Buff, debuff, skill and resistance](game_effect_skill_lifecycle_followup.md) | 116 | 116 | 0 | 112 |
| [Behavior, events, dialogue, hooks and script bridge](game_behavior_events_dialogue_followup.md) | 104 | 102 | 2 | 0 |
| [Core runtime owners](game_core_followup.md) | 44 | 44 | 0 | 26 |
| [Inventory revision persistence](game_item_inventory_persistence_followup.md) | 7 | 0 | 0 | 0 |
| [Runtime lifecycle arguments](game_runtime_argument_followup.md) | 76 | 76 | 2 | 0 |
| [Character checkpoints and persistence faults](game_snapshot_fault_followup.md) | 29 | 18 | 0 | 0 |
| [World spatial APIs](game_world_spatial_followup.md) | 155 | 155 | 3 | 118 |
| [Item and modifier owners](game_item_lifecycle_followup.md) | 81 | 81 | 44 | 17 |
| [World component initialization and transfer](game_world_owner_fault_followup.md) | 27 | 27 | 0 | 0 |
| [Game-side voxel bridge](game_voxel_bridge_followup.md) | 77 | 77 | 2 | 0 |
| [Economy table and catalog arguments](game_economy_atomic_followup.md) | 99 | 95 | 3 | 53 |
| [Catalog and nested definitions](game_content_economy_components_followup.md) | 60 | 60 | 0 | 60 |
| [Crafting, equipment, recipe book and upgrades](game_crafting_equipment_followup.md) | 229 | 213 | 1 | 93 |
| **Additional cases** | **1,309** | **1,265** | **62** | **655** |

The original Game audit identified 1,425 cases, including 1,381 lifecycle or ownership cases and 44 ordinary cases. The economy and content checklists count each receiver, prepared argument, and injected failure separately. The earlier broad case family IDs retain their remaining scope.

The tracker initializes two allocating maps. Failure of its second map currently tears down the first but leaves a fresh parent in U. The checklist requires D and proves that the intended second allocation failed. Progression constructors also reset the class's thread-local error, which can erase a sibling object's diagnostic. Runtime argument cases cover calls where an invalid live object can be discovered only after a world loader starts clearing current game data. The world owner checklist includes failures after earlier components have been acquired. The inventory, equipment and quest restore paths also need precise owner and control-block failure handling.
