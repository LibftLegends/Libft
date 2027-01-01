Game_TARGET := Game.a
Game_DEBUG_TARGET := Game_debug.a
Game_FEATURES := Game/Inventory Game/Crafting Game/Equipment Game/Economy Game/Combat Game/Skill Game/Effect Game/Quest Game/Dialogue Game/Achievement Game/Progression Game/Character Game/Event Game/Save Game/Terrain Game/World Game/Session Game/Combat2D Game/Projectile Game/Feedback Game/Level Game/Checkpoint Game/Interaction Game/Consequences Game/Faction Game/WorldEvent Game/Spawn Game/Survival Game/Ability Game/Discovery Game/SaveMigration

Game/Inventory_TESTS := test_game_inventory,test_game_item,test_inventory_
Game/Inventory_SOURCES := game_inventory.cpp game_inventory_item.cpp
Game/Inventory_HEADERS := inventory.hpp item.hpp

Game/Crafting_TESTS := test_game_craft,test_game_recipe,test_game_data_catalog,test_prepared_craft,test_recipe_book,test_data_catalog
Game/Crafting_SOURCES := game_crafting.cpp game_crafting_data_catalog.cpp game_crafting_recipe_book.cpp
Game/Crafting_HEADERS := crafting.hpp data_catalog.hpp recipe_book.hpp
Game/Crafting_DEPENDS := Game/Inventory
Game/Crafting_LIBS := Buffer

Game/Equipment_TESTS := test_game_equipment,test_game_loadout
Game/Equipment_SOURCES := game_equipment.cpp
Game/Equipment_HEADERS := equipment.hpp
Game/Equipment_DEPENDS := Game/Inventory

Game/Economy_TESTS := test_game_economy,test_game_vendor,test_game_price,test_game_currency,test_game_rarity,test_currency_,test_price_,test_economy_,test_vendor_,test_rarity_
Game/Economy_SOURCES := game_economy_currency_rate.cpp game_economy_table.cpp game_economy_price_definition.cpp game_economy_rarity_band.cpp game_economy_vendor_profile.cpp
Game/Economy_HEADERS := currency_rate.hpp economy_table.hpp price_definition.hpp rarity_band.hpp vendor_profile.hpp

Game/Combat_TESTS := test_game_resistance
Game/Combat_SOURCES := game_combat_resistance.cpp
Game/Combat_HEADERS := resistance.hpp

Game/Skill_TESTS := test_game_skill
Game/Skill_SOURCES := game_skill.cpp
Game/Skill_HEADERS := skill.hpp

Game/Effect_TESTS := test_game_buff,test_game_debuff
Game/Effect_SOURCES := game_effect_buff.cpp game_effect_debuff.cpp
Game/Effect_HEADERS := buff.hpp debuff.hpp

Game/Quest_TESTS := test_game_quest,test_game_goal,test_goal_
Game/Quest_SOURCES := game_quest.cpp
Game/Quest_HEADERS := quest.hpp
Game/Quest_DEPENDS := Game/Inventory

Game/Dialogue_TESTS := test_game_dialogue,test_dialogue_
Game/Dialogue_SOURCES := game_dialogue_line.cpp game_dialogue_script.cpp game_dialogue_table.cpp
Game/Dialogue_HEADERS := dialogue_line.hpp dialogue_script.hpp dialogue_table.hpp

Game/Achievement_TESTS := test_game_achievement,test_achievement_
Game/Achievement_SOURCES := game_achievement.cpp
Game/Achievement_HEADERS := achievement.hpp

Game/Progression_TESTS := test_game_progress,test_game_upgrade,test_game_experience,test_game_reputation,test_experience_
Game/Progression_SOURCES := game_progression_experience_table.cpp game_progression_progress_tracker.cpp game_progression_reputation.cpp game_progression_upgrade.cpp
Game/Progression_HEADERS := experience_table.hpp progress_tracker.hpp reputation.hpp upgrade.hpp
Game/Progression_DEPENDS := Game/Achievement Game/Quest

Game/Character_TESTS := test_game_character
Game/Character_SOURCES := game_character_add_remove.cpp game_character_constructor.cpp game_character_getters_setters.cpp game_character_metrics.cpp game_character_misc.cpp game_character_save_load.cpp game_character_snapshot.cpp
Game/Character_HEADERS := character.hpp character_snapshot.hpp
Game/Character_DEPENDS := Game/Combat Game/Effect Game/Equipment Game/Progression Game/Skill
Game/Character_LIBS := Advanced JSon Observability

Game/Event_TESTS := test_game_event,test_event_
Game/Event_SOURCES := game_event.cpp game_event_scheduler.cpp game_event_scheduler_telemetry.cpp
Game/Event_HEADERS := event.hpp event_scheduler.hpp event_scheduler_telemetry.hpp
Game/Event_LIBS := Advanced JSon Observability

Game/Save_TESTS := test_serialize_character,test_serialize_inventory,test_serialize_equipment,test_serialize_quest,test_game_character_save,test_game_character_load
Game/Save_SOURCES := game_save_load.cpp game_save.cpp
Game/Save_HEADERS := save.hpp
Game/Save_DEPENDS := Game/Character

Game/Terrain_TESTS := test_game_voxel,test_game_delta,test_game_block
Game/Terrain_SOURCES := game_terrain_block_edit_op.cpp game_terrain_voxel_chunk.cpp game_terrain_voxel_region.cpp game_terrain_world_delta.cpp
Game/Terrain_HEADERS := block_edit_op.hpp voxel_chunk.hpp voxel_region.hpp world_delta.hpp
Game/Terrain_LIBS := Buffer File Geometry Math Observability RNG

Game/World_TESTS := test_game_world,test_game_region,test_world_,test_game_spatial
Game/World_SOURCES := game_world_region_definition.cpp game_world.cpp game_world_region.cpp game_world_registry.cpp game_world_replay.cpp
Game/World_HEADERS := region_backend.hpp region_definition.hpp world.hpp world_region.hpp world_registry.hpp world_replay.hpp
Game/World_DEPENDS := AI/Pathfinding Game/Crafting Game/Dialogue Game/Economy Game/Event Game/Save Game/Terrain
Game/World_LIBS := Compression Encryption Networking Parser Storage Threading

Game/Session_TESTS := test_game_server,test_game_runtime,test_game_state,test_game_hooks,test_game_script
Game/Session_SOURCES := game_session_hooks.cpp game_session_scripting_bridge.cpp game_session_server.cpp game_session_state.cpp
Game/Session_HEADERS := hooks.hpp scripting_bridge.hpp server.hpp state.hpp
Game/Session_DEPENDS := Game/World
Game/Session_LIBS := Scripting

Game/Combat2D_TESTS := test_game_combat2d_
Game/Combat2D_DEPENDS := Physics/TileCollision
Game/Combat2D_SOURCES := game_combat2d.cpp
Game/Combat2D_HEADERS := combat2d.hpp

Game/Projectile_TESTS := test_game_projectile_
Game/Projectile_DEPENDS := Physics/TileCollision
Game/Projectile_SOURCES := game_projectile.cpp
Game/Projectile_HEADERS := projectile.hpp

Game/Feedback_TESTS := test_game_feedback_
Game/Feedback_SOURCES := game_feedback.cpp
Game/Feedback_HEADERS := feedback.hpp

Game/Level_TESTS := test_game_level_
Game/Level_DEPENDS := Graphics/Tilemap
Game/Level_SOURCES := game_level.cpp
Game/Level_HEADERS := level.hpp

Game/Checkpoint_TESTS := test_game_checkpoint_
Game/Checkpoint_DEPENDS := Game/Level Physics/Platformer
Game/Checkpoint_SOURCES := game_checkpoint.cpp
Game/Checkpoint_HEADERS := checkpoint.hpp

Game/Interaction_TESTS := test_game_interaction_
Game/Interaction_SOURCES := game_interaction.cpp
Game/Interaction_HEADERS := interaction.hpp

Game/Consequences_TESTS := test_game_consequences_
Game/Consequences_SOURCES := game_consequences.cpp
Game/Consequences_HEADERS := consequences.hpp

Game/Faction_TESTS := test_game_faction_
Game/Faction_SOURCES := game_faction.cpp
Game/Faction_HEADERS := faction.hpp

Game/WorldEvent_TESTS := test_game_world_event_
Game/WorldEvent_SOURCES := game_world_event.cpp
Game/WorldEvent_HEADERS := world_event.hpp

Game/Spawn_TESTS := test_game_spawn_
Game/Spawn_SOURCES := game_spawn.cpp
Game/Spawn_HEADERS := spawn.hpp

Game/Survival_TESTS := test_game_survival_
Game/Survival_DEPENDS := AI/Needs
Game/Survival_SOURCES := game_survival.cpp
Game/Survival_HEADERS := survival.hpp

Game/Ability_TESTS := test_game_ability_
Game/Ability_SOURCES := game_ability.cpp
Game/Ability_HEADERS := ability.hpp

Game/Discovery_TESTS := test_game_discovery_
Game/Discovery_SOURCES := game_discovery.cpp
Game/Discovery_HEADERS := discovery.hpp

Game/SaveMigration_TESTS := test_game_save_migration_
Game/SaveMigration_SOURCES := game_save_migration.cpp
Game/SaveMigration_HEADERS := save_migration.hpp

Game_SOURCES := $(foreach group,$(Game_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))

Game_HEADERS := $(foreach group,$(Game_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
