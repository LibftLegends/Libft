#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_engine_transform_failed_create_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.create(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_find_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.find(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_remove_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.remove({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_set_local_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_local({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_get_local_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_local output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_local({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_set_parent_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_parent({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_get_parent_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_parent({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_failed_get_world_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_world output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_world({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_create_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.create(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_find_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.find(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_remove_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.remove({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_set_local_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_local({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_get_local_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_local output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_local({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_set_parent_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_parent({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_get_parent_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_parent({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_allocation_failed_get_world_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_world output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_world({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_create_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.create(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_find_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.find(1U, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_remove_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.remove({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_set_local_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_local({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_get_local_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_local output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_local({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_set_parent_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.set_parent({}, {});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_get_parent_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_handle output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_parent({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_moved_get_world_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_world output = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.get_world({}, output);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_destroyed_remove_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.remove({});
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_failed_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.initialize(0U));
    ft_transform_tree source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_allocation_failed_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t status = tree.initialize(2U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    ft_transform_tree source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_moved_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(tree));
    ft_transform_tree source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_destroyed_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.destroy());
    ft_transform_tree source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_live_aborts)
{
    ft_transform_tree tree;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    ft_transform_tree source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_engine_transform_fresh_move_into_populated_aborts)
{
    ft_transform_tree tree;
    ft_transform_tree source;
    ft_transform_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(17U, handle));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)tree.move(source);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(handle));
    return (1);
}
