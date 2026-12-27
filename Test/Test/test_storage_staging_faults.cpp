#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include <string>
#include <algorithm>

// STO-X04
FT_TEST(test_storage_stage_update_reserve)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    ft_size_t index = 0;
    while (index < 9)
    {
        const auto key = std::to_string(index);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_set(key.c_str(), "old"));
        kv_store_operation op{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(op, key.c_str(), "new"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(op)));
        ++index;
    }
    const auto *end = owner._data.end();
    const auto size = owner._data.size();
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
        FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT(heap.control.denied_size > 0);
    }
    FT_ASSERT_EQ(size, owner._data.size());
    FT_ASSERT(end == owner._data.end());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    index = 0;
    while (index < ops.size())
    {
        FT_ASSERT_EQ(0, ft_strcmp("old", owner.kv_get(ops[index]._key.c_str())));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(ops));
    index = 0;
    while (index < ops.size())
    {
        FT_ASSERT_EQ(0, ft_strcmp("new", owner.kv_get(ops[index]._key.c_str())));
        ++index;
    }
    return (1);
}

// STO-X05
FT_TEST(test_storage_stage_addition_growth)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    ft_size_t index = 0;
    while (index < 9)
    {
        const auto key = std::to_string(index);
        kv_store_operation op{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(op, key.c_str(), "new"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(op)));
        ++index;
    }
    const auto *end = owner._data.end();
    const auto size = owner._data.size();
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(19U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
        FT_ASSERT_EQ(19U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT(heap.control.denied_size >= 9U * sizeof(kv_store_snapshot_entry));
    }
    FT_ASSERT_EQ(size, owner._data.size());
    FT_ASSERT(end == owner._data.end());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(ops));
    index = 0;
    while (index < ops.size())
    {
        FT_ASSERT_EQ(0, ft_strcmp("new", owner.kv_get(ops[index]._key.c_str())));
        ++index;
    }
    return (1);
}

// STO-X06
FT_TEST(test_storage_stage_final_map)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    ft_size_t index = 0;
    while (index < 2)
    {
        const auto key = std::to_string(index);
        kv_store_operation op{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(op, key.c_str(), "new"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(op)));
        ++index;
    }
    const auto *end = owner._data.end();
    const auto size = owner._data.size();
    FT_ASSERT_EQ(size, owner._data.capacity());
    const auto capacity = std::max(size + 2U, owner._data.next_insert_capacity());
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
        FT_ASSERT_EQ(5U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT_EQ(capacity * sizeof(Pair<ft_string, kv_store_entry>), heap.control.denied_size);
    }
    FT_ASSERT_EQ(size, owner._data.size());
    FT_ASSERT(end == owner._data.end());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(ops));
    index = 0;
    while (index < ops.size())
    {
        FT_ASSERT_EQ(0, ft_strcmp("new", owner.kv_get(ops[index]._key.c_str())));
        ++index;
    }
    return (1);
}

// STO-X07
FT_TEST(test_storage_stage_addition_value)
{
    kv_store owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("Fixtures/lifecycle_store.json"));
    ft_vector<kv_store_operation> ops;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.initialize());
    ft_size_t index = 0;
    while (index < 2)
    {
        const auto key = std::to_string(index);
        kv_store_operation op{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, kv_store_init_set_operation(op, key.c_str(), "new"));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ops.push_back(ft_move(op)));
        ++index;
    }
    const auto *end = owner._data.end();
    const auto size = owner._data.size();
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.kv_apply(ops));
        FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT(heap.control.denied_size > 0);
    }
    FT_ASSERT_EQ(size, owner._data.size());
    FT_ASSERT(end == owner._data.end());
    FT_ASSERT_EQ(0, ft_strcmp("value", owner.kv_get("sample")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.kv_apply(ops));
    index = 0;
    while (index < ops.size())
    {
        FT_ASSERT_EQ(0, ft_strcmp("new", owner.kv_get(ops[index]._key.c_str())));
        ++index;
    }
    return (1);
}
