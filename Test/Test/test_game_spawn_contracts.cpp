#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Spawn/spawn.hpp"

FT_TEST(test_game_spawn_additional_boundaries)
{
    ft_spawn_site site{1,1,1,0};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_despawn(site,UINT64_MAX));
    FT_ASSERT_EQ(1U, site.live);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, game_spawn(site,1,nullptr,nullptr));
    return (1);
}

FT_TEST(test_game_spawn_cycle)
{
    ft_spawn_site site{2,2,5,0};
    auto create = [](void *) noexcept -> int32_t
    {
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_FULL, game_spawn(site, 0, create, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_despawn(site, 10));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_despawn(site, 11));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, game_despawn(site, 12));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, game_spawn(site, 14, create, nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_spawn(site, 15, create, nullptr));
    FT_ASSERT_EQ(20U, site.ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game_spawn(site, 20, create, nullptr));
    FT_ASSERT_EQ(2U, site.live);
    return (1);
}

FT_TEST(test_game_spawn_failure)
{
    ft_spawn_site site{0,2,1,0};
    auto create = [](void *) noexcept -> int32_t
    {
        return (FT_ERR_NO_MEMORY);
    };
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, game_spawn(site, 0, create, nullptr));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, game_spawn(site, UINT64_MAX, create, nullptr));
    FT_ASSERT_EQ(0U, site.live);
    FT_ASSERT_EQ(0U, site.ready);
    return (1);
}
