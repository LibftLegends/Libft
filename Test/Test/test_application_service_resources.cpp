#include "test_application_service_fixture.hpp"
#include "test_storage_worker_probe.hpp"
#include "../../Modules/Application/application_service_test_hooks.hpp"

namespace
{
struct service_fault
{
    inline static thread_local service_fault *current{};
    parser_heap heap;
    int32_t observed{};

    int32_t prepare()
    {
        current = this;
        return (heap.begin());
    }

    static void arm()
    {
        if (current->heap.deny() == FT_ERR_SUCCESS)
            ++current->observed;
        return ;
    }

    ~service_fault()
    {
        application_service_test::before_settings_copy = ft_nullptr;
        application_service_test::before_store_copy = ft_nullptr;
        current = ft_nullptr;
    }
};
}

// APP-AR01
FT_TEST(test_application_resource_initialize_root)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(settings));
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, probe.heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(settings._database_root_path == db.root);
    FT_ASSERT(settings._database_relative_path == db.name);
    FT_ASSERT(settings._encryption_key == "test-only");
    FT_ASSERT(settings._encryption_algorithm_name == "fixture");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR02
FT_TEST(test_application_resource_initialize_relative)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(settings));
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, probe.heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(settings._database_root_path == db.root);
    FT_ASSERT(settings._database_relative_path == db.name);
    FT_ASSERT(settings._encryption_key == "test-only");
    FT_ASSERT(settings._encryption_algorithm_name == "fixture");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR03
FT_TEST(test_application_resource_initialize_key)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(3U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(settings));
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, probe.heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(settings._database_root_path == db.root);
    FT_ASSERT(settings._database_relative_path == db.name);
    FT_ASSERT(settings._encryption_key == "test-only");
    FT_ASSERT(settings._encryption_algorithm_name == "fixture");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR04
FT_TEST(test_application_resource_initialize_algorithm)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(4U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(settings));
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT_EQ(4U, probe.heap.control.allocation_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(settings._database_root_path == db.root);
    FT_ASSERT(settings._database_relative_path == db.name);
    FT_ASSERT(settings._encryption_key == "test-only");
    FT_ASSERT(settings._encryption_algorithm_name == "fixture");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR07
FT_TEST(test_application_resource_initialize_owned_settings)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    application_service_test::before_settings_copy = service_fault::arm;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(settings));
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    application_service_test::before_settings_copy = ft_nullptr;
    FT_ASSERT_EQ(1, probe.observed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(settings._database_root_path == db.root);
    FT_ASSERT(settings._database_relative_path == db.name);
    FT_ASSERT(settings._encryption_key == "test-only");
    FT_ASSERT(settings._encryption_algorithm_name == "fixture");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR05
FT_TEST(test_application_resource_database_absent)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_delete(db.path.c_str()));
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(settings));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    constexpr char valid[] = "{\"kv_store\":{}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(db.path.c_str(), valid, sizeof(valid) - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR06
FT_TEST(test_application_resource_database_syntax)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service owner;
    constexpr char bad[] = "{";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(db.path.c_str(), bad, sizeof(bad) - 1));
    FT_ASSERT_EQ(FT_ERR_IO, owner.initialize(settings));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    constexpr char valid[] = "{\"kv_store\":{}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(db.path.c_str(), valid, sizeof(valid) - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR08
FT_TEST(test_application_resource_database_approval)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service owner;
    constexpr char bad[] = "{\"kv_store\":{\"application/auth/settings/manual_login_approval\":\"other\"}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(db.path.c_str(), bad, sizeof(bad) - 1));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(settings));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    constexpr char valid[] = "{\"kv_store\":{}}";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, file_write_all(db.path.c_str(), valid, sizeof(valid) - 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT(owner.is_initialised());
    return (1);
}

// APP-AR09
FT_TEST(test_application_resource_settings_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(settings));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.kv_set("unsaved", "live"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(1U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(source.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp("live", source._credential_store.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("live", owner._credential_store.kv_get("unsaved")));
    FT_ASSERT(owner._settings._database_relative_path == db.name);
    return (1);
}

// APP-AR10
FT_TEST(test_application_resource_path_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(settings));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.kv_set("unsaved", "live"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.heap.deny(5U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(source.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp("live", source._credential_store.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("live", owner._credential_store.kv_get("unsaved")));
    FT_ASSERT(owner._settings._database_relative_path == db.name);
    return (1);
}

// APP-AR11
FT_TEST(test_application_resource_store_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(settings));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.kv_set("unsaved", "live"));
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    application_service_test::before_store_copy = service_fault::arm;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    application_service_test::before_store_copy = ft_nullptr;
    FT_ASSERT_EQ(1, probe.observed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(source.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp("live", source._credential_store.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(0, ft_strcmp("live", owner._credential_store.kv_get("unsaved")));
    FT_ASSERT(owner._settings._database_relative_path == db.name);
    return (1);
}

// APP-AR12
FT_TEST(test_application_resource_threaded_move)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(settings));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.kv_set("unsaved", "live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.enable_thread_safety());
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    application_service_test::before_store_copy = service_fault::arm;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.move(source));
    application_service_test::before_store_copy = ft_nullptr;
    FT_ASSERT_EQ(1, probe.observed);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT(probe.heap.control.denied_size > 0);
    FT_ASSERT_EQ(0U, probe.heap.control.allocation_slots);
    FT_ASSERT(source.is_initialised());
    FT_ASSERT_EQ(0, ft_strcmp("live", source._credential_store.kv_get("unsaved")));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("live", owner._credential_store.kv_get("unsaved")));
    FT_ASSERT(owner._settings._database_relative_path == db.name);
    return (1);
}

// APP-AR13
FT_TEST(test_application_resource_threaded_transfer)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(db.root.c_str(), db.name.c_str(),
        "test-only", FT_FALSE, "fixture"));
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(settings));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.kv_set("unsaved", "live"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._credential_store.enable_thread_safety());
    service_fault probe;
    FT_ASSERT_EQ(1, probe.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    const auto *original = source._database_path.c_str();
    static thread_local ft_bool copied;
    copied = FT_FALSE;
    application_service_test::before_store_copy = []() { copied = FT_TRUE; };
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT(copied);
    FT_ASSERT(owner._database_path.c_str() != original);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0, ft_strcmp("live", owner._credential_store.kv_get("unsaved")));
    FT_ASSERT(owner._settings._database_relative_path == db.name);
    return (1);
}

// APP-AR14
FT_TEST(test_application_resource_store_cleanup)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    auto &store = owner._credential_store;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.enable_thread_safety());
    storage_worker_probe probe(store);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, store.start_background_compaction(60));
    FT_ASSERT(probe.waiting(1));
    probe.fail_join = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, owner.destroy());
    FT_ASSERT_EQ(1, probe.joined);
    FT_ASSERT(!store._background_wake && !store._background_thread.joinable());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    return (1);
}

// APP-AR15
FT_TEST(test_application_resource_list_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    ft_vector<ft_string> names;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_logged_in_usernames(names);
        return ;
    }));
    return (1);
}

// APP-AR16
FT_TEST(test_application_resource_list_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    ft_vector<ft_string> names;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_logged_in_usernames(names);
        return ;
    }));
    return (1);
}

// APP-AR17
FT_TEST(test_application_resource_password_token)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token.is_initialised() && !token.empty());
    return (1);
}

// APP-AR18
FT_TEST(test_application_resource_signal_token)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.destroy());
    int32_t channel[2];
    FT_ASSERT_EQ(0, pipe(channel));
    const auto configured = owner.set_login_signal_output_file_descriptor(channel[1]);
    const auto sent = owner.request_login_signal_one_time_password("local");
    (void)close(channel[1]);
    char bytes[512]{};
    const auto length = read(channel[0], bytes, sizeof(bytes) - 1);
    (void)close(channel[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, configured);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sent);
    FT_ASSERT(length > 0);
    auto *code = std::strstr(bytes, ": ");
    FT_ASSERT(code);
    code += 2;
    code[std::strcspn(code, "\r\n")] = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_with_signal("local", code, "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token.is_initialised() && !token.empty());
    ft_bool logged = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.is_user_logged_in("local", logged));
    FT_ASSERT(logged);
    return (1);
}

// APP-AR19
FT_TEST(test_application_resource_last_failed_login_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token.is_initialised() && !token.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.record_login_failure("local", "127.0.0.1"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_failed_login_ip_address("local", token));
    FT_ASSERT(token.is_initialised() && token == "127.0.0.1");
    return (1);
}

// APP-AR20
FT_TEST(test_application_resource_last_successful_login_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token.is_initialised() && !token.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_last_successful_login_ip_address("local", token));
    FT_ASSERT(token.is_initialised() && token == "127.0.0.1");
    return (1);
}

// APP-AR21
FT_TEST(test_application_resource_login_session_client_address)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.register_user("local", "fixture-password"));
    ft_bool accepted = FT_FALSE;
    ft_string token;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.login_user("local", "fixture-password", "127.0.0.1", token, accepted));
    FT_ASSERT(accepted && token.is_initialised() && !token.empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, token.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_client_ip_address("local", token));
    FT_ASSERT(token.is_initialised() && token == "127.0.0.1");
    return (1);
}
