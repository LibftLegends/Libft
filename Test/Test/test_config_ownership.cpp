#include "test_config_fixture.hpp"

// CPE-L01
FT_TEST(test_config_null_entry_prepare)
{
    config_probe probe;

    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_entry_prepare_thread_safety(ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

// CPE-L02
FT_TEST(test_config_null_entry_lock_clears_flag)
{
    ft_bool acquired = FT_TRUE;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_entry_lock(ft_nullptr, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    return (1);
}

// CPE-L03
FT_TEST(test_config_free_after_owner_lock_error)
{
    config_test_file file;
    config_probe probe;

    FT_ASSERT(file.create("[section]\nkey=value\n"));
    FT_ASSERT(probe.begin());
    config_data *data = config_parse(file.path);
    FT_ASSERT(config_test_row(data, 0U, "section", "key", "value"));
    FT_ASSERT(data->mutex && data->mutex->_native_mutex);
    FT_ASSERT_EQ(9U, probe.memory.allocation_slots);
    pt_mutex_fail_lock_for_test = data->mutex;
    config_data_free(data);
    FT_ASSERT_EQ(ft_nullptr, pt_mutex_fail_lock_for_test);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-L01
FT_TEST(test_config_owner_allocation_denied)
{
    config_probe probe;
    const ft_size_t cap = sizeof(config_data) - 1U;

    FT_ASSERT(probe.begin());
    cma_set_alloc_limit(cap);
    config_data *data = config_data_create();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(ft_nullptr, data);
    FT_ASSERT(config_test_limit(failure, sizeof(config_data), cap));
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    data = config_data_create();
    FT_ASSERT(data && data->mutex);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-L02
FT_TEST(test_config_owner_native_denied)
{
    config_probe probe;

    FT_ASSERT(probe.begin());
    pt_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(ft_nullptr, config_data_create());
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    config_data *data = config_data_create();
    FT_ASSERT(data && data->mutex && data->mutex->_native_mutex);
    config_data_free(data);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-L03
FT_TEST(test_config_null_owner_prepare)
{
    config_probe probe;

    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, config_data_prepare_thread_safety(ft_nullptr));
    FT_ASSERT_EQ(0U, probe.memory.allocation_attempts);
    return (1);
}

// CFP-L04
FT_TEST(test_config_repeat_owner_prepare)
{
    config_data *data = config_data_create();
    FT_ASSERT(data && data->mutex);
    pt_mutex *original = data->mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_data_prepare_thread_safety(data));
    FT_ASSERT(original == data->mutex);
    config_data_free(data);
    return (1);
}

static int32_t config_test_entry_denied(ft_bool native)
{
    config_entry entry{};
    config_probe probe;

    FT_ASSERT(probe.begin());
    if (native)
        pt_mutex_fail_native_allocation_for_test = true;
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            probe.memory, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, config_entry_prepare_thread_safety(&entry));
    FT_ASSERT_EQ(ft_nullptr, entry.mutex);
    FT_ASSERT(!pt_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    if (!native)
    {
        FT_ASSERT_EQ(sizeof(pt_mutex), probe.memory.denied_size);
        FT_ASSERT_EQ(sizeof(pt_mutex), g_cma_malloc_failure_for_test.size);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, g_cma_malloc_failure_for_test.error);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    FT_ASSERT(entry.mutex && entry.mutex->_native_mutex);
    config_entry_teardown_thread_safety(&entry);
    FT_ASSERT_EQ(0U, probe.memory.allocation_slots);
    return (1);
}

// CFP-L05
FT_TEST(test_config_entry_outer_denied)
{
    return (config_test_entry_denied(FT_FALSE));
}

// CFP-L06
FT_TEST(test_config_entry_native_denied)
{
    return (config_test_entry_denied(FT_TRUE));
}

// CFP-L07
FT_TEST(test_config_repeat_entry_prepare)
{
    config_entry entry{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    pt_mutex *original = entry.mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    FT_ASSERT(original && entry.mutex == original);
    config_entry_teardown_thread_safety(&entry);
    return (1);
}

// CFP-L08
FT_TEST(test_config_repeat_entry_teardown)
{
    char fields[] = "xyz";
    config_entry entry{ft_nullptr, fields, fields + 1, fields + 2};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    config_entry_teardown_thread_safety(&entry);
    FT_ASSERT_EQ(ft_nullptr, entry.mutex);
    config_entry_teardown_thread_safety(&entry);
    FT_ASSERT_EQ(ft_nullptr, entry.mutex);
    FT_ASSERT(entry.section == fields && entry.key == fields + 1 && entry.value == fields + 2);
    return (1);
}

// CFP-L09
FT_TEST(test_config_entry_lock_failure_retry)
{
    config_probe probe;
    config_entry entry{};
    ft_bool acquired = FT_TRUE;

    FT_ASSERT(probe.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    pt_mutex_fail_lock_for_test = entry.mutex;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, config_entry_lock(&entry, &acquired));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(ft_nullptr, pt_mutex_fail_lock_for_test);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_lock(&entry, &acquired));
    FT_ASSERT_EQ(FT_TRUE, acquired);
    config_entry_unlock(&entry, acquired);
    config_entry_teardown_thread_safety(&entry);
    return (1);
}

// CFP-L10
FT_TEST(test_config_entry_unlock_false)
{
    config_entry entry{};
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_prepare_thread_safety(&entry));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, config_entry_lock(&entry, &acquired));
    config_entry_unlock(&entry, FT_FALSE);
    const ft_bool held = entry.mutex->is_owned_by_thread(pt_thread_self());
    config_entry_unlock(&entry, acquired);
    FT_ASSERT(held);
    FT_ASSERT(!entry.mutex->is_owned_by_thread(pt_thread_self()));
    config_entry_teardown_thread_safety(&entry);
    return (1);
}
