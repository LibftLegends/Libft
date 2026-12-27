#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"

// VMR-O15
FT_TEST(test_voxel_light_section_nonzero_uniform_endpoints)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT(source.is_uniform());
    FT_ASSERT_EQ(0x31U, source.get(0U));
    FT_ASSERT_EQ(0x31U, source.get(4095U));
    return (1);
}

// VMR-O16
FT_TEST(test_voxel_light_section_point_edit_keeps_neighbors)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT(!source.is_uniform());
    FT_ASSERT_EQ(0x31U, source.get(316U));
    FT_ASSERT_EQ(0x7dU, source.get(317U));
    FT_ASSERT_EQ(0x31U, source.get(318U));
    return (1);
}

// VMR-O17
FT_TEST(test_voxel_light_section_repeated_uniform_value)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(1U, 0x31U));
    FT_ASSERT(source.is_uniform());
    FT_ASSERT(source._lights == ft_nullptr);
    return (1);
}

// VMR-O18
FT_TEST(test_voxel_light_section_fill_discards_edits)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(317U, 0x7dU));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.fill(0x22U));
    FT_ASSERT(source.is_uniform());
    FT_ASSERT(source._lights == ft_nullptr);
    FT_ASSERT_EQ(0x22U, source.get(317U));
    return (1);
}

// VMR-O19
FT_TEST(test_voxel_light_section_assign_copies_endpoints)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    uint8_t values[4096] = {};
    values[0] = 4U;
    values[4095] = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_dense(values));
    values[0] = 0U;
    values[4095] = 0U;
    FT_ASSERT(!source.is_uniform());
    FT_ASSERT_EQ(4U, source.get(0U));
    FT_ASSERT_EQ(5U, source.get(4095U));
    return (1);
}

// VML-R07
FT_TEST(test_voxel_light_section_point_allocation_failure)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    g_voxel_light_failure = VOXEL_FAIL_POINT;
    const int32_t result = source.set(1U, 7U);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(source.is_uniform());
    uint16_t index = 0U;
    while (index < 4096U)
    {
        FT_ASSERT_EQ(0x31U, source.get(index));
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set(1U, 7U));
    return (1);
}

// VMR-O20
FT_TEST(test_voxel_light_section_dense_allocation_failure)
{
    voxel_light_section source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(0x31U));
    uint8_t values[4096] = {};
    values[0] = 4U;
    values[4095] = 5U;
    g_voxel_light_failure = VOXEL_FAIL_DENSE;
    const int32_t result = source.assign_dense(values);
    const ft_bool consumed = (g_voxel_light_failure == VOXEL_FAIL_NONE);
    g_voxel_light_failure = VOXEL_FAIL_NONE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(source.is_uniform());
    uint16_t index = 0U;
    while (index < 4096U)
    {
        FT_ASSERT_EQ(0x31U, source.get(index));
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.assign_dense(values));
    return (1);
}

#endif
