#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Particle2D/particle2d.hpp"

FT_TEST(test_graphics_particle2d_additional_boundaries)
{
    ft_emitter emitter{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, step_sparks(emitter,{}));
    ft_spark item{};
    emitter = {&item,0,1,0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, emit_sparks(emitter,{{INT32_MIN,0},{-1,0},2,1},0,1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step_sparks(emitter,{}));
    FT_ASSERT_EQ(INT32_MIN, item.position.x);
    return (1);
}

FT_TEST(test_graphics_particle2d_reuse)
{
    ft_spark items[2]{};
    ft_emitter emitter{items,0,2,7};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, emit_sparks(emitter, {{},{},1,1}, 2, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, emit_sparks(emitter, {{},{1,2},2,9}, 0, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step_sparks(emitter, {0,1}));
    FT_ASSERT_EQ(1U, emitter.count);
    FT_ASSERT_EQ(3, items[0].position.y);
    FT_ASSERT_EQ(9U, items[0].color);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step_sparks(emitter, {}));
    FT_ASSERT_EQ(0U, emitter.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, emit_sparks(emitter, {{},{},2,8}, 1, 2));
    return (1);
}

FT_TEST(test_graphics_particle2d_capacity)
{
    ft_spark item{};
    ft_emitter emitter{&item,0,1,7};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, emit_sparks(emitter, {}, 0, 1));
    FT_ASSERT_EQ(FT_ERR_FULL, emit_sparks(emitter, {{},{},1,1}, 2, 2));
    FT_ASSERT_EQ(7U, emitter.seed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, emit_sparks(emitter, {{INT32_MAX,0},{1,0},2,1}, 0, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, step_sparks(emitter, {}));
    FT_ASSERT_EQ(INT32_MAX, item.position.x);
    return (1);
}
