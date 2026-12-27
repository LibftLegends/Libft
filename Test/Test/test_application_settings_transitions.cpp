#include "test_parser_guard_fixture.hpp"
#include "../../Modules/Application/application_settings.hpp"

// ASF-01
FT_TEST(test_application_settings_defaults)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "");
    FT_ASSERT(owner._database_relative_path == "");
    FT_ASSERT(owner._encryption_key == "");
    FT_ASSERT(owner._encryption_algorithm_name == "aes-128-ecb-base64");
    FT_ASSERT_EQ(FT_FALSE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_FALSE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(1, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(300, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(28800, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-02
FT_TEST(test_application_settings_encryption_algorithm_name_custom)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_algorithm_name("alternate"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "alternate");
    return (1);
}

// ASF-03
FT_TEST(test_application_settings_encryption_algorithm_name_null)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_algorithm_name(ft_nullptr));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "aes-128-ecb-base64");
    return (1);
}

// ASF-04
FT_TEST(test_application_settings_encryption_key_null)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_key(ft_nullptr));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_key(output));
    FT_ASSERT(output == "");
    return (1);
}

// ASF-22
FT_TEST(test_application_settings_encryption_algorithm_name_empty)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_algorithm_name(""));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "aes-128-ecb-base64");
    return (1);
}

// ASF-05
FT_TEST(test_application_settings_session_positive)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(77));
    int64_t out = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_timeout_seconds(out));
    FT_ASSERT_EQ(77, out);
    return (1);
}

// ASF-06
FT_TEST(test_application_settings_signal_token_zero)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(77));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_login_signal_token_timeout_seconds(0));
    int64_t out = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_signal_token_timeout_seconds(out));
    FT_ASSERT_EQ(77, out);
    return (1);
}

// ASF-07
FT_TEST(test_application_settings_session_zero)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(77));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_login_session_timeout_seconds(0));
    int64_t out = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_timeout_seconds(out));
    FT_ASSERT_EQ(77, out);
    return (1);
}

// ASF-23
FT_TEST(test_application_settings_signal_token_negative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(77));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_login_signal_token_timeout_seconds(-1));
    int64_t out = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_signal_token_timeout_seconds(out));
    FT_ASSERT_EQ(77, out);
    return (1);
}

// ASF-24
FT_TEST(test_application_settings_session_negative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(77));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_login_session_timeout_seconds(-1));
    int64_t out = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_login_session_timeout_seconds(out));
    FT_ASSERT_EQ(77, out);
    return (1);
}

// ASF-08
FT_TEST(test_application_settings_set_null_root)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_database_location(ft_nullptr, "new.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-10
FT_TEST(test_application_settings_init_null_root)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ft_nullptr, "new.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-09
FT_TEST(test_application_settings_set_null_relative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_database_location("new", ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-11
FT_TEST(test_application_settings_init_null_relative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize("new", ft_nullptr));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-25
FT_TEST(test_application_settings_set_empty_root)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_database_location("", "new.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-27
FT_TEST(test_application_settings_init_empty_root)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize("", "new.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-26
FT_TEST(test_application_settings_set_empty_relative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_database_location("new", ""));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-28
FT_TEST(test_application_settings_init_empty_relative)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize("new", ""));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// APP-SET-I01
FT_TEST(test_application_settings_default_failure)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize());
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "aes-128-ecb-base64");
    return (1);
}

// ASF-12
FT_TEST(test_application_settings_copy_fail_database_root_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-31
FT_TEST(test_application_settings_destroyed_output_database_root_path)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_root_path(output));
    FT_ASSERT(output == "profile");
    return (1);
}

// ASF-35
FT_TEST(test_application_settings_output_fail_database_root_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    ft_string output;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_database_root_path(output));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_root_path(output));
    FT_ASSERT(output == "profile");
    return (1);
}

// ASF-13
FT_TEST(test_application_settings_copy_fail_database_relative_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(attempt + 2U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-16
FT_TEST(test_application_settings_init_fail_database_relative_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(attempt + 3U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-32
FT_TEST(test_application_settings_destroyed_output_database_relative_path)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-36
FT_TEST(test_application_settings_output_fail_database_relative_path)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    ft_string output;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_database_relative_path(output));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_database_relative_path(output));
    FT_ASSERT(output == "people.json");
    return (1);
}

// ASF-14
FT_TEST(test_application_settings_copy_fail_encryption_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(attempt + 3U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-17
FT_TEST(test_application_settings_init_fail_encryption_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(attempt + 4U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_key(output));
    FT_ASSERT(output == "unit-key");
    return (1);
}

// ASF-29
FT_TEST(test_application_settings_replace_fail_encryption_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.set_encryption_key("replacement"));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_key("replacement"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_key(output));
    FT_ASSERT(output == "replacement");
    return (1);
}

// ASF-33
FT_TEST(test_application_settings_destroyed_output_encryption_key)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_key(output));
    FT_ASSERT(output == "unit-key");
    return (1);
}

// ASF-37
FT_TEST(test_application_settings_output_fail_encryption_key)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    ft_string output;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_encryption_key(output));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_key(output));
    FT_ASSERT(output == "unit-key");
    return (1);
}

// ASF-15
FT_TEST(test_application_settings_copy_fail_encryption_algorithm_name)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(attempt + 4U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-18
FT_TEST(test_application_settings_init_fail_encryption_algorithm_name)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(attempt + 5U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "label");
    return (1);
}

// ASF-30
FT_TEST(test_application_settings_replace_fail_encryption_algorithm_name)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.set_encryption_algorithm_name("replacement"));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_encryption_algorithm_name("replacement"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "replacement");
    return (1);
}

// ASF-34
FT_TEST(test_application_settings_destroyed_output_encryption_algorithm_name)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "label");
    return (1);
}

// ASF-38
FT_TEST(test_application_settings_output_fail_encryption_algorithm_name)
{
    parser_heap heap;
    FT_ASSERT_EQ(1, heap.begin());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    ft_string output;
    const auto slots = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const auto attempt = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_encryption_algorithm_name(output));
    FT_ASSERT_EQ(attempt + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size > 0);
    FT_ASSERT_EQ(slots, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output.get_lifecycle_state());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_encryption_algorithm_name(output));
    FT_ASSERT(output == "label");
    return (1);
}

// APP-L5a
FT_TEST(test_application_settings_fresh_destroy)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// APP-L6a
FT_TEST(test_application_settings_repeat_destroy)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// APP-L7a
FT_TEST(test_application_settings_reuse_new_configuration)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("next", "after.json"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "next");
    FT_ASSERT(owner._database_relative_path == "after.json");
    FT_ASSERT(owner._encryption_key == "");
    FT_ASSERT(owner._encryption_algorithm_name == "aes-128-ecb-base64");
    FT_ASSERT_EQ(FT_FALSE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_FALSE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(1, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(300, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(28800, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-39
FT_TEST(test_application_settings_repeat_default)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED,
        "application_settings::initialize", [&]()
    {
        (void)owner.initialize();
        return ;
    }, "initialize called on initialised instance"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-40
FT_TEST(test_application_settings_repeat_configured)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(1, parser_guard(FT_CLASS_STATE_INITIALISED,
        "application_settings::initialize", [&]()
    {
        (void)owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label");
        return ;
    }, "initialize called on initialised instance"));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// APP-SET-C03
FT_TEST(test_application_settings_copy_fresh_source)
{
    application_settings owner;
    application_settings source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

// APP-SET-M02
FT_TEST(test_application_settings_move_fresh_source)
{
    application_settings owner;
    application_settings source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(source);
        return ;
    }));
    return (1);
}

// ASF-41
FT_TEST(test_application_settings_rvalue_fresh_source)
{
    application_settings owner;
    application_settings source;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

// APP-SET-C04
FT_TEST(test_application_settings_copy_into_live_destroyed_source)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    return (1);
}

// APP-SET-M01
FT_TEST(test_application_settings_move_destroyed_source)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    return (1);
}

// ASF-19
FT_TEST(test_application_settings_copy_into_fresh_destroyed_source)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    return (1);
}

// ASF-42
FT_TEST(test_application_settings_rvalue_destroyed_source)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._database_root_path.is_initialised());
    FT_ASSERT(!owner._database_relative_path.is_initialised());
    FT_ASSERT(!owner._encryption_key.is_initialised());
    FT_ASSERT(!owner._encryption_algorithm_name.is_initialised());
    return (1);
}

// APP-SET-C01
FT_TEST(test_application_settings_copy_fresh)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT(owner._database_root_path.c_str() != source._database_root_path.c_str());
    FT_ASSERT(owner._database_relative_path.c_str() != source._database_relative_path.c_str());
    FT_ASSERT(owner._encryption_key.c_str() != source._encryption_key.c_str());
    FT_ASSERT(owner._encryption_algorithm_name.c_str() != source._encryption_algorithm_name.c_str());
    return (1);
}

// ASF-20
FT_TEST(test_application_settings_copy_live)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._database_root_path == "profile");
    FT_ASSERT(source._database_relative_path == "people.json");
    FT_ASSERT(source._encryption_key == "unit-key");
    FT_ASSERT(source._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, source._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, source._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, source._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, source._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, source._login_session_timeout_seconds);
    FT_ASSERT(owner._database_root_path.c_str() != source._database_root_path.c_str());
    FT_ASSERT(owner._database_relative_path.c_str() != source._database_relative_path.c_str());
    FT_ASSERT(owner._encryption_key.c_str() != source._encryption_key.c_str());
    FT_ASSERT(owner._encryption_algorithm_name.c_str() != source._encryption_algorithm_name.c_str());
    return (1);
}

// APP-SET-C02
FT_TEST(test_application_settings_self_copy)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    return (1);
}

// ASF-47
FT_TEST(test_application_settings_self_rvalue)
{
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_login_session_timeout_seconds(345));
    const auto *key = owner._encryption_key.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(owner)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT(key == owner._encryption_key.c_str());
    return (1);
}

// ASF-21
FT_TEST(test_application_settings_move_destroyed)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto *database_root_path = source._database_root_path.c_str();
    const auto *database_relative_path = source._database_relative_path.c_str();
    const auto *encryption_key = source._encryption_key.c_str();
    const auto *encryption_algorithm_name = source._encryption_algorithm_name.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._database_root_path.c_str() == database_root_path);
    FT_ASSERT(owner._database_relative_path.c_str() == database_relative_path);
    FT_ASSERT(owner._encryption_key.c_str() == encryption_key);
    FT_ASSERT(owner._encryption_algorithm_name.c_str() == encryption_algorithm_name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

// ASF-43
FT_TEST(test_application_settings_rvalue_fresh)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto *database_root_path = source._database_root_path.c_str();
    const auto *database_relative_path = source._database_relative_path.c_str();
    const auto *encryption_key = source._encryption_key.c_str();
    const auto *encryption_algorithm_name = source._encryption_algorithm_name.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._database_root_path.c_str() == database_root_path);
    FT_ASSERT(owner._database_relative_path.c_str() == database_relative_path);
    FT_ASSERT(owner._encryption_key.c_str() == encryption_key);
    FT_ASSERT(owner._encryption_algorithm_name.c_str() == encryption_algorithm_name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

// ASF-44
FT_TEST(test_application_settings_rvalue_destroyed)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto *database_root_path = source._database_root_path.c_str();
    const auto *database_relative_path = source._database_relative_path.c_str();
    const auto *encryption_key = source._encryption_key.c_str();
    const auto *encryption_algorithm_name = source._encryption_algorithm_name.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._database_root_path.c_str() == database_root_path);
    FT_ASSERT(owner._database_relative_path.c_str() == database_relative_path);
    FT_ASSERT(owner._encryption_key.c_str() == encryption_key);
    FT_ASSERT(owner._encryption_algorithm_name.c_str() == encryption_algorithm_name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

// ASF-45
FT_TEST(test_application_settings_rvalue_live)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto *database_root_path = source._database_root_path.c_str();
    const auto *database_relative_path = source._database_relative_path.c_str();
    const auto *encryption_key = source._encryption_key.c_str();
    const auto *encryption_algorithm_name = source._encryption_algorithm_name.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._database_root_path.c_str() == database_root_path);
    FT_ASSERT(owner._database_relative_path.c_str() == database_relative_path);
    FT_ASSERT(owner._encryption_key.c_str() == encryption_key);
    FT_ASSERT(owner._encryption_algorithm_name.c_str() == encryption_algorithm_name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

// ASF-46
FT_TEST(test_application_settings_move_fresh)
{
    application_settings source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize("profile", "people.json", "unit-key", FT_TRUE, "label"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_manual_login_approval_enabled(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_output_file_descriptor(9));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_signal_token_timeout_seconds(72));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_login_session_timeout_seconds(345));
    application_settings owner;
    const auto *database_root_path = source._database_root_path.c_str();
    const auto *database_relative_path = source._database_relative_path.c_str();
    const auto *encryption_key = source._encryption_key.c_str();
    const auto *encryption_algorithm_name = source._encryption_algorithm_name.c_str();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(owner._database_root_path == "profile");
    FT_ASSERT(owner._database_relative_path == "people.json");
    FT_ASSERT(owner._encryption_key == "unit-key");
    FT_ASSERT(owner._encryption_algorithm_name == "label");
    FT_ASSERT_EQ(FT_TRUE, owner._encryption_enabled);
    FT_ASSERT_EQ(FT_TRUE, owner._manual_login_approval_enabled);
    FT_ASSERT_EQ(9, owner._login_signal_output_file_descriptor);
    FT_ASSERT_EQ(72, owner._login_signal_token_timeout_seconds);
    FT_ASSERT_EQ(345, owner._login_session_timeout_seconds);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(owner._database_root_path.c_str() == database_root_path);
    FT_ASSERT(owner._database_relative_path.c_str() == database_relative_path);
    FT_ASSERT(owner._encryption_key.c_str() == encryption_key);
    FT_ASSERT(owner._encryption_algorithm_name.c_str() == encryption_algorithm_name);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}
