# Second Game and CardGame regression batch

Windows MinGW passed **1,000/1,000** new registrations and **6,057/6,057** in the combined run. Six new files contain 856 registrations. The existing draw policy file contains the other 144 new registrations.

## Coverage

| Source | New tests | What each group verifies |
|---|---:|---|
| [Catalog entries](../../Test/Test/test_game_data_catalog_retired_entries.cpp) | 31 | [Catalog rows 30 to 60](game_content_economy_components_followup.md) cover destroyed item definitions, recipe blueprints, loadout entries and blueprints. |
| [World components](../../Test/Test/test_game_world_retired_components.cpp) | 26 | [Core W01 to W26](game_core_followup.md) cover 20 accessors, two event calls and four move transitions. |
| [Graph paths](../../Test/Test/test_game_pathfinding_route_topology.cpp) | 143 | All 128 subsets of seven directed edges and 15 extra self-loop layouts. Each checks all 16 ordered vertex pairs against Floyd-Warshall distances and verifies every returned step. |
| [Resource payments](../../Test/Test/test_card_game_resources_tag_payment.cpp) | 256 | Eight ownership patterns, eight tag requirements and four amounts. Checks exact allocations, exhausted units, unchanged balances on rejection and isolation between players. |
| [Choice deadlines](../../Test/Test/test_card_game_choices_deadline_mix.cpp) | 256 | Four choices each have four possible states. Checks manual selections, expiry, future deadlines and no deadline across serialization, pending views and default resolution. |
| [Draw policy](../../Test/Test/test_card_game_draw_policy.cpp) | 144 | Four deck sizes, three hand limits, four draw counts and three discard requirements. Checks overflow and empty events in order, hand identities and outstanding discards. |
| [Shuffle streams](../../Test/Test/test_card_game_engine_shuffle_streams.cpp) | 144 | Two players, twelve deck sizes and six seeds. Checks instance conservation, card identity and agreement between caller and engine random streams over three rounds. |

[Game](game_module_review.md) gains 57 planned cases and 143 additional graph cases. [CardGame](cardgame_module_review.md) gains 800 supplemental cases. The original audit counts are unchanged. The [previous batch](game_cardgame_1000_implementation_batch.md) is recorded separately.

## Verification

The focused FT_TEST_NAME_FILTER was `test_game_world_retired_,test_game_item_definition_retired_,test_game_recipe_blueprint_retired_,test_game_loadout_blueprint_retired_,test_game_loadout_entry_retired_,_deadline_mix_,_tag_payment_,_route_topology_,_draw_window_,_shuffle_streams_`. The combined filter was `test_game_,test_card_game_,test_scripting_,test_cma_failure_controller_`. These runs cover the selected registrations only. The Windows abort fixture observes the signal in process. It leaves diagnostic wording and native child-process isolation unverified.
