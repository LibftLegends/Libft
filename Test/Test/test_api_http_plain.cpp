#include "../test_internal.hpp"
#include "../../Modules/API/api_http_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <thread>
#include <string>

struct api_http_chunk_test_sink
{
    ft_string output;
    uint32_t body_calls;
    uint32_t final_calls;
};

static ft_bool api_http_collect_test_chunk(const char *bytes, ft_size_t length,
    ft_bool is_final_chunk, void *context)
{
    auto &sink = *static_cast<api_http_chunk_test_sink *>(context);
    if (is_final_chunk)
    {
        ++sink.final_calls;
        return (length == 0);
    }
    ++sink.body_calls;
    return (sink.output.append(bytes, length) == FT_ERR_SUCCESS);
}

FT_TEST(test_api_http_stream_chunked_preserves_binary_payload_and_trailer_boundary)
{
    constexpr char FIRST_PART[] = "3\r\na\0";
    constexpr char SECOND_PART[] = "b\r\n2\r\ncd\r\n0\r\nName: value\r";
    constexpr char EXPECTED[] = "a\0bcd";
    api_http_chunk_test_sink sink{};
    api_streaming_handler handler;
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    handler.set_user_data(&sink);
    handler.set_body_callback(api_http_collect_test_chunk);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(FIRST_PART, sizeof(FIRST_PART) - 1U));
    int64_t remaining = -1;
    ft_bool trailers = FT_FALSE;
    ft_bool final = FT_FALSE;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_TRUE, api_http_stream_process_chunked_buffer(buffer,
        remaining, trailers, final, &handler, error));
    FT_ASSERT_EQ(3, remaining);
    FT_ASSERT_EQ(2U, buffer.size());
    FT_ASSERT_EQ(0U, sink.body_calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append(SECOND_PART, sizeof(SECOND_PART) - 1U));
    FT_ASSERT_EQ(FT_TRUE, api_http_stream_process_chunked_buffer(buffer,
        remaining, trailers, final, &handler, error));
    FT_ASSERT_EQ(FT_TRUE, trailers);
    FT_ASSERT_EQ(FT_FALSE, final);
    FT_ASSERT_EQ(FT_TRUE, buffer == "Name: value\r");
    FT_ASSERT_EQ(2U, sink.body_calls);
    FT_ASSERT_EQ(sizeof(EXPECTED) - 1U, sink.output.size());
    FT_ASSERT_EQ(0, ft_memcmp(EXPECTED, sink.output.c_str(), sink.output.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("\n\r\nNEXT", 7U));
    FT_ASSERT_EQ(FT_TRUE, api_http_stream_process_chunked_buffer(buffer,
        remaining, trailers, final, &handler, error));
    FT_ASSERT_EQ(FT_FALSE, trailers);
    FT_ASSERT_EQ(FT_TRUE, final);
    FT_ASSERT_EQ(FT_TRUE, buffer == "NEXT");
    FT_ASSERT_EQ(FT_TRUE, api_http_stream_process_chunked_buffer(buffer,
        remaining, trailers, final, &handler, error));
    FT_ASSERT_EQ(1U, sink.final_calls);
    FT_ASSERT_EQ(FT_TRUE, buffer == "NEXT");
    return (1);
}

FT_TEST(test_api_http_stream_chunked_validates_delimiter_before_callback)
{
    api_http_chunk_test_sink sink{};
    api_streaming_handler handler;
    ft_string buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, handler.initialize());
    handler.set_user_data(&sink);
    handler.set_body_callback(api_http_collect_test_chunk);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize("3\r\nabcX\n"));
    int64_t remaining = -1;
    ft_bool trailers = FT_FALSE;
    ft_bool final = FT_FALSE;
    int32_t error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_FALSE, api_http_stream_process_chunked_buffer(buffer,
        remaining, trailers, final, &handler, error));
    FT_ASSERT_EQ(FT_ERR_IO, error);
    FT_ASSERT_EQ(0U, sink.body_calls);
    FT_ASSERT_EQ(0U, sink.final_calls);
    return (1);
}

FT_TEST(test_api_streaming_handler_move_transfers_callback_and_mutex)
{
    api_http_chunk_test_sink sink{};
    api_streaming_handler source;
    api_streaming_handler target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sink.output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.enable_thread_safety());
    source.set_body_callback(api_http_collect_test_chunk);
    source.set_user_data(&sink);
    pt_recursive_mutex *source_mutex = source.get_mutex_for_validation();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
    FT_ASSERT_EQ(source_mutex, target.get_mutex_for_validation());
    ft_bool should_continue = FT_FALSE;
    FT_ASSERT_EQ(FT_TRUE, target.invoke_body_callback("abc", 3U, FT_FALSE, should_continue));
    FT_ASSERT_EQ(FT_TRUE, should_continue);
    FT_ASSERT_EQ(FT_TRUE, sink.output == "abc");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT(!target._headers_callback && !target._body_callback && !target._user_data);
    FT_ASSERT(!target._mutex);
    return (1);
}

FT_TEST(test_api_transport_hook_snapshot_survives_other_thread_replacement)
{
    uint32_t first_value = 0;
    uint32_t second_value = 0;
    api_transport_hooks first{};
    api_transport_hooks second{};
    first.user_data = &first_value;
    second.user_data = &second_value;
    api_clear_transport_hooks();
    api_set_transport_hooks(&first);
    const api_transport_hooks *original = api_get_transport_hooks();
    if (original == ft_nullptr)
    {
        api_clear_transport_hooks();
        return (0);
    }
    std::thread writer([&]() {
        api_set_transport_hooks(&second);
        return ;
    });
    writer.join();
    const ft_bool original_intact = original->user_data == &first_value;
    const api_transport_hooks *updated = api_get_transport_hooks();
    const ft_bool replacement_visible = updated != ft_nullptr
        && updated->user_data == &second_value;
    api_set_transport_hooks(ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, original_intact);
    FT_ASSERT_EQ(FT_TRUE, replacement_visible);
    FT_ASSERT(api_get_transport_hooks() == ft_nullptr);
    return (1);
}

#if NETWORKING_HAS_OPENSSL
FT_TEST(test_api_signing_hmac_streams_large_body_under_cma_limit)
{
    const std::string body(131072U, 'x');
    const api_hmac_signature_input input = {
        "POST", "/v1/resource", "content-type:application/json", "tag=tree&x=1", body.c_str()
    };
    const uint8_t key[] = {'s', 'e', 'c', 'r', 'e', 't'};
    ft_string signature;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, signature.initialize(
        "............................................"));
    cma_set_alloc_limit(1);
    const int32_t status = api_sign_request_hmac_sha256(input, key, sizeof(key), signature);
    cma_set_alloc_limit(0);
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(signature == "DxjfcgiDGIHD74DF45px6/rgKIhN/jk9X2J/fpsyqUY=");
    api_hmac_signature_input invalid = input;
    invalid.path = ft_nullptr;
    FT_ASSERT_EQ(-1, api_sign_request_hmac_sha256(invalid, key, sizeof(key), signature));
    FT_ASSERT(signature == "DxjfcgiDGIHD74DF45px6/rgKIhN/jk9X2J/fpsyqUY=");
    return (1);
}

FT_TEST(test_api_signing_hmac_header_appends_to_existing_output)
{
    const api_hmac_signature_input input = {
        "POST", "/v1/resource", "content-type:application/json", "", "{\"ok\":true}"
    };
    const uint8_t key[] = {'s', 'e', 'c', 'r', 'e', 't'};
    ft_string header;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, header.initialize("Existing: value\r\n"));
    FT_ASSERT_EQ(0, api_apply_hmac_signature_header(input, key, sizeof(key), "X-Signature", header));
    FT_ASSERT(header == "Existing: value\r\nX-Signature: jyahK7KdXeTAsWB9y99qdzuUS5V6UK8fdyx51G18uBY=");
    return (1);
}

FT_TEST(test_api_signing_oauth_retains_signature_and_validates_parameter_array)
{
    const api_oauth1_parameter extra = {"status", "active"};
    api_oauth1_parameters input = {
        "POST", "https://api.example.com/resource", "key123", "secret456",
        "token789", "tokensecret", "1700000000", "randomstring",
        "HMAC-SHA256", "1.0", &extra, 1U
    };
    ft_string header;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, header.initialize());
    FT_ASSERT_EQ(0, api_build_oauth1_authorization_header(input, header));
    const char *const expected =
        "Authorization: OAuth oauth_consumer_key=\"key123\", oauth_nonce=\"randomstring\", "
        "oauth_signature_method=\"HMAC-SHA256\", oauth_timestamp=\"1700000000\", "
        "oauth_token=\"token789\", oauth_version=\"1.0\", status=\"active\", "
        "oauth_signature=\"Lih20ttr%2Fmuyb8m5AqpjPKa%2FNzc%2BYT%2FRvRZKId3RS2o%3D\"";
    FT_ASSERT(header == expected);
    input.additional_parameters = ft_nullptr;
    FT_ASSERT_EQ(-1, api_build_oauth1_authorization_header(input, header));
    FT_ASSERT(header == expected);
    input.additional_parameters = &extra;
    input.signature_method = "HMAC-SHA1";
    FT_ASSERT_EQ(-1, api_build_oauth1_authorization_header(input, header));
    FT_ASSERT(header == expected);

    FT_ASSERT_EQ(FT_ERR_SUCCESS, header.assign("key123", 6U));
    input.signature_method = ft_nullptr;
    input.consumer_key = header.c_str();
    FT_ASSERT_EQ(0, api_build_oauth1_authorization_header(input, header));
    FT_ASSERT_EQ(0, ft_memcmp(header.c_str(), "key123", 6U));
    FT_ASSERT_EQ(0, ft_strcmp(header.c_str() + 6U, expected));
    return (1);
}
#endif
