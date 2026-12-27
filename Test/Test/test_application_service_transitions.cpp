#include "test_application_service_fixture.hpp"
namespace
{
int32_t check_profile(application_auth_service &service, const auth_database &file,
    const char *present, const char *missing)
{
    FT_ASSERT(service.is_initialised());
    FT_ASSERT(service._settings._database_relative_path == file.name);
    ft_bool known = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.user_exists(present, known));
    FT_ASSERT(known);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, service.user_exists(missing, known));
    FT_ASSERT(!known);
    return (1);
}
}

// APP-AUTH-L01
FT_TEST(test_application_service_fresh_destroy)
{
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.is_initialised());
    return (1);
}

// APP-AUTH-L02
FT_TEST(test_application_service_uninitialised_settings)
{
    application_auth_service owner;
    application_settings settings;
    const auto result = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::initialize", "application_settings::", [&]()
    {
        (void)owner.initialize(settings);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    return (1);
}

// APP-AUTH-L03
FT_TEST(test_application_service_destroyed_settings)
{
    application_auth_service owner;
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.destroy());
    const auto result = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::initialize", "application_settings::", [&]()
    {
        (void)owner.initialize(settings);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    return (1);
}

// APP-AUTH-L04
FT_TEST(test_application_service_repeat_settings)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(next.root.c_str(), next.name.c_str()));
    const auto result = argument_guard(FT_CLASS_STATE_INITIALISED,
        "application_auth_service::initialize", "application_auth_service::initialize", [&]()
    {
        (void)owner.initialize(settings);
        return ;
    }, [&]()
    {
        return (owner.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L05
FT_TEST(test_application_service_repeat_path)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    const auto result = argument_guard(FT_CLASS_STATE_INITIALISED,
        "application_auth_service::initialize", "application_auth_service::initialize", [&]()
    {
        (void)owner.initialize(next.root.c_str(), next.name.c_str());
        return ;
    }, [&]()
    {
        return (owner.is_initialised() && heap.control.allocation_attempts == 0);
    });
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L06
FT_TEST(test_application_service_reuse_settings)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_settings settings;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, settings.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(settings));
    FT_ASSERT_EQ(1, check_profile(owner, next, "another", "fixture-user"));
    return (1);
}

// APP-AUTH-L29
FT_TEST(test_application_service_reuse_path)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(owner, next, "another", "fixture-user"));
    return (1);
}

// APP-AUTH-L11
FT_TEST(test_application_service_self_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L24
FT_TEST(test_application_service_self_rvalue)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L10
FT_TEST(test_application_service_fresh_source_copy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    application_auth_service source;
    const auto result = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::initialize", "application_auth_service::move", [&]()
    {
        (void)owner.initialize(source);
        return ;
    }, [&]()
    {
        return (owner.is_initialised() && owner._database_path.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L15
FT_TEST(test_application_service_fresh_source_rvalue)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    application_auth_service source;
    const auto result = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::initialize", "application_auth_service::move", [&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }, [&]()
    {
        return (owner.is_initialised() && owner._database_path.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L16
FT_TEST(test_application_service_fresh_source_move)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    application_auth_service source;
    const auto result = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::initialize", "application_auth_service::move", [&]()
    {
        (void)owner.move(source);
        return ;
    }, [&]()
    {
        return (owner.is_initialised() && owner._database_path.is_initialised());
    });
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L07
FT_TEST(test_application_service_copy_live_into_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L08
FT_TEST(test_application_service_copy_live_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L09
FT_TEST(test_application_service_copy_live_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L13
FT_TEST(test_application_service_copy_destroyed_into_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L12
FT_TEST(test_application_service_copy_destroyed_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L14
FT_TEST(test_application_service_copy_destroyed_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L28
FT_TEST(test_application_service_rvalue_live_into_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L17
FT_TEST(test_application_service_rvalue_live_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L18
FT_TEST(test_application_service_rvalue_live_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L21
FT_TEST(test_application_service_rvalue_destroyed_into_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L22
FT_TEST(test_application_service_rvalue_destroyed_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L23
FT_TEST(test_application_service_rvalue_destroyed_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L19
FT_TEST(test_application_service_move_live_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L20
FT_TEST(test_application_service_move_live_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(1, check_profile(owner, db, "fixture-user", "another"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(1, check_profile(source, db, "fixture-user", "another"));
    return (1);
}

// APP-AUTH-L25
FT_TEST(test_application_service_move_destroyed_into_fresh)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L26
FT_TEST(test_application_service_move_destroyed_into_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-AUTH-L27
FT_TEST(test_application_service_move_destroyed_into_live)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    auth_database next;
    FT_ASSERT_EQ(1, next.prepare("{\"kv_store\":{\"application/auth/users/another\":\"record\"}}"));
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(next.root.c_str(), next.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._settings.is_initialised());
    FT_ASSERT(!owner._database_path.is_initialised());
    FT_ASSERT(owner._credential_store.get_lifecycle_state() != FT_CLASS_STATE_INITIALISED);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// APP-L8a
FT_TEST(test_application_service_repeat_destroy)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner.is_initialised());
    return (1);
}

// APP-SET-O01
FT_TEST(test_application_service_empty_root)
{
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize("", "valid.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// APP-SET-O02
FT_TEST(test_application_service_empty_relative)
{
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize("root", ""));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}
