#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

enum tree_state
{
    TREE_FRESH,
    TREE_DESTROYED,
    TREE_FAILED,
    TREE_EMPTY,
    TREE_LIVE,
    TREE_DENIED
};

static int32_t prepare_tree(ft_transform_tree &tree, tree_state state,
    ft_transform_handle &handle)
{
    if (state == TREE_FRESH)
        return (1);
    if (state == TREE_FAILED)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
        return (1);
    }
    if (state == TREE_DENIED)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
        const int32_t status = tree.initialize(2U);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(2U));
    if (state == TREE_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    if (state == TREE_LIVE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(17U, handle));
    return (1);
}

static int32_t check_tree_transfer(tree_state from, tree_state to)
{
    ft_transform_tree source;
    ft_transform_tree destination;
    ft_transform_handle original = {};
    ft_transform_handle replaced = {};
    ft_transform_handle output = {};

    FT_ASSERT_EQ(1, prepare_tree(source, from, original));
    FT_ASSERT_EQ(1, prepare_tree(destination, to, replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.create(17U, output));
    if (from != TREE_EMPTY && from != TREE_LIVE)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT(destination._slots == nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(2U));
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(replaced));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.remove(output));
    if (from == TREE_LIVE)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.find(17U, output));
        FT_ASSERT_EQ(original.generation, output.generation);
        FT_ASSERT_EQ(original.index, output.index);
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.find(17U, output));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(17U, output));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.create(18U, output));
    FT_ASSERT_EQ(FT_ERR_FULL, destination.create(19U, output));
    return (1);
}

FT_TEST(test_engine_transform_move_destroyed_into_empty)
{
    return (check_tree_transfer(TREE_DESTROYED, TREE_EMPTY));
}

FT_TEST(test_engine_transform_move_destroyed_into_denied)
{
    return (check_tree_transfer(TREE_DESTROYED, TREE_DENIED));
}

FT_TEST(test_engine_transform_move_failed_into_empty)
{
    return (check_tree_transfer(TREE_FAILED, TREE_EMPTY));
}

FT_TEST(test_engine_transform_move_failed_into_denied)
{
    return (check_tree_transfer(TREE_FAILED, TREE_DENIED));
}

FT_TEST(test_engine_transform_move_empty_into_fresh)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_FRESH));
}

FT_TEST(test_engine_transform_move_empty_into_destroyed)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_DESTROYED));
}

FT_TEST(test_engine_transform_move_empty_into_failed)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_FAILED));
}

FT_TEST(test_engine_transform_move_empty_into_empty)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_EMPTY));
}

FT_TEST(test_engine_transform_move_empty_into_live)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_LIVE));
}

FT_TEST(test_engine_transform_move_empty_into_denied)
{
    return (check_tree_transfer(TREE_EMPTY, TREE_DENIED));
}

FT_TEST(test_engine_transform_move_live_into_empty)
{
    return (check_tree_transfer(TREE_LIVE, TREE_EMPTY));
}

FT_TEST(test_engine_transform_move_live_into_denied)
{
    return (check_tree_transfer(TREE_LIVE, TREE_DENIED));
}

FT_TEST(test_engine_transform_move_denied_into_fresh)
{
    return (check_tree_transfer(TREE_DENIED, TREE_FRESH));
}

FT_TEST(test_engine_transform_move_denied_into_destroyed)
{
    return (check_tree_transfer(TREE_DENIED, TREE_DESTROYED));
}

FT_TEST(test_engine_transform_move_denied_into_failed)
{
    return (check_tree_transfer(TREE_DENIED, TREE_FAILED));
}

FT_TEST(test_engine_transform_move_denied_into_empty)
{
    return (check_tree_transfer(TREE_DENIED, TREE_EMPTY));
}

FT_TEST(test_engine_transform_move_denied_into_live)
{
    return (check_tree_transfer(TREE_DENIED, TREE_LIVE));
}

FT_TEST(test_engine_transform_move_denied_into_denied)
{
    return (check_tree_transfer(TREE_DENIED, TREE_DENIED));
}
