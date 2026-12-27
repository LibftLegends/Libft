#include "../test_internal.hpp"
#include "../../Modules/Game/game_hooks.hpp"
#include "../../Modules/Game/game_character.hpp"
#include "../../Modules/Game/game_item.hpp"
#include "../../Modules/Game/game_world.hpp"
#include "../../Modules/Game/game_event.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cstdint>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Game/game_achievement.hpp"
#include "../../Modules/Game/game_buff.hpp"
#include "../../Modules/Game/game_crafting.hpp"
#include "../../Modules/Game/game_currency_rate.hpp"
#include "../../Modules/Game/game_debuff.hpp"
#include "../../Modules/Game/game_dialogue_line.hpp"
#include "../../Modules/Game/game_dialogue_script.hpp"
#include "../../Modules/Game/game_dialogue_table.hpp"
#include "../../Modules/Game/game_economy_table.hpp"
#include "../../Modules/Game/game_pathfinding.hpp"
#include "../../Modules/Game/game_price_definition.hpp"
#include "../../Modules/Game/game_quest.hpp"
#include "../../Modules/Game/game_rarity_band.hpp"
#include "../../Modules/Game/game_region_definition.hpp"
#include "../../Modules/Game/game_skill.hpp"
#include "../../Modules/Game/game_upgrade.hpp"
#include "../../Modules/Game/game_vendor_profile.hpp"
#include "../../Modules/Game/game_world_region.hpp"
#include "../../Modules/Game/game_world_registry.hpp"
#include "../../Modules/Game/game_world_replay.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/pair.hpp"
#include "../../Modules/Template/shared_ptr.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_game_hooks_reset_clears_callbacks)
{
    game_hooks hooks;
    game_character character;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, character.initialize());
    game_item item;
    game_world world;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, world.initialize());
    game_event event;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, event.initialize());
    int crafted_invocations;
    int damaged_invocations;
    int event_invocations;

    crafted_invocations = 0;
    damaged_invocations = 0;
    event_invocations = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize());
    hooks.set_on_item_crafted(ft_function<void(game_character&, game_item&)>([&crafted_invocations](game_character &character_ref, game_item &item_ref)
    {
        (void)character_ref;
        (void)item_ref;
        crafted_invocations = crafted_invocations + 1;
        return ;
    }));
    hooks.set_on_character_damaged(ft_function<void(game_character&, int, uint8_t)>([&damaged_invocations](game_character &character_ref, int damage, uint8_t type)
    {
        (void)character_ref;
        (void)damage;
        (void)type;
        damaged_invocations = damaged_invocations + 1;
        return ;
    }));
    hooks.set_on_event_triggered(ft_function<void(game_world&, game_event&)>([&event_invocations](game_world &world_ref, game_event &event_ref)
    {
        (void)world_ref;
        (void)event_ref;
        event_invocations = event_invocations + 1;
        return ;
    }));
    hooks.reset();
    hooks.invoke_on_item_crafted(character, item);
    hooks.invoke_on_character_damaged(character, 7, static_cast<uint8_t>(3));
    hooks.invoke_on_event_triggered(world, event);
    FT_ASSERT_EQ(0, crafted_invocations);
    FT_ASSERT_EQ(0, damaged_invocations);
    FT_ASSERT_EQ(0, event_invocations);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, hooks.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.get_error());
    return (1);
}
