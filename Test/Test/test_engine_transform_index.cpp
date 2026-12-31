#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Transform/transform.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include <atomic>

FT_TEST(test_engine_transform_unlink_first_middle_last_move_and_reuse)
{
    ft_transform_tree tree;
    ft_transform_tree moved;
    ft_transform_handle handles[9] = {};
    ft_transform_handle found = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(9U));
    while (index < 9U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(index + 1U, handles[index]));
        if (index >= 2U)
            FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[index], handles[0]));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[5], handles[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[2], handles[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[8], handles[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[8], handles[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(handles[6], handles[5]));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, tree.set_parent(handles[1], handles[6]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.remove(handles[4]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.move(tree));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.remove(handles[0]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.create(10U, found));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.create(11U, found));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_parent(found, found));
    FT_ASSERT_EQ(0U, found.generation);
    index = 2U;
    while (index < 9U)
    {
        if (index == 4U)
            FT_ASSERT_EQ(FT_ERR_NOT_FOUND, moved.get_parent(handles[index], found));
        else
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_parent(handles[index], found));
            if (index == 3U || index == 7U)
                FT_ASSERT_EQ(0U, found.generation);
            else if (index == 6U)
                FT_ASSERT_EQ(handles[5].generation, found.generation);
            else
                FT_ASSERT_EQ(handles[1].generation, found.generation);
        }
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.remove(handles[1]));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_parent(handles[5], found));
    FT_ASSERT_EQ(0U, found.generation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, moved.get_parent(handles[6], found));
    FT_ASSERT_EQ(handles[5].generation, found.generation);
    return (1);
}

static int32_t churn_transforms(ft_transform_tree &tree)
{
    ft_transform_handle handles[256] = {};
    uint32_t round = 0U;

    while (round < 20U)
    {
        uint32_t index = 0U;

        while (index < 256U)
        {
            const uint64_t stable_id = (static_cast<uint64_t>(index + 1U) << 32U) | (index + 1U);

            if (handles[index].generation == 0U
                && tree.create(stable_id, handles[index]) != FT_ERR_SUCCESS)
                return (0);
            ft_transform_handle found = {};

            if (tree.find(stable_id, found) != FT_ERR_SUCCESS
                || found.index != handles[index].index || found.generation != handles[index].generation
                || tree.create(stable_id, found) != FT_ERR_ALREADY_EXISTS)
                return (0);
            ++index;
        }
        index = 0U;
        while (index < 256U)
        {
            const uint32_t victim = (index * 73U + round) % 256U;
            const uint64_t stable_id = (static_cast<uint64_t>(victim + 1U) << 32U) | (victim + 1U);
            ft_transform_handle found = {};

            if (tree.remove(handles[victim]) != FT_ERR_SUCCESS
                || tree.remove(handles[victim]) != FT_ERR_NOT_FOUND
                || tree.find(stable_id, found) != FT_ERR_NOT_FOUND)
                return (0);
            handles[victim] = {};
            index += 2U;
        }
        ++round;
    }
    return (1);
}

FT_TEST(test_engine_transform_repeated_id_churn_no_allocations)
{
    ft_transform_tree tree;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(256U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t success = churn_transforms(tree);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(1, success);
    return (1);
}

extern thread_local std::atomic<uint64_t> *ft_transform_generation_for_test;

FT_TEST(test_engine_transform_exhaustion_preserves_free_slot_and_parent)
{
    ft_transform_tree tree;
    ft_transform_handle parent = {};
    ft_transform_handle child = {};
    ft_transform_handle output = {14U, 15U};
    std::atomic<uint64_t> counter{UINT64_MAX - 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(1U, parent));
    ft_transform_generation_for_test = &counter;
    const int32_t last = tree.create(4U, child);
    const int32_t exhausted = tree.create(7U, output);
    ft_transform_generation_for_test = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, last);
    FT_ASSERT_EQ(UINT64_MAX, child.generation);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, exhausted);
    FT_ASSERT_EQ(14U, output.index);
    FT_ASSERT_EQ(15U, output.generation);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, tree.find(7U, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.set_parent(child, parent));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.create(7U, output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tree.get_parent(child, output));
    FT_ASSERT_EQ(parent.index, output.index);
    FT_ASSERT_EQ(parent.generation, output.generation);
    return (1);
}
