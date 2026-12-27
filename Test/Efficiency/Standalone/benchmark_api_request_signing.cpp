#include "../../../Modules/API/api_request_signing.hpp"
#include <chrono>
#include <cstdio>
#include <string>

int main()
{
#if NETWORKING_HAS_OPENSSL
    const std::string body(131072U, 'x');
    const uint8_t key[] = {'s', 'e', 'c', 'r', 'e', 't'};
    const api_hmac_signature_input input = {
        "POST", "/v1/resource", "content-type:application/json", "tag=tree&x=1", body.c_str()
    };
    constexpr uint32_t ITERATIONS = 2000U;
    ft_string signature;
    if (signature.initialize() != FT_ERR_SUCCESS)
        return (1);
    uint32_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        if (api_sign_request_hmac_sha256(input, key, sizeof(key), signature) != 0)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    if (!(signature == "DxjfcgiDGIHD74DF45px6/rgKIhN/jk9X2J/fpsyqUY="))
        return (1);
    std::printf("128 KiB request HMAC %.3f us/request\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
#else
    std::fprintf(stderr, "OpenSSL support is required.\n");
    return (1);
#endif
}
