#include "test_lifecycle_guard_fixture.hpp"

#ifdef GAME_USE_VOXEL_REGION_BACKEND
#include "../../Modules/Voxel/voxel_lighting.hpp"
#include "../../Modules/Voxel/voxel_api.hpp"
#include "../../Modules/Voxel/voxel_shadow.hpp"
#include <cmath>

struct shadow_probe
{
    int32_t surface;
    uint32_t calls;
};

static ft_bool shadow_surface(void *data, int32_t, int32_t height, int32_t) noexcept
{
    shadow_probe *probe = static_cast<shadow_probe *>(data);
    probe->calls++;
    return (height == probe->surface);
}

// VMR-O10
FT_TEST(test_voxel_shadow_solid_start)
{
    shadow_probe probe = {10, 0U};
    int32_t result = -70;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_shadow_find_receiver(0, 10, 0, 0, shadow_surface, &probe, &result));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(10, result);
    return (1);
}

// VMR-O11
FT_TEST(test_voxel_shadow_air_start)
{
    shadow_probe probe = {9, 0U};
    int32_t result = -70;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, voxel_shadow_find_receiver(0, 10, 0, 0, shadow_surface, &probe, &result));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(-70, result);
    return (1);
}

// VMR-O12
FT_TEST(test_voxel_shadow_last_surface)
{
    shadow_probe probe = {7, 0U};
    int32_t result = -70;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_shadow_find_receiver(0, 10, 0, 3, shadow_surface, &probe, &result));
    FT_ASSERT_EQ(4U, probe.calls);
    FT_ASSERT_EQ(7, result);
    return (1);
}

// VMR-O13
FT_TEST(test_voxel_shadow_negative_height_fade)
{
    FT_ASSERT_EQ(FP_ZERO, std::fpclassify(voxel_shadow_height_fade(5.0, 3, -1.0)));
    return (1);
}

#endif
