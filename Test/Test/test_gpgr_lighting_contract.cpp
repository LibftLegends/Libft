#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_lighting_limits)
{
    ft_directional_light lights[FT_GPU_LIGHT_LIMIT] = {};
    ft_gpu_lighting pass = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate(pass));
    pass.count = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
    pass.lights = lights;
    pass.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, gpu_lighting_validate(pass));
    pass.count = FT_GPU_LIGHT_LIMIT + 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, gpu_lighting_validate(pass));
    pass.count = FT_GPU_LIGHT_LIMIT;
    ft_size_t index = 0U;
    while (index < FT_GPU_LIGHT_LIMIT)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
        lights[index++].toward_light.z = std::numeric_limits<double>::max();
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate(pass));
    return (1);
}

FT_TEST(test_gpgr_lighting_shadow_boundaries)
{
    ft_gpu_texture shadow;
    ft_gpu_lighting pass = {};
    pass.shadow = &shadow;
    pass.receiver_depth = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
    pass.receiver_depth = 1U;
    pass.bias = 255U;
    pass.radius = 4U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate(pass));
    pass.radius = 5U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, gpu_lighting_validate(pass));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, shadow._initialised_state);
    return (1);
}

FT_TEST(test_gpgr_lighting_zero)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.toward_light.z = 0.0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_nan_x)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.toward_light.x = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_inf_y)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.toward_light.y = std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_inf_z)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.toward_light.z = -std::numeric_limits<double>::infinity();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_negative)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.intensity = -0.5;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_nan_power)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.intensity = std::numeric_limits<double>::quiet_NaN();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_power_range)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.intensity = 65536.0;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_maximum)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.intensity = 65535.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_off)
{
    ft_directional_light light = {{0.0, 0.0, 1.0}};
    light.intensity = 0.0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate({&light, 1U}));
    return (1);
}

FT_TEST(test_gpgr_lighting_fresh_canvas_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.illuminate(source, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_lighting_destroyed_canvas_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.illuminate(source, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_lighting_failed_canvas_aborts)
{
    ft_gpu_canvas source;
    ft_gpu_canvas destination;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.illuminate(source, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_lighting_visibility_conflicts)
{
    ft_gpu_texture texture;
    ft_gpu_lighting pass = {};
    pass.visibility = &texture;
    pass.shadow = &texture;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
    pass.shadow = nullptr;
    pass.bias = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
    pass.bias = 0U;
    pass.radius = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_lighting_validate(pass));
    pass.radius = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_lighting_validate(pass));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, texture._initialised_state);
    return (1);
}
