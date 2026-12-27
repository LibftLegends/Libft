#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Time/time.hpp"
#include <chrono>

namespace
{
thread_local int64_t storage_now = 100;
thread_local int32_t storage_reads = 0;

struct storage_clock
{
    storage_clock()
    {
        storage_now = 100;
        time_set_clock_now_hook([]()
        {
            ++storage_reads;
            return (std::chrono::system_clock::time_point(std::chrono::seconds(storage_now)));
        });
    }

    ~storage_clock()
    {
        time_reset_clock_now_hook();
    }
};
}

// STO-N01
FT_TEST(test_storage_null_key)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_set(ft_nullptr, "next"));
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N02
FT_TEST(test_storage_null_value)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_set("sample", ft_nullptr));
        FT_ASSERT_EQ(0U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N03
FT_TEST(test_storage_key_allocation)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_set("sample", "next"));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("sample", "next"));
    FT_ASSERT_EQ(0, ft_strcmp("next", owner.kv_get("sample")));
    return (1);
}

// STO-N04
FT_TEST(test_storage_value_allocation)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_set("sample", "next"));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("sample", "next"));
    FT_ASSERT_EQ(0, ft_strcmp("next", owner.kv_get("sample")));
    return (1);
}

// STO-N05
FT_TEST(test_storage_insert_alias)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("new"));
    const auto *first = key.c_str();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_insert_if_absent(ft_move(key), ft_move(key)));
    FT_ASSERT(key.c_str() == first && key == "new");
    FT_ASSERT_EQ(1U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N06
FT_TEST(test_storage_insert_empty)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize(""));
    const auto *first = key.c_str();
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("content"));
    const auto *second = value.c_str();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_insert_if_absent(ft_move(key), ft_move(value)));
    FT_ASSERT(key.c_str() == first && key == "");
    FT_ASSERT(value.c_str() == second && value == "content");
    FT_ASSERT_EQ(1U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N07
FT_TEST(test_storage_insert_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_string key;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("new"));
    const auto *first = key.c_str();
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("content"));
    const auto *second = value.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.kv_insert_if_absent(ft_move(key), ft_move(value)));
    }
    FT_ASSERT(key.c_str() == first && key == "new");
    FT_ASSERT(value.c_str() == second && value == "content");
    FT_ASSERT_EQ(1U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_insert_if_absent(ft_move(key), ft_move(value)));
    FT_ASSERT_EQ(0, ft_strcmp("content", owner.kv_get("new")));
    return (1);
}

// STO-N08
FT_TEST(test_storage_get_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    {
        parser_lock_error failure;
        FT_ASSERT(owner.kv_get("sample") == ft_nullptr);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N09
FT_TEST(test_storage_get_clock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    storage_clock timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("due", "entry", 5));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    storage_now = -1;
    storage_reads = 0;
    FT_ASSERT(owner.kv_get("sample") == ft_nullptr);
    FT_ASSERT(storage_reads > 0);
    storage_now = 100;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N10
FT_TEST(test_storage_delete_null)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_delete(ft_nullptr));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N11
FT_TEST(test_storage_delete_missing)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    int32_t notifications = 0;
    const auto notify = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(notify, ft_nullptr,
        &notifications, FT_FALSE));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_delete("missing"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(0, notifications);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N12
FT_TEST(test_storage_delete_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t notifications = 0;
    const auto notify = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(notify, ft_nullptr,
        &notifications, FT_FALSE));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_delete("sample"));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(0, notifications);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_delete("sample"));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("sample"));
    return (1);
}

// STO-N13
FT_TEST(test_storage_conditional_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    int32_t notifications = 0;
    const auto notify = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(notify, ft_nullptr,
        &notifications, FT_FALSE));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_delete_if_value_matches("sample", "value"));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(0, notifications);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_delete_if_value_matches("sample", "value"));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("sample"));
    return (1);
}

// STO-N14
FT_TEST(test_storage_metrics_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    after.set_operations = 101;
    after.delete_operations = 102;
    after.get_hits = 103;
    after.get_misses = 104;
    after.prune_operations = 105;
    after.pruned_entries = 106;
    after.total_prune_duration_ms = 107;
    after.last_prune_duration_ms = 108;
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.get_metrics(after));
    }
    FT_ASSERT_EQ(101, after.set_operations);
    FT_ASSERT_EQ(102, after.delete_operations);
    FT_ASSERT_EQ(103, after.get_hits);
    FT_ASSERT_EQ(104, after.get_misses);
    FT_ASSERT_EQ(105, after.prune_operations);
    FT_ASSERT_EQ(106, after.pruned_entries);
    FT_ASSERT_EQ(107, after.total_prune_duration_ms);
    FT_ASSERT_EQ(108, after.last_prune_duration_ms);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(before.prune_operations, after.prune_operations);
    FT_ASSERT_EQ(before.pruned_entries, after.pruned_entries);
    FT_ASSERT_EQ(before.total_prune_duration_ms, after.total_prune_duration_ms);
    FT_ASSERT_EQ(before.last_prune_duration_ms, after.last_prune_duration_ms);
    return (1);
}

// STO-N15
FT_TEST(test_storage_prune_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    storage_clock timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("due", "entry", 5));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    FT_ASSERT_EQ(105, owner._next_expiration);
    storage_reads = 0;
    storage_now = 105;
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.prune_expired());
    }
    FT_ASSERT_EQ(0, storage_reads);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(105, owner._next_expiration);
    FT_ASSERT_EQ(2U, owner._data.size());
    FT_ASSERT_EQ(before.prune_operations, after.prune_operations);
    FT_ASSERT_EQ(before.pruned_entries, after.pruned_entries);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.prune_expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.pruned_entries + 1, after.pruned_entries);
    FT_ASSERT_EQ(1U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-N16
FT_TEST(test_storage_prune_clock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    storage_clock timer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("due", "entry", 5));
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    FT_ASSERT_EQ(105, owner._next_expiration);
    storage_reads = 0;
    storage_now = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.prune_expired());
    FT_ASSERT(storage_reads > 0);
    storage_now = 105;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(105, owner._next_expiration);
    FT_ASSERT_EQ(2U, owner._data.size());
    FT_ASSERT_EQ(before.prune_operations, after.prune_operations);
    FT_ASSERT_EQ(before.pruned_entries, after.pruned_entries);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.prune_expired());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.pruned_entries + 1, after.pruned_entries);
    FT_ASSERT_EQ(1U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}
