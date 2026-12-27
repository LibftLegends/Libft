#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Storage/storage_mutex_test_hooks.hpp"

namespace
{
struct mutex_probe
{
    const ft_bool prior = pt_recursive_mutex_fail_native_allocation_for_test;

    mutex_probe(int32_t object, int32_t native)
    {
        storage_mutex_test::attempts = 0;
        storage_mutex_test::released = 0;
        storage_mutex_test::rejected = object;
        storage_mutex_test::native = native;
        storage_mutex_test::enabled = FT_TRUE;
    }

    ~mutex_probe()
    {
        storage_mutex_test::enabled = FT_FALSE;
        pt_recursive_mutex_fail_native_allocation_for_test = prior;
    }
};
}

// STO-W01
FT_TEST(test_storage_mutex_store_object)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(1, 0);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(1, storage_mutex_test::attempts);
        FT_ASSERT_EQ(0, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W02
FT_TEST(test_storage_mutex_store_native)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(0, 1);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(1, storage_mutex_test::attempts);
        FT_ASSERT_EQ(1, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W03
FT_TEST(test_storage_mutex_background_object)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(2, 0);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(2, storage_mutex_test::attempts);
        FT_ASSERT_EQ(1, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W04
FT_TEST(test_storage_mutex_background_native)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(0, 2);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(2, storage_mutex_test::attempts);
        FT_ASSERT_EQ(2, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W05
FT_TEST(test_storage_mutex_replication_object)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(3, 0);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(3, storage_mutex_test::attempts);
        FT_ASSERT_EQ(2, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W06
FT_TEST(test_storage_mutex_replication_native)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        mutex_probe probe(0, 3);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(3, storage_mutex_test::attempts);
        FT_ASSERT_EQ(3, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT(!owner._background_mutex && !owner._replication_mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-E-P3a
FT_TEST(test_storage_mutex_entry_object)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    {
        mutex_probe probe(1, 0);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(1, storage_mutex_test::attempts);
        FT_ASSERT_EQ(0, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-E-P3b
FT_TEST(test_storage_mutex_entry_native)
{
    kv_store_entry owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    {
        mutex_probe probe(0, 1);
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
        FT_ASSERT_EQ(1, storage_mutex_test::attempts);
        FT_ASSERT_EQ(1, storage_mutex_test::released);
        FT_ASSERT(!pt_recursive_mutex_fail_native_allocation_for_test);
    }
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// STO-W07
FT_TEST(test_storage_mutex_repeat_enable)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    mutex_probe probe(1, 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, storage_mutex_test::attempts);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("sample", "changed"));
    FT_ASSERT_EQ(0, ft_strcmp("changed", owner.kv_get("sample")));
    return (1);
}
