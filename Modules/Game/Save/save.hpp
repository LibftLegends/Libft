#ifndef GAME_SAVE_HPP
# define GAME_SAVE_HPP

#include "../Character/character.hpp"
#include "../Inventory/inventory.hpp"
#include "../Quest/quest.hpp"
#include "../../Formats/JSon/json.hpp"

json_group *serialize_character(const game_character &character);
json_group *serialize_inventory(const game_inventory &inventory);
json_group *serialize_equipment(const game_character &character);
json_group *serialize_quest(const game_quest &quest);
int32_t deserialize_character(game_character &character, json_group *group);
int32_t deserialize_inventory(game_inventory &inventory, json_group *group);
int32_t deserialize_equipment(game_character &character, json_group *group);
int32_t deserialize_quest(game_quest &quest, json_group *group);
int32_t deserialize_equipment(game_character &character, json_group *group, ft_bool stats_already_applied);

#endif
