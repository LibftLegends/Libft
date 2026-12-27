#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Application/application_settings.hpp"

// APP-SET-G01-U
FT_TEST(test_application_settings_set_database_location_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_database_location", "application_settings::set_database_location", [&]()
    {
        (void)owner.set_database_location("root", "database.json");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G01-D
FT_TEST(test_application_settings_set_database_location_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_database_location", "application_settings::set_database_location", [&]()
    {
        (void)owner.set_database_location("root", "database.json");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G02-U
FT_TEST(test_application_settings_get_database_root_path_fresh)
{
    application_settings owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_database_root_path", "application_settings::get_database_root_path", [&]()
    {
        (void)owner.get_database_root_path(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G02-D
FT_TEST(test_application_settings_get_database_root_path_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_database_root_path", "application_settings::get_database_root_path", [&]()
    {
        (void)owner.get_database_root_path(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G03-U
FT_TEST(test_application_settings_get_database_relative_path_fresh)
{
    application_settings owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_database_relative_path", "application_settings::get_database_relative_path", [&]()
    {
        (void)owner.get_database_relative_path(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G03-D
FT_TEST(test_application_settings_get_database_relative_path_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_database_relative_path", "application_settings::get_database_relative_path", [&]()
    {
        (void)owner.get_database_relative_path(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G04-U
FT_TEST(test_application_settings_set_encryption_key_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_encryption_key", "application_settings::set_encryption_key", [&]()
    {
        (void)owner.set_encryption_key("fixture");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G04-D
FT_TEST(test_application_settings_set_encryption_key_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_encryption_key", "application_settings::set_encryption_key", [&]()
    {
        (void)owner.set_encryption_key("fixture");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G05-U
FT_TEST(test_application_settings_get_encryption_key_fresh)
{
    application_settings owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_encryption_key", "application_settings::get_encryption_key", [&]()
    {
        (void)owner.get_encryption_key(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G05-D
FT_TEST(test_application_settings_get_encryption_key_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_encryption_key", "application_settings::get_encryption_key", [&]()
    {
        (void)owner.get_encryption_key(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G06-U
FT_TEST(test_application_settings_set_encryption_algorithm_name_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_encryption_algorithm_name", "application_settings::set_encryption_algorithm_name", [&]()
    {
        (void)owner.set_encryption_algorithm_name("label");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G06-D
FT_TEST(test_application_settings_set_encryption_algorithm_name_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_encryption_algorithm_name", "application_settings::set_encryption_algorithm_name", [&]()
    {
        (void)owner.set_encryption_algorithm_name("label");
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G07-U
FT_TEST(test_application_settings_get_encryption_algorithm_name_fresh)
{
    application_settings owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_encryption_algorithm_name", "application_settings::get_encryption_algorithm_name", [&]()
    {
        (void)owner.get_encryption_algorithm_name(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G07-D
FT_TEST(test_application_settings_get_encryption_algorithm_name_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    const auto *original = output.c_str();
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_encryption_algorithm_name", "application_settings::get_encryption_algorithm_name", [&]()
    {
        (void)owner.get_encryption_algorithm_name(output);
        return ;
    }, [&]()
    {
        return (output.c_str() == original && output == "keep");
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G08-U
FT_TEST(test_application_settings_set_encryption_enabled_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_encryption_enabled", "application_settings::set_encryption_enabled", [&]()
    {
        (void)owner.set_encryption_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G08-D
FT_TEST(test_application_settings_set_encryption_enabled_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_encryption_enabled", "application_settings::set_encryption_enabled", [&]()
    {
        (void)owner.set_encryption_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G09-U
FT_TEST(test_application_settings_is_encryption_enabled_fresh)
{
    application_settings owner;
    ft_bool output = FT_TRUE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::is_encryption_enabled", "application_settings::is_encryption_enabled", [&]()
    {
        (void)owner.is_encryption_enabled(output);
        return ;
    }, [&]()
    {
        return (output == FT_TRUE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G09-D
FT_TEST(test_application_settings_is_encryption_enabled_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool output = FT_TRUE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::is_encryption_enabled", "application_settings::is_encryption_enabled", [&]()
    {
        (void)owner.is_encryption_enabled(output);
        return ;
    }, [&]()
    {
        return (output == FT_TRUE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G10-U
FT_TEST(test_application_settings_set_manual_login_approval_enabled_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_manual_login_approval_enabled", "application_settings::set_manual_login_approval_enabled", [&]()
    {
        (void)owner.set_manual_login_approval_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G10-D
FT_TEST(test_application_settings_set_manual_login_approval_enabled_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_manual_login_approval_enabled", "application_settings::set_manual_login_approval_enabled", [&]()
    {
        (void)owner.set_manual_login_approval_enabled(FT_TRUE);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G11-U
FT_TEST(test_application_settings_is_manual_login_approval_enabled_fresh)
{
    application_settings owner;
    ft_bool output = FT_TRUE;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::is_manual_login_approval_enabled", "application_settings::is_manual_login_approval_enabled", [&]()
    {
        (void)owner.is_manual_login_approval_enabled(output);
        return ;
    }, [&]()
    {
        return (output == FT_TRUE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G11-D
FT_TEST(test_application_settings_is_manual_login_approval_enabled_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_bool output = FT_TRUE;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::is_manual_login_approval_enabled", "application_settings::is_manual_login_approval_enabled", [&]()
    {
        (void)owner.is_manual_login_approval_enabled(output);
        return ;
    }, [&]()
    {
        return (output == FT_TRUE);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G12-U
FT_TEST(test_application_settings_set_login_signal_output_file_descriptor_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_login_signal_output_file_descriptor", "application_settings::set_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.set_login_signal_output_file_descriptor(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G12-D
FT_TEST(test_application_settings_set_login_signal_output_file_descriptor_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_login_signal_output_file_descriptor", "application_settings::set_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.set_login_signal_output_file_descriptor(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G13-U
FT_TEST(test_application_settings_get_login_signal_output_file_descriptor_fresh)
{
    application_settings owner;
    int32_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_login_signal_output_file_descriptor", "application_settings::get_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.get_login_signal_output_file_descriptor(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G13-D
FT_TEST(test_application_settings_get_login_signal_output_file_descriptor_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int32_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_login_signal_output_file_descriptor", "application_settings::get_login_signal_output_file_descriptor", [&]()
    {
        (void)owner.get_login_signal_output_file_descriptor(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G14-U
FT_TEST(test_application_settings_set_login_signal_token_timeout_seconds_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_login_signal_token_timeout_seconds", "application_settings::set_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.set_login_signal_token_timeout_seconds(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G14-D
FT_TEST(test_application_settings_set_login_signal_token_timeout_seconds_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_login_signal_token_timeout_seconds", "application_settings::set_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.set_login_signal_token_timeout_seconds(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G15-U
FT_TEST(test_application_settings_get_login_signal_token_timeout_seconds_fresh)
{
    application_settings owner;
    int64_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_login_signal_token_timeout_seconds", "application_settings::get_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.get_login_signal_token_timeout_seconds(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G15-D
FT_TEST(test_application_settings_get_login_signal_token_timeout_seconds_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_login_signal_token_timeout_seconds", "application_settings::get_login_signal_token_timeout_seconds", [&]()
    {
        (void)owner.get_login_signal_token_timeout_seconds(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G16-U
FT_TEST(test_application_settings_set_login_session_timeout_seconds_fresh)
{
    application_settings owner;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::set_login_session_timeout_seconds", "application_settings::set_login_session_timeout_seconds", [&]()
    {
        (void)owner.set_login_session_timeout_seconds(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G16-D
FT_TEST(test_application_settings_set_login_session_timeout_seconds_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::set_login_session_timeout_seconds", "application_settings::set_login_session_timeout_seconds", [&]()
    {
        (void)owner.set_login_session_timeout_seconds(42);
        return ;
    }, [&]()
    {
        return (!owner.is_initialised());
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G17-U
FT_TEST(test_application_settings_get_login_session_timeout_seconds_fresh)
{
    application_settings owner;
    int64_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "application_settings::get_login_session_timeout_seconds", "application_settings::get_login_session_timeout_seconds", [&]()
    {
        (void)owner.get_login_session_timeout_seconds(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}

// APP-SET-G17-D
FT_TEST(test_application_settings_get_login_session_timeout_seconds_destroyed)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    int64_t output = -71;
    const auto guarded = argument_guard(FT_CLASS_STATE_DESTROYED,
        "application_settings::get_login_session_timeout_seconds", "application_settings::get_login_session_timeout_seconds", [&]()
    {
        (void)owner.get_login_session_timeout_seconds(output);
        return ;
    }, [&]()
    {
        return (output == -71);
    });
    FT_ASSERT_EQ(1, guarded);
    return (1);
}
