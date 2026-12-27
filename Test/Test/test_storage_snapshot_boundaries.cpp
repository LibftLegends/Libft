#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include <string>

namespace
{
int32_t append_snapshot(ft_vector<kv_store_snapshot_entry> &output,
    const char *key, const char *value, int64_t expiry = 0)
{
    kv_store_snapshot_entry item{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.key.initialize(key));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.value.initialize(value));
    item.has_expiration = expiry != 0;
    item.expiration_timestamp = expiry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(ft_move(item)));
    return (1);
}
}

// STO-S01
FT_TEST(test_storage_snapshot_export_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "prior", "keep", 55));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.export_snapshot(entries));
    }
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT(entries[0].key == "prior" && entries[0].value == "keep");
    FT_ASSERT(entries[0].has_expiration && entries[0].expiration_timestamp == 55);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-S02
FT_TEST(test_storage_snapshot_export_reserve)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "prior", "keep", 55));
    const auto capacity = entries.capacity();
    ft_size_t index = 0;
    while (index < capacity)
    {
        const auto key = std::to_string(index);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set(key.c_str(), "extra"));
        ++index;
    }
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.export_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT(entries[0].key == "prior" && entries[0].value == "keep");
    FT_ASSERT(entries[0].has_expiration && entries[0].expiration_timestamp == 55);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-S03
FT_TEST(test_storage_snapshot_export_later_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "prior", "keep", 55));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("second", "payload"));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.export_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT(entries[0].key == "prior" && entries[0].value == "keep");
    FT_ASSERT(entries[0].has_expiration && entries[0].expiration_timestamp == 55);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("payload", owner.kv_get("second")));
    return (1);
}

// STO-S04
FT_TEST(test_storage_snapshot_export_value)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "prior", "keep", 55));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("second", "payload"));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.export_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT(entries[0].key == "prior" && entries[0].value == "keep");
    FT_ASSERT(entries[0].has_expiration && entries[0].expiration_timestamp == 55);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("payload", owner.kv_get("second")));
    return (1);
}

// STO-S05
FT_TEST(test_storage_suffix_store_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<ft_string> output;
    ft_string old;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize("before"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(ft_move(old)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.export_key_suffixes("sam", output));
    }
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT(output[0] == "before");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.export_key_suffixes("sam", output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT(output[0] == "ple");
    return (1);
}

// STO-S06
FT_TEST(test_storage_suffix_output_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<ft_string> output;
    ft_string old;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, old.initialize("before"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(ft_move(old)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.export_key_suffixes("sam", output));
    }
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT(output[0] == "before");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.export_key_suffixes("sam", output));
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT(output[0] == "ple");
    return (1);
}

// STO-S07
FT_TEST(test_storage_snapshot_import_vector_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "first", "one"));
    FT_ASSERT_EQ(1, append_snapshot(entries, "second", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("dated", "old", 86400));
    const auto schedule = owner._next_expiration;
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.import_snapshot(entries));
    }
    FT_ASSERT_EQ(schedule, owner._next_expiration);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(2U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("old", owner.kv_get("dated")));
    return (1);
}

// STO-S08
FT_TEST(test_storage_snapshot_import_later_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "first", "one"));
    FT_ASSERT_EQ(1, append_snapshot(entries, "second", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("dated", "old", 86400));
    const auto schedule = owner._next_expiration;
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.import_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(schedule, owner._next_expiration);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(2U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("old", owner.kv_get("dated")));
    return (1);
}

// STO-S09
FT_TEST(test_storage_snapshot_import_later_value)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(1, append_snapshot(entries, "first", "one"));
    FT_ASSERT_EQ(1, append_snapshot(entries, "second", "two"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("dated", "old", 86400));
    const auto schedule = owner._next_expiration;
    kv_store_metrics before{};
    kv_store_metrics after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(before));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.import_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(schedule, owner._next_expiration);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_metrics(after));
    FT_ASSERT_EQ(before.set_operations, after.set_operations);
    FT_ASSERT_EQ(before.delete_operations, after.delete_operations);
    FT_ASSERT_EQ(before.get_hits, after.get_hits);
    FT_ASSERT_EQ(before.get_misses, after.get_misses);
    FT_ASSERT_EQ(2U, owner._data.size());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(0, ft_strcmp("old", owner.kv_get("dated")));
    return (1);
}

// STO-S10
FT_TEST(test_storage_snapshot_import_index_fallback)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    ft_size_t index = 0;
    while (index < 63)
    {
        const auto key = std::to_string(index);
        FT_ASSERT_EQ(1, append_snapshot(entries, key.c_str(), "initial"));
        ++index;
    }
    FT_ASSERT_EQ(1, append_snapshot(entries, "7", "last", INT64_C(4102444800)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.import_snapshot(entries));
    FT_ASSERT(heap.control.denied_size > 0);
    ft_vector<kv_store_snapshot_entry> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.export_snapshot(output));
    FT_ASSERT_EQ(63U, output.size());
    index = 0;
    while (index < 63)
    {
        FT_ASSERT(output[index].key == std::to_string(index).c_str());
        if (index == 7)
        {
            FT_ASSERT(output[index].value == "last");
            FT_ASSERT(output[index].has_expiration);
            FT_ASSERT_EQ(INT64_C(4102444800), output[index].expiration_timestamp);
        }
        else
        {
            FT_ASSERT(output[index].value == "initial");
            FT_ASSERT(!output[index].has_expiration);
        }
        ++index;
    }
    return (1);
}
