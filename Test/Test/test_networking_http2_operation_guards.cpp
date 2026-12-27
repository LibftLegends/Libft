#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/http2_client.hpp"
#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Template/move.hpp"
#include <cstring>

// NET-H2-OPS-HF01-U
FT_TEST(test_networking_http2_header_field_set_name_uninitialised)
{
    http2_header_field owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_name",
        "http2_header_field::lock", [&]() { (void)owner.set_name(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF01-D
FT_TEST(test_networking_http2_header_field_set_name_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_name",
        "http2_header_field::lock", [&]() { (void)owner.set_name(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF02-U
FT_TEST(test_networking_http2_header_field_set_name_from_cstr_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_name_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.set_name_from_cstr("x"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF02-D
FT_TEST(test_networking_http2_header_field_set_name_from_cstr_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_name_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.set_name_from_cstr("x"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF03-U
FT_TEST(test_networking_http2_header_field_set_name_from_buffer_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_name_from_buffer",
        "http2_header_field::lock", [&]() { (void)owner.set_name_from_buffer("x", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF03-D
FT_TEST(test_networking_http2_header_field_set_name_from_buffer_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_name_from_buffer",
        "http2_header_field::lock", [&]() { (void)owner.set_name_from_buffer("x", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF04-U
FT_TEST(test_networking_http2_header_field_set_value_uninitialised)
{
    http2_header_field owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_value",
        "http2_header_field::lock", [&]() { (void)owner.set_value(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF04-D
FT_TEST(test_networking_http2_header_field_set_value_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_value",
        "http2_header_field::lock", [&]() { (void)owner.set_value(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF05-U
FT_TEST(test_networking_http2_header_field_set_value_from_cstr_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_value_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.set_value_from_cstr("v"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF05-D
FT_TEST(test_networking_http2_header_field_set_value_from_cstr_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_value_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.set_value_from_cstr("v"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF06-U
FT_TEST(test_networking_http2_header_field_set_value_from_buffer_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::set_value_from_buffer",
        "http2_header_field::lock", [&]() { (void)owner.set_value_from_buffer("v", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF06-D
FT_TEST(test_networking_http2_header_field_set_value_from_buffer_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::set_value_from_buffer",
        "http2_header_field::lock", [&]() { (void)owner.set_value_from_buffer("v", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF07-U
FT_TEST(test_networking_http2_header_field_assign_uninitialised)
{
    http2_header_field owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("v"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::assign",
        "http2_header_field::lock", [&]() { (void)owner.assign(text, value); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0 && value.size() == 1U); }));
    return (1);
}

// NET-H2-OPS-HF07-D
FT_TEST(test_networking_http2_header_field_assign_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize("v"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::assign",
        "http2_header_field::lock", [&]() { (void)owner.assign(text, value); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0 && value.size() == 1U); }));
    return (1);
}

// NET-H2-OPS-HF08-U
FT_TEST(test_networking_http2_header_field_assign_from_cstr_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::assign_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.assign_from_cstr("x", "v"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF08-D
FT_TEST(test_networking_http2_header_field_assign_from_cstr_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::assign_from_cstr",
        "http2_header_field::lock", [&]() { (void)owner.assign_from_cstr("x", "v"); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF09-U
FT_TEST(test_networking_http2_header_field_assign_from_buffers_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::assign_from_buffers",
        "http2_header_field::lock", [&]() { (void)owner.assign_from_buffers("x", 1U, "v", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF09-D
FT_TEST(test_networking_http2_header_field_assign_from_buffers_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::assign_from_buffers",
        "http2_header_field::lock", [&]() { (void)owner.assign_from_buffers("x", 1U, "v", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF10-U
FT_TEST(test_networking_http2_header_field_copy_name_uninitialised)
{
    http2_header_field owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::copy_name",
        "http2_header_field::lock", [&]() { (void)owner.copy_name(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF10-D
FT_TEST(test_networking_http2_header_field_copy_name_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::copy_name",
        "http2_header_field::lock", [&]() { (void)owner.copy_name(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF11-U
FT_TEST(test_networking_http2_header_field_copy_value_uninitialised)
{
    http2_header_field owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::copy_value",
        "http2_header_field::lock", [&]() { (void)owner.copy_value(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF11-D
FT_TEST(test_networking_http2_header_field_copy_value_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::copy_value",
        "http2_header_field::lock", [&]() { (void)owner.copy_value(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-HF12-U
FT_TEST(test_networking_http2_header_field_clear_uninitialised)
{
    http2_header_field owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_header_field::clear",
        "http2_header_field::lock", [&]() { (void)owner.clear(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-HF12-D
FT_TEST(test_networking_http2_header_field_clear_destroyed)
{
    http2_header_field owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_header_field::clear",
        "http2_header_field::lock", [&]() { (void)owner.clear(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR01-U
FT_TEST(test_networking_http2_frame_set_type_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::set_type",
        "http2_frame::lock", [&]() { (void)owner.set_type(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR01-D
FT_TEST(test_networking_http2_frame_set_type_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::set_type",
        "http2_frame::lock", [&]() { (void)owner.set_type(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR02-U
FT_TEST(test_networking_http2_frame_get_type_uninitialised)
{
    http2_frame owner;
    uint8_t byte = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::get_type",
        "http2_frame::lock", [&]() { (void)owner.get_type(byte); },
        [&]() { return (byte == 17U); }));
    return (1);
}

// NET-H2-OPS-FR02-D
FT_TEST(test_networking_http2_frame_get_type_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t byte = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::get_type",
        "http2_frame::lock", [&]() { (void)owner.get_type(byte); },
        [&]() { return (byte == 17U); }));
    return (1);
}

// NET-H2-OPS-FR03-U
FT_TEST(test_networking_http2_frame_set_flags_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::set_flags",
        "http2_frame::lock", [&]() { (void)owner.set_flags(4U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR03-D
FT_TEST(test_networking_http2_frame_set_flags_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::set_flags",
        "http2_frame::lock", [&]() { (void)owner.set_flags(4U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR04-U
FT_TEST(test_networking_http2_frame_get_flags_uninitialised)
{
    http2_frame owner;
    uint8_t byte = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::get_flags",
        "http2_frame::lock", [&]() { (void)owner.get_flags(byte); },
        [&]() { return (byte == 17U); }));
    return (1);
}

// NET-H2-OPS-FR04-D
FT_TEST(test_networking_http2_frame_get_flags_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t byte = 17U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::get_flags",
        "http2_frame::lock", [&]() { (void)owner.get_flags(byte); },
        [&]() { return (byte == 17U); }));
    return (1);
}

// NET-H2-OPS-FR05-U
FT_TEST(test_networking_http2_frame_set_stream_identifier_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::set_stream_identifier",
        "http2_frame::lock", [&]() { (void)owner.set_stream_identifier(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR05-D
FT_TEST(test_networking_http2_frame_set_stream_identifier_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::set_stream_identifier",
        "http2_frame::lock", [&]() { (void)owner.set_stream_identifier(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR06-U
FT_TEST(test_networking_http2_frame_get_stream_identifier_uninitialised)
{
    http2_frame owner;
    uint32_t identifier = 23U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::get_stream_identifier",
        "http2_frame::lock", [&]() { (void)owner.get_stream_identifier(identifier); },
        [&]() { return (identifier == 23U); }));
    return (1);
}

// NET-H2-OPS-FR06-D
FT_TEST(test_networking_http2_frame_get_stream_identifier_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t identifier = 23U;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::get_stream_identifier",
        "http2_frame::lock", [&]() { (void)owner.get_stream_identifier(identifier); },
        [&]() { return (identifier == 23U); }));
    return (1);
}

// NET-H2-OPS-FR07-U
FT_TEST(test_networking_http2_frame_set_payload_uninitialised)
{
    http2_frame owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::set_payload",
        "http2_frame::lock", [&]() { (void)owner.set_payload(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-FR07-D
FT_TEST(test_networking_http2_frame_set_payload_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::set_payload",
        "http2_frame::lock", [&]() { (void)owner.set_payload(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-FR08-U
FT_TEST(test_networking_http2_frame_set_payload_from_buffer_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::set_payload_from_buffer",
        "http2_frame::lock", [&]() { (void)owner.set_payload_from_buffer("x", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR08-D
FT_TEST(test_networking_http2_frame_set_payload_from_buffer_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::set_payload_from_buffer",
        "http2_frame::lock", [&]() { (void)owner.set_payload_from_buffer("x", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR09-U
FT_TEST(test_networking_http2_frame_copy_payload_uninitialised)
{
    http2_frame owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::copy_payload",
        "http2_frame::lock", [&]() { (void)owner.copy_payload(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-FR09-D
FT_TEST(test_networking_http2_frame_copy_payload_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::copy_payload",
        "http2_frame::lock", [&]() { (void)owner.copy_payload(text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-FR10-U
FT_TEST(test_networking_http2_frame_clear_payload_uninitialised)
{
    http2_frame owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_frame::clear_payload",
        "http2_frame::lock", [&]() { (void)owner.clear_payload(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-FR10-D
FT_TEST(test_networking_http2_frame_clear_payload_destroyed)
{
    http2_frame owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_frame::clear_payload",
        "http2_frame::lock", [&]() { (void)owner.clear_payload(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM01-U
FT_TEST(test_networking_http2_stream_manager_open_stream_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::open_stream",
        "http2_stream_manager::lock", [&]() { (void)owner.open_stream(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM01-D
FT_TEST(test_networking_http2_stream_manager_open_stream_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::open_stream",
        "http2_stream_manager::lock", [&]() { (void)owner.open_stream(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM02-U
FT_TEST(test_networking_http2_stream_manager_append_data_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::append_data",
        "http2_stream_manager::lock", [&]() { (void)owner.append_data(1U, "a", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM02-D
FT_TEST(test_networking_http2_stream_manager_append_data_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::append_data",
        "http2_stream_manager::lock", [&]() { (void)owner.append_data(1U, "a", 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM03-U
FT_TEST(test_networking_http2_stream_manager_close_stream_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::close_stream",
        "http2_stream_manager::lock", [&]() { (void)owner.close_stream(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM03-D
FT_TEST(test_networking_http2_stream_manager_close_stream_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::close_stream",
        "http2_stream_manager::lock", [&]() { (void)owner.close_stream(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM04-U
FT_TEST(test_networking_http2_stream_manager_get_stream_buffer_uninitialised)
{
    http2_stream_manager owner;
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_stream_buffer",
        "http2_stream_manager::lock", [&]() { (void)owner.get_stream_buffer(1U, text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-SM04-D
FT_TEST(test_networking_http2_stream_manager_get_stream_buffer_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_stream_buffer",
        "http2_stream_manager::lock", [&]() { (void)owner.get_stream_buffer(1U, text); },
        [&]() { return (std::strcmp(text.c_str(), "seed") == 0); }));
    return (1);
}

// NET-H2-OPS-SM05-U
FT_TEST(test_networking_http2_stream_manager_update_priority_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::update_priority",
        "http2_stream_manager::lock", [&]() { (void)owner.update_priority(1U, 0U, 8U, FT_FALSE); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM05-D
FT_TEST(test_networking_http2_stream_manager_update_priority_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::update_priority",
        "http2_stream_manager::lock", [&]() { (void)owner.update_priority(1U, 0U, 8U, FT_FALSE); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM06-U
FT_TEST(test_networking_http2_stream_manager_get_priority_uninitialised)
{
    http2_stream_manager owner;
    uint8_t byte = 17U;
    uint32_t identifier = 23U;
    ft_bool exclusive = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_priority",
        "http2_stream_manager::lock", [&]() { (void)owner.get_priority(1U, identifier, byte, exclusive); },
        [&]() { return (byte == 17U && identifier == 23U && exclusive == FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM06-D
FT_TEST(test_networking_http2_stream_manager_get_priority_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t byte = 17U;
    uint32_t identifier = 23U;
    ft_bool exclusive = FT_TRUE;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_priority",
        "http2_stream_manager::lock", [&]() { (void)owner.get_priority(1U, identifier, byte, exclusive); },
        [&]() { return (byte == 17U && identifier == 23U && exclusive == FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM07-U
FT_TEST(test_networking_http2_stream_manager_update_remote_initial_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::update_remote_initial_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_remote_initial_window(4096U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM07-D
FT_TEST(test_networking_http2_stream_manager_update_remote_initial_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::update_remote_initial_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_remote_initial_window(4096U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM08-U
FT_TEST(test_networking_http2_stream_manager_update_local_initial_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::update_local_initial_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_local_initial_window(4096U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM08-D
FT_TEST(test_networking_http2_stream_manager_update_local_initial_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::update_local_initial_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_local_initial_window(4096U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM09-U
FT_TEST(test_networking_http2_stream_manager_get_local_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_local_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM09-D
FT_TEST(test_networking_http2_stream_manager_get_local_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_local_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM10-U
FT_TEST(test_networking_http2_stream_manager_get_remote_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_remote_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM10-D
FT_TEST(test_networking_http2_stream_manager_get_remote_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_remote_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM11-U
FT_TEST(test_networking_http2_stream_manager_increase_local_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::increase_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.increase_local_window(1U, 2U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM11-D
FT_TEST(test_networking_http2_stream_manager_increase_local_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::increase_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.increase_local_window(1U, 2U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM12-U
FT_TEST(test_networking_http2_stream_manager_increase_remote_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::increase_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.increase_remote_window(1U, 2U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM12-D
FT_TEST(test_networking_http2_stream_manager_increase_remote_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::increase_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.increase_remote_window(1U, 2U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM13-U
FT_TEST(test_networking_http2_stream_manager_reserve_send_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::reserve_send_window",
        "http2_stream_manager::lock", [&]() { (void)owner.reserve_send_window(1U, 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM13-D
FT_TEST(test_networking_http2_stream_manager_reserve_send_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::reserve_send_window",
        "http2_stream_manager::lock", [&]() { (void)owner.reserve_send_window(1U, 1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM14-U
FT_TEST(test_networking_http2_stream_manager_update_connection_local_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::update_connection_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_connection_local_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM14-D
FT_TEST(test_networking_http2_stream_manager_update_connection_local_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::update_connection_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_connection_local_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM15-U
FT_TEST(test_networking_http2_stream_manager_update_connection_remote_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::update_connection_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_connection_remote_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM15-D
FT_TEST(test_networking_http2_stream_manager_update_connection_remote_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::update_connection_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.update_connection_remote_window(1U); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM16-U
FT_TEST(test_networking_http2_stream_manager_get_connection_local_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_connection_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_connection_local_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM16-D
FT_TEST(test_networking_http2_stream_manager_get_connection_local_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_connection_local_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_connection_local_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM17-U
FT_TEST(test_networking_http2_stream_manager_get_connection_remote_window_uninitialised)
{
    http2_stream_manager owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_stream_manager::get_connection_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_connection_remote_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-SM17-D
FT_TEST(test_networking_http2_stream_manager_get_connection_remote_window_destroyed)
{
    http2_stream_manager owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_stream_manager::get_connection_remote_window",
        "http2_stream_manager::lock", [&]() { (void)owner.get_connection_remote_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST01-U
FT_TEST(test_networking_http2_settings_state_apply_remote_settings_uninitialised)
{
    http2_settings_state owner;
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_type(4U));
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::apply_remote_settings",
        "http2_settings_state::apply_remote_settings", [&]() { (void)owner.apply_remote_settings(frame, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST01-D
FT_TEST(test_networking_http2_settings_state_apply_remote_settings_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_type(4U));
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::apply_remote_settings",
        "http2_settings_state::apply_remote_settings", [&]() { (void)owner.apply_remote_settings(frame, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST02-U
FT_TEST(test_networking_http2_settings_state_update_local_initial_window_uninitialised)
{
    http2_settings_state owner;
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::update_local_initial_window",
        "http2_settings_state::update_local_initial_window", [&]() { (void)owner.update_local_initial_window(4096U, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST02-D
FT_TEST(test_networking_http2_settings_state_update_local_initial_window_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::update_local_initial_window",
        "http2_settings_state::update_local_initial_window", [&]() { (void)owner.update_local_initial_window(4096U, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST03-U
FT_TEST(test_networking_http2_settings_state_update_remote_initial_window_uninitialised)
{
    http2_settings_state owner;
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::update_remote_initial_window",
        "http2_settings_state::update_remote_initial_window", [&]() { (void)owner.update_remote_initial_window(4096U, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST03-D
FT_TEST(test_networking_http2_settings_state_update_remote_initial_window_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    http2_stream_manager streams;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, streams.initialize());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::update_remote_initial_window",
        "http2_settings_state::update_remote_initial_window", [&]() { (void)owner.update_remote_initial_window(4096U, streams); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST04-U
FT_TEST(test_networking_http2_settings_state_get_header_table_size_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_header_table_size",
        "http2_settings_state::get_header_table_size", [&]() { (void)owner.get_header_table_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST04-D
FT_TEST(test_networking_http2_settings_state_get_header_table_size_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_header_table_size",
        "http2_settings_state::get_header_table_size", [&]() { (void)owner.get_header_table_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST05-U
FT_TEST(test_networking_http2_settings_state_get_enable_push_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_enable_push",
        "http2_settings_state::get_enable_push", [&]() { (void)owner.get_enable_push(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST05-D
FT_TEST(test_networking_http2_settings_state_get_enable_push_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_enable_push",
        "http2_settings_state::get_enable_push", [&]() { (void)owner.get_enable_push(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST06-U
FT_TEST(test_networking_http2_settings_state_get_max_concurrent_streams_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_max_concurrent_streams",
        "http2_settings_state::get_max_concurrent_streams", [&]() { (void)owner.get_max_concurrent_streams(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST06-D
FT_TEST(test_networking_http2_settings_state_get_max_concurrent_streams_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_max_concurrent_streams",
        "http2_settings_state::get_max_concurrent_streams", [&]() { (void)owner.get_max_concurrent_streams(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST07-U
FT_TEST(test_networking_http2_settings_state_get_initial_local_window_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_initial_local_window",
        "http2_settings_state::get_initial_local_window", [&]() { (void)owner.get_initial_local_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST07-D
FT_TEST(test_networking_http2_settings_state_get_initial_local_window_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_initial_local_window",
        "http2_settings_state::get_initial_local_window", [&]() { (void)owner.get_initial_local_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST08-U
FT_TEST(test_networking_http2_settings_state_get_initial_remote_window_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_initial_remote_window",
        "http2_settings_state::get_initial_remote_window", [&]() { (void)owner.get_initial_remote_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST08-D
FT_TEST(test_networking_http2_settings_state_get_initial_remote_window_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_initial_remote_window",
        "http2_settings_state::get_initial_remote_window", [&]() { (void)owner.get_initial_remote_window(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST09-U
FT_TEST(test_networking_http2_settings_state_get_max_frame_size_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_max_frame_size",
        "http2_settings_state::get_max_frame_size", [&]() { (void)owner.get_max_frame_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST09-D
FT_TEST(test_networking_http2_settings_state_get_max_frame_size_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_max_frame_size",
        "http2_settings_state::get_max_frame_size", [&]() { (void)owner.get_max_frame_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST10-U
FT_TEST(test_networking_http2_settings_state_get_max_header_list_size_uninitialised)
{
    http2_settings_state owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_settings_state::get_max_header_list_size",
        "http2_settings_state::get_max_header_list_size", [&]() { (void)owner.get_max_header_list_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NET-H2-OPS-ST10-D
FT_TEST(test_networking_http2_settings_state_get_max_header_list_size_destroyed)
{
    http2_settings_state owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_settings_state::get_max_header_list_size",
        "http2_settings_state::get_max_header_list_size", [&]() { (void)owner.get_max_header_list_size(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

#endif
