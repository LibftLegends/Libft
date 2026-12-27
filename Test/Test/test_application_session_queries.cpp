#include "test_application_store_denial.hpp"

// APP-TX22
FT_TEST(test_application_session_login_session_client_ip_address_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_login_session_client_ip_address("local", output));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT(output == "keep");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_client_ip_address("local", output));
    FT_ASSERT(output == "127.0.0.1");
    return (1);
}

// APP-TX23
FT_TEST(test_application_session_login_session_timestamp_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    int64_t output = -51;
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_login_session_timestamp("local", output));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(-51, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_timestamp("local", output));
    FT_ASSERT(output > 0);
    return (1);
}

// APP-TX24
FT_TEST(test_application_session_last_failed_login_ip_address_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.record_login_failure("local", "127.0.0.1"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_last_failed_login_ip_address("local", output));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT(output == "keep");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_ip_address("local", output));
    FT_ASSERT(output == "127.0.0.1");
    return (1);
}

// APP-TX25
FT_TEST(test_application_session_last_successful_login_ip_address_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_last_successful_login_ip_address("local", output));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT(output == "keep");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_successful_login_ip_address("local", output));
    FT_ASSERT(output == "127.0.0.1");
    return (1);
}

// APP-TX26
FT_TEST(test_application_session_absent_end)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    int32_t calls = 0;
    const auto notify = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_SUCCESS);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._credential_store.register_replication_sink(
        notify, ft_nullptr, &calls, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.end_user_session("local"));
    FT_ASSERT_EQ(0, calls);
    ft_bool exists = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(exists);
    return (1);
}

// APP-TX27
FT_TEST(test_application_session_delete_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    {
        store_denial fault(owner._credential_store, 1);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.end_user_session("local"));
        FT_ASSERT_EQ(1, fault.calls);
    }
    ft_bool logged = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_user_logged_in("local", logged));
    FT_ASSERT(logged);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.end_user_session("local"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_user_logged_in("local", logged));
    FT_ASSERT(!logged);
    return (1);
}

// APP-TX28
FT_TEST(test_application_session_status_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    ft_bool logged = FT_TRUE;
    store_denial fault(owner._credential_store, 1);
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.is_user_logged_in("local", logged));
    FT_ASSERT_EQ(1, fault.calls);
    FT_ASSERT(logged);
    return (1);
}

// APP-TX29
FT_TEST(test_application_session_missing_failed_login_count)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    int64_t output = 92;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_failed_login_count("local", output));
    FT_ASSERT_EQ(0, output);
    return (1);
}

// APP-TX30
FT_TEST(test_application_session_missing_consecutive_failed_login_count)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    int64_t output = 92;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_consecutive_failed_login_count("local", output));
    FT_ASSERT_EQ(0, output);
    return (1);
}

// APP-TX31
FT_TEST(test_application_session_missing_last_failed_login_ip_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_last_failed_login_ip_address("local", output));
    FT_ASSERT(output == "keep");
    return (1);
}

// APP-TX32
FT_TEST(test_application_session_missing_last_successful_login_ip_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_last_successful_login_ip_address("local", output));
    FT_ASSERT(output == "keep");
    return (1);
}

// APP-TX33
FT_TEST(test_application_session_missing_last_failed_login_timestamp)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    int64_t output = 92;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_last_failed_login_timestamp("local", output));
    FT_ASSERT_EQ(92, output);
    return (1);
}

// APP-TX34
FT_TEST(test_application_session_missing_last_successful_login_timestamp)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    int64_t output = 92;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_last_successful_login_timestamp("local", output));
    FT_ASSERT_EQ(92, output);
    return (1);
}

// APP-TX35
FT_TEST(test_application_session_timestamp_range)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._credential_store.kv_set(
        "application/auth/audit/last_failed_timestamp/local", "9223372036854775808"));
    int64_t timestamp = 54;
    const auto status = owner.get_last_failed_login_timestamp("local", timestamp);
    FT_ASSERT(status == FT_ERR_CONFIGURATION || status == FT_ERR_OUT_OF_RANGE);
    FT_ASSERT_EQ(54, timestamp);
    return (1);
}

// APP-TX36
FT_TEST(test_application_session_user_list_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("prior"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted);
    ft_vector<ft_string> names;
    ft_string first;
    ft_string second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize("before"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize("after"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.push_back(ft_move(first)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.push_back(ft_move(second)));
    store_denial fault(owner._credential_store, 1);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_logged_in_usernames(names));
    FT_ASSERT_EQ(1, fault.calls);
    FT_ASSERT_EQ(2U, names.size());
    FT_ASSERT(names[0] == "before" && names[1] == "after");
    return (1);
}
