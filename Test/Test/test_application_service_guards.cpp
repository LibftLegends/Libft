#include "test_application_service_fixture.hpp"

// APP-AUTH-G01-U
FT_TEST(test_application_service_register_user_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::register_user",
        "application_auth_service::register_user", [&]()
    {
        (void)owner.register_user("fixture-user", "fixture-password");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G01-D
FT_TEST(test_application_service_register_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::register_user",
        "application_auth_service::register_user", [&]()
    {
        (void)owner.register_user("fixture-user", "fixture-password");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G02-U
FT_TEST(test_application_service_authenticate_user_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::authenticate_user",
        "application_auth_service::authenticate_user", [&]()
    {
        (void)owner.authenticate_user("fixture-user", "fixture-password", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G02-D
FT_TEST(test_application_service_authenticate_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::authenticate_user",
        "application_auth_service::authenticate_user", [&]()
    {
        (void)owner.authenticate_user("fixture-user", "fixture-password", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G03-U
FT_TEST(test_application_service_user_exists_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::user_exists",
        "application_auth_service::user_exists", [&]()
    {
        (void)owner.user_exists("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G03-D
FT_TEST(test_application_service_user_exists_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::user_exists",
        "application_auth_service::user_exists", [&]()
    {
        (void)owner.user_exists("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G04-U
FT_TEST(test_application_service_remove_user_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::remove_user",
        "application_auth_service::remove_user", [&]()
    {
        (void)owner.remove_user("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G04-D
FT_TEST(test_application_service_remove_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::remove_user",
        "application_auth_service::remove_user", [&]()
    {
        (void)owner.remove_user("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G05-U
FT_TEST(test_application_service_set_manual_login_approval_enabled_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::set_manual_login_approval_enabled",
        "application_auth_service::set_manual_login_approval_enabled", [&]()
    {
        (void)owner.set_manual_login_approval_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G05-D
FT_TEST(test_application_service_set_manual_login_approval_enabled_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::set_manual_login_approval_enabled",
        "application_auth_service::set_manual_login_approval_enabled", [&]()
    {
        (void)owner.set_manual_login_approval_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G06-U
FT_TEST(test_application_service_is_manual_login_approval_enabled_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::is_manual_login_approval_enabled",
        "application_auth_service::is_manual_login_approval_enabled", [&]()
    {
        (void)owner.is_manual_login_approval_enabled(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G06-D
FT_TEST(test_application_service_is_manual_login_approval_enabled_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::is_manual_login_approval_enabled",
        "application_auth_service::is_manual_login_approval_enabled", [&]()
    {
        (void)owner.is_manual_login_approval_enabled(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G07-U
FT_TEST(test_application_service_set_login_approval_required_for_user_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::set_login_approval_required_for_user",
        "application_auth_service::set_login_approval_required_for_user", [&]()
    {
        (void)owner.set_login_approval_required_for_user("fixture-user", FT_TRUE);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G07-D
FT_TEST(test_application_service_set_login_approval_required_for_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::set_login_approval_required_for_user",
        "application_auth_service::set_login_approval_required_for_user", [&]()
    {
        (void)owner.set_login_approval_required_for_user("fixture-user", FT_TRUE);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G08-U
FT_TEST(test_application_service_is_login_approval_required_for_user_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::is_login_approval_required_for_user",
        "application_auth_service::is_login_approval_required_for_user", [&]()
    {
        (void)owner.is_login_approval_required_for_user("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G08-D
FT_TEST(test_application_service_is_login_approval_required_for_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::is_login_approval_required_for_user",
        "application_auth_service::is_login_approval_required_for_user", [&]()
    {
        (void)owner.is_login_approval_required_for_user("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G09-U
FT_TEST(test_application_service_approve_login_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::approve_login",
        "application_auth_service::approve_login", [&]()
    {
        (void)owner.approve_login("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G09-D
FT_TEST(test_application_service_approve_login_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::approve_login",
        "application_auth_service::approve_login", [&]()
    {
        (void)owner.approve_login("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G10-U
FT_TEST(test_application_service_revoke_login_approval_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::revoke_login_approval",
        "application_auth_service::revoke_login_approval", [&]()
    {
        (void)owner.revoke_login_approval("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G10-D
FT_TEST(test_application_service_revoke_login_approval_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::revoke_login_approval",
        "application_auth_service::revoke_login_approval", [&]()
    {
        (void)owner.revoke_login_approval("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G11-U
FT_TEST(test_application_service_is_login_approved_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::is_login_approved",
        "application_auth_service::is_login_approved", [&]()
    {
        (void)owner.is_login_approved("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G11-D
FT_TEST(test_application_service_is_login_approved_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::is_login_approved",
        "application_auth_service::is_login_approved", [&]()
    {
        (void)owner.is_login_approved("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G12-U
FT_TEST(test_application_service_set_login_signal_output_file_descriptor_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::set_login_signal_output_file_descriptor",
        "application_auth_service::set_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.set_login_signal_output_file_descriptor(17);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G12-D
FT_TEST(test_application_service_set_login_signal_output_file_descriptor_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::set_login_signal_output_file_descriptor",
        "application_auth_service::set_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.set_login_signal_output_file_descriptor(17);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G13-U
FT_TEST(test_application_service_get_login_signal_output_file_descriptor_fresh)
{
    application_auth_service owner;
    int32_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_login_signal_output_file_descriptor",
        "application_auth_service::get_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.get_login_signal_output_file_descriptor(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G13-D
FT_TEST(test_application_service_get_login_signal_output_file_descriptor_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_login_signal_output_file_descriptor",
        "application_auth_service::get_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.get_login_signal_output_file_descriptor(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G14-U
FT_TEST(test_application_service_set_login_signal_token_timeout_seconds_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::set_login_signal_token_timeout_seconds",
        "application_auth_service::set_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.set_login_signal_token_timeout_seconds(60);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G14-D
FT_TEST(test_application_service_set_login_signal_token_timeout_seconds_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::set_login_signal_token_timeout_seconds",
        "application_auth_service::set_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.set_login_signal_token_timeout_seconds(60);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G15-U
FT_TEST(test_application_service_get_login_signal_token_timeout_seconds_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_login_signal_token_timeout_seconds",
        "application_auth_service::get_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.get_login_signal_token_timeout_seconds(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G15-D
FT_TEST(test_application_service_get_login_signal_token_timeout_seconds_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_login_signal_token_timeout_seconds",
        "application_auth_service::get_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.get_login_signal_token_timeout_seconds(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G16-U
FT_TEST(test_application_service_set_login_session_timeout_seconds_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::set_login_session_timeout_seconds",
        "application_auth_service::set_login_session_timeout_seconds", [&]()
    {
        (void)owner.set_login_session_timeout_seconds(60);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G16-D
FT_TEST(test_application_service_set_login_session_timeout_seconds_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::set_login_session_timeout_seconds",
        "application_auth_service::set_login_session_timeout_seconds", [&]()
    {
        (void)owner.set_login_session_timeout_seconds(60);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G17-U
FT_TEST(test_application_service_get_login_session_timeout_seconds_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_login_session_timeout_seconds",
        "application_auth_service::get_login_session_timeout_seconds", [&]()
    {
        (void)owner.get_login_session_timeout_seconds(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G17-D
FT_TEST(test_application_service_get_login_session_timeout_seconds_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_login_session_timeout_seconds",
        "application_auth_service::get_login_session_timeout_seconds", [&]()
    {
        (void)owner.get_login_session_timeout_seconds(result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G18-U
FT_TEST(test_application_service_end_user_session_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::end_user_session",
        "application_auth_service::end_user_session", [&]()
    {
        (void)owner.end_user_session("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G18-D
FT_TEST(test_application_service_end_user_session_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::end_user_session",
        "application_auth_service::end_user_session", [&]()
    {
        (void)owner.end_user_session("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G19-U
FT_TEST(test_application_service_is_user_logged_in_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::is_user_logged_in",
        "application_auth_service::is_user_logged_in", [&]()
    {
        (void)owner.is_user_logged_in("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G19-D
FT_TEST(test_application_service_is_user_logged_in_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::is_user_logged_in",
        "application_auth_service::is_user_logged_in", [&]()
    {
        (void)owner.is_user_logged_in("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G20-U
FT_TEST(test_application_service_get_logged_in_usernames_fresh)
{
    application_auth_service owner;
    ft_vector<ft_string> names;
    ft_string keep;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, keep.initialize("keep"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.push_back(ft_move(keep)));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_logged_in_usernames",
        "application_auth_service::get_logged_in_usernames", [&]()
    {
        (void)owner.get_logged_in_usernames(names);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && names.size() == 1 && names[0] == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G20-D
FT_TEST(test_application_service_get_logged_in_usernames_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<ft_string> names;
    ft_string keep;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, keep.initialize("keep"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, names.push_back(ft_move(keep)));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_logged_in_usernames",
        "application_auth_service::get_logged_in_usernames", [&]()
    {
        (void)owner.get_logged_in_usernames(names);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && names.size() == 1 && names[0] == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G21-U
FT_TEST(test_application_service_get_failed_login_count_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_failed_login_count",
        "application_auth_service::get_failed_login_count", [&]()
    {
        (void)owner.get_failed_login_count("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G21-D
FT_TEST(test_application_service_get_failed_login_count_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_failed_login_count",
        "application_auth_service::get_failed_login_count", [&]()
    {
        (void)owner.get_failed_login_count("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G22-U
FT_TEST(test_application_service_get_consecutive_failed_login_count_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_consecutive_failed_login_count",
        "application_auth_service::get_consecutive_failed_login_count", [&]()
    {
        (void)owner.get_consecutive_failed_login_count("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G22-D
FT_TEST(test_application_service_get_consecutive_failed_login_count_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_consecutive_failed_login_count",
        "application_auth_service::get_consecutive_failed_login_count", [&]()
    {
        (void)owner.get_consecutive_failed_login_count("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G23-U
FT_TEST(test_application_service_get_last_failed_login_ip_address_fresh)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_last_failed_login_ip_address",
        "application_auth_service::get_last_failed_login_ip_address", [&]()
    {
        (void)owner.get_last_failed_login_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G23-D
FT_TEST(test_application_service_get_last_failed_login_ip_address_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_last_failed_login_ip_address",
        "application_auth_service::get_last_failed_login_ip_address", [&]()
    {
        (void)owner.get_last_failed_login_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G24-U
FT_TEST(test_application_service_get_last_failed_login_timestamp_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_last_failed_login_timestamp",
        "application_auth_service::get_last_failed_login_timestamp", [&]()
    {
        (void)owner.get_last_failed_login_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G24-D
FT_TEST(test_application_service_get_last_failed_login_timestamp_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_last_failed_login_timestamp",
        "application_auth_service::get_last_failed_login_timestamp", [&]()
    {
        (void)owner.get_last_failed_login_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G25-U
FT_TEST(test_application_service_get_last_successful_login_ip_address_fresh)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_last_successful_login_ip_address",
        "application_auth_service::get_last_successful_login_ip_address", [&]()
    {
        (void)owner.get_last_successful_login_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G25-D
FT_TEST(test_application_service_get_last_successful_login_ip_address_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_last_successful_login_ip_address",
        "application_auth_service::get_last_successful_login_ip_address", [&]()
    {
        (void)owner.get_last_successful_login_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G26-U
FT_TEST(test_application_service_get_last_successful_login_timestamp_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_last_successful_login_timestamp",
        "application_auth_service::get_last_successful_login_timestamp", [&]()
    {
        (void)owner.get_last_successful_login_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G26-D
FT_TEST(test_application_service_get_last_successful_login_timestamp_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_last_successful_login_timestamp",
        "application_auth_service::get_last_successful_login_timestamp", [&]()
    {
        (void)owner.get_last_successful_login_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G27-U
FT_TEST(test_application_service_get_login_session_client_ip_address_fresh)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_login_session_client_ip_address",
        "application_auth_service::get_login_session_client_ip_address", [&]()
    {
        (void)owner.get_login_session_client_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G27-D
FT_TEST(test_application_service_get_login_session_client_ip_address_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_login_session_client_ip_address",
        "application_auth_service::get_login_session_client_ip_address", [&]()
    {
        (void)owner.get_login_session_client_ip_address("fixture-user", output);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G28-U
FT_TEST(test_application_service_get_login_session_timestamp_fresh)
{
    application_auth_service owner;
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::get_login_session_timestamp",
        "application_auth_service::get_login_session_timestamp", [&]()
    {
        (void)owner.get_login_session_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G28-D
FT_TEST(test_application_service_get_login_session_timestamp_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t result = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::get_login_session_timestamp",
        "application_auth_service::get_login_session_timestamp", [&]()
    {
        (void)owner.get_login_session_timestamp("fixture-user", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G29-U
FT_TEST(test_application_service_login_user_fresh)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::login_user",
        "application_auth_service::login_user", [&]()
    {
        (void)owner.login_user("fixture-user", "fixture-password", "127.0.0.1", output, result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && output == "keep" && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G29-D
FT_TEST(test_application_service_login_user_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::login_user",
        "application_auth_service::login_user", [&]()
    {
        (void)owner.login_user("fixture-user", "fixture-password", "127.0.0.1", output, result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && output == "keep" && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G30-U
FT_TEST(test_application_service_login_with_signal_fresh)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::login_with_signal",
        "application_auth_service::login_with_signal", [&]()
    {
        (void)owner.login_with_signal("fixture-user", "123456", "127.0.0.1", output, result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && output == "keep" && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G30-D
FT_TEST(test_application_service_login_with_signal_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::login_with_signal",
        "application_auth_service::login_with_signal", [&]()
    {
        (void)owner.login_with_signal("fixture-user", "123456", "127.0.0.1", output, result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && output == "keep" && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G31-U
FT_TEST(test_application_service_request_login_signal_one_time_password_fresh)
{
    application_auth_service owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::request_login_signal_one_time_password",
        "application_auth_service::request_login_signal_one_time_password", [&]()
    {
        (void)owner.request_login_signal_one_time_password("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G31-D
FT_TEST(test_application_service_request_login_signal_one_time_password_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::request_login_signal_one_time_password",
        "application_auth_service::request_login_signal_one_time_password", [&]()
    {
        (void)owner.request_login_signal_one_time_password("fixture-user");
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G32-U
FT_TEST(test_application_service_authenticate_login_signal_one_time_password_fresh)
{
    application_auth_service owner;
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_auth_service::authenticate_login_signal_one_time_password",
        "application_auth_service::authenticate_login_signal_one_time_password", [&]()
    {
        (void)owner.authenticate_login_signal_one_time_password("fixture-user", "123456", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G32-D
FT_TEST(test_application_service_authenticate_login_signal_one_time_password_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool result = FT_FALSE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_auth_service::authenticate_login_signal_one_time_password",
        "application_auth_service::authenticate_login_signal_one_time_password", [&]()
    {
        (void)owner.authenticate_login_signal_one_time_password("fixture-user", "123456", result);
        return ;
    }, [&]()
    {
        return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && result == FT_FALSE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-AUTH-G33-U
FT_TEST(test_application_service_is_initialised_fresh)
{
    application_auth_service owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// APP-AUTH-G33-D
FT_TEST(test_application_service_is_initialised_destroyed)
{
    auth_database db;
    FT_ASSERT_EQ(1, db.prepare());
    application_auth_service owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(db.root.c_str(), db.name.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}
