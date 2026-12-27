#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/http2_client.hpp"
#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Template/move.hpp"
#include <cstring>

// NET-H2-HF-03
FT_TEST(test_networking_http2_header_field_lifecycle_duplicate)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.assign_from_cstr("x-id", "seven"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "http2_header_field::initialize",
        "http2_header_field::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-H2-HF-04
FT_TEST(test_networking_http2_header_field_lifecycle_copy_self)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.assign_from_cstr("x-id", "seven"));
    http2_header_field &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    return (1);
}

// NET-H2-HF-05
FT_TEST(test_networking_http2_header_field_lifecycle_copy_fresh_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::initialize",
        "http2_header_field::move", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-HF-06
FT_TEST(test_networking_http2_header_field_lifecycle_copy_destroyed_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-HF-08
FT_TEST(test_networking_http2_header_field_lifecycle_copy_to_destroyed)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", source._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", source._value.c_str()));
    return (1);
}

// NET-H2-HF-09
FT_TEST(test_networking_http2_header_field_lifecycle_copy_replace)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", source._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", source._value.c_str()));
    return (1);
}

// NET-H2-HF-10
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_self)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.assign_from_cstr("x-id", "seven"));
    http2_header_field &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    return (1);
}

// NET-H2-HF-11
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_fresh_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::initialize",
        "http2_header_field::move", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-HF-12
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_destroyed_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-HF-13
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_to_fresh)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-HF-14
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_to_destroyed)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-HF-15
FT_TEST(test_networking_http2_header_field_lifecycle_rvalue_replace)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-HF-18
FT_TEST(test_networking_http2_header_field_lifecycle_move_fresh_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::initialize",
        "http2_header_field::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-HF-19
FT_TEST(test_networking_http2_header_field_lifecycle_move_destroyed_source)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-HF-20
FT_TEST(test_networking_http2_header_field_lifecycle_move_to_destroyed)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-HF-21
FT_TEST(test_networking_http2_header_field_lifecycle_move_replace)
{
    http2_header_field owner;
    http2_header_field source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.assign_from_cstr("x-id", "seven"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0, std::strcmp("x-id", owner._name.c_str()));
    FT_ASSERT_EQ(0, std::strcmp("seven", owner._value.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-HF-22
FT_TEST(test_networking_http2_header_field_lifecycle_destroy_fresh)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-H2-HF-23
FT_TEST(test_networking_http2_header_field_lifecycle_destroy_twice)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-HF-25
FT_TEST(test_networking_http2_header_field_lifecycle_enable_thread_safety_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::enable_thread_safety",
        "http2_header_field::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-HF-26
FT_TEST(test_networking_http2_header_field_lifecycle_enable_thread_safety_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::enable_thread_safety",
        "http2_header_field::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-HF-28
FT_TEST(test_networking_http2_header_field_lifecycle_enable_twice)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    const auto *mutex = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(mutex == owner._mutex);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// NET-H2-HF-29
FT_TEST(test_networking_http2_header_field_lifecycle_disable_thread_safety_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::disable_thread_safety",
        "http2_header_field::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-HF-30
FT_TEST(test_networking_http2_header_field_lifecycle_disable_thread_safety_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::disable_thread_safety",
        "http2_header_field::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-HF-31
FT_TEST(test_networking_http2_header_field_lifecycle_disable_enabled)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-HF-32
FT_TEST(test_networking_http2_header_field_lifecycle_disable_plain)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-HF-33
FT_TEST(test_networking_http2_header_field_lifecycle_disabled_33)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-HF-34
FT_TEST(test_networking_http2_header_field_lifecycle_disabled_34)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-HF-35
FT_TEST(test_networking_http2_header_field_lifecycle_enabled_query)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-02
FT_TEST(test_networking_http2_frame_lifecycle_reuse)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._payload.size());
    return (1);
}

// NET-H2-FR-03
FT_TEST(test_networking_http2_frame_lifecycle_duplicate)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.set_type(1U));
    FT_ASSERT(owner.set_flags(4U));
    FT_ASSERT(owner.set_stream_identifier(3U));
    FT_ASSERT(owner.set_payload_from_buffer("body", 4U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "http2_frame::initialize",
        "http2_frame::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-H2-FR-04
FT_TEST(test_networking_http2_frame_lifecycle_copy_self)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.set_type(1U));
    FT_ASSERT(owner.set_flags(4U));
    FT_ASSERT(owner.set_stream_identifier(3U));
    FT_ASSERT(owner.set_payload_from_buffer("body", 4U));
    http2_frame &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    return (1);
}

// NET-H2-FR-05
FT_TEST(test_networking_http2_frame_lifecycle_copy_fresh_source)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::initialize",
        "http2_frame::move", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-FR-08
FT_TEST(test_networking_http2_frame_lifecycle_copy_to_destroyed)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source._type);
    FT_ASSERT_EQ(4U, source._flags);
    FT_ASSERT_EQ(3U, source._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", source._payload.c_str()));
    return (1);
}

// NET-H2-FR-09
FT_TEST(test_networking_http2_frame_lifecycle_copy_replace)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(1U, source._type);
    FT_ASSERT_EQ(4U, source._flags);
    FT_ASSERT_EQ(3U, source._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", source._payload.c_str()));
    return (1);
}

// NET-H2-FR-11
FT_TEST(test_networking_http2_frame_lifecycle_rvalue_fresh_source)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::initialize",
        "http2_frame::move", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-FR-12
FT_TEST(test_networking_http2_frame_lifecycle_rvalue_destroyed_source)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-FR-14
FT_TEST(test_networking_http2_frame_lifecycle_rvalue_to_destroyed)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-FR-15
FT_TEST(test_networking_http2_frame_lifecycle_rvalue_replace)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-FR-17
FT_TEST(test_networking_http2_frame_lifecycle_move_to_fresh)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-FR-18
FT_TEST(test_networking_http2_frame_lifecycle_move_fresh_source)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::initialize",
        "http2_frame::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-FR-19
FT_TEST(test_networking_http2_frame_lifecycle_move_destroyed_source)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-FR-20
FT_TEST(test_networking_http2_frame_lifecycle_move_to_destroyed)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-FR-21
FT_TEST(test_networking_http2_frame_lifecycle_move_replace)
{
    http2_frame owner;
    http2_frame source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.set_type(1U));
    FT_ASSERT(source.set_flags(4U));
    FT_ASSERT(source.set_stream_identifier(3U));
    FT_ASSERT(source.set_payload_from_buffer("body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(1U, owner._type);
    FT_ASSERT_EQ(4U, owner._flags);
    FT_ASSERT_EQ(3U, owner._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("body", owner._payload.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-FR-22
FT_TEST(test_networking_http2_frame_lifecycle_destroy_fresh)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-H2-FR-23
FT_TEST(test_networking_http2_frame_lifecycle_destroy_twice)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-FR-25
FT_TEST(test_networking_http2_frame_lifecycle_enable_thread_safety_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::enable_thread_safety",
        "http2_frame::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-FR-26
FT_TEST(test_networking_http2_frame_lifecycle_enable_thread_safety_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::enable_thread_safety",
        "http2_frame::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-FR-28
FT_TEST(test_networking_http2_frame_lifecycle_enable_twice)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    const auto *mutex = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(mutex == owner._mutex);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-29
FT_TEST(test_networking_http2_frame_lifecycle_disable_thread_safety_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::disable_thread_safety",
        "http2_frame::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-FR-30
FT_TEST(test_networking_http2_frame_lifecycle_disable_thread_safety_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::disable_thread_safety",
        "http2_frame::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-FR-31
FT_TEST(test_networking_http2_frame_lifecycle_disable_enabled)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-32
FT_TEST(test_networking_http2_frame_lifecycle_disable_plain)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-33
FT_TEST(test_networking_http2_frame_lifecycle_disabled_33)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-34
FT_TEST(test_networking_http2_frame_lifecycle_disabled_34)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-FR-40
FT_TEST(test_networking_http2_frame_lifecycle_disabled_40)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-03
FT_TEST(test_networking_http2_stream_manager_lifecycle_duplicate)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.open_stream(1U));
    FT_ASSERT(owner.append_data(1U, "body", 4U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "http2_stream_manager::initialize",
        "http2_stream_manager::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-H2-SM-04
FT_TEST(test_networking_http2_stream_manager_lifecycle_copy_self)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.open_stream(1U));
    FT_ASSERT(owner.append_data(1U, "body", 4U));
    http2_stream_manager &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    return (1);
}

// NET-H2-SM-05
FT_TEST(test_networking_http2_stream_manager_lifecycle_copy_fresh_source)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::initialize",
        "http2_stream_manager::move", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-SM-44
FT_TEST(test_networking_http2_stream_manager_lifecycle_copy_independent)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    ft_string buffer_source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_source.initialize());
    FT_ASSERT(source.get_stream_buffer(1U, buffer_source));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_source.c_str()));
    FT_ASSERT(owner.append_data(1U, "a", 1U));
    FT_ASSERT(source.append_data(1U, "b", 1U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner_after;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner_after.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner_after));
    FT_ASSERT_EQ(0, std::strcmp("bodya", buffer_owner_after.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    ft_string buffer_source_after;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_source_after.initialize());
    FT_ASSERT(source.get_stream_buffer(1U, buffer_source_after));
    FT_ASSERT_EQ(0, std::strcmp("bodyb", buffer_source_after.c_str()));
    return (1);
}

// NET-H2-SM-08
FT_TEST(test_networking_http2_stream_manager_lifecycle_copy_to_destroyed)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    ft_string buffer_source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_source.initialize());
    FT_ASSERT(source.get_stream_buffer(1U, buffer_source));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_source.c_str()));
    return (1);
}

// NET-H2-SM-09
FT_TEST(test_networking_http2_stream_manager_lifecycle_copy_replace)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    ft_string buffer_source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_source.initialize());
    FT_ASSERT(source.get_stream_buffer(1U, buffer_source));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_source.c_str()));
    return (1);
}

// NET-H2-SM-10
FT_TEST(test_networking_http2_stream_manager_lifecycle_rvalue_self)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT(owner.open_stream(1U));
    FT_ASSERT(owner.append_data(1U, "body", 4U));
    http2_stream_manager &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    return (1);
}

// NET-H2-SM-11
FT_TEST(test_networking_http2_stream_manager_lifecycle_rvalue_fresh_source)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::initialize",
        "http2_stream_manager::move", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-SM-12
FT_TEST(test_networking_http2_stream_manager_lifecycle_rvalue_destroyed_source)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-SM-14
FT_TEST(test_networking_http2_stream_manager_lifecycle_rvalue_to_destroyed)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-SM-15
FT_TEST(test_networking_http2_stream_manager_lifecycle_rvalue_replace)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-SM-18
FT_TEST(test_networking_http2_stream_manager_lifecycle_move_fresh_source)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::initialize",
        "http2_stream_manager::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-SM-19
FT_TEST(test_networking_http2_stream_manager_lifecycle_move_destroyed_source)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-SM-20
FT_TEST(test_networking_http2_stream_manager_lifecycle_move_to_destroyed)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-SM-21
FT_TEST(test_networking_http2_stream_manager_lifecycle_move_replace)
{
    http2_stream_manager owner;
    http2_stream_manager source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT(source.open_stream(1U));
    FT_ASSERT(source.append_data(1U, "body", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    ft_string buffer_owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer_owner.initialize());
    FT_ASSERT(owner.get_stream_buffer(1U, buffer_owner));
    FT_ASSERT_EQ(0, std::strcmp("body", buffer_owner.c_str()));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-SM-22
FT_TEST(test_networking_http2_stream_manager_lifecycle_destroy_fresh)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-H2-SM-23
FT_TEST(test_networking_http2_stream_manager_lifecycle_destroy_twice)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-SM-26
FT_TEST(test_networking_http2_stream_manager_lifecycle_enable_thread_safety_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::enable_thread_safety",
        "http2_stream_manager::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-SM-27
FT_TEST(test_networking_http2_stream_manager_lifecycle_enable_thread_safety_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::enable_thread_safety",
        "http2_stream_manager::enable_thread_safety", [&]() { (void)owner.enable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-SM-29
FT_TEST(test_networking_http2_stream_manager_lifecycle_enable_twice)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    const auto *mutex = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(mutex == owner._mutex);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-30
FT_TEST(test_networking_http2_stream_manager_lifecycle_disable_thread_safety_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::disable_thread_safety",
        "http2_stream_manager::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-SM-31
FT_TEST(test_networking_http2_stream_manager_lifecycle_disable_thread_safety_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::disable_thread_safety",
        "http2_stream_manager::disable_thread_safety", [&]() { (void)owner.disable_thread_safety(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-SM-32
FT_TEST(test_networking_http2_stream_manager_lifecycle_disable_enabled)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-33
FT_TEST(test_networking_http2_stream_manager_lifecycle_disable_plain)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT(!owner._mutex);
    FT_ASSERT(!owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-34
FT_TEST(test_networking_http2_stream_manager_lifecycle_disabled_33)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-35
FT_TEST(test_networking_http2_stream_manager_lifecycle_disabled_34)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    return (1);
}

// NET-H2-SM-40
FT_TEST(test_networking_http2_stream_manager_lifecycle_enabled_query)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner._mutex != ft_nullptr);
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// NET-H2-ST-02
FT_TEST(test_networking_http2_settings_state_lifecycle_reuse)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(65535U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(65535U, owner.get_initial_local_window());
    return (1);
}

// NET-H2-ST-03
FT_TEST(test_networking_http2_settings_state_lifecycle_duplicate)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(owner.update_local_initial_window(4096U, streams));
    FT_ASSERT(owner.update_remote_initial_window(8192U, streams));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "http2_settings_state::initialize",
        "http2_settings_state::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_INITIALISED); }));
    return (1);
}

// NET-H2-ST-04
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_self)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(owner.update_local_initial_window(4096U, streams));
    FT_ASSERT(owner.update_remote_initial_window(8192U, streams));
    http2_settings_state &source = owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    return (1);
}

// NET-H2-ST-05
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_fresh_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::initialize",
        "http2_settings_state::move", [&]() { (void)owner.initialize(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-ST-06
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_destroyed_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-ST-07
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_to_fresh)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(4096U, source.get_initial_local_window());
    FT_ASSERT_EQ(8192U, source.get_initial_remote_window());
    return (1);
}

// NET-H2-ST-08
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_to_destroyed)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(4096U, source.get_initial_local_window());
    FT_ASSERT_EQ(8192U, source.get_initial_remote_window());
    return (1);
}

// NET-H2-ST-09
FT_TEST(test_networking_http2_settings_state_lifecycle_copy_replace)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(4096U, source.get_initial_local_window());
    FT_ASSERT_EQ(8192U, source.get_initial_remote_window());
    return (1);
}

// NET-H2-ST-11
FT_TEST(test_networking_http2_settings_state_lifecycle_rvalue_fresh_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::initialize",
        "http2_settings_state::move", [&]() { (void)owner.initialize(ft_move(source)); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-ST-12
FT_TEST(test_networking_http2_settings_state_lifecycle_rvalue_destroyed_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-ST-13
FT_TEST(test_networking_http2_settings_state_lifecycle_rvalue_to_fresh)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-14
FT_TEST(test_networking_http2_settings_state_lifecycle_rvalue_to_destroyed)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-15
FT_TEST(test_networking_http2_settings_state_lifecycle_rvalue_replace)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-17
FT_TEST(test_networking_http2_settings_state_lifecycle_move_to_fresh)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-18
FT_TEST(test_networking_http2_settings_state_lifecycle_move_fresh_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::initialize",
        "http2_settings_state::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-H2-ST-19
FT_TEST(test_networking_http2_settings_state_lifecycle_move_destroyed_source)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-ST-20
FT_TEST(test_networking_http2_settings_state_lifecycle_move_to_destroyed)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-21
FT_TEST(test_networking_http2_settings_state_lifecycle_move_replace)
{
    http2_settings_state owner;
    http2_settings_state source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(source.update_local_initial_window(4096U, streams));
    FT_ASSERT(source.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(4096U, owner.get_initial_local_window());
    FT_ASSERT_EQ(8192U, owner.get_initial_remote_window());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// NET-H2-ST-22
FT_TEST(test_networking_http2_settings_state_lifecycle_destroy_fresh)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-H2-ST-23
FT_TEST(test_networking_http2_settings_state_lifecycle_destroy_twice)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// NET-H2-ST-24
FT_TEST(test_networking_http2_settings_state_lifecycle_destroy_live)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(owner.update_local_initial_window(4096U, streams));
    FT_ASSERT(owner.update_remote_initial_window(8192U, streams));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

#endif
