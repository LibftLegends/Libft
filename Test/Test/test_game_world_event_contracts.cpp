#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/WorldEvent/world_event.hpp"

FT_TEST(test_game_world_event_retry)
{
    ft_world_trigger event{1,2,4,2,0};
    ft_bool fired = 0;
    int32_t status = FT_ERR_IO;
    auto action = [](void *context, uint64_t) noexcept -> int32_t
    {
        return (*static_cast<int32_t *>(context));
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 3, 4, action, &status, fired));
    FT_ASSERT_EQ(0, fired);
    FT_ASSERT_EQ(FT_ERR_IO, game_trigger(event, 1, 4, action, &status, fired));
    FT_ASSERT_EQ(4U, event.earliest);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 1, 4, action, &status, fired));
    FT_ASSERT_EQ(1, fired);
    FT_ASSERT_EQ(6U, event.earliest);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 1, 5, action, &status, fired));
    FT_ASSERT_EQ(0, fired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 1, UINT64_MAX, action, &status, fired));
    FT_ASSERT_EQ(1, event.exhausted);
    return (1);
}

FT_TEST(test_game_world_event_once)
{
    ft_world_trigger event{};
    ft_bool fired = 0;
    auto action = [](void *, uint64_t) noexcept -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_trigger(event, 0, 0, nullptr, nullptr, fired));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 0, 0, action, nullptr, fired));
    FT_ASSERT_EQ(1, fired);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_trigger(event, 0, 1, action, nullptr, fired));
    FT_ASSERT_EQ(0, fired);
    return (1);
}
