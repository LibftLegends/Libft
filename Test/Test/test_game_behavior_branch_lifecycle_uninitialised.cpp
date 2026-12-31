#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_behavior_tree.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_game_lifecycle_helpers.hpp"

FT_TEST(test_game_behavior_selector_tick_uninitialised_aborts)
{
    game_behavior_selector value;
    game_behavior_context context;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.tick(context);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_behavior_sequence_tick_uninitialised_aborts)
{
    game_behavior_sequence value;
    game_behavior_context context;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.tick(context);
        return ;
    }));
    return (1);
}
