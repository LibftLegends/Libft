#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Template/move.hpp"

FT_TEST(test_storage_kv_store_insert_if_absent_reuses_owned_buffers)
{
    constexpr char PATH[] = "test_storage_unique_owned_insert.json";
    constexpr char DOCUMENT[] = "{\"kv_store\":{}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(PATH, DOCUMENT, sizeof(DOCUMENT) - 1U));
    kv_store store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(PATH));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("seed", "seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("temporary", "warm"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_delete("temporary"));
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("target"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("original"));
    const char *key_buffer = key.c_str();
    const char *value_buffer = value.c_str();
    cma_set_alloc_limit(1);
    const int32_t inserted = store.kv_insert_if_absent(ft_move(key), ft_move(value));
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, inserted);
    FT_ASSERT(store.kv_get("target") == value_buffer);
    const auto *entry = store._data.find_as("target");
    FT_ASSERT(entry != store._data.end());
    FT_ASSERT(entry->key.c_str() == key_buffer);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.assign("target", sizeof("target") - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign("replacement", sizeof("replacement") - 1U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, store.kv_insert_if_absent(ft_move(key), ft_move(value)));
    FT_ASSERT(store.kv_get("target") == value_buffer);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(PATH));
    return (1);
}

static int32_t observe_unique_store_insert(const ft_vector<kv_store_operation> &operations,
    void *context)
{
    if (operations.size() != 1 || operations[0]._type != KV_STORE_OPERATION_TYPE_SET
        || operations[0]._key != "target" || operations[0]._value != "original"
        || operations[0]._has_ttl)
        return (FT_ERR_INVALID_OPERATION);
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_storage_kv_store_insert_if_absent_notifies_for_committed_entries)
{
    constexpr char PATH[] = "test_storage_unique_replicated_insert.json";
    constexpr char DOCUMENT[] = "{\"kv_store\":{}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(PATH, DOCUMENT, sizeof(DOCUMENT) - 1U));
    kv_store store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(PATH));
    uint32_t notifications = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(
        observe_unique_store_insert, ft_nullptr, &notifications, FT_FALSE));
    ft_string key;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.initialize("target"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("original"));
    cma_set_alloc_limit(1);
    const int32_t failed = store.kv_insert_if_absent(ft_move(key), ft_move(value));
    cma_set_alloc_limit(0);
    FT_ASSERT(failed != FT_ERR_SUCCESS);
    FT_ASSERT(!store.kv_contains("target"));
    FT_ASSERT_EQ(0U, notifications);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_insert_if_absent(ft_move(key), ft_move(value)));
    FT_ASSERT_EQ(1U, notifications);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, key.assign("target", sizeof("target") - 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.assign("replacement", sizeof("replacement") - 1U));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, store.kv_insert_if_absent(ft_move(key), ft_move(value)));
    FT_ASSERT_EQ(1U, notifications);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(PATH));
    return (1);
}
