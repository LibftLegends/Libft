#include "../test_internal.hpp"
#include <string>
#include "../../Modules/Application/application_auth_service.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Filesystem/filesystem.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Time/time.hpp"

static constexpr char SESSION_KEY[] = "application/auth/sessions/fixture-user";
static constexpr char SUCCESS_IP_KEY[] = "application/auth/audit/last_successful_ip/fixture-user";
static constexpr char SUCCESS_TIME_KEY[] = "application/auth/audit/last_successful_timestamp/fixture-user";
static constexpr char FAILURE_COUNT_KEY[] = "application/auth/audit/consecutive_failed_count/fixture-user";
static thread_local uint32_t g_session_clock_reads;

static std::chrono::system_clock::time_point fail_session_expiration_clock()
{
    ++g_session_clock_reads;
    if (g_session_clock_reads == 1)
        return (std::chrono::system_clock::time_point(std::chrono::seconds(1000)));
    return (std::chrono::system_clock::time_point(std::chrono::seconds(-1)));
}

struct auth_session_transaction_sink
{
    kv_store *store;
    uint32_t batches = 0;
    ft_bool replace_session = FT_FALSE;
    ft_bool replacement_written = FT_FALSE;
};

static int32_t observe_session_transaction(const ft_vector<kv_store_operation> &operations,
    void *context)
{
    auto &sink = *static_cast<auth_session_transaction_sink *>(context);
    if (sink.batches != 0 && sink.replace_session)
        return (FT_ERR_SUCCESS);
    if (operations.size() != 4 || operations[0]._key != SESSION_KEY
        || operations[1]._key != FAILURE_COUNT_KEY || operations[2]._key != SUCCESS_IP_KEY
        || operations[3]._key != SUCCESS_TIME_KEY || !operations[0]._has_ttl)
        return (FT_ERR_INVALID_OPERATION);
    if (!sink.replace_session)
    {
        ft_size_t index = 0;
        while (index < operations.size())
        {
            if (!operations[index]._has_value || operations[index]._type != KV_STORE_OPERATION_TYPE_SET
                || (index != 0 && operations[index]._has_ttl))
                return (FT_ERR_INVALID_OPERATION);
            ++index;
        }
        if (operations[0]._ttl_seconds != 60 || operations[1]._value != "0"
            || operations[2]._value != "192.0.2.88" || operations[0]._value.size() < 33U
            || operations[3]._value.size() == 0
            || std::string(operations[0]._value.c_str() + 32)
                != std::string("|192.0.2.88|") + operations[3]._value.c_str())
            return (FT_ERR_INVALID_OPERATION);
    }
    ++sink.batches;
    if (!sink.replace_session)
        return (FT_ERR_SUCCESS);
    sink.replacement_written = sink.store->kv_set(SESSION_KEY, "newer|other|999") == FT_ERR_SUCCESS;
    return (FT_ERR_IO);
}

FT_TEST(test_application_auth_service_ttl_failure_preserves_audit)
{
    constexpr char DATABASE[] = "{\"kv_store\":{\"application/auth/sessions/fixture-user\":\"previous|192.0.2.1|100\","
        "\"application/auth/audit/last_successful_timestamp/fixture-user\":\"100\",\"application/auth/audit/last_successful_ip/fixture-user\":\"old\",\"application/auth/audit/consecutive_failed_count/fixture-user\":\"3\"}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_session_transaction", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user("fixture-user", "fixture-password"));
    kv_store &store = service._credential_store;
    auth_session_transaction_sink sink = {&store};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(
        observe_session_transaction, ft_nullptr, &sink, FT_FALSE));
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("192.0.2.88"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.set_login_session_timeout_seconds(60));
    g_session_clock_reads = 0;
    time_set_clock_now_hook(fail_session_expiration_clock);
    const int32_t clock_failure = service.begin_user_session("fixture-user", token.c_str(), token);
    time_reset_clock_now_hook();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, clock_failure);
    FT_ASSERT_EQ(2U, g_session_clock_reads);
    FT_ASSERT(token == "192.0.2.88");
    FT_ASSERT_EQ(0U, sink.batches);
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SESSION_KEY), "previous|192.0.2.1|100"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SUCCESS_TIME_KEY), "100"));

    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SUCCESS_IP_KEY), "old"));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(FAILURE_COUNT_KEY), "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}

FT_TEST(test_application_auth_service_creates_session_and_audit_in_one_transaction)
{
    constexpr char DATABASE[] = "{\"kv_store\":{\"application/auth/sessions/fixture-user\":\"previous|192.0.2.1|100\","
        "\"application/auth/audit/last_successful_timestamp/fixture-user\":\"100\",\"application/auth/audit/last_successful_ip/fixture-user\":\"old\",\"application/auth/audit/consecutive_failed_count/fixture-user\":\"3\"}}";
    ft_string path;
    ft_string root;
    ft_string name;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, path.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, root.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, name.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("libft_session_transaction", "json", &path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_split_path(path.c_str(), &root, &name));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(path.c_str(), DATABASE, sizeof(DATABASE) - 1U));
    application_auth_service service;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.initialize(root.c_str(), name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.register_user("fixture-user", "fixture-password"));
    kv_store &store = service._credential_store;
    auth_session_transaction_sink sink = {&store};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(
        observe_session_transaction, ft_nullptr, &sink, FT_FALSE));
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("192.0.2.88"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.set_login_session_timeout_seconds(60));
    ft_bool authenticated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.login_user(
        "fixture-user", "fixture-password", token.c_str(), token, authenticated));
    FT_ASSERT_EQ(FT_TRUE, authenticated);
    FT_ASSERT_EQ(1U, sink.batches);
    FT_ASSERT_EQ(32U, token.size());
    const char *stored_session = store.kv_get(SESSION_KEY);
    FT_ASSERT(stored_session != ft_nullptr);
    FT_ASSERT_EQ(0, ft_memcmp(stored_session, token.c_str(), token.size()));
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SUCCESS_IP_KEY), "192.0.2.88"));
    int64_t session_timestamp = -1;
    int64_t audit_timestamp = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_login_session_timestamp("fixture-user", session_timestamp));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.get_last_successful_login_timestamp("fixture-user", audit_timestamp));
    FT_ASSERT_EQ(session_timestamp, audit_timestamp);

    sink.batches = 0;
    sink.replace_session = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.assign("prior output", 12));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, service.begin_user_session("fixture-user", "address", token));
    FT_ASSERT(token == "prior output");
    FT_ASSERT_EQ(FT_TRUE, sink.replacement_written);
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SESSION_KEY), "newer|other|999"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.unregister_replication_sink(
        observe_session_transaction, ft_nullptr, &sink));
    char signal_hash[65];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.build_login_signal_one_time_password_hash(
        "fixture-code", signal_hash, sizeof(signal_hash)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/login_signal/fixture-user", signal_hash));
    authenticated = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.login_with_signal(
        "fixture-user", "fixture-code", "192.0.2.90", token, authenticated));
    FT_ASSERT_EQ(FT_TRUE, authenticated);
    FT_ASSERT_EQ(32U, token.size());
    FT_ASSERT_EQ(0, ft_strcmp(store.kv_get(SUCCESS_IP_KEY), "192.0.2.90"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(path.c_str()));
    return (1);
}
