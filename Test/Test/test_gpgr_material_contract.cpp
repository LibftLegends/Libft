#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Backends/GPGR/ft_gpu_canvas.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_gpgr_material_defaults)
{
    const ft_gpu_material material = {};
    FT_ASSERT(material.texture == nullptr);
    FT_ASSERT(material.program == nullptr);
    FT_ASSERT_EQ(0xffffffffU, material.tint);
    FT_ASSERT_EQ(FT_MATERIAL_OPAQUE, material.mode);
    FT_ASSERT_EQ(128U, material.cutoff);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_material_validate(material));
    return (1);
}

FT_TEST(test_gpgr_material_validation_has_no_resource_side_effects)
{
    ft_gpu_texture texture;
    ft_gpu_shader program;
    ft_gpu_material material = {&texture, &program};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_material_validate(material));
    material.mode = FT_MATERIAL_MASK;
    material.cutoff = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_material_validate(material));
    material.cutoff = 255U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_material_validate(material));
    material.mode = FT_MATERIAL_BLEND;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gpu_material_validate(material));
    material.mode = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, gpu_material_validate(material));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, texture._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, program._initialised_state);
    return (1);
}

FT_TEST(test_gpgr_material_draw_fresh_canvas_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw_material({}, nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_material_draw_destroyed_canvas_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, canvas.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw_material({}, nullptr, 0U);
        return ;
    }));
    return (1);
}

FT_TEST(test_gpgr_material_draw_failed_canvas_aborts)
{
    ft_gpu_canvas canvas;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, canvas.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)canvas.draw_material({}, nullptr, 0U);
        return ;
    }));
    return (1);
}
