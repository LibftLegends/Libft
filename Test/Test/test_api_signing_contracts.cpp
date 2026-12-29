#include "test_parser_argument_fixture.hpp"
#include "../../Modules/API/api_request_signing.hpp"
#include "../../Modules/API/api_signing_test_probe.hpp"

#if NETWORKING_HAS_OPENSSL
namespace
{
using signing_step = api_signing_test::step;

struct signing_probe
{
    static inline thread_local signing_probe *active{};
    signing_probe *prior = active;
    decltype(api_signing_test::observe) previous = api_signing_test::observe;
    test_cma_failure_controller *heap{};
    signing_step target{};
    signing_step last{};
    ft_size_t count = 0;
    ft_size_t entries = 0;
    ft_bool armed = FT_FALSE;
    ft_bool started_mac = FT_FALSE;

    signing_probe()
    {
        active = this;
        api_signing_test::observe = [](signing_step stage, ft_size_t entry_count)
        {
            auto &probe = *active;
            ++probe.count;
            probe.last = stage;
            if (stage == signing_step::oauth_mac || stage == signing_step::mac)
                probe.started_mac = FT_TRUE;
            if (!probe.heap || probe.target != stage || probe.armed)
                return ;
            if ((stage == signing_step::entry || stage == signing_step::key
                || stage == signing_step::value) && entry_count != 6)
                return ;
            probe.entries = entry_count;
            auto operation = TEST_CMA_FAILURE_ALLOCATE;
            if (stage == signing_step::signature || stage == signing_step::commit
                || stage == signing_step::base || stage == signing_step::encoded
                || stage == signing_step::output)
                operation = TEST_CMA_FAILURE_REALLOCATE;
            probe.armed = test_cma_failure_controller_fail_next(*probe.heap, operation) == FT_ERR_SUCCESS;
        };
    }

    ~signing_probe()
    {
        api_signing_test::observe = previous;
        active = prior;
    }
};

constexpr uint8_t sample_key[] = {'s', 'e', 'c', 'r', 'e', 't'};
constexpr char expected_signature[] = "jyahK7KdXeTAsWB9y99qdzuUS5V6UK8fdyx51G18uBY=";
struct signing_input
{
    api_hmac_signature_input request{"POST", "/v1/resource", "content-type:application/json",
        ft_nullptr, "{\"ok\":true}"};
    api_oauth1_parameter extra{"status", "active"};
    api_oauth1_parameters oauth{"POST", "https://api.example.com/resource", "key123", "secret456",
        "token789", "tokensecret", "1700000000", "randomstring", "HMAC-SHA256", "1.0", &extra, 1};
};
}

// API-SIGN-01U
FT_TEST(test_api_signature_guard_uninitialised)
{
    signing_input input;
    ft_string output;
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_sign_request_hmac_sha256", "ft_string::",
        [&]() { (void)api_sign_request_hmac_sha256(input.request, sample_key, sizeof(sample_key), output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::signature); }));
    return (1);
}

// API-SIGN-01D
FT_TEST(test_api_signature_guard_destroyed)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_sign_request_hmac_sha256", "ft_string::",
        [&]() { (void)api_sign_request_hmac_sha256(input.request, sample_key, sizeof(sample_key), output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::signature); }));
    return (1);
}

// API-SIGN-02U
FT_TEST(test_api_hmac_header_guard_uninitialised)
{
    signing_input input;
    ft_string output;
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_apply_hmac_signature_header", "ft_string::",
        [&]() { (void)api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), "X-Test", output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::commit); }));
    return (1);
}

// API-SIGN-02D
FT_TEST(test_api_hmac_header_guard_destroyed)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_apply_hmac_signature_header", "ft_string::",
        [&]() { (void)api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), "X-Test", output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::commit); }));
    return (1);
}

// API-SIGN-03U
FT_TEST(test_api_oauth_header_guard_uninitialised)
{
    signing_input input;
    ft_string output;
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_UNINITIALISED,
        "api_build_oauth1_authorization_header", "ft_string::",
        [&]() { (void)api_build_oauth1_authorization_header(input.oauth, output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::output); }));
    return (1);
}

// API-SIGN-03D
FT_TEST(test_api_oauth_header_guard_destroyed)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    signing_probe watch;
    FT_ASSERT_EQ(1, argument_guard(FT_CLASS_STATE_DESTROYED,
        "api_build_oauth1_authorization_header", "ft_string::",
        [&]() { (void)api_build_oauth1_authorization_header(input.oauth, output); },
        [&]() { return (watch.count > 0 && watch.last == signing_step::output); }));
    return (1);
}

// API-SIGN-04
FT_TEST(test_api_signing_null_key)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    FT_ASSERT_EQ(-1, api_sign_request_hmac_sha256(input.request, ft_nullptr, sizeof(sample_key), output));
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-05
FT_TEST(test_api_signing_empty_key)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    FT_ASSERT_EQ(-1, api_sign_request_hmac_sha256(input.request, sample_key, 0, output));
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-06
FT_TEST(test_api_signing_null_method)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    input.request.method = ft_nullptr;
    FT_ASSERT_EQ(-1, api_sign_request_hmac_sha256(input.request, sample_key, sizeof(sample_key), output));
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-07
FT_TEST(test_api_signing_null_header_name)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    FT_ASSERT_EQ(-1, api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), ft_nullptr, output));
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-08
FT_TEST(test_api_signing_denied_signature)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::signature;
        watch.heap = &heap.control;
        const int32_t result = api_sign_request_hmac_sha256(input.request, sample_key, sizeof(sample_key), output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    FT_ASSERT_EQ(0, api_sign_request_hmac_sha256(input.request, sample_key, sizeof(sample_key), output));
    FT_ASSERT(output == expected_signature);
    return (1);
}

// API-SIGN-09
FT_TEST(test_api_signing_denied_scratch)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::scratch;
        watch.heap = &heap.control;
        const int32_t result = api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx", output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-10
FT_TEST(test_api_signing_denied_commit)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::commit;
        watch.heap = &heap.control;
        const int32_t result = api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), "X-Test", output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    FT_ASSERT_EQ(0, api_apply_hmac_signature_header(input.request, sample_key, sizeof(sample_key), "X-Test", output));
    FT_ASSERT(output == "prefixX-Test: jyahK7KdXeTAsWB9y99qdzuUS5V6UK8fdyx51G18uBY=");
    return (1);
}

// API-SIGN-11
FT_TEST(test_api_signing_denied_reserve)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::reserve;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(1U, watch.count);
        FT_ASSERT_EQ(7U * sizeof(void *), heap.control.denied_size);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-12
FT_TEST(test_api_signing_denied_entry)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::entry;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(6U, watch.entries);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-13
FT_TEST(test_api_signing_denied_key)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    input.extra.key = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::key;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(6U, watch.entries);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-14
FT_TEST(test_api_signing_denied_value)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    input.extra.value = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::value;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(6U, watch.entries);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-15
FT_TEST(test_api_signing_denied_normalize)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::normalize;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT_EQ(7U, watch.entries);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-16
FT_TEST(test_api_signing_denied_base)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::base;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-17
FT_TEST(test_api_signing_denied_secret)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    input.oauth.consumer_secret = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    input.oauth.token_secret = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::secret;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(!watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-18
FT_TEST(test_api_signing_denied_encoded)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::encoded;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    return (1);
}

// API-SIGN-19
FT_TEST(test_api_signing_denied_output)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("prefix"));
    const ft_size_t before = heap.control.allocation_slots;
    {
        signing_probe watch;
        watch.target = signing_step::output;
        watch.heap = &heap.control;
        const int32_t result = api_build_oauth1_authorization_header(input.oauth, output);
        FT_ASSERT_EQ(-1, result);
        FT_ASSERT(watch.armed && watch.last == watch.target);
        FT_ASSERT(heap.control.denied_size > 0);
        FT_ASSERT(watch.started_mac);
    }
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT(output == "prefix");
    FT_ASSERT_EQ(0, api_build_oauth1_authorization_header(input.oauth, output));
    FT_ASSERT(output == "prefixAuthorization: OAuth oauth_consumer_key=\"key123\", oauth_nonce=\"randomstring\", oauth_signature_method=\"HMAC-SHA256\", oauth_timestamp=\"1700000000\", oauth_token=\"token789\", oauth_version=\"1.0\", status=\"active\", oauth_signature=\"Lih20ttr%2Fmuyb8m5AqpjPKa%2FNzc%2BYT%2FRvRZKId3RS2o%3D\"");
    return (1);
}

// API-SIGN-20
FT_TEST(test_api_signing_no_token)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    input.oauth.token = ft_nullptr;
    input.oauth.token_secret = ft_nullptr;
    FT_ASSERT_EQ(0, api_build_oauth1_authorization_header(input.oauth, output));
    FT_ASSERT(output == "Authorization: OAuth oauth_consumer_key=\"key123\", oauth_nonce=\"randomstring\", oauth_signature_method=\"HMAC-SHA256\", oauth_timestamp=\"1700000000\", oauth_version=\"1.0\", status=\"active\", oauth_signature=\"RfPw%2Fjx3%2F%2FRbSEdHQyrwHsALiiwdgwa%2Bp1JjuKUoQV0%3D\"");
    return (1);
}

// API-SIGN-21
FT_TEST(test_api_signing_default_version)
{
    signing_input input;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    input.oauth.version = ft_nullptr;
    FT_ASSERT_EQ(0, api_build_oauth1_authorization_header(input.oauth, output));
    FT_ASSERT(output == "Authorization: OAuth oauth_consumer_key=\"key123\", oauth_nonce=\"randomstring\", oauth_signature_method=\"HMAC-SHA256\", oauth_timestamp=\"1700000000\", oauth_token=\"token789\", oauth_version=\"1.0\", status=\"active\", oauth_signature=\"Lih20ttr%2Fmuyb8m5AqpjPKa%2FNzc%2BYT%2FRvRZKId3RS2o%3D\"");
    return (1);
}
#endif
