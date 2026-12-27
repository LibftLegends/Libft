#include "test_parser_dom_fixture.hpp"
#include "../../Modules/API/api_http_internal.hpp"
#include "../../Modules/API/api.hpp"

// API-RS05
FT_TEST(test_api_streaming_handler_headers_without_callback_is_successful_noop)
{
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    uint32_t count = 0;
    handler.set_user_data(&count);
    FT_ASSERT(handler.invoke_headers_callback(200, "X-ID: a"));
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// API-RS06
FT_TEST(test_api_streaming_handler_body_without_callback_continues)
{
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    uint32_t count = 0;
    handler.set_user_data(&count);
    ft_bool proceed = FT_FALSE;
    FT_ASSERT(handler.invoke_body_callback("abc", 3, FT_FALSE, proceed));
    FT_ASSERT(proceed);
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// API-RS07
FT_TEST(test_api_http_stream_callback_stop_stops_chunk_delivery)
{
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    uint32_t count = 0;
    handler.set_user_data(&count);
    handler.set_body_callback([](const char *bytes, ft_size_t size, ft_bool last, void *data) -> ft_bool
    {
        auto &events = *static_cast<uint32_t *>(data);
        ++events;
        if (last || size != 3 || !bytes || ft_memcmp(bytes, "abc", 3))
            events += 100;
        return (FT_FALSE);
    });
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize("3\r\nabc\r\n1\r\nd\r\n0\r\n\r\n"));
    int64_t remaining = -1;
    ft_bool trailers = FT_FALSE;
    ft_bool final_sent = FT_FALSE;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT(!api_http_stream_process_chunked_buffer(buffer, remaining, trailers, final_sent, &handler, error));
    FT_ASSERT_EQ(FT_ERR_IO, error);
    FT_ASSERT(!final_sent);
    FT_ASSERT_EQ(1U, count);
    return (1);
}

// API-RS08
FT_TEST(test_api_streaming_handler_body_lock_failure_sets_outputs)
{
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    uint32_t count = 0;
    handler.set_user_data(&count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.enable_thread_safety());
    ft_bool result;
    ft_bool proceed = FT_FALSE;
    handler.set_body_callback([](const char *, ft_size_t, ft_bool, void *data) -> ft_bool
    {
        ++*static_cast<uint32_t *>(data);
        return (FT_TRUE);
    });
    {
        parser_lock_error deny;
        result = handler.invoke_body_callback("abc", 3, FT_FALSE, proceed);
    }
    FT_ASSERT(proceed);
    FT_ASSERT(!result);
    FT_ASSERT_EQ(0U, count);
    return (1);
}

// API-RS09
FT_TEST(test_api_streaming_handler_headers_lock_failure_skips_callback)
{
    api_streaming_handler handler;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    uint32_t count = 0;
    handler.set_user_data(&count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.enable_thread_safety());
    ft_bool result;
    handler.set_headers_callback([](int32_t, const char *, void *data)
    {
        ++*static_cast<uint32_t *>(data);
    });
    {
        parser_lock_error deny;
        result = handler.invoke_headers_callback(200, "X-ID: a");
    }
    FT_ASSERT(!result);
    FT_ASSERT_EQ(0U, count);
    return (1);
}
