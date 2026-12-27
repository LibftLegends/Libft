#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/http2_client.hpp"
#if NETWORKING_HAS_OPENSSL
#include "../../Modules/Template/move.hpp"
#include <cstring>
#include "test_parser_dom_fixture.hpp"
#include <new>

// H2F-L01
FT_TEST(test_networking_http2_facade_http2_encode_frame_1)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_encode_frame",
        "http2_frame::", [&]() { (void)http2_encode_frame(frame, output, error); },
        [&]() { return (std::strcmp(output.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-L02
FT_TEST(test_networking_http2_facade_http2_encode_frame_2)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_encode_frame",
        "http2_frame::", [&]() { (void)http2_encode_frame(frame, output, error); },
        [&]() { return (std::strcmp(output.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-L03
FT_TEST(test_networking_http2_facade_http2_decode_frame_3)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    const unsigned char wire[9] = {0, 0, 0, 4};
    ft_size_t offset = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_decode_frame",
        "http2_frame::", [&]() { (void)http2_decode_frame(wire, sizeof(wire), offset, frame, error); },
        [&]() { return (offset == 0U); }));
    return (1);
}

// H2F-L04
FT_TEST(test_networking_http2_facade_http2_decode_frame_4)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.destroy());
    const unsigned char wire[9] = {0, 0, 0, 4};
    ft_size_t offset = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_decode_frame",
        "http2_frame::", [&]() { (void)http2_decode_frame(wire, sizeof(wire), offset, frame, error); },
        [&]() { return (offset == 0U); }));
    return (1);
}

// H2F-L05
FT_TEST(test_networking_http2_facade_http2_compress_headers_5)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_compress_headers",
        "ft_vector::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (std::strcmp(block.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-L06
FT_TEST(test_networking_http2_facade_http2_compress_headers_6)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_compress_headers",
        "ft_vector::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (std::strcmp(block.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-L07
FT_TEST(test_networking_http2_facade_http2_encode_frame_7)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_stream_identifier(1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_encode_frame",
        "ft_string::", [&]() { (void)http2_encode_frame(frame, output, error); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// H2F-L08
FT_TEST(test_networking_http2_facade_http2_encode_frame_8)
{
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_stream_identifier(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_encode_frame",
        "ft_string::", [&]() { (void)http2_encode_frame(frame, output, error); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// H2F-L09
FT_TEST(test_networking_http2_facade_http2_compress_headers_9)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_compress_headers",
        "ft_string::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (headers.size() == 1U); }));
    return (1);
}

// H2F-L10
FT_TEST(test_networking_http2_facade_http2_compress_headers_10)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_compress_headers",
        "ft_string::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (headers.size() == 1U); }));
    return (1);
}

// H2F-L11
FT_TEST(test_networking_http2_facade_http2_decompress_headers_11)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_decompress_headers",
        "ft_string::", [&]() { (void)http2_decompress_headers(block, headers, error); },
        [&]() { return (headers.size() == 1U); }));
    return (1);
}

// H2F-L12
FT_TEST(test_networking_http2_facade_http2_decompress_headers_12)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_decompress_headers",
        "ft_string::", [&]() { (void)http2_decompress_headers(block, headers, error); },
        [&]() { return (headers.size() == 1U); }));
    return (1);
}

// H2F-L13
FT_TEST(test_networking_http2_facade_http2_decompress_headers_13)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.assign(2U, 0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_decompress_headers",
        "ft_vector::", [&]() { (void)http2_decompress_headers(block, headers, error); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// H2F-L14
FT_TEST(test_networking_http2_facade_http2_decompress_headers_14)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.assign(2U, 0));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_decompress_headers",
        "ft_vector::", [&]() { (void)http2_decompress_headers(block, headers, error); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// H2F-L15
FT_TEST(test_networking_http2_facade_http2_compress_headers_15)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    http2_header_field *field = headers.begin();
    FT_ASSERT(field);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, field->destroy());
    field->~http2_header_field();
    ::new (field) http2_header_field();
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "http2_compress_headers",
        "http2_header_field::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (std::strcmp(block.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-L16
FT_TEST(test_networking_http2_facade_http2_compress_headers_16)
{
    int32_t error = FT_ERR_INTERNAL;
    ft_vector<http2_header_field> headers;
    ft_string block;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    http2_header_field entry;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry.initialize());
    FT_ASSERT(entry.assign_from_cstr("x", "v"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(entry));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, block.initialize("seed"));
    http2_header_field *field = headers.begin();
    FT_ASSERT(field);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, field->destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "http2_compress_headers",
        "http2_header_field::", [&]() { (void)http2_compress_headers(headers, block, error); },
        [&]() { return (std::strcmp(block.c_str(), "seed") == 0); }));
    return (1);
}

// H2F-S01
FT_TEST(test_networking_http2_facade_window_1)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    const auto local = manager.get_local_window(1U);
    const auto connection = manager.get_connection_local_window();
    FT_ASSERT(manager.append_data(1U, ft_nullptr, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.get_error());
    FT_ASSERT_EQ(local, manager.get_local_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_local_window());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT(manager.get_stream_buffer(1U, output));
    FT_ASSERT_EQ(0U, output.size());
    return (1);
}

// H2F-S02
FT_TEST(test_networking_http2_facade_window_2)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.append_data(1U, "old", 3U));
    const auto local = manager.get_local_window(1U);
    const auto connection = manager.get_connection_local_window();
    FT_ASSERT(!manager.append_data(1U, ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, manager.get_error());
    FT_ASSERT_EQ(local, manager.get_local_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_local_window());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT(manager.get_stream_buffer(1U, output));
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(0, std::strcmp(output.c_str(), "old"));
    return (1);
}

// H2F-S03
FT_TEST(test_networking_http2_facade_window_3)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    const auto connection = manager.get_connection_local_window();
    const auto before = manager.get_local_window(1U);
    FT_ASSERT(manager.increase_local_window(1U, 3U));
    FT_ASSERT_EQ(before + 3U, manager.get_local_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_local_window());
    return (1);
}

// H2F-S04
FT_TEST(test_networking_http2_facade_window_4)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    const auto connection = manager.get_connection_remote_window();
    const auto before = manager.get_remote_window(1U);
    FT_ASSERT(manager.increase_remote_window(1U, 3U));
    FT_ASSERT_EQ(before + 3U, manager.get_remote_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_remote_window());
    return (1);
}

// H2F-S05
FT_TEST(test_networking_http2_facade_window_5)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.update_connection_local_window(0x7FFFFFFFU - manager.get_connection_local_window()));
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_local_window());
    return (1);
}

// H2F-S06
FT_TEST(test_networking_http2_facade_window_6)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.update_connection_remote_window(0x7FFFFFFFU - manager.get_connection_remote_window()));
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_remote_window());
    return (1);
}

// H2F-S07
FT_TEST(test_networking_http2_facade_window_7)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.open_stream(3U));
    const auto capacity = manager.get_connection_remote_window();
    FT_ASSERT(manager.reserve_send_window(1U, capacity));
    const auto available = manager.get_remote_window(3U);
    FT_ASSERT(available > 0U);
    FT_ASSERT(!manager.reserve_send_window(3U, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, manager.get_error());
    FT_ASSERT_EQ(0U, manager.get_connection_remote_window());
    FT_ASSERT_EQ(available, manager.get_remote_window(3U));
    return (1);
}

// H2F-S09
FT_TEST(test_networking_http2_facade_window_9)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    const auto connection = manager.get_connection_local_window();
    const auto before = manager.get_local_window(1U);
    FT_ASSERT(!manager.increase_local_window(1U, 0x80000000U - before));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, manager.get_error());
    FT_ASSERT_EQ(before, manager.get_local_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_local_window());
    return (1);
}

// H2F-S10
FT_TEST(test_networking_http2_facade_window_10)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    const auto connection = manager.get_connection_remote_window();
    const auto before = manager.get_remote_window(1U);
    FT_ASSERT(!manager.increase_remote_window(1U, 0x80000000U - before));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, manager.get_error());
    FT_ASSERT_EQ(before, manager.get_remote_window(1U));
    FT_ASSERT_EQ(connection, manager.get_connection_remote_window());
    return (1);
}

// H2F-S11
FT_TEST(test_networking_http2_facade_window_11)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.update_connection_local_window(0x7FFFFFFFU - manager.get_connection_local_window()));
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_local_window());
    FT_ASSERT(!manager.update_connection_local_window(1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, manager.get_error());
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_local_window());
    return (1);
}

// H2F-S12
FT_TEST(test_networking_http2_facade_window_12)
{
    http2_stream_manager manager;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, manager.initialize());
    FT_ASSERT(manager.open_stream(1U));
    FT_ASSERT(manager.update_connection_remote_window(0x7FFFFFFFU - manager.get_connection_remote_window()));
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_remote_window());
    FT_ASSERT(!manager.update_connection_remote_window(1U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, manager.get_error());
    FT_ASSERT_EQ(0x7FFFFFFFU, manager.get_connection_remote_window());
    return (1);
}

// H2F-07
FT_TEST(test_networking_http2_facade_encode_growth)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t error = FT_ERR_INTERNAL;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    char body[64];
    std::memset(body, 65, sizeof(body));
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_stream_identifier(1U));
    FT_ASSERT(frame.set_payload_from_buffer(body, sizeof(body)));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT(!http2_encode_frame(frame, output, error));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(129U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp("sentinel", output.c_str()));
    FT_ASSERT(http2_encode_frame(frame, output, error));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT_EQ(73U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(body, output.c_str() + 9U, sizeof(body)));
    return (1);
}

// H2F-08
FT_TEST(test_networking_http2_facade_decode_growth)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_type(1U));
    FT_ASSERT(frame.set_flags(4U));
    FT_ASSERT(frame.set_stream_identifier(3U));
    FT_ASSERT(frame.set_payload_from_buffer("old", 3U));
    unsigned char wire[73] = {0, 0, 64, 0, 1, 0, 0, 0, 5};
    std::memset(wire + 9, 65, 64U);
    ft_size_t offset = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT(!http2_decode_frame(wire, sizeof(wire), offset, frame, error));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(0U, offset);
    FT_ASSERT_EQ(1U, frame._type);
    FT_ASSERT_EQ(4U, frame._flags);
    FT_ASSERT_EQ(3U, frame._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("old", frame._payload.c_str()));
    FT_ASSERT_EQ(129U, heap.control.denied_size);
    FT_ASSERT(http2_decode_frame(wire, sizeof(wire), offset, frame, error));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT_EQ(73U, offset);
    FT_ASSERT_EQ(0U, frame._type);
    FT_ASSERT_EQ(1U, frame._flags);
    FT_ASSERT_EQ(5U, frame._stream_identifier);
    FT_ASSERT_EQ(64U, frame._payload.size());
    FT_ASSERT_EQ(0, std::memcmp(wire + 9, frame._payload.c_str(), 64U));
    return (1);
}

// H2F-09
FT_TEST(test_networking_http2_facade_header_growth)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t error = FT_ERR_INTERNAL;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("sentinel"));
    char body[64];
    std::memset(body, 65, sizeof(body));
    ft_vector<http2_header_field> headers;
    http2_header_field field;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, field.initialize());
    FT_ASSERT(field.assign_from_buffers("k", 1U, body, sizeof(body)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, headers.push_back(field));
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        heap.control, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT(!http2_compress_headers(headers, output, error));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(129U, heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp("sentinel", output.c_str()));
    FT_ASSERT(http2_compress_headers(headers, output, error));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    FT_ASSERT_EQ(71U, output.size());
    FT_ASSERT_EQ(0, std::memcmp(body, output.c_str() + 7U, sizeof(body)));
    return (1);
}

// H2F-10
FT_TEST(test_networking_http2_facade_null_input)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_type(1U));
    FT_ASSERT(frame.set_flags(4U));
    FT_ASSERT(frame.set_stream_identifier(3U));
    FT_ASSERT(frame.set_payload_from_buffer("old", 3U));
    ft_size_t offset = 0U;
    FT_ASSERT(!http2_decode_frame(ft_nullptr, 9U, offset, frame, error));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(0U, offset);
    FT_ASSERT_EQ(1U, frame._type);
    FT_ASSERT_EQ(4U, frame._flags);
    FT_ASSERT_EQ(3U, frame._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("old", frame._payload.c_str()));
    return (1);
}

// H2F-12
FT_TEST(test_networking_http2_facade_offset_bounds)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t error = FT_ERR_INTERNAL;
    http2_frame frame;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT(frame.set_type(1U));
    FT_ASSERT(frame.set_flags(4U));
    FT_ASSERT(frame.set_stream_identifier(3U));
    FT_ASSERT(frame.set_payload_from_buffer("old", 3U));
    unsigned char wire[73] = {0, 0, 64, 0, 1, 0, 0, 0, 5};
    std::memset(wire + 9, 65, 64U);
    ft_size_t offset = 74U;
    FT_ASSERT(!http2_decode_frame(wire, sizeof(wire), offset, frame, error));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(74U, offset);
    FT_ASSERT_EQ(1U, frame._type);
    FT_ASSERT_EQ(4U, frame._flags);
    FT_ASSERT_EQ(3U, frame._stream_identifier);
    FT_ASSERT_EQ(0, std::strcmp("old", frame._payload.c_str()));
    return (1);
}

// H2F-11
FT_TEST(test_networking_http2_facade_null_alpn)
{
    ft_bool selected = FT_TRUE;
    int32_t error = FT_ERR_INTERNAL;
    FT_ASSERT(!http2_select_alpn_protocol(ft_nullptr, selected, error));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    FT_ASSERT_EQ(FT_FALSE, selected);
    return (1);
}

#endif
