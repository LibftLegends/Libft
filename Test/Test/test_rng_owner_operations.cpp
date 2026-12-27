#include "test_rng_owner_probe.hpp"

// RLO-X01-U
FT_TEST(test_rng_owner_x01_u_deck_disable_thread_safety)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X01-D
FT_TEST(test_rng_owner_x01_d_deck_disable_thread_safety)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X02-U
FT_TEST(test_rng_owner_x02_u_table_enable_thread_safety)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// RLO-X02-D
FT_TEST(test_rng_owner_x02_d_table_enable_thread_safety)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// RLO-X03-U
FT_TEST(test_rng_owner_x03_u_table_disable_thread_safety)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X03-D
FT_TEST(test_rng_owner_x03_d_table_disable_thread_safety)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X04-U
FT_TEST(test_rng_owner_x04_u_entry_enable_thread_safety)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// RLO-X04-D
FT_TEST(test_rng_owner_x04_d_entry_enable_thread_safety)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// RLO-X05-U
FT_TEST(test_rng_owner_x05_u_entry_disable_thread_safety)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_UNINITIALISED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X05-D
FT_TEST(test_rng_owner_x05_d_entry_disable_thread_safety)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(rng_owner_probe::state(owner, FT_CLASS_STATE_DESTROYED));
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// RLO-X06-U
FT_TEST(test_rng_owner_x06_u_entry_set_item)
{
    rng_owner_probe::entry owner;
    int32_t item = 9;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_item(&item);
        return ;
    }));
    return (1);
}

// RLO-X06-D
FT_TEST(test_rng_owner_x06_d_entry_set_item)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t item = 9;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_item(&item);
        return ;
    }));
    return (1);
}

// RLO-X07-U
FT_TEST(test_rng_owner_x07_u_entry_get_item)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_item();
        return ;
    }));
    return (1);
}

// RLO-X07-D
FT_TEST(test_rng_owner_x07_d_entry_get_item)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_item();
        return ;
    }));
    return (1);
}

// RLO-X08-U
FT_TEST(test_rng_owner_x08_u_entry_set_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_weight(3);
        return ;
    }));
    return (1);
}

// RLO-X08-D
FT_TEST(test_rng_owner_x08_d_entry_set_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_weight(3);
        return ;
    }));
    return (1);
}

// RLO-X09-U
FT_TEST(test_rng_owner_x09_u_entry_get_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_weight();
        return ;
    }));
    return (1);
}

// RLO-X09-D
FT_TEST(test_rng_owner_x09_d_entry_get_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_weight();
        return ;
    }));
    return (1);
}

// RLO-X10-U
FT_TEST(test_rng_owner_x10_u_entry_set_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_rarity(2);
        return ;
    }));
    return (1);
}

// RLO-X10-D
FT_TEST(test_rng_owner_x10_d_entry_set_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.set_rarity(2);
        return ;
    }));
    return (1);
}

// RLO-X11-U
FT_TEST(test_rng_owner_x11_u_entry_get_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_rarity();
        return ;
    }));
    return (1);
}

// RLO-X11-D
FT_TEST(test_rng_owner_x11_d_entry_get_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_rarity();
        return ;
    }));
    return (1);
}

// RLO-X12-U
FT_TEST(test_rng_owner_x12_u_entry_get_effective_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_effective_weight();
        return ;
    }));
    return (1);
}

// RLO-X12-D
FT_TEST(test_rng_owner_x12_d_entry_get_effective_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_effective_weight();
        return ;
    }));
    return (1);
}

// RLO-O01
FT_TEST(test_rng_owner_o01_deck_draw_top_element)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto result = owner.draw_top_element();
    FT_ASSERT_EQ(FT_ERR_EMPTY, result.key);
    FT_ASSERT(!result.value);
    return (1);
}

// RLO-O02
FT_TEST(test_rng_owner_o02_deck_draw_top_element)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    const auto result = owner.draw_top_element();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == &owner_items[2]);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 2U));
    return (1);
}

// RLO-O03
FT_TEST(test_rng_owner_o03_deck_peek_top_element)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto result = owner.peek_top_element();
    FT_ASSERT_EQ(FT_ERR_EMPTY, result.key);
    FT_ASSERT(!result.value);
    return (1);
}

// RLO-O04
FT_TEST(test_rng_owner_o04_deck_peek_top_element)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    const auto result = owner.peek_top_element();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == &owner_items[2]);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O05
FT_TEST(test_rng_owner_o05_deck_pop_random_element_lock_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.pop_random_element();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O06
FT_TEST(test_rng_owner_o06_deck_get_random_element_lock_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_random_element();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O07
FT_TEST(test_rng_owner_o07_deck_draw_top_element_lock_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.draw_top_element();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O08
FT_TEST(test_rng_owner_o08_deck_peek_top_element_lock_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.peek_top_element();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O09
FT_TEST(test_rng_owner_o09_deck_shuffle_lock_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_items[3]{};
    ft_size_t owner_index = 0;
    while (owner_index < 3U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.push_back(&owner_items[owner_index]));
        ++owner_index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.shuffle();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::matches(owner, owner_items, 3U));
    return (1);
}

// RLO-O10
FT_TEST(test_rng_owner_o10_deck_native_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(!owner.ft_vector<int32_t *>::is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-O11
FT_TEST(test_rng_owner_o11_deck_native_failure)
{
    rng_owner_probe::deck owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ft_vector<int32_t *>::enable_thread_safety());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner.ft_vector<int32_t *>::is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-O12
FT_TEST(test_rng_owner_o12_table_add_element_lock_failure)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t replacement = 3;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.add_element(&replacement, 3, 0);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O13
FT_TEST(test_rng_owner_o13_table_get_random_loot_lock_failure)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_random_loot();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O14
FT_TEST(test_rng_owner_o14_table_pop_random_loot_lock_failure)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.pop_random_loot();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O15
FT_TEST(test_rng_owner_o15_table_size_lock_failure)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_element(&owner_item, 7, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.size();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(0U, result);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O16
FT_TEST(test_rng_owner_o16_table_native_failure)
{
    rng_owner_probe::table owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// RLO-O17
FT_TEST(test_rng_owner_o17_entry_get_item)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&item));
    const auto result = owner.get_item();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == &item);
    return (1);
}

// RLO-O18
FT_TEST(test_rng_owner_o18_entry_get_item)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(ft_nullptr));
    const auto result = owner.get_item();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == ft_nullptr);
    return (1);
}

// RLO-O19
FT_TEST(test_rng_owner_o19_entry_get_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(9));
    const auto result = owner.get_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 9);
    return (1);
}

// RLO-O20
FT_TEST(test_rng_owner_o20_entry_get_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_weight(0));
    const auto result = owner.get_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 7);
    return (1);
}

// RLO-O21
FT_TEST(test_rng_owner_o21_entry_get_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_weight(-1));
    const auto result = owner.get_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 7);
    return (1);
}

// RLO-O22
FT_TEST(test_rng_owner_o22_entry_get_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(2));
    const auto result = owner.get_rarity();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 2);
    return (1);
}

// RLO-O23
FT_TEST(test_rng_owner_o23_entry_get_rarity)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(-1));
    const auto result = owner.get_rarity();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 0);
    return (1);
}

// RLO-O24
FT_TEST(test_rng_owner_o24_entry_get_effective_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(2));
    const auto result = owner.get_effective_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 2);
    return (1);
}

// RLO-O25
FT_TEST(test_rng_owner_o25_entry_get_effective_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(3));
    const auto result = owner.get_effective_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 1);
    return (1);
}

// RLO-O26
FT_TEST(test_rng_owner_o26_entry_get_effective_weight)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(3));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(INT32_MAX));
    const auto result = owner.get_effective_weight();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.key);
    FT_ASSERT(result.value == 1);
    return (1);
}

// RLO-O27
FT_TEST(test_rng_owner_o27_entry_set_item_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t replacement = 3;
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_item(&replacement);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O28
FT_TEST(test_rng_owner_o28_entry_get_item_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_item();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O29
FT_TEST(test_rng_owner_o29_entry_set_weight_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_weight(9);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O30
FT_TEST(test_rng_owner_o30_entry_get_weight_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_weight();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O31
FT_TEST(test_rng_owner_o31_entry_set_rarity_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.set_rarity(2);
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O32
FT_TEST(test_rng_owner_o32_entry_get_rarity_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_rarity();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O33
FT_TEST(test_rng_owner_o33_entry_get_effective_weight_lock_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t owner_item = 73;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_item(&owner_item));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_weight(7));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_rarity(1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto prior = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = owner.get_effective_weight();
    pt_recursive_mutex_lock_override_error_code.store(prior);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result.key);
    FT_ASSERT(!result.value);
    FT_ASSERT(rng_owner_probe::matches(owner, &owner_item));
    return (1);
}

// RLO-O34
FT_TEST(test_rng_owner_o34_entry_native_failure)
{
    rng_owner_probe::entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}
