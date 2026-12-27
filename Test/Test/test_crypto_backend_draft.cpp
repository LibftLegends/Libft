#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Crypto/crypto_primitives.hpp"
#include <cstring>
#include "../../Modules/Crypto/crypto_network_backend.hpp"
#include "../../Modules/Crypto/crypto_test_hooks.hpp"
#include "../../Modules/Crypto/crypto_session.hpp"
#include "../../Modules/Crypto/crypto_x25519.hpp"
#include "../../Modules/Crypto/crypto_random.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_parser_vector_probe.hpp"
namespace
{
    const uint8_t key[32] = {
        0x80U, 0x81U, 0x82U, 0x83U, 0x84U, 0x85U, 0x86U, 0x87U,
        0x88U, 0x89U, 0x8aU, 0x8bU, 0x8cU, 0x8dU, 0x8eU, 0x8fU,
        0x90U, 0x91U, 0x92U, 0x93U, 0x94U, 0x95U, 0x96U, 0x97U,
        0x98U, 0x99U, 0x9aU, 0x9bU, 0x9cU, 0x9dU, 0x9eU, 0x9fU
    };
    const uint8_t nonce[12] = {
        0x07U, 0x00U, 0x00U, 0x00U, 0x40U, 0x41U, 0x42U, 0x43U,
        0x44U, 0x45U, 0x46U, 0x47U
    };
    const uint8_t associated_data[12] = {
        0x50U, 0x51U, 0x52U, 0x53U, 0xc0U, 0xc1U, 0xc2U, 0xc3U,
        0xc4U, 0xc5U, 0xc6U, 0xc7U
    };
    const uint8_t plaintext[] =
        "Ladies and Gentlemen of the class of '99: If I could offer you only "
        "one tip for the future, sunscreen would be it.";
    const uint8_t expected_ciphertext[114] = {
        0xd3U, 0x1aU, 0x8dU, 0x34U, 0x64U, 0x8eU, 0x60U, 0xdbU,
        0x7bU, 0x86U, 0xafU, 0xbcU, 0x53U, 0xefU, 0x7eU, 0xc2U,
        0xa4U, 0xadU, 0xedU, 0x51U, 0x29U, 0x6eU, 0x08U, 0xfeU,
        0xa9U, 0xe2U, 0xb5U, 0xa7U, 0x36U, 0xeeU, 0x62U, 0xd6U,
        0x3dU, 0xbeU, 0xa4U, 0x5eU, 0x8cU, 0xa9U, 0x67U, 0x12U,
        0x82U, 0xfaU, 0xfbU, 0x69U, 0xdaU, 0x92U, 0x72U, 0x8bU,
        0x1aU, 0x71U, 0xdeU, 0x0aU, 0x9eU, 0x06U, 0x0bU, 0x29U,
        0x05U, 0xd6U, 0xa5U, 0xb6U, 0x7eU, 0xcdU, 0x3bU, 0x36U,
        0x92U, 0xddU, 0xbdU, 0x7fU, 0x2dU, 0x77U, 0x8bU, 0x8cU,
        0x98U, 0x03U, 0xaeU, 0xe3U, 0x28U, 0x09U, 0x1bU, 0x58U,
        0xfaU, 0xb3U, 0x24U, 0xe4U, 0xfaU, 0xd6U, 0x75U, 0x94U,
        0x55U, 0x85U, 0x80U, 0x8bU, 0x48U, 0x31U, 0xd7U, 0xbcU,
        0x3fU, 0xf4U, 0xdeU, 0xf0U, 0x8eU, 0x4bU, 0x7aU, 0x9dU,
        0xe5U, 0x76U, 0xd2U, 0x65U, 0x86U, 0xceU, 0xc6U, 0x4bU,
        0x61U, 0x16U
    };
    const uint8_t expected_tag[16] = {
        0x1aU, 0xe1U, 0x0bU, 0x59U, 0x4fU, 0x09U, 0xe2U, 0x6aU,
        0x7eU, 0x90U, 0x2eU, 0xcbU, 0xd0U, 0x60U, 0x06U, 0x91U
    };
const uint8_t other_key[32] = {23U};
const uint8_t zero[32]{};
thread_local ft_bool erased;
struct entropy_reset
{
    ~entropy_reset() { (void)crypto_test_random_clear(); }
};
}

// CRY-BL01
FT_TEST(test_crypto_cry_bl01)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ft_nullptr, 32U));
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BL02
FT_TEST(test_crypto_cry_bl02)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(key, 31U));
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BL03
FT_TEST(test_crypto_cry_bl03)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "crypto_network_backend::initialize",
        "crypto_network_backend::initialize", [&]() { (void)owner.initialize(other_key, 32U); },
        [&]() { return (!owner.test_is_wiped()); }));
    return (1);
}

// CRY-BL04-U
FT_TEST(test_crypto_cry_bl04_u)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BL04-D
FT_TEST(test_crypto_cry_bl04_d)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BL05
FT_TEST(test_crypto_cry_bl05)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BL06
FT_TEST(test_crypto_cry_bl06)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(other_key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    {
        ft_vector<uint8_t> out;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
        uint8_t tag[16];
        std::memset(tag, 0xa5, sizeof(tag));
        FT_ASSERT(owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
        FT_ASSERT_EQ(114U, out.size());
        FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
        FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, 16U));
    }
    {
        ft_vector<uint8_t> out;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
        FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
        FT_ASSERT_EQ(114U, out.size());
        FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    }
    return (1);
}

// CRY-BL07
FT_TEST(test_crypto_cry_bl07)
{
    crypto_network_backend owner;
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    {
        ft_vector<uint8_t> out;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
        uint8_t tag[16];
        std::memset(tag, 0xa5, sizeof(tag));
        FT_ASSERT(owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
        FT_ASSERT_EQ(114U, out.size());
        FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
        FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, 16U));
    }
    {
        ft_vector<uint8_t> out;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
        FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
        FT_ASSERT_EQ(114U, out.size());
        FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    return (1);
}

// CRY-BL09
FT_TEST(test_crypto_cry_bl09)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(other_key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT(source.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.swap(source));
    ft_vector<uint8_t> recovered;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, recovered.initialize());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT(owner.open(nonce, associated_data, 12U, &out[0], out.size(), tag, recovered));
    FT_ASSERT_EQ(114U, recovered.size());
    FT_ASSERT_EQ(0, std::memcmp(&recovered[0], plaintext, 114U));
    {
        ft_vector<uint8_t> second_output;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, second_output.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, second_output.push_back(81U));
        FT_ASSERT(source.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, second_output));
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, second_output.is_initialised());
        FT_ASSERT_EQ(114U, second_output.size());
        FT_ASSERT_EQ(0, std::memcmp(&second_output[0], plaintext, 114U));
    }
    return (1);
}

// CRY-BL10
FT_TEST(test_crypto_cry_bl10)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    uint8_t sentinel[16];
    std::memset(sentinel, 0xa5, sizeof(sentinel));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_network_backend::seal",
        "crypto_network_backend::seal", [&]() { (void)owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag); },
        [&]() { return (parser_vector_probe::count(out) == 1U && out[0] == 81U && std::memcmp(tag, sentinel, 16U) == 0); }));
    return (1);
}

// CRY-BL11
FT_TEST(test_crypto_cry_bl11)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_network_backend::open",
        "crypto_network_backend::open", [&]() { (void)owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out); },
        [&]() { return (parser_vector_probe::count(out) == 1U && out[0] == 81U); }));
    return (1);
}

// CRY-BO11
FT_TEST(test_crypto_cry_bo11)
{
    crypto_network_backend owner;
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    uint8_t sentinel[16];
    std::memset(sentinel, 0xa5, sizeof(sentinel));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::seal",
        "crypto_network_backend::seal", [&]() { (void)owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag); },
        [&]() { return (parser_vector_probe::count(out) == 1U && out[0] == 81U && std::memcmp(tag, sentinel, 16U) == 0); }));
    return (1);
}

// CRY-BO14
FT_TEST(test_crypto_cry_bo14)
{
    crypto_network_backend owner;
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::open",
        "crypto_network_backend::open", [&]() { (void)owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out); },
        [&]() { return (parser_vector_probe::count(out) == 1U && out[0] == 81U); }));
    return (1);
}

// CRY-BF-01
FT_TEST(test_crypto_cry_bf_01)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BF-02
FT_TEST(test_crypto_cry_bf_02)
{
    erased = FT_FALSE;
    crypto_network_backend::test_cleanup = [](const crypto_network_backend &ctx) {
        erased = ctx.test_is_wiped() && ctx.test_state() == FT_CLASS_STATE_DESTROYED;
    };
    {
        crypto_network_backend owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    }
    crypto_network_backend::test_cleanup = ft_nullptr;
    FT_ASSERT(erased);
    return (1);
}

// CRY-BF-03
FT_TEST(test_crypto_cry_bf_03)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t oversized[33]{};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(oversized, 33U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BF-04
FT_TEST(test_crypto_cry_bf_04)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(ft_nullptr, 32U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BF-05
FT_TEST(test_crypto_cry_bf_05)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(other_key, 32U));
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BF-06
FT_TEST(test_crypto_cry_bf_06)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BF-07
FT_TEST(test_crypto_cry_bf_07)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BL08
FT_TEST(test_crypto_cry_bl08)
{
    crypto_network_backend owner;
    crypto_network_backend source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::move",
        "crypto_network_backend::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.test_is_wiped()); }));
    return (1);
}

// CRY-BF-08
FT_TEST(test_crypto_cry_bf_08)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    crypto_network_backend source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::move",
        "crypto_network_backend::move", [&]() { (void)owner.move(source); },
        [&]() { return (!owner.test_is_wiped()); }));
    return (1);
}

// CRY-BF-09
FT_TEST(test_crypto_cry_bf_09)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_network_backend source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::move",
        "crypto_network_backend::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.test_is_wiped()); }));
    return (1);
}

// CRY-BF-10
FT_TEST(test_crypto_cry_bf_10)
{
    crypto_network_backend owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::move",
        "crypto_network_backend::move", [&]() { (void)owner.move(owner); },
        [&]() { return (owner.test_is_wiped()); }));
    return (1);
}

// CRY-BF-11
FT_TEST(test_crypto_cry_bf_11)
{
    crypto_network_backend owner;
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    return (1);
}

// CRY-BF-12
FT_TEST(test_crypto_cry_bf_12)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    return (1);
}

// CRY-BF-13
FT_TEST(test_crypto_cry_bf_13)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_is_wiped());
    return (1);
}

// CRY-BF-14
FT_TEST(test_crypto_cry_bf_14)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_is_wiped());
    return (1);
}

// CRY-BF-15
FT_TEST(test_crypto_cry_bf_15)
{
    crypto_network_backend owner;
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::swap",
        "crypto_network_backend::swap", [&]() { (void)owner.swap(source); },
        [&]() { return (owner.test_is_wiped() && !source.test_is_wiped()); }));
    return (1);
}

// CRY-BF-16
FT_TEST(test_crypto_cry_bf_16)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_network_backend::swap",
        "crypto_network_backend::swap", [&]() { (void)owner.swap(source); },
        [&]() { return (owner.test_is_wiped() && !source.test_is_wiped()); }));
    return (1);
}

// CRY-BF-17
FT_TEST(test_crypto_cry_bf_17)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    crypto_network_backend source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_network_backend::swap",
        "crypto_network_backend::swap", [&]() { (void)owner.swap(source); },
        [&]() { return (!owner.test_is_wiped() && source.test_is_wiped()); }));
    return (1);
}

// CRY-BF-18
FT_TEST(test_crypto_cry_bf_18)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    crypto_network_backend source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_network_backend::swap",
        "crypto_network_backend::swap", [&]() { (void)owner.swap(source); },
        [&]() { return (!owner.test_is_wiped() && source.test_is_wiped()); }));
    return (1);
}

// CRY-BF-19
FT_TEST(test_crypto_cry_bf_19)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.swap(owner));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BF-21
FT_TEST(test_crypto_cry_bf_21)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT(owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, 16U));
    return (1);
}

// CRY-BF-22
FT_TEST(test_crypto_cry_bf_22)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT(owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, 16U));
    return (1);
}

// CRY-BF-23
FT_TEST(test_crypto_cry_bf_23)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BF-24
FT_TEST(test_crypto_cry_bf_24)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BF-25
FT_TEST(test_crypto_cry_bf_25)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT(!owner.seal(ft_nullptr, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, out.is_initialised());
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, 16U));
    return (1);
}

// CRY-BF-26
FT_TEST(test_crypto_cry_bf_26)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.destroy());
    FT_ASSERT(!owner.open(ft_nullptr, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, out.is_initialised());
    return (1);
}

// CRY-BF-27
FT_TEST(test_crypto_cry_bf_27)
{
    crypto_network_backend owner;
    entropy_reset reset;
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_seed(17U));
    uint8_t expected[32];
    std::memset(expected, 0xa5, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_random_bytes(expected + 1U, 30U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_seed(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.random_bytes(output + 1U, 30U));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 32U));
    return (1);
}

// CRY-BF-28
FT_TEST(test_crypto_cry_bf_28)
{
    crypto_network_backend owner;
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    uint8_t expected[32];
    std::memset(expected, 0xa5, sizeof(expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.wipe(output, 0U));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 32U));
    return (1);
}

// CRY-BO01
FT_TEST(test_crypto_cry_bo01)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t peer[32];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.public_key(other_key, peer));
    uint8_t client[88];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_session_keys(key, peer, plaintext, 114U, crypto_network_role::CLIENT,
        client, client + 32U, client + 64U, client + 76U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.public_key(key, peer));
    uint8_t server[88];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_session_keys(other_key, peer, plaintext, 114U, crypto_network_role::SERVER,
        server, server + 32U, server + 64U, server + 76U));
    FT_ASSERT_EQ(0, std::memcmp(client, server + 32U, 32U));
    FT_ASSERT_EQ(0, std::memcmp(client + 32U, server, 32U));
    FT_ASSERT_EQ(0, std::memcmp(client + 64U, server + 76U, 12U));
    FT_ASSERT_EQ(0, std::memcmp(client + 76U, server + 64U, 12U));
    return (1);
}

// CRY-BO02
FT_TEST(test_crypto_cry_bo02)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t peer[32];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.public_key(other_key, peer));
    uint8_t client[88];
    uint8_t expected[88];
    std::memset(expected, 0xa5, sizeof(expected));
    std::memset(client, 0xa5, sizeof(client));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.derive_session_keys(key, peer, plaintext, 114U, static_cast<crypto_network_role>(2U),
        client, client + 32U, client + 64U, client + 76U));
    FT_ASSERT_EQ(0, std::memcmp(client, expected, 88U));
    return (1);
}

// CRY-BO03
FT_TEST(test_crypto_cry_bo03)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t out[44];
    uint8_t expected[44];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_derive_key_update(key, 5U, expected, expected + 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.derive_key_update(key, 5U, out, out + 32U));
    FT_ASSERT_EQ(0, std::memcmp(out, expected, 44U));
    return (1);
}

// CRY-BO04
FT_TEST(test_crypto_cry_bo04)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    uint8_t expected[32];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_x25519_public_key(key, expected));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.public_key(key, output));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 32U));
    return (1);
}

// CRY-BO05
FT_TEST(test_crypto_cry_bo05)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    const uint8_t expected[32] = {
        0xbaU, 0x78U, 0x16U, 0xbfU, 0x8fU, 0x01U, 0xcfU, 0xeaU,
        0x41U, 0x41U, 0x40U, 0xdeU, 0x5dU, 0xaeU, 0x22U, 0x23U,
        0xb0U, 0x03U, 0x61U, 0xa3U, 0x96U, 0x17U, 0x7aU, 0x9cU,
        0xb4U, 0x10U, 0xffU, 0x61U, 0xf2U, 0x00U, 0x15U, 0xadU
    };
    const uint8_t msg[] = {97U, 98U, 99U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.sha256(msg, 3U, output));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 32U));
    return (1);
}

// CRY-BO06
FT_TEST(test_crypto_cry_bo06)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    const uint8_t expected[32] = {
        0xbdU, 0xd7U, 0xc1U, 0x55U, 0xb3U, 0x72U, 0x2fU, 0xddU,
        0xb8U, 0x16U, 0xb7U, 0xfdU, 0xedU, 0x29U, 0x97U, 0x06U,
        0xedU, 0x08U, 0xb2U, 0xe5U, 0xd0U, 0xffU, 0x0aU, 0xe5U,
        0xe6U, 0x95U, 0xfcU, 0x80U, 0x86U, 0xb2U, 0x23U, 0xdcU
    };
    const uint8_t msg[] = {97U, 98U, 99U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.hmac_sha256(key, 32U, msg, 3U, output));
    FT_ASSERT_EQ(0, std::memcmp(output, expected, 32U));
    return (1);
}

// CRY-BO07
FT_TEST(test_crypto_cry_bo07)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    uint8_t output[32];
    std::memset(output, 0xa5, sizeof(output));
    entropy_reset reset;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_seed(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, crypto_test_random_fail_next());
    FT_ASSERT_EQ(FT_ERR_IO, owner.random_bytes(output, 32U));
    FT_ASSERT_EQ(0, std::memcmp(output, zero, 32U));
    return (1);
}

// CRY-BO10
FT_TEST(test_crypto_cry_bo10)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    FT_ASSERT(owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], expected_ciphertext, 114U));
    FT_ASSERT_EQ(0, std::memcmp(tag, expected_tag, 16U));
    return (1);
}

// CRY-BO15
FT_TEST(test_crypto_cry_bo15)
{
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    FT_ASSERT(owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, out.is_initialised());
    FT_ASSERT_EQ(114U, out.size());
    FT_ASSERT_EQ(0, std::memcmp(&out[0], plaintext, 114U));
    return (1);
}

// CRY-BO12
FT_TEST(test_crypto_cry_bo12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    uint8_t tag[16];
    std::memset(tag, 0xa5, sizeof(tag));
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(!owner.seal(nonce, associated_data, 12U, plaintext, 114U, out, tag));
    FT_ASSERT(out.empty());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(0, std::memcmp(tag, zero, 16U));
    return (1);
}

// CRY-BO13
FT_TEST(test_crypto_cry_bo13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    crypto_network_backend owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(key, 32U));
    ft_vector<uint8_t> out;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, out.push_back(81U));
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT(!owner.open(nonce, associated_data, 12U, expected_ciphertext, 114U, expected_tag, out));
    FT_ASSERT(out.empty());
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    return (1);
}
