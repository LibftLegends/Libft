# Game core runtime follow-up

**Implemented 44/44**  The [second batch](game_cardgame_second_1000_implementation_batch.md) covers W01 through W26. The [current batch](game_spatial_inventory_regression_batch.md) covers W27, S01 to S10, T01 to T04 and C01 to C03. The inventory below describes the original gaps.

Source/body inventory limited to the four core owners `game_world`, `game_server`, `game_state`, and `game_character`. Character save/load/snapshot behavior is excluded (owned by the separate persistence review); `game_world_region`, registry/replay, voxel/content/catalog subsystems, Voxel, and CardGame are also outside this pass.

The legacy Game rows in [`missing_test_case_count.md`](../missing_test_case_count.md#game) primarily cover `game_inventory` and the three Game world-delta classes. `GAME-L09` already records world destroy/reinitialize, repeated destroy and self-move; `GAME-L10` already records server U/D start/run, error access, cleanup and reinitialization. This sidecar adds only distinct core-owner method/state outcomes. Existing bodies were inspected in the `test_game_world*`, `test_game_server*`, `test_game_state*`, and `test_game_character*` groups.

## `game_world`

Every component accessor below has a lifecycle guard in `game_world.cpp`, with mutable and const overloads. Existing world tests assert component access while initialized, but no direct destroyed-receiver accessor assertion was found. Construct a real world, initialize, destroy, then make each one method call in its own abort registration.

| ID | Method / state | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-W01 | nonconst `get_event_scheduler`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_event_scheduler` |
| GAME-CORE-W02 | const `get_event_scheduler`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_event_scheduler_const` |
| GAME-CORE-W03 | nonconst `get_world_registry`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_world_registry` |
| GAME-CORE-W04 | const `get_world_registry`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_world_registry_const` |
| GAME-CORE-W05 | nonconst `get_replay_session`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_replay_session` |
| GAME-CORE-W06 | const `get_replay_session`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_replay_session_const` |
| GAME-CORE-W07 | nonconst `get_economy_table`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_economy_table` |
| GAME-CORE-W08 | const `get_economy_table`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_economy_table_const` |
| GAME-CORE-W09 | nonconst `get_crafting`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_crafting` |
| GAME-CORE-W10 | const `get_crafting`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_crafting_const` |
| GAME-CORE-W11 | nonconst `get_dialogue_table`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_dialogue_table` |
| GAME-CORE-W12 | const `get_dialogue_table`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_dialogue_table_const` |
| GAME-CORE-W13 | nonconst `get_world_region`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_world_region` |
| GAME-CORE-W14 | const `get_world_region`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_world_region_const` |
| GAME-CORE-W15 | nonconst `get_quest`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_quest` |
| GAME-CORE-W16 | const `get_quest`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_quest_const` |
| GAME-CORE-W17 | nonconst `get_vendor_profile`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_vendor_profile` |
| GAME-CORE-W18 | const `get_vendor_profile`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_vendor_profile_const` |
| GAME-CORE-W19 | nonconst `get_upgrade`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_upgrade` |
| GAME-CORE-W20 | const `get_upgrade`, D receiver | Lifecycle abort. | IMPLEMENTED `test_game_world_retired_get_upgrade_const` |
| GAME-CORE-W21 | `schedule_event`, D receiver | With a separately initialized event argument, abort before scheduling. | IMPLEMENTED `test_game_world_retired_schedule_event` |
| GAME-CORE-W22 | `update_events`, D receiver | With initialized shared self and ordinary tick/log arguments, abort before processing. | IMPLEMENTED `test_game_world_retired_update_events` |

`move()` source-state coverage: existing world bodies cover self-move, U-source abort, and an initialized source moved into a fresh destination (`test_game_world_move_transfers_scheduler_state`). No world-level D-source propagation body or live-source-to-D-destination body was found.

| ID | Move source → destination | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-W23 | D → U | Success; destination ends D, source stays D. | IMPLEMENTED `test_game_world_retired_move_d_to_u` |
| GAME-CORE-W24 | D → D | Success; both remain D. | IMPLEMENTED `test_game_world_retired_move_d_to_d` |
| GAME-CORE-W25 | D → I | Existing destination is cleaned; destination ends D; source stays D. | IMPLEMENTED `test_game_world_retired_move_d_to_i` |
| GAME-CORE-W26 | I → D | D destination receives live component handles; source becomes D/empty and destination operations remain usable. | IMPLEMENTED `test_game_world_retired_move_i_to_d` |

Initialization failure site: `game_world::initialize()` allocates its component owners and explicitly tears down partial setup on failure. No focused world initialization allocation-failure/retry body was found. Add one deterministic CMA-limited initialization test targeting the first component-owner allocation; require `FT_ERR_NO_MEMORY`, parent state D, no retained component owner, and successful retry after clearing the limit.

| ID | Failure site | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-W27 | first `game_world` component-owner allocation fails | Exact injected failure; complete partial cleanup; parent D; retry initializes successfully. | IMPLEMENTED `test_game_world_acquisition_event_scheduler_object` |

Count: **27 missing tests**.

## `game_server`

`GAME-L10` covers destroyed `start()`/`run_once()`, error queries, cleanup and reuse. Existing U/D bodies separately cover join/leave callback registration and thread-safety controls. The declarations also expose raw-message callback registration, parsed-message callback registration, and `send_to_client`; no matching U/D body was found. Each uses ordinary initialized arguments (for send, an initialized message string) and one abort call.

| ID | Method / receiver state | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-S01 | `set_message_callback`, U | Lifecycle abort. | IMPLEMENTED `test_game_core_server_set_message_callback_fresh` |
| GAME-CORE-S02 | `set_message_callback`, D | Lifecycle abort. | IMPLEMENTED `test_game_core_server_set_message_callback_destroyed` |
| GAME-CORE-S03 | `set_parsed_message_callback`, U | Lifecycle abort. | IMPLEMENTED `test_game_core_server_set_parsed_message_callback_fresh` |
| GAME-CORE-S04 | `set_parsed_message_callback`, D | Lifecycle abort. | IMPLEMENTED `test_game_core_server_set_parsed_message_callback_destroyed` |
| GAME-CORE-S05 | `send_to_client`, U | Lifecycle abort before transport use. | IMPLEMENTED `test_game_core_server_send_to_client_fresh` |
| GAME-CORE-S06 | `send_to_client`, D | Lifecycle abort before transport use. | IMPLEMENTED `test_game_core_server_send_to_client_destroyed` |
| GAME-CORE-S07 | `move`, D source → U destination | Success; destination D, source remains D. | IMPLEMENTED `test_game_core_server_retired_into_fresh` |
| GAME-CORE-S08 | `move`, D source → D destination | Success; both remain D. | IMPLEMENTED `test_game_core_server_retired_into_destroyed` |
| GAME-CORE-S09 | `move`, D source → I destination | Destination cleanup honored; result D; source remains D. | IMPLEMENTED `test_game_core_server_retired_into_active` |
| GAME-CORE-S10 | `move`, I source → D destination | Successful replacement/transfer; source D and destination retains the source world, client map and auth token. | IMPLEMENTED `test_game_core_server_transfers_client_and_world` |

The move implementation explicitly propagates D sources and allows U/D/I destinations. Current move bodies prove live transfer into U and failure rollback when destination/source locks prevent a transfer; they do not prove D-source propagation or successful live replacement of a D destination.

Count: **10 missing tests**.

## `game_state`

`test_game_state_lifecycle_uninitialised.cpp`, `test_game_state_destroyed_state_additional.cpp`, and `test_game_state_destroyed_state_residual.cpp` contain individual U/D abort probes for the public collection, variable, character, hook, dispatch, and thread-safety operations, plus valid destroyed-state error queries and reinitialization. Existing state movement bodies test live-source transfers and staging/lock failures. No source-D move propagation or live-source → D-destination assertion was found.

| ID | Move source → destination | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-T01 | D → U | Success; destination D; source D. | IMPLEMENTED `test_game_core_state_retired_into_fresh` |
| GAME-CORE-T02 | D → D | Success; both remain D. | IMPLEMENTED `test_game_core_state_retired_into_destroyed` |
| GAME-CORE-T03 | D → I | Initialized destination is cleaned; destination D; source D. | IMPLEMENTED `test_game_core_state_retired_into_active` |
| GAME-CORE-T04 | I → D | Successful transfer of worlds, characters, variables and hooks; source D; destination remains usable. | IMPLEMENTED `test_game_core_state_transfers_collections_and_hooks` |

Count: **4 missing tests**.

## `game_character`

The lifecycle transition tests cover live movement into U/I destinations, source-U abort, source-D propagation into U/I, self-move, thread-safety transfer, allocation/lock failures, retry, and cleanup. The remaining receiver-state pairing is a live source moved into a D destination. `add_skill` validates the lifecycle state of both receiver and its `game_skill` argument; no test was found for a live receiver with a U or D skill argument. Use actual initialized/destroyed skill objects and verify the character's skill map remains unchanged after each abort.

| ID | Method / argument state | Required assertion | Status and registration |
|---|---|---|---|
| GAME-CORE-C01 | `move`, I source → D destination | Success; destination owns source values/components; source D. | IMPLEMENTED `test_game_core_character_transfers_skill_and_stats` |
| GAME-CORE-C02 | `add_skill`, initialized character + U skill | Lifecycle abort at the skill argument guard; character skill map unchanged. | IMPLEMENTED `test_game_core_character_skill_fresh` |
| GAME-CORE-C03 | `add_skill`, initialized character + D skill | Lifecycle abort at the skill argument guard; character skill map unchanged. | IMPLEMENTED `test_game_core_character_skill_destroyed` |

Count: **3 missing tests**.

## Counts and boundaries

- Missing tests: **44** (world 27, server 10, state 4, character 3).
- Existing-body corrections: **0**.
- Retired cases: **0**.
- These are additions beside the existing Game rows; none replaces `GAME-L01`–`GAME-L13` or inventory rows. Persistence and snapshot tests are excluded to avoid overlap with the separate save/load review.
