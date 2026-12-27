#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"

// STO-T5a
FT_TEST(test_storage_suffix_zero)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_delete_unreplicated_keys_by_suffix(ft_nullptr, 0, ""));
    FT_ASSERT_EQ(0, ft_strcmp("1", owner.kv_get("red/one.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("2", owner.kv_get("blue/next.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T5b
FT_TEST(test_storage_suffix_null)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_delete_unreplicated_keys_by_suffix(ft_nullptr, 2, ".tmp"));
    FT_ASSERT_EQ(0, ft_strcmp("1", owner.kv_get("red/one.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("2", owner.kv_get("blue/next.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T5c
FT_TEST(test_storage_suffix_empty)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    const std::string_view prefixes[] = {"red/", "blue/"};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_delete_unreplicated_keys_by_suffix(prefixes, 2, ""));
    FT_ASSERT_EQ(0, ft_strcmp("1", owner.kv_get("red/one.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("2", owner.kv_get("blue/next.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T5d
FT_TEST(test_storage_suffix_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    const std::string_view prefixes[] = {"red/", "blue/"};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_delete_unreplicated_keys_by_suffix(prefixes, 2, ".tmp"));
    }
    FT_ASSERT_EQ(0, ft_strcmp("1", owner.kv_get("red/one.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("2", owner.kv_get("blue/next.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T5e
FT_TEST(test_storage_suffix_match)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    const std::string_view prefixes[] = {"red/", "blue/"};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_delete_unreplicated_keys_by_suffix(prefixes, 2, ".tmp"));
    FT_ASSERT(!owner.kv_contains("red/one.tmp"));
    FT_ASSERT(!owner.kv_contains("blue/next.tmp"));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T6
FT_TEST(test_storage_suffix_listener)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.tmp", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("blue/next.tmp", "2"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("red/one.txt", "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set("green/two.tmp", "4"));
    const std::string_view prefixes[] = {"red/", "blue/"};
    int32_t notifications = 0;
    const auto notify = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_replication_sink(notify, ft_nullptr,
        &notifications, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, owner.kv_delete_unreplicated_keys_by_suffix(prefixes, 2, ".tmp"));
    FT_ASSERT_EQ(0, notifications);
    FT_ASSERT_EQ(0, ft_strcmp("1", owner.kv_get("red/one.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("2", owner.kv_get("blue/next.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("3", owner.kv_get("red/one.txt")));
    FT_ASSERT_EQ(0, ft_strcmp("4", owner.kv_get("green/two.tmp")));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T7a
FT_TEST(test_storage_ship_delivered)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    int32_t calls = 0;
    const auto receive = [](const ft_vector<kv_store_snapshot_entry> &entries,
        void *context) -> int32_t
    {
        if (entries.size() == 1 && entries[0].key == "sample"
            && entries[0].value == "value" && !entries[0].has_expiration)
            ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.ship_replication_snapshot(receive, &calls));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T7b
FT_TEST(test_storage_ship_refused)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    int32_t calls = 0;
    const auto receive = [](const ft_vector<kv_store_snapshot_entry> &entries,
        void *context) -> int32_t
    {
        if (entries.size() == 1 && entries[0].key == "sample"
            && entries[0].value == "value" && !entries[0].has_expiration)
            ++*static_cast<int32_t *>(context);
        return (FT_ERR_NO_MEMORY);
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.ship_replication_snapshot(receive, &calls));
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T7c
FT_TEST(test_storage_ship_missing)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    int32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.ship_replication_snapshot(ft_nullptr, &calls));
    FT_ASSERT_EQ(0, calls);
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    return (1);
}

// STO-T2
FT_TEST(test_storage_counter_duplicate)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation record0{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record0, "seq", "47"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record0)));
    kv_store_operation record1{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record1, "seq", "47"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record1)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 2));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("seq"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT(ops[0]._key == "seq" && ops[0]._value == "47");
    FT_ASSERT(ops[1]._key == "seq" && ops[1]._value == "47");
    return (1);
}

// STO-T3a
FT_TEST(test_storage_counter_excess)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation record0{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record0, "seq", "47"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record0)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 2));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("seq"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT(ops[0]._key == "seq" && ops[0]._value == "47");
    return (1);
}

// STO-T3b
FT_TEST(test_storage_counter_lock)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation record0{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record0, "seq", "47"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record0)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.enable_thread_safety());
    {
        parser_lock_error failure;
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 1));
    }
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("seq"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT(ops[0]._key == "seq" && ops[0]._value == "47");
    return (1);
}

// STO-T3c
FT_TEST(test_storage_counter_delete)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation record0{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_delete_operation(record0, "sample"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record0)));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 1));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("seq"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT(ops[0]._key == "sample");
    return (1);
}

// STO-T3e
FT_TEST(test_storage_counter_empty)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    kv_store_operation record0{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record0, "seq", "47"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record0)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops[0]._key.assign("", 0));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.kv_apply_incrementing(ops, 1));
    FT_ASSERT_EQ(FT_FALSE, owner.kv_contains("seq"));
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT(ops[0]._key == "" && ops[0]._value == "47");
    return (1);
}
