#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

static void fresh_create(ft_transform_tree &tree)
{
    ft_transform_handle output = {};
    (void)tree.create(1U, output);
    return ;
}

FT_TEST(test_engine_transform_fresh_create_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_create));
    return (1);
}

static void destroyed_create(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    ft_transform_handle output = {};
    (void)tree.create(1U, output);
    return ;
}

FT_TEST(test_engine_transform_destroyed_create_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_create));
    return (1);
}

static void fresh_find(ft_transform_tree &tree)
{
    ft_transform_handle output = {};
    (void)tree.find(1U, output);
    return ;
}

FT_TEST(test_engine_transform_fresh_find_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_find));
    return (1);
}

static void destroyed_find(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    ft_transform_handle output = {};
    (void)tree.find(1U, output);
    return ;
}

FT_TEST(test_engine_transform_destroyed_find_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_find));
    return (1);
}

static void fresh_remove(ft_transform_tree &tree)
{
    (void)tree.remove({});
    return ;
}

FT_TEST(test_engine_transform_fresh_remove_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_remove));
    return (1);
}

static void fresh_set_local(ft_transform_tree &tree)
{
    (void)tree.set_local({}, {});
    return ;
}

FT_TEST(test_engine_transform_fresh_set_local_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_set_local));
    return (1);
}

static void destroyed_set_local(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)tree.set_local({}, {});
    return ;
}

FT_TEST(test_engine_transform_destroyed_set_local_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_set_local));
    return (1);
}

static void fresh_get_local(ft_transform_tree &tree)
{
    ft_transform_local output;
    (void)tree.get_local({}, output);
    return ;
}

FT_TEST(test_engine_transform_fresh_get_local_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_get_local));
    return (1);
}

static void destroyed_get_local(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    ft_transform_local output;
    (void)tree.get_local({}, output);
    return ;
}

FT_TEST(test_engine_transform_destroyed_get_local_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_get_local));
    return (1);
}

static void fresh_get_world(ft_transform_tree &tree)
{
    ft_transform_world output = {};
    (void)tree.get_world({}, output);
    return ;
}

FT_TEST(test_engine_transform_fresh_get_world_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_get_world));
    return (1);
}

static void destroyed_get_world(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    ft_transform_world output = {};
    (void)tree.get_world({}, output);
    return ;
}

FT_TEST(test_engine_transform_destroyed_get_world_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_get_world));
    return (1);
}

static void fresh_get_parent(ft_transform_tree &tree)
{
    ft_transform_handle output = {};
    (void)tree.get_parent({}, output);
    return ;
}

FT_TEST(test_engine_transform_fresh_get_parent_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_get_parent));
    return (1);
}

static void destroyed_get_parent(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    ft_transform_handle output = {};
    (void)tree.get_parent({}, output);
    return ;
}

FT_TEST(test_engine_transform_destroyed_get_parent_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_get_parent));
    return (1);
}

static void fresh_set_parent(ft_transform_tree &tree)
{
    (void)tree.set_parent({}, {});
    return ;
}

FT_TEST(test_engine_transform_fresh_set_parent_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_set_parent));
    return (1);
}

static void destroyed_set_parent(ft_transform_tree &tree)
{
    if (tree.initialize(1U) != FT_ERR_SUCCESS)
        return ;
    if (tree.destroy() != FT_ERR_SUCCESS)
        return ;
    (void)tree.set_parent({}, {});
    return ;
}

FT_TEST(test_engine_transform_destroyed_set_parent_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        destroyed_set_parent));
    return (1);
}

static void fresh_move(ft_transform_tree &tree)
{
    ft_transform_tree destination;
    (void)destination.move(tree);
    return ;
}

FT_TEST(test_engine_transform_fresh_move_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_move));
    return (1);
}

static void fresh_self_move(ft_transform_tree &tree)
{
    (void)tree.move(tree);
    return ;
}

FT_TEST(test_engine_transform_fresh_self_move_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_transform_tree>(
        fresh_self_move));
    return (1);
}

// The Windows abort helper jumps back without unwinding the callback stack.
static thread_local ft_transform_tree *active_tree = ft_nullptr;

static void live_double_initialize()
{
    (void)active_tree->initialize(0U);
    return ;
}

FT_TEST(test_engine_transform_live_double_initialize_aborts)
{
    ft_transform_tree tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    active_tree = &tree;
    const int32_t aborted = test_expect_sigabrt_signal(live_double_initialize);
    active_tree = ft_nullptr;
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    return (1);
}

FT_TEST(test_engine_transform_destroy_fresh_repeat_and_restart)
{
    ft_transform_tree tree;
    ft_transform_handle first = {};
    ft_transform_handle second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, tree._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, tree._initialised_state);
    FT_ASSERT(tree._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.find(1U, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, second));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.remove(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(second));
    return (1);
}

FT_TEST(test_engine_transform_invalid_capacity_retry)
{
    ft_transform_tree tree;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, tree._initialised_state);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, tree.initialize(UINT64_MAX));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, tree._initialised_state);
    FT_ASSERT(tree._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failure_retry)
{
    ft_transform_tree tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = tree.initialize(32U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, tree._initialised_state);
    FT_ASSERT(tree._slots == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(32U));
    return (1);
}

FT_TEST(test_engine_transform_scope_exit_releases_storage)
{
    ft_size_t before_allocations = 0U;
    ft_size_t before_frees = 0U;
    ft_size_t allocations = 0U;
    ft_size_t frees = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before_allocations, &before_frees));
    {
        ft_transform_tree tree;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(3U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations, &frees));
    FT_ASSERT(allocations > before_allocations);
    FT_ASSERT_EQ(allocations - before_allocations, frees - before_frees);
    return (1);
}
