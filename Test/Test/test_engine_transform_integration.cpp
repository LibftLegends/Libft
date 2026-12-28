#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include "../../Modules/Engine/Core/engine.hpp"

struct transform_scene
{
    ft_transform_tree tree;
    ft_transform_handle player;
    ft_transform_handle lantern;
    ft_transform_world rendered;
};

static int32_t move_player(ft_engine &, void *context, uint64_t tick) noexcept
{
    transform_scene *scene = static_cast<transform_scene *>(context);

    return (scene->tree.set_local(scene->player, {static_cast<double>(tick), 4.0}));
}

static int32_t present_lantern(ft_engine &, void *context, uint64_t) noexcept
{
    transform_scene *scene = static_cast<transform_scene *>(context);

    return (scene->tree.get_world(scene->lantern, scene->rendered));
}

FT_TEST(test_engine_transform_core_commits_and_stale_parent_failure)
{
    ft_engine engine;
    transform_scene scene = {};
    const ft_engine_callbacks callbacks = {ft_nullptr, move_player, present_lantern};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.create(1U, scene.player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.create(2U, scene.lantern));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.set_parent(scene.lantern, scene.player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.set_local(scene.lantern, {1.0, -2.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize(callbacks, &scene));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.step());
    FT_ASSERT_DOUBLE_EQ(1.0, scene.rendered.position_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.run(99U));
    FT_ASSERT_DOUBLE_EQ(100.0, scene.rendered.position_x);
    FT_ASSERT_DOUBLE_EQ(2.0, scene.rendered.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, scene.tree.remove(scene.player));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, engine.step());
    FT_ASSERT_EQ(100U, engine.completed_steps());
    FT_ASSERT_DOUBLE_EQ(100.0, scene.rendered.position_x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}
