#include "test_isolated_case.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/Parser/document_backend.hpp"
#include "../../Modules/Template/move.hpp"
#include <new>
#include <cstdlib>

namespace
{
template <typename T>
ft_bool invalidate(T &object, ft_bool destroyed)
{
    if (destroyed)
        return (object.destroy() == FT_ERR_SUCCESS);
    std::destroy_at(&object);
    new (&object) T();
    return (FT_TRUE);
}

int32_t probe_argument(int32_t id)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_bool destroyed = (id % 2 == 0);
    if (id >= 26 && id <= 31)
        destroyed = !destroyed;
    uint8_t state = FT_CLASS_STATE_UNINITIALISED;
    if (destroyed)
        state = FT_CLASS_STATE_DESTROYED;
    ft_string key;
    ft_string value;
    ft_vector<kv_store_operation> ops;
    ft_vector<kv_store_snapshot_entry> entries;
    ft_vector<ft_string> suffixes;
    ft_memory_document_source source;
    ft_memory_document_sink sink;

    if (id <= 4)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("absent"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("payload"));
        if (id <= 2)
        {
            FT_ASSERT(invalidate(key, destroyed));
        }
        else
            FT_ASSERT(invalidate(value, destroyed));
    }
    else if (id <= 18 || id >= 33)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
        if (id == 5 || id == 6 || id == 13 || id == 14)
        {
            FT_ASSERT(invalidate(ops, destroyed));
        }
        else
        {
            if (id >= 33)
            {
                kv_store_operation counter{};
                FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(counter, "seq", "0"));
                FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(counter)));
            }
            kv_store_operation record{};
            if (id == 11 || id == 12 || id >= 37)
            {
                FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_delete_operation(record, "sample"));
            }
            else
                FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record, "other", "0"));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record)));
            auto &last = ops[ops.size() - 1];
            if (id == 9 || id == 10 || id == 17 || id == 18 || id == 35 || id == 36)
            {
                FT_ASSERT(invalidate(last._value, destroyed));
            }
            else
                FT_ASSERT(invalidate(last._key, destroyed));
        }
    }
    else if (id <= 24)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
        if (id <= 20)
        {
            FT_ASSERT(invalidate(entries, destroyed));
        }
        else
        {
            kv_store_snapshot_entry item{};
            FT_ASSERT_EQ(FT_ERR_SUCCESS, item.key.initialize("item"));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, item.value.initialize("payload"));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.push_back(ft_move(item)));
            if (id <= 22)
            {
                FT_ASSERT(invalidate(entries[0].key, destroyed));
            }
            else
                FT_ASSERT(invalidate(entries[0].value, destroyed));
        }
    }
    else if (id == 27)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, suffixes.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, suffixes.destroy());
    }
    else if (id == 29)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.destroy());
    }
    else if (id == 31)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    }
    const char *delegate = "ft_string";
    if (id == 5 || id == 6 || id == 13 || id == 14 || id == 19 || id == 20
        || id == 26 || id == 27)
        delegate = "ft_vector";
    if (id >= 28 && id <= 31)
        delegate = "ft_memory_document";
    const auto guarded = argument_guard(state, "kv_store::", delegate, [&]()
    {
        if (id <= 4)
            (void)owner.kv_insert_if_absent(ft_move(key), ft_move(value));
        else if (id <= 12)
            (void)owner.kv_apply(ops);
        else if (id <= 18 || id >= 33)
            (void)owner.kv_apply_incrementing(ops, 1);
        else if (id <= 24)
            (void)owner.import_snapshot(entries);
        else if (id <= 27)
            (void)owner.export_key_suffixes("sam", suffixes);
        else if (id <= 29)
            (void)owner.write_snapshot(sink);
        else
            (void)owner.read_snapshot(source);
        return ;
    }, [&]()
    {
        return (id < 33 || ops[0]._value == "0");
    });
    if (guarded == 1)
        std::_Exit(0);
    std::_Exit(7);
}
}

int32_t storage_argument_child(int32_t id)
{
    if (id < 1 || id > 38 || id == 25 || id == 32)
        return (2);
    (void)probe_argument(id);
    return (3);
}

// STO-A01
FT_TEST(test_storage_insert_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(1, isolated_storage));
    return (1);
}

// STO-A02
FT_TEST(test_storage_insert_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(2, isolated_storage));
    return (1);
}

// STO-A03
FT_TEST(test_storage_insert_value_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(3, isolated_storage));
    return (1);
}

// STO-A04
FT_TEST(test_storage_insert_value_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(4, isolated_storage));
    return (1);
}

// STO-A05
FT_TEST(test_storage_apply_vector_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(5, isolated_storage));
    return (1);
}

// STO-A06
FT_TEST(test_storage_apply_vector_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(6, isolated_storage));
    return (1);
}

// STO-A07
FT_TEST(test_storage_set_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(7, isolated_storage));
    return (1);
}

// STO-A08
FT_TEST(test_storage_set_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(8, isolated_storage));
    return (1);
}

// STO-A09
FT_TEST(test_storage_set_value_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(9, isolated_storage));
    return (1);
}

// STO-A10
FT_TEST(test_storage_set_value_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(10, isolated_storage));
    return (1);
}

// STO-A11
FT_TEST(test_storage_delete_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(11, isolated_storage));
    return (1);
}

// STO-A12
FT_TEST(test_storage_delete_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(12, isolated_storage));
    return (1);
}

// STO-A13
FT_TEST(test_storage_increment_vector_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(13, isolated_storage));
    return (1);
}

// STO-A14
FT_TEST(test_storage_increment_vector_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(14, isolated_storage));
    return (1);
}

// STO-A15
FT_TEST(test_storage_counter_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(15, isolated_storage));
    return (1);
}

// STO-A16
FT_TEST(test_storage_counter_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(16, isolated_storage));
    return (1);
}

// STO-A17
FT_TEST(test_storage_counter_value_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(17, isolated_storage));
    return (1);
}

// STO-A18
FT_TEST(test_storage_counter_value_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(18, isolated_storage));
    return (1);
}

// STO-A19
FT_TEST(test_storage_import_vector_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(19, isolated_storage));
    return (1);
}

// STO-A20
FT_TEST(test_storage_import_vector_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(20, isolated_storage));
    return (1);
}

// STO-A21
FT_TEST(test_storage_import_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(21, isolated_storage));
    return (1);
}

// STO-A22
FT_TEST(test_storage_import_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(22, isolated_storage));
    return (1);
}

// STO-A23
FT_TEST(test_storage_import_value_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(23, isolated_storage));
    return (1);
}

// STO-A24
FT_TEST(test_storage_import_value_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(24, isolated_storage));
    return (1);
}

// STO-A26
FT_TEST(test_storage_suffix_vector_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(26, isolated_storage));
    return (1);
}

// STO-A27
FT_TEST(test_storage_suffix_vector_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(27, isolated_storage));
    return (1);
}

// STO-A28
FT_TEST(test_storage_snapshot_sink_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(28, isolated_storage));
    return (1);
}

// STO-A29
FT_TEST(test_storage_snapshot_sink_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(29, isolated_storage));
    return (1);
}

// STO-A30
FT_TEST(test_storage_snapshot_source_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(30, isolated_storage));
    return (1);
}

// STO-A31
FT_TEST(test_storage_snapshot_source_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(31, isolated_storage));
    return (1);
}

// STO-A33
FT_TEST(test_storage_trailing_key_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(33, isolated_storage));
    return (1);
}

// STO-A34
FT_TEST(test_storage_trailing_key_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(34, isolated_storage));
    return (1);
}

// STO-A35
FT_TEST(test_storage_trailing_value_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(35, isolated_storage));
    return (1);
}

// STO-A36
FT_TEST(test_storage_trailing_value_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(36, isolated_storage));
    return (1);
}

// STO-A37
FT_TEST(test_storage_trailing_delete_fresh)
{
    FT_ASSERT_EQ(0, run_isolated_case(37, isolated_storage));
    return (1);
}

// STO-A38
FT_TEST(test_storage_trailing_delete_destroyed)
{
    FT_ASSERT_EQ(0, run_isolated_case(38, isolated_storage));
    return (1);
}

// STO-A25
FT_TEST(test_storage_export_destroyed_vector)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_snapshot_entry> entries;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entries.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.export_snapshot(entries));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, entries.is_initialised());
    FT_ASSERT_EQ(1U, entries.size());
    FT_ASSERT(entries[0].key == "sample");
    FT_ASSERT(entries[0].value == "value");
    FT_ASSERT_EQ(FT_FALSE, entries[0].has_expiration);
    return (1);
}

// STO-A32
FT_TEST(test_storage_apply_preserves_input_buffers)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    kv_store_operation record{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(record, "item", "payload"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(record)));
    const auto &input = ops;
    const auto *key = input[0]._key.c_str();
    const auto *value = input[0]._value.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(input));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, input.is_initialised());
    FT_ASSERT_EQ(1U, input.size());
    FT_ASSERT(input[0]._key.is_initialised());
    FT_ASSERT(input[0]._value.is_initialised());
    FT_ASSERT(input[0]._key.c_str() == key && input[0]._key == "item");
    FT_ASSERT(input[0]._value.c_str() == value && input[0]._value == "payload");
    const auto *stored = owner.kv_get("item");
    FT_ASSERT(stored && stored != value && std::strcmp(stored, "payload") == 0);
    return (1);
}
