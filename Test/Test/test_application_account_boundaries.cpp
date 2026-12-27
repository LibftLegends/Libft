#include "test_application_service_fixture.hpp"
#include "../../Modules/Storage/storage_backend_test_hooks.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

#include "test_application_store_denial.hpp"

// APP-A-R01
FT_TEST(test_application_account_record_rollback)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    cma_set_alloc_limit(97U);
    const auto result = owner.register_user("local", "fixture-password");
    const auto rejected = g_cma_malloc_failure_for_test.size;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(98U, rejected);
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.authenticate_user("local", "fixture-password", accepted));
    FT_ASSERT(accepted);
    return (1);
}

// APP-A-R02
FT_TEST(test_application_account_null_name)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_user(ft_nullptr, "fixture-password"));
    FT_ASSERT_EQ(0U, owner._credential_store._data.size());
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    return (1);
}

// APP-A-R03
FT_TEST(test_application_account_empty_name)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_user("", "fixture-password"));
    FT_ASSERT_EQ(0U, owner._credential_store._data.size());
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    return (1);
}

// APP-A-R04
FT_TEST(test_application_account_null_password)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_user("local", ft_nullptr));
    FT_ASSERT_EQ(0U, owner._credential_store._data.size());
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    return (1);
}

// APP-A-R05
FT_TEST(test_application_account_empty_password)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.register_user("local", ""));
    FT_ASSERT_EQ(0U, owner._credential_store._data.size());
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    return (1);
}

// APP-A-R06
FT_TEST(test_application_account_insertion_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    {
        store_denial denial(owner._credential_store, 2);
        FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.register_user("local", "fixture-password"));
        FT_ASSERT_EQ(2, denial.calls);
    }
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    return (1);
}

// APP-A-D01
FT_TEST(test_application_account_audit_cleanup)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    auto &store = owner._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/audit/consecutive_failed_count/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/audit/last_failed_ip/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/audit/last_failed_timestamp/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/audit/last_successful_ip/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("application/auth/audit/last_successful_timestamp/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.kv_set("elsewhere/local", "1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.remove_user("local"));
    FT_ASSERT(!store.kv_contains("application/auth/audit/consecutive_failed_count/local"));
    FT_ASSERT(!store.kv_contains("application/auth/audit/last_failed_ip/local"));
    FT_ASSERT(!store.kv_contains("application/auth/audit/last_failed_timestamp/local"));
    FT_ASSERT(!store.kv_contains("application/auth/audit/last_successful_ip/local"));
    FT_ASSERT(!store.kv_contains("application/auth/audit/last_successful_timestamp/local"));
    FT_ASSERT(!store.kv_contains("application/auth/users/local"));
    FT_ASSERT_EQ(0, ft_strcmp("1", store.kv_get("elsewhere/local")));
    ft_bool exists = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", exists));
    FT_ASSERT(!exists);
    return (1);
}

// APP-A-U01
FT_TEST(test_application_account_empty_auth_name)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    ft_bool accepted = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.authenticate_user("", "fixture-password", accepted));
    FT_ASSERT(!accepted);
    return (1);
}

// APP-A-U02
FT_TEST(test_application_account_user_exists_rollback)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    ft_bool value = FT_TRUE;
    cma_set_alloc_limit(1U);
    const auto result = owner.user_exists("local", value);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.user_exists("local", value));
    FT_ASSERT(!value);
    return (1);
}

// APP-A-U03
FT_TEST(test_application_account_is_login_approval_required_for_user_rollback)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool value = FT_TRUE;
    cma_set_alloc_limit(1U);
    const auto result = owner.is_login_approval_required_for_user("local", value);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approval_required_for_user("local", value));
    FT_ASSERT(!value);
    return (1);
}

// APP-A-U04
FT_TEST(test_application_account_is_login_approved_rollback)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool value = FT_TRUE;
    cma_set_alloc_limit(1U);
    const auto result = owner.is_login_approved("local", value);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(value);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approved("local", value));
    FT_ASSERT(!value);
    return (1);
}

// APP-A-U05
FT_TEST(test_application_account_lookup_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool value = FT_TRUE;
    {
        store_denial denial(owner._credential_store, 1);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.user_exists("local", value));
        FT_ASSERT_EQ(1, denial.calls);
    }
    FT_ASSERT(value);
    return (1);
}

// APP-A-P01
FT_TEST(test_application_account_approval_restart)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    ft_bool flag = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_manual_login_approval_enabled(flag));
    FT_ASSERT(flag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._credential_store.kv_flush());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    flag = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_manual_login_approval_enabled(flag));
    FT_ASSERT(flag);
    FT_ASSERT_EQ(FT_ERR_PERMISSION_DENIED, owner.authenticate_user("local", "fixture-password", flag));
    FT_ASSERT(!flag);
    return (1);
}

// APP-A-P02
FT_TEST(test_application_account_global_staging)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_FALSE));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_manual_login_approval_enabled(FT_TRUE));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
    }
    ft_bool flag = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_manual_login_approval_enabled(flag));
    FT_ASSERT(!flag);
    FT_ASSERT_EQ(0, ft_strcmp("0", owner._credential_store.kv_get("application/auth/settings/manual_login_approval")));
    return (1);
}

// APP-A-P03
FT_TEST(test_application_account_requirement_staging)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_login_approval_required_for_user("local", FT_TRUE));
        FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
    }
    ft_bool flag = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approval_required_for_user("local", flag));
    FT_ASSERT(!flag);
    return (1);
}

// APP-A-P04
FT_TEST(test_application_account_requirement_unknown)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.set_login_approval_required_for_user("local", FT_TRUE));
    FT_ASSERT(!owner._credential_store.kv_contains("application/auth/settings/approval_required/local"));
    return (1);
}

// APP-A-P05
FT_TEST(test_application_account_approve_unknown)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.approve_login("local"));
    FT_ASSERT(!owner._credential_store.kv_contains("application/auth/approvals/local"));
    return (1);
}

// APP-A-P06
FT_TEST(test_application_account_approval_key)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    {
        parser_heap heap;
        FT_ASSERT_EQ(1, heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.approve_login("local"));
        FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
        FT_ASSERT(heap.control.denied_size > 0);
    }
    ft_bool flag = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approved("local", flag));
    FT_ASSERT(!flag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.approve_login("local"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approved("local", flag));
    FT_ASSERT(flag);
    return (1);
}

// APP-A-P07
FT_TEST(test_application_account_revoke_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.approve_login("local"));
    {
        store_denial denial(owner._credential_store, 1);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.revoke_login_approval("local"));
        FT_ASSERT_EQ(1, denial.calls);
    }
    ft_bool flag = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approved("local", flag));
    FT_ASSERT(flag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.revoke_login_approval("local"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approved("local", flag));
    FT_ASSERT(!flag);
    return (1);
}

// APP-A-P08
FT_TEST(test_application_account_remove_requirement_lock)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_approval_required_for_user("local", FT_TRUE));
    {
        store_denial denial(owner._credential_store, 2);
        FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_login_approval_required_for_user("local", FT_FALSE));
        FT_ASSERT_EQ(2, denial.calls);
    }
    ft_bool flag = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approval_required_for_user("local", flag));
    FT_ASSERT(flag);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_approval_required_for_user("local", FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_login_approval_required_for_user("local", flag));
    FT_ASSERT(!flag);
    return (1);
}

// APP-A-P09
FT_TEST(test_application_account_postcommit_approval)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare("{\"kv_store\":{}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    int32_t delivered = 0;
    const auto refuse = [](const ft_vector<kv_store_operation> &, void *context) -> int32_t
    {
        ++*static_cast<int32_t *>(context);
        return (FT_ERR_IO);
    };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._credential_store.register_replication_sink(
        refuse, ft_nullptr, &delivered, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(1, delivered);
    FT_ASSERT_EQ(0, ft_strcmp("1", owner._credential_store.kv_get("application/auth/settings/manual_login_approval")));
    ft_bool flag = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_manual_login_approval_enabled(flag));
    FT_ASSERT(flag);
    return (1);
}
