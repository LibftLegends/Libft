#include "../test_internal.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Storage/kv_store.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"

static constexpr char EMPTY_STORE[] = "{\"kv_store\":{}}";
static int64_t g_conditional_delete_seconds;

static std::chrono::system_clock::time_point conditional_delete_clock()
{
    return (std::chrono::system_clock::time_point(
        std::chrono::seconds(g_conditional_delete_seconds)));
}

FT_TEST(test_storage_kv_store_conditional_delete_checks_live_value_without_allocating)
{
    const char *path = "test_storage_conditional_delete.json";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, EMPTY_STORE, sizeof(EMPTY_STORE) - 1U));
    kv_store store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("target", "current"));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, store.kv_delete_if_value_matches("target", "old"));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, store.kv_delete_if_value_matches("target", "currenx"));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, store.kv_delete_if_value_matches("target", ft_nullptr));
    cma_set_alloc_limit(1);
    const int32_t deletion = store.kv_delete_if_value_matches("target", "current");
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, deletion);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, store.kv_delete_if_value_matches("target", "current"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("target", ""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_delete_if_value_matches("target", ""));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    return (1);
}

FT_TEST(test_storage_kv_store_conditional_delete_handles_expired_aliases)
{
    const char *path = "test_storage_conditional_delete_expiry.json";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, EMPTY_STORE, sizeof(EMPTY_STORE) - 1U));
    kv_store store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(path));
    g_conditional_delete_seconds = 100;
    time_set_clock_now_hook(conditional_delete_clock);
    const int32_t alias_setup = store.kv_set("alias", "current", 1);
    const int32_t target_setup = store.kv_set("target", "current");
    const char *expected = store.kv_get("alias");
    const ft_bool has_alias = expected != ft_nullptr;
    g_conditional_delete_seconds = 101;
    const int32_t live_deletion = store.kv_delete_if_value_matches("target", expected);
    const int32_t expired_setup = store.kv_set("expired", "current", 1);
    g_conditional_delete_seconds = 102;
    const int32_t expired_deletion = store.kv_delete_if_value_matches("expired", "current");
    time_reset_clock_now_hook();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, alias_setup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, expired_setup);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target_setup);
    FT_ASSERT_EQ(FT_TRUE, has_alias);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live_deletion);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, expired_deletion);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    return (1);
}

static int32_t record_conditional_delete(const ft_vector<kv_store_operation> &operations,
    void *context)
{
    if (operations.size() != 1 || operations[0]._type != KV_STORE_OPERATION_TYPE_DELETE
        || operations[0]._key != "target")
        return (FT_ERR_INVALID_OPERATION);
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_storage_kv_store_conditional_delete_notifies_only_after_commit)
{
    const char *path = "test_storage_conditional_delete_replication.json";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path, EMPTY_STORE, sizeof(EMPTY_STORE) - 1U));
    kv_store store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.initialize(path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("target", "current"));
    uint32_t notifications = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(
            record_conditional_delete, ft_nullptr, &notifications, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, store.kv_delete_if_value_matches("target", "old"));
    cma_set_alloc_limit(1);
    const int32_t failed_deletion = store.kv_delete_if_value_matches("target", "current");
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, failed_deletion);
    FT_ASSERT_EQ(0U, notifications);
    FT_ASSERT(store.kv_contains("target"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_delete_if_value_matches("target", "current"));
    FT_ASSERT_EQ(1U, notifications);
    FT_ASSERT(!store.kv_contains("target"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path));
    return (1);
}
