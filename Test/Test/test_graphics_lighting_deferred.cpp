#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Lighting/deferred.hpp"

FT_TEST(test_graphics_lighting_deferred_validation)
{
    ft_deferred_light light{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_validate_pass(light));
    light.light.toward_light.z = 1;
    light.radius = 9;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, lighting_validate_pass(light));
    light.radius = 8;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, lighting_validate_pass(light));
    light.bias = -1.0F;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, lighting_validate_pass(light));
    return (1);
}
