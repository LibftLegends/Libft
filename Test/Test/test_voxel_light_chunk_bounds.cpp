#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VML-R01
FT_TEST(test_voxel_light_chunk_get_x_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(-1, 17, 5));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O21
FT_TEST(test_voxel_light_chunk_set_x_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(-1, 17, 5, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

// VML-R02
FT_TEST(test_voxel_light_chunk_get_x_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(16, 17, 5));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O24a
FT_TEST(test_voxel_light_chunk_set_x_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(16, 17, 5, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

// VML-R03
FT_TEST(test_voxel_light_chunk_get_y_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(3, -1, 5));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O22
FT_TEST(test_voxel_light_chunk_set_y_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(3, -1, 5, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

// VML-R04
FT_TEST(test_voxel_light_chunk_get_y_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(3, 256, 5));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O24b
FT_TEST(test_voxel_light_chunk_set_y_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(3, 256, 5, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

// VML-R05
FT_TEST(test_voxel_light_chunk_get_z_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(3, 17, -1));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O23
FT_TEST(test_voxel_light_chunk_set_z_below)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(3, 17, -1, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

// VML-R06
FT_TEST(test_voxel_light_chunk_get_z_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(0U, source.get(3, 17, 16));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    return (1);
}

// VMR-O24c
FT_TEST(test_voxel_light_chunk_set_z_above)
{
    voxel_light_chunk source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(3, 17, 5, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.set(3, 17, 16, 7U));
    FT_ASSERT_EQ(0x7dU, source.get(3, 17, 5));
    FT_ASSERT_EQ(0x31U, source.get(0, 0, 0));
    FT_ASSERT_EQ(0x31U, source.get(15, 255, 15));
    return (1);
}

#endif
