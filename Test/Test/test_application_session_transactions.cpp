#include "test_application_service_fixture.hpp"
#include "test_application_scratch.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/Time/time.hpp"
#include <chrono>
#include <cerrno>
#include <string>

namespace
{
namespace stages = application_service_test;
constexpr char session_key[] = "application/auth/sessions/local";
constexpr char signal_key[] = "application/auth/login_signal/local";
constexpr char last_ip[] = "application/auth/audit/last_successful_ip/local";
constexpr char last_time[] = "application/auth/audit/last_successful_timestamp/local";
constexpr char consecutive[] = "application/auth/audit/consecutive_failed_count/local";

struct transaction_probe
{
    inline static thread_local transaction_probe *current{};
    application_scratch scratch;
    parser_heap heap;
    int32_t number{};
    int32_t hits{};
    int32_t writes{};
    int32_t delivered{};
    ft_size_t detail{};
    ft_size_t commits{};
    ft_bool fail_notice{};

    static int32_t notify(const ft_vector<kv_store_operation> &batch, void *data)
    {
        auto &probe = *static_cast<transaction_probe *>(data);
        ++probe.delivered;
        probe.commits = batch.size();
        if (probe.fail_notice)
        {
            probe.fail_notice = FT_FALSE;
            return (FT_ERR_IO);
        }
        return (FT_ERR_SUCCESS);
    }

    static int64_t write_signal(int32_t, const void *, ft_size_t)
    {
        ++current->writes;
        if (current->number == 17 && current->writes == 1)
            return (1);
        errno = EIO;
        return (-1);
    }

    static void select(stages::stage step, ft_size_t detail)
    {
        const auto id = current->number;
        if ((step == stages::session_clock && (id == 3 || id == 10))
            || (step == stages::failure_clock && id == 20))
        {
            ++current->hits;
            time_set_clock_now_hook([]()
            {
                return (std::chrono::system_clock::time_point(std::chrono::seconds(-1)));
            });
            return ;
        }
        ft_size_t ordinal = 0;
        if ((step == stages::encode_token && (id == 2 || id == 13))
            || (step == stages::session_commit && id == 8)
            || (step == stages::signal_message && id == 16)
            || (step == stages::signal_commit && id == 14)
            || (step == stages::signal_consume && id == 19)
            || (step == stages::audit_value && id == 7 && detail == 1)
            || (step == stages::audit_value && id == 21 && detail == 2))
            ordinal = 1;
        if (step == stages::session_key && id >= 4 && id <= 6)
        {
            ordinal = 1;
            if (id == 5)
                ordinal = 2;
            if (id == 6)
                ordinal = 4;
        }
        if (ordinal && current->heap.deny(ordinal) == FT_ERR_SUCCESS)
        {
            ++current->hits;
            current->detail = detail;
        }
        return ;
    }

    int32_t arm(int32_t id)
    {
        current = this;
        number = id;
        stages::fail_entropy = id == 1 || id == 12;
        stages::observe = select;
        su_set_write_syscall_hook(write_signal);
        if (id == 1 || id == 3 || id == 9 || id == 10 || id == 12 || id == 15
            || id == 17 || id == 18 || id == 20)
            return (1);
        return (heap.begin());
    }

    void reset()
    {
        stages::observe = ft_nullptr;
        stages::fail_entropy = FT_FALSE;
        time_reset_clock_now_hook();
        su_reset_write_syscall_hook();
        current = ft_nullptr;
        return ;
    }

    ~transaction_probe()
    {
        if (current == this)
            reset();
    }
};
}

// APP-TX01
FT_TEST(test_application_session_creation_entropy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(1));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, stages::entropy_calls);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX02
FT_TEST(test_application_session_creation_token_allocation)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(2));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(33U, probe.heap.control.denied_size);
    FT_ASSERT_EQ(1, probe.scratch.small);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX03
FT_TEST(test_application_session_creation_timestamp)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(3));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX04
FT_TEST(test_application_session_creation_key)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(4));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX05
FT_TEST(test_application_session_creation_record)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(5));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX06
FT_TEST(test_application_session_creation_audit_key)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(6));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX07
FT_TEST(test_application_session_creation_audit_value)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(1, probe.arm(7));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX08
FT_TEST(test_application_session_creation_store_staging)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(session_key, "previous"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(transaction_probe::notify, ft_nullptr, &probe, FT_FALSE));
    FT_ASSERT_EQ(1, probe.arm(8));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT_EQ(4U, probe.detail);
    FT_ASSERT_EQ(0, probe.delivered);
    FT_ASSERT_EQ(0, ft_strcmp("previous", store.kv_get(session_key)));
    return (1);
}

// APP-TX09
FT_TEST(test_application_session_creation_postcommit)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_ip, "127.0.0.5"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(last_time, "100"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(consecutive, "3"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(transaction_probe::notify, ft_nullptr, &probe, FT_FALSE));
    probe.fail_notice = FT_TRUE;
    FT_ASSERT_EQ(1, probe.arm(9));
    const auto status = owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT_EQ(0, ft_strcmp("127.0.0.5", store.kv_get(last_ip)));
    FT_ASSERT_EQ(0, ft_strcmp("100", store.kv_get(last_time)));
    FT_ASSERT_EQ(0, ft_strcmp("3", store.kv_get(consecutive)));
    FT_ASSERT(!store.kv_contains(session_key));
    FT_ASSERT(probe.delivered > 0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token != "prior");
    return (1);
}

// APP-TX10
FT_TEST(test_application_session_signal_clock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    int32_t channel[2];
    FT_ASSERT_EQ(0, pipe(channel));
    const auto configured = owner.set_login_signal_output_file_descriptor(channel[1]);
    const auto sent = owner.request_login_signal_one_time_password("local");
    (void)close(channel[1]);
    char bytes[256]{};
    const auto length = read(channel[0], bytes, sizeof(bytes) - 1);
    (void)close(channel[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, configured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sent);
    FT_ASSERT(length > 0);
    auto *code = std::strstr(bytes, ": ");
    FT_ASSERT(code);
    code += 2;
    code[std::strcspn(code, "\r\n")] = 0;
    FT_ASSERT_EQ(1, probe.arm(10));
    const auto status = owner.login_with_signal("local", code, "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(!accepted && token == "prior");
    FT_ASSERT(!store.kv_contains(session_key));
    FT_ASSERT(!store.kv_contains(last_time) && !store.kv_contains(last_ip));
    FT_ASSERT(!store.kv_contains(signal_key));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.authenticate_login_signal_one_time_password("local", code, accepted));
    FT_ASSERT(!accepted);
    return (1);
}

// APP-TX12
FT_TEST(test_application_session_issuance_entropy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(signal_key, "prior"));
    FT_ASSERT_EQ(1, probe.arm(12));
    const auto status = owner.request_login_signal_one_time_password("local");
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, stages::entropy_calls);
    FT_ASSERT_EQ(0, probe.writes);
    FT_ASSERT_EQ(0, ft_strcmp("prior", store.kv_get(signal_key)));
    return (1);
}

// APP-TX13
FT_TEST(test_application_session_issuance_encoding)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(signal_key, "prior"));
    FT_ASSERT_EQ(1, probe.arm(13));
    const auto status = owner.request_login_signal_one_time_password("local");
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(33U, probe.heap.control.denied_size);
    FT_ASSERT_EQ(1, probe.scratch.small);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(0, probe.writes);
    FT_ASSERT_EQ(0, ft_strcmp("prior", store.kv_get(signal_key)));
    return (1);
}

// APP-TX14
FT_TEST(test_application_session_issuance_staging)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set(signal_key, "prior"));
    FT_ASSERT_EQ(1, probe.arm(14));
    const auto status = owner.request_login_signal_one_time_password("local");
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(0, probe.writes);
    FT_ASSERT_EQ(0, ft_strcmp("prior", store.kv_get(signal_key)));
    return (1);
}

// APP-TX15
FT_TEST(test_application_session_issuance_output)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(1, probe.arm(15));
    const auto status = owner.request_login_signal_one_time_password("local");
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, probe.writes);
    FT_ASSERT(!store.kv_contains(signal_key));
    int32_t channel[2];
    FT_ASSERT_EQ(0, pipe(channel));
    const auto configured = owner.set_login_signal_output_file_descriptor(channel[1]);
    const auto sent = owner.request_login_signal_one_time_password("local");
    (void)close(channel[1]);
    char bytes[256]{};
    const auto length = read(channel[0], bytes, sizeof(bytes) - 1);
    (void)close(channel[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, configured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sent);
    FT_ASSERT(length > 0);
    auto *code = std::strstr(bytes, ": ");
    FT_ASSERT(code);
    code += 2;
    code[std::strcspn(code, "\r\n")] = 0;
    ft_bool accepted = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.authenticate_login_signal_one_time_password("local", code, accepted));
    FT_ASSERT(accepted);
    return (1);
}

// APP-TX16
FT_TEST(test_application_session_issuance_message)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    // The failure backend must outlive any store entries allocated during the transaction.
    transaction_probe probe;
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    const std::string user(160, 'u');
    const std::string key = "application/auth/login_signal/" + user;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user(user.c_str(), "fixture-password"));
    auto &store = owner._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(1, probe.arm(16));
    const auto status = owner.request_login_signal_one_time_password(user.c_str());
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(195U, probe.detail);
    FT_ASSERT_EQ(probe.detail, probe.heap.control.denied_size);
    FT_ASSERT_EQ(0, probe.writes);
    FT_ASSERT(!store.kv_contains(key.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    return (1);
}

// APP-TX17
FT_TEST(test_application_session_issuance_partial)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    const std::string user(160, 'u');
    const std::string key = "application/auth/login_signal/" + user;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user(user.c_str(), "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(1, probe.arm(17));
    const auto status = owner.request_login_signal_one_time_password(user.c_str());
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT(probe.writes >= 2);
    FT_ASSERT(!store.kv_contains(key.c_str()));
    return (1);
}

// APP-TX18
FT_TEST(test_application_session_issuance_notice)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(17));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(transaction_probe::notify, ft_nullptr, &probe, FT_FALSE));
    probe.fail_notice = FT_TRUE;
    FT_ASSERT_EQ(1, probe.arm(18));
    const auto status = owner.request_login_signal_one_time_password("local");
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(0, probe.writes);
    FT_ASSERT(probe.delivered > 0);
    FT_ASSERT(!store.kv_contains(signal_key));
    return (1);
}

// APP-TX19
FT_TEST(test_application_session_consumption_notice)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    // The failure backend must outlive any store entries allocated during the transaction.
    transaction_probe probe;
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    int32_t channel[2];
    FT_ASSERT_EQ(0, pipe(channel));
    const auto configured = owner.set_login_signal_output_file_descriptor(channel[1]);
    const auto sent = owner.request_login_signal_one_time_password("local");
    (void)close(channel[1]);
    char bytes[256]{};
    const auto length = read(channel[0], bytes, sizeof(bytes) - 1);
    (void)close(channel[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, configured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sent);
    FT_ASSERT(length > 0);
    auto *code = std::strstr(bytes, ": ");
    FT_ASSERT(code);
    code += 2;
    code[std::strcspn(code, "\r\n")] = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.register_replication_sink(transaction_probe::notify, ft_nullptr, &probe, FT_FALSE));
    ft_bool accepted = FT_TRUE;
    FT_ASSERT_EQ(1, probe.arm(19));
    const auto status = owner.authenticate_login_signal_one_time_password("local", code, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && store.kv_contains(signal_key));
    FT_ASSERT_EQ(0, probe.delivered);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.authenticate_login_signal_one_time_password("local", code, accepted));
    FT_ASSERT(accepted && !store.kv_contains(signal_key));
    FT_ASSERT_EQ(1, probe.delivered);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    return (1);
}

// APP-TX20
FT_TEST(test_application_session_failure_time)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.record_login_failure("local", "127.0.0.9"));
    int64_t timestamp = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_timestamp("local", timestamp));
    FT_ASSERT_EQ(1, probe.arm(20));
    const auto status = owner.login_user("local", "different-fixture", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(!accepted && token == "prior");
    int64_t count = 0;
    int64_t current = 0;
    ft_string address;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_failed_login_count("local", count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_consecutive_failed_login_count("local", count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_ip_address("local", address));
    FT_ASSERT(address == "127.0.0.9");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_timestamp("local", current));
    FT_ASSERT_EQ(timestamp, current);
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}

// APP-TX21
FT_TEST(test_application_session_failure_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    auto &store = owner._credential_store;
    transaction_probe probe;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.record_login_failure("local", "127.0.0.9"));
    int64_t timestamp = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_timestamp("local", timestamp));
    FT_ASSERT_EQ(1, probe.arm(21));
    const auto status = owner.login_user("local", "different-fixture", "127.0.0.1", token, accepted);
    probe.reset();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    FT_ASSERT_EQ(1, probe.hits);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(!accepted && token == "prior");
    int64_t count = 0;
    int64_t current = 0;
    ft_string address;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_failed_login_count("local", count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_consecutive_failed_login_count("local", count));
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_ip_address("local", address));
    FT_ASSERT(address == "127.0.0.9");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_timestamp("local", current));
    FT_ASSERT_EQ(timestamp, current);
    FT_ASSERT(!store.kv_contains(session_key));
    return (1);
}
