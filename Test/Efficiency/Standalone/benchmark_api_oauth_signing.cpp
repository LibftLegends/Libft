#include "../../../Modules/API/api_request_signing.hpp"
#include <chrono>
#include <cstdio>
#include <string>

int main()
{
#if NETWORKING_HAS_OPENSSL
    constexpr uint32_t REPEATS = 128U;
    constexpr uint32_t ITERATIONS = 1000U;
    std::string value;
    uint32_t index = 0;
    while (index < REPEATS)
    {
        value += "Az /~\xc3\xa9+";
        ++index;
    }
    const api_oauth1_parameter extra = {"status", value.c_str()};
    const api_oauth1_parameters input = {
        "post", "https://api.example.com/resource", "key123", "secret456",
        "token789", "tokensecret", "1700000000", "randomstring",
        "HMAC-SHA256", "1.0", &extra, 1U
    };
    ft_string header;
    if (header.initialize() != FT_ERR_SUCCESS)
        return (1);
    index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (header.clear() != FT_ERR_SUCCESS
            || api_build_oauth1_authorization_header(input, header) != 0)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (header.find("status=\"Az%20%2F~%C3%A9%2B") == ft_string::npos
        || header.find("oauth_signature=\"qXFYY2zg01c9VbRxFALwDiPhKqyDKPjfxFX9ThpZghg%3D\"")
            == ft_string::npos)
        return (1);
    std::printf("OAuth header %.3f us/request\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
#else
    std::fprintf(stderr, "OpenSSL support is required.\n");
    return (1);
#endif
}
