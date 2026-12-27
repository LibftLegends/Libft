#include "test_rng_owner_probe.hpp"

// RLO-DKL01
FT_TEST(test_rng_owner_dkl01_deck_destroy_u)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

// RLO-DKL02
FT_TEST(test_rng_owner_dkl02_deck_destroy_i)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[32]{};
    ft_size_t owner_index = 0;
    while (owner_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-DKL03
FT_TEST(test_rng_owner_dkl03_deck_destroy_d)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-DKL05
FT_TEST(test_rng_owner_dkl05_deck_reinitialize)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[32]{};
    ft_size_t owner_index = 0;
    while (owner_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::safe(owner, FT_FALSE));
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

// RLO-DKL06
FT_TEST(test_rng_owner_dkl06_deck_copy_i_into_u)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, source_items, 32U));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 32U));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(source));
    return (1);
}

// RLO-DKL07
FT_TEST(test_rng_owner_dkl07_deck_copy_i_into_i)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_items[3]{};
    ft_size_t target_index = 0;
    while (target_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.push_back(&target_items[target_index]));
        ++target_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, source_items, 32U));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 32U));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(source));
    return (1);
}

// RLO-DKL08
FT_TEST(test_rng_owner_dkl08_deck_copy_i_into_d)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, source_items, 32U));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 32U));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(source));
    return (1);
}

// RLO-DKL09
FT_TEST(test_rng_owner_dkl09_deck_copy_d_into_i)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_items[3]{};
    ft_size_t target_index = 0;
    while (target_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.push_back(&target_items[target_index]));
        ++target_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-DKL10
FT_TEST(test_rng_owner_dkl10_deck_copy_d_into_d)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-DKL11
FT_TEST(test_rng_owner_dkl11_deck_move_d_into_i)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_items[3]{};
    ft_size_t target_index = 0;
    while (target_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, target.push_back(&target_items[target_index]));
        ++target_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-DKL12
FT_TEST(test_rng_owner_dkl12_deck_move_d_into_d)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-DKL13
FT_TEST(test_rng_owner_dkl13_deck_move_i_into_d)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    rng_owner_probe::deck target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, source_items, 32U));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-DKL14
FT_TEST(test_rng_owner_dkl14_deck_self_copy_i)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[32]{};
    ft_size_t owner_index = 0;
    while (owner_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = rng_owner_probe::mutex(owner);
    FT_ASSERT(mutex != ft_nullptr);
    const auto *storage = rng_owner_probe::storage(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::mutex(owner) == mutex);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 32U));
    FT_ASSERT(rng_owner_probe::safe(owner, FT_TRUE));
    FT_ASSERT(rng_owner_probe::storage(owner) == storage);
    return (1);
}

// RLO-DKL15
FT_TEST(test_rng_owner_dkl15_deck_self_copy_d)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-DKL16
FT_TEST(test_rng_owner_dkl16_deck_self_move_d)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-DKL19
FT_TEST(test_rng_owner_dkl19_deck_implicit_release)
{
    int32_t items[32]{};
    ft_size_t allocated = 0;
    ft_size_t before = 0;
    ft_size_t freed = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &freed));
    {
        rng_owner_probe::deck owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        ft_size_t index = 0;
        while (index < 32U)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&items[index]));
            ++index;
        }
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocated, &after));
    FT_ASSERT(allocated > before);
    FT_ASSERT_EQ(allocated - before, after - freed);
    return (1);
}

// RLO-DKL20
FT_TEST(test_rng_owner_dkl20_deck_copy_with_safety)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::deck target;
    auto *original = rng_owner_probe::mutex(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::safe(target, FT_TRUE));
    FT_ASSERT(rng_owner_probe::matches(target, source_items, 32U));
    FT_ASSERT(rng_owner_probe::mutex(target) != original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::safe(source, FT_TRUE));
    FT_ASSERT(rng_owner_probe::mutex(source) == original);
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 32U));
    return (1);
}

// RLO-DKL21
FT_TEST(test_rng_owner_dkl21_deck_repeat_enable)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *original = rng_owner_probe::mutex(owner);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(!consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(rng_owner_probe::mutex(owner) == original);
    FT_ASSERT(rng_owner_probe::safe(owner, FT_TRUE));
    return (1);
}

// RLO-DKL22
FT_TEST(test_rng_owner_dkl22_deck_repeat_disable)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::safe(owner, FT_FALSE));
    return (1);
}

// RLO-LTL01
FT_TEST(test_rng_owner_ltl01_table_destroy_u)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

// RLO-LTL02
FT_TEST(test_rng_owner_ltl02_table_destroy_i)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LTL03
FT_TEST(test_rng_owner_ltl03_table_destroy_d)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LTL05
FT_TEST(test_rng_owner_ltl05_table_reinitialize)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 1, 0));
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-LTL06
FT_TEST(test_rng_owner_ltl06_table_copy_d_into_u)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL07
FT_TEST(test_rng_owner_ltl07_table_copy_d_into_i)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.add_element(&target_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL08
FT_TEST(test_rng_owner_ltl08_table_copy_d_into_d)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL09
FT_TEST(test_rng_owner_ltl09_table_move_d_into_u)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL10
FT_TEST(test_rng_owner_ltl10_table_move_d_into_i)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.add_element(&target_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL11
FT_TEST(test_rng_owner_ltl11_table_move_d_into_d)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LTL12
FT_TEST(test_rng_owner_ltl12_table_copy_i_into_i)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.add_element(&target_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(source));
    return (1);
}

// RLO-LTL13
FT_TEST(test_rng_owner_ltl13_table_copy_i_into_d)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(target) != rng_owner_probe::storage(source));
    return (1);
}

// RLO-LTL14
FT_TEST(test_rng_owner_ltl14_table_move_i_into_i)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.add_element(&target_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.size() == 0U);
    return (1);
}

// RLO-LTL15
FT_TEST(test_rng_owner_ltl15_table_move_i_into_d)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    rng_owner_probe::table target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.size() == 0U);
    return (1);
}

// RLO-LTL16
FT_TEST(test_rng_owner_ltl16_table_self_copy_i)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = rng_owner_probe::mutex(owner);
    FT_ASSERT(mutex != ft_nullptr);
    const auto *storage = rng_owner_probe::storage(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::mutex(owner) == mutex);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT(rng_owner_probe::storage(owner) == storage);
    return (1);
}

// RLO-LTL17
FT_TEST(test_rng_owner_ltl17_table_self_move_i)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = rng_owner_probe::mutex(owner);
    FT_ASSERT(mutex != ft_nullptr);
    const auto *storage = rng_owner_probe::storage(owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::mutex(owner) == mutex);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT(rng_owner_probe::storage(owner) == storage);
    return (1);
}

// RLO-LTL18
FT_TEST(test_rng_owner_ltl18_table_self_copy_d)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LTL19
FT_TEST(test_rng_owner_ltl19_table_self_move_d)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LTL22
FT_TEST(test_rng_owner_ltl22_table_implicit_release)
{
    int32_t item = 32;
    ft_size_t allocated = 0;
    ft_size_t before = 0;
    ft_size_t freed = 0;
    ft_size_t after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &freed));
    {
        rng_owner_probe::table owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&item, 7, 0));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocated, &after));
    FT_ASSERT(allocated > before);
    FT_ASSERT_EQ(allocated - before, after - freed);
    return (1);
}

// RLO-LTL23
FT_TEST(test_rng_owner_ltl23_table_repeat_enable)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *original = rng_owner_probe::mutex(owner);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(!consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(rng_owner_probe::mutex(owner) == original);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-LTL24
FT_TEST(test_rng_owner_ltl24_table_repeat_disable)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-LEL01
FT_TEST(test_rng_owner_lel01_entry_defaults)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LEL02
FT_TEST(test_rng_owner_lel02_entry_destroy_u)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    return (1);
}

// RLO-LEL03
FT_TEST(test_rng_owner_lel03_entry_destroy_i)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LEL04
FT_TEST(test_rng_owner_lel04_entry_destroy_d)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LEL06
FT_TEST(test_rng_owner_lel06_entry_reinitialize)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(rng_owner_probe::defaults(owner));
    return (1);
}

// RLO-LEL07
FT_TEST(test_rng_owner_lel07_entry_copy_d_into_u)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL08
FT_TEST(test_rng_owner_lel08_entry_copy_d_into_i)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_item(&target_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL09
FT_TEST(test_rng_owner_lel09_entry_copy_d_into_d)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL10
FT_TEST(test_rng_owner_lel10_entry_move_d_into_u)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL11
FT_TEST(test_rng_owner_lel11_entry_move_d_into_i)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_item(&target_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL12
FT_TEST(test_rng_owner_lel12_entry_move_d_into_d)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_DESTROYED));
    return (1);
}

// RLO-LEL13
FT_TEST(test_rng_owner_lel13_entry_copy_i_into_u)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(!target.is_thread_safe());
    return (1);
}

// RLO-LEL14
FT_TEST(test_rng_owner_lel14_entry_copy_i_into_i)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_item(&target_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(!target.is_thread_safe());
    return (1);
}

// RLO-LEL15
FT_TEST(test_rng_owner_lel15_entry_copy_i_into_d)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(!target.is_thread_safe());
    return (1);
}

// RLO-LEL16
FT_TEST(test_rng_owner_lel16_entry_move_i_into_u)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::defaults(source));
    return (1);
}

// RLO-LEL17
FT_TEST(test_rng_owner_lel17_entry_move_i_into_i)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    int32_t target_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_item(&target_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::defaults(source));
    return (1);
}

// RLO-LEL18
FT_TEST(test_rng_owner_lel18_entry_move_i_into_d)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    rng_owner_probe::entry target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::defaults(source));
    return (1);
}

// RLO-LEL19
FT_TEST(test_rng_owner_lel19_entry_self_copy_i)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = rng_owner_probe::mutex(owner);
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::mutex(owner) == mutex);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-LEL20
FT_TEST(test_rng_owner_lel20_entry_self_move_i)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *mutex = rng_owner_probe::mutex(owner);
    FT_ASSERT(mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::mutex(owner) == mutex);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-LEL21
FT_TEST(test_rng_owner_lel21_entry_self_copy_d)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LEL22
FT_TEST(test_rng_owner_lel22_entry_self_move_d)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(owner));
    return (1);
}

// RLO-LEL25
FT_TEST(test_rng_owner_lel25_entry_copy_with_safety)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::entry target;
    auto *original = rng_owner_probe::mutex(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(target.is_thread_safe());
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::mutex(target) != original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.disable_thread_safety());
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == original);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    return (1);
}

// RLO-LEL26
FT_TEST(test_rng_owner_lel26_entry_move_with_safety)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::entry target;
    auto *original = rng_owner_probe::mutex(source);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(target.is_thread_safe());
    FT_ASSERT(rng_owner_probe::matches(target, &source_item));
    FT_ASSERT(rng_owner_probe::mutex(target) != original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.disable_thread_safety());
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == original);
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::defaults(source));
    return (1);
}

// RLO-LEL27
FT_TEST(test_rng_owner_lel27_entry_enable)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-LEL29
FT_TEST(test_rng_owner_lel29_entry_disable)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-LEL28
FT_TEST(test_rng_owner_lel28_entry_repeat_enable)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    auto *original = rng_owner_probe::mutex(owner);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto status = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(!consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT(rng_owner_probe::mutex(owner) == original);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-LEL30
FT_TEST(test_rng_owner_lel30_entry_repeat_disable)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-LF01
FT_TEST(test_rng_owner_lf01_deck_copy_storage)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[32]{};
    ft_size_t source_index = 0;
    while (source_index < 32U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    rng_owner_probe::deck target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    cma_set_alloc_limit(1U);
    const auto result = target.initialize(source);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::safe(source, FT_FALSE));
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 32U));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF02
FT_TEST(test_rng_owner_lf02_deck_copy_native)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[3]{};
    ft_size_t source_index = 0;
    while (source_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::deck target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.initialize(source);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::safe(source, FT_TRUE));
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 3U));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF03
FT_TEST(test_rng_owner_lf03_deck_move_lock)
{
    rng_owner_probe::deck source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_items[3]{};
    ft_size_t source_index = 0;
    while (source_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.push_back(&source_items[source_index]));
        ++source_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::deck target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(ft_move(source));
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(rng_owner_probe::safe(source, FT_TRUE));
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, source_items, 3U));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF04
FT_TEST(test_rng_owner_lf04_table_copy_lock)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::table target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF05
FT_TEST(test_rng_owner_lf05_table_move_lock)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::table target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.initialize(ft_move(source));
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF06
FT_TEST(test_rng_owner_lf06_table_copy_native)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::table target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.initialize(source);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF07
FT_TEST(test_rng_owner_lf07_table_move_native)
{
    rng_owner_probe::table source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_element(&source_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::table target;
    const auto *storage = rng_owner_probe::storage(source);
    const auto *mutex = rng_owner_probe::mutex(source);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.initialize(ft_move(source));
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    FT_ASSERT(rng_owner_probe::storage(source) == storage);
    return (1);
}

// RLO-LF08
FT_TEST(test_rng_owner_lf08_entry_copy_native)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::entry target;
    const auto *mutex = rng_owner_probe::mutex(source);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.initialize(source);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    return (1);
}

// RLO-LF09
FT_TEST(test_rng_owner_lf09_entry_move_native)
{
    rng_owner_probe::entry source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    int32_t source_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_item(&source_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    rng_owner_probe::entry target;
    const auto *mutex = rng_owner_probe::mutex(source);
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = target.initialize(ft_move(source));
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(rng_owner_probe::state(target, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(rng_owner_probe::released(target));
    FT_ASSERT(rng_owner_probe::state(source, FT_CLASS_STATE_INITIALISED));
    FT_ASSERT(source.is_thread_safe());
    FT_ASSERT(rng_owner_probe::mutex(source) == mutex);
    FT_ASSERT(rng_owner_probe::matches(source, &source_item));
    return (1);
}
