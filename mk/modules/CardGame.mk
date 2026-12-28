CardGame_TARGET := CardGame.a
CardGame_DEBUG_TARGET := CardGame_debug.a
CardGame_FEATURES := CardGame/Card CardGame/Deck CardGame/Board CardGame/Effect CardGame/Choice CardGame/Turn CardGame/Trigger CardGame/Replay CardGame/Scripting

CardGame/Card_TESTS := test_card_game_collection,test_card_game_usage,test_card_game_random
CardGame/Card_SOURCES := card_game_card_collection.cpp
CardGame/Card_HEADERS := collection.hpp limits.hpp rng.hpp

CardGame/Deck_TESTS := test_card_game_deck,test_card_game_format
CardGame/Deck_SOURCES := card_game_deck_code.cpp card_game_deck_format.cpp
CardGame/Deck_HEADERS := deck_code.hpp format.hpp
CardGame/Deck_DEPENDS := CardGame/Card
CardGame/Deck_LIBS := Crypto Encoding

CardGame/Board_TESTS := test_card_game_zone,test_card_game_ordered
CardGame/Board_SOURCES := card_game_board_ordered_zone.cpp card_game_board_zone_store.cpp
CardGame/Board_HEADERS := ordered_zone.hpp zone_store.hpp
CardGame/Board_DEPENDS := CardGame/Card

CardGame/Effect_TESTS := test_card_game_resource,test_card_game_allowance
CardGame/Effect_SOURCES := card_game_effect_allowances.cpp card_game_effect_resources_core.cpp card_game_effect_resources_payment.cpp card_game_effect_resources_snapshot.cpp card_game_effect_resources_units.cpp card_game_effect_usage_limits.cpp
CardGame/Effect_HEADERS := resources.hpp usage_limits.hpp
CardGame/Effect_DEPENDS := CardGame/Card

CardGame/Choice_TESTS := test_card_game_choice
CardGame/Choice_SOURCES := card_game_choice_choices.cpp
CardGame/Choice_HEADERS := choices.hpp
CardGame/Choice_DEPENDS := CardGame/Card

CardGame/Turn_TESTS := test_card_game_engine,test_card_game_draw,test_card_game_command
CardGame/Turn_SOURCES := card_game_turn_commands.cpp card_game_turn_core.cpp card_game_turn_decks.cpp card_game_turn_delta.cpp card_game_turn_events.cpp card_game_turn_match.cpp card_game_turn_modifiers_combat.cpp card_game_turn_player_zones.cpp card_game_turn_registration.cpp card_game_turn_snapshot.cpp card_game_turn_zones.cpp
CardGame/Turn_HEADERS := card_game.hpp card_game_turn_internal.hpp
CardGame/Turn_DEPENDS := CardGame/Board CardGame/Choice CardGame/Deck CardGame/Effect

CardGame/Trigger_TESTS := test_card_game_resolution
CardGame/Trigger_SOURCES := card_game_trigger_resolution_stack.cpp
CardGame/Trigger_HEADERS := resolution_stack.hpp
CardGame/Trigger_DEPENDS := CardGame/Turn

CardGame/Replay_TESTS := test_card_game_replay,test_card_game_simulation
CardGame/Replay_SOURCES := card_game_replay.cpp
CardGame/Replay_HEADERS := replay.hpp
CardGame/Replay_DEPENDS := CardGame/Turn
CardGame/Replay_LIBS := File Observability RNG

CardGame/Scripting_TESTS := test_card_game_script
CardGame/Scripting_SOURCES := card_game_scripting_script_bridge.cpp
CardGame/Scripting_HEADERS := script_bridge.hpp
CardGame/Scripting_DEPENDS := CardGame/Turn
CardGame/Scripting_LIBS := Scripting

CardGame_SOURCES := $(foreach group,$(CardGame_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))

CardGame_HEADERS := $(foreach group,$(CardGame_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
