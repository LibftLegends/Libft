#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Physics/Destruction/destruction.hpp"

FT_TEST(test_physics_destruction_break_retry)
{
    ft_breakable tile{1,8,2};
    int32_t status = FT_ERR_IO;
    auto remove = [](void *context, const ft_breakable &) noexcept -> int32_t
    {
        return (*static_cast<int32_t *>(context));
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, damage_terrain(tile,4,remove,&status));
    FT_ASSERT_EQ(FT_ERR_IO, damage_terrain(tile,4,remove,&status));
    FT_ASSERT_EQ(4U, tile.durability);
    status = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, damage_terrain(tile,8,remove,&status));
    FT_ASSERT_EQ(0U, tile.durability);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, damage_terrain(tile,8,remove,&status));
    return (1);
}

FT_TEST(test_physics_destruction_invalid)
{
    ft_breakable tile{1,8,2};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, damage_terrain(tile,1,nullptr,nullptr));
    FT_ASSERT_EQ(8U, tile.durability);
    return (1);
}
