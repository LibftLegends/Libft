#include "../test_internal.hpp"
#include "../../Modules/Game/game_buff.hpp"
#include "../../Modules/Game/game_debuff.hpp"
#include "../../Modules/Game/game_resistance.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_game_buff_rejects_negative_id)
{
    game_buff buff;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.initialize());

    buff.set_id(-4);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buff.get_error());

    FT_ASSERT_EQ(0, buff.get_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.get_error());
    FT_ASSERT_EQ(0, buff.get_id());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.get_error());
    return (1);
}

FT_TEST(test_game_buff_duration_addition_rejects_negative)
{
    game_buff buff;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.initialize());

    buff.add_duration(-3);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, buff.get_error());

    FT_ASSERT_EQ(0, buff.get_duration());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.get_error());
    FT_ASSERT_EQ(0, buff.get_duration());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buff.get_error());
    return (1);
}

FT_TEST(test_game_debuff_modifier_updates_apply_deltas)
{
    game_debuff debuff;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debuff.initialize());

    debuff.set_modifier2(5);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debuff.get_error());
    debuff.sub_modifier2(2);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debuff.get_error());
    debuff.add_modifier2(4);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debuff.get_error());

    FT_ASSERT_EQ(7, debuff.get_modifier2());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, debuff.get_error());
    return (1);
}

FT_TEST(test_game_resistance_reset_clears_values)
{
    game_resistance resistance;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.initialize());

    resistance.set_values(25, 10);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());

    FT_ASSERT_EQ(25, resistance.get_percent());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());
    FT_ASSERT_EQ(10, resistance.get_flat());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.reset());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());
    FT_ASSERT_EQ(0, resistance.get_percent());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());
    FT_ASSERT_EQ(0, resistance.get_flat());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resistance.get_error());
    return (1);
}

FT_TEST(test_game_resistance_set_values_copy_values)
{
    game_resistance source;
    game_resistance destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());

    source.set_values(15, 3);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    destination.set_values(source.get_percent(), source.get_flat());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());

    FT_ASSERT_EQ(15, destination.get_percent());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(3, destination.get_flat());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    FT_ASSERT_EQ(15, source.get_percent());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    FT_ASSERT_EQ(3, source.get_flat());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_error());
    return (1);
}
