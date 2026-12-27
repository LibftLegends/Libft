#include "../test_internal.hpp"
#include "../../Modules/Application/application_auth_service.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <atomic>
#include <thread>

static constexpr char TOTAL_KEY[] = "application/auth/audit/failed_count/fixture-user";
static constexpr char CONSECUTIVE_KEY[] = "application/auth/audit/consecutive_failed_count/fixture-user";
static constexpr char ADDRESS_KEY[] = "application/auth/audit/last_failed_ip/fixture-user";
static constexpr char TIMESTAMP_KEY[] = "application/auth/audit/last_failed_timestamp/fixture-user";
static constexpr uint32_t ATTEMPTS_PER_CALLER = 48;

static int32_t inspect_failed_login_batch(const ft_vector<kv_store_operation> &operations, void *context)
{
    if (operations.size() != 4 || operations[0]._key != TOTAL_KEY
        || operations[1]._key != CONSECUTIVE_KEY || operations[2]._key != ADDRESS_KEY
        || operations[3]._key != TIMESTAMP_KEY || operations[0]._value != "97"
        || operations[1]._value != "97" || operations[2]._value != "192.0.2.3")
        return (FT_ERR_INVALID_OPERATION);
    ft_size_t index = 0;
    while (index < operations.size())
    {
        if (operations[index]._type != KV_STORE_OPERATION_TYPE_SET || !operations[index]._has_value)
            return (FT_ERR_INVALID_OPERATION);
        ++index;
    }
    ++*static_cast<uint32_t *>(context);
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_application_auth_service_rejects_counter_configuration)
{
    constexpr char DATABASE[] = "{\"kv_store\":{}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_auth_counter", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user("fixture-user", "fixture-password"));
    kv_store &store = service._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(TOTAL_KEY, "17"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(CONSECUTIVE_KEY, "invalid"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(ADDRESS_KEY, "previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(TIMESTAMP_KEY, "100"));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, service.record_login_failure("fixture-user", "ignored"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(TOTAL_KEY), "17"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(CONSECUTIVE_KEY), "invalid"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(ADDRESS_KEY), "previous"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(TIMESTAMP_KEY), "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}

FT_TEST(test_application_auth_service_rejects_counter_out_of_range)
{
    constexpr char DATABASE[] = "{\"kv_store\":{}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_auth_counter", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user("fixture-user", "fixture-password"));
    kv_store &store = service._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(TOTAL_KEY, "17"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(CONSECUTIVE_KEY, "9223372036854775807"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(ADDRESS_KEY, "previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(TIMESTAMP_KEY, "100"));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, service.record_login_failure("fixture-user", "ignored"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(TOTAL_KEY), "17"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(CONSECUTIVE_KEY), "9223372036854775807"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(ADDRESS_KEY), "previous"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(TIMESTAMP_KEY), "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}

FT_TEST(test_application_auth_service_failed_login_counters_commit_together)
{
    constexpr char DATABASE[] = "{\"kv_store\":{}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_auth_counter", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user("fixture-user", "fixture-password"));
    kv_store &store = service._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(TOTAL_KEY, "0"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(CONSECUTIVE_KEY, "0"));
    std::atomic<ft_bool> start{FT_FALSE};
    const auto record = [&service](const char *address, uint32_t &completed)
    {
        while (completed < ATTEMPTS_PER_CALLER
            && service.record_login_failure("fixture-user", address) == FT_ERR_SUCCESS)
            ++completed;
        return ;
    };
    uint32_t worker_completed = 0;
    std::thread worker([&]()
    {
        while (!start.load(std::memory_order_acquire))
            std::this_thread::yield();
        record("192.0.2.1", worker_completed);
        return ;
    });
    start.store(FT_TRUE, std::memory_order_release);
    uint32_t caller_completed = 0;
    record("192.0.2.2", caller_completed);
    worker.join();
    FT_ASSERT_EQ(ATTEMPTS_PER_CALLER, caller_completed);
    FT_ASSERT_EQ(ATTEMPTS_PER_CALLER, worker_completed);
    int64_t total = 0;
    int64_t consecutive = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_failed_login_count("fixture-user", total));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_consecutive_failed_login_count("fixture-user", consecutive));
    FT_ASSERT_EQ(2U * ATTEMPTS_PER_CALLER, total);
    FT_ASSERT_EQ(total, consecutive);

    uint32_t notifications = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(
        inspect_failed_login_batch, ft_nullptr, &notifications, FT_FALSE));
    ft_string token;
    ft_bool authenticated = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED,
        service.login_user("fixture-user", "wrong-password", "192.0.2.3", token, authenticated));
    FT_ASSERT_EQ(FT_FALSE, authenticated);
    FT_ASSERT_EQ(1U, notifications);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.unregister_replication_sink(
        inspect_failed_login_batch, ft_nullptr, &notifications));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}
