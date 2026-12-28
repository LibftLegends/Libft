#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

FT_TEST(test_engine_transform_move_live_into_fresh)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    ft_transform_handle child = {};
    ft_transform_world world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(11U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_parent(child, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_local(source_handle, {7.0, 9.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.remove(child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(9.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.remove(source_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_live_into_live)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    ft_transform_handle child = {};
    ft_transform_world world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(11U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_parent(child, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_local(source_handle, {7.0, 9.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.remove(child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(9.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.remove(source_handle));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_live_into_destroyed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    ft_transform_handle child = {};
    ft_transform_world world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(11U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_parent(child, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_local(source_handle, {7.0, 9.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.remove(child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(9.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.remove(source_handle));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_live_into_failed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    ft_transform_handle child = {};
    ft_transform_world world = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(11U, child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_parent(child, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_local(source_handle, {7.0, 9.0}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.remove(child));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_world(child, world));
    FT_ASSERT_DOUBLE_EQ(7.0, world.position_x);
    FT_ASSERT_DOUBLE_EQ(9.0, world.position_y);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.remove(source_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_destroyed_into_fresh)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    return (1);
}

FT_TEST(test_engine_transform_move_destroyed_into_live)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_destroyed_into_destroyed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_destroyed_into_failed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle source_handle = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(10U, source_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    return (1);
}

FT_TEST(test_engine_transform_move_failed_into_fresh)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    return (1);
}

FT_TEST(test_engine_transform_move_failed_into_live)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_failed_into_destroyed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle destination_handle = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(10U, destination_handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(destination_handle));
    return (1);
}

FT_TEST(test_engine_transform_move_failed_into_failed)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.initialize(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U));
    return (1);
}

FT_TEST(test_engine_transform_self_move_live_and_destroyed)
{
    ft_transform_tree tree;
    ft_transform_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.move(tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.move(tree));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, tree._initialised_state);
    return (1);
}
