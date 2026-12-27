#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Crypto/crypto_primitives.hpp"
#include <cstring>

namespace
{
thread_local ft_bool clean_exit;
constexpr uint8_t abc[32] = {
    0xbaU, 0x78U, 0x16U, 0xbfU, 0x8fU, 0x01U, 0xcfU, 0xeaU,
    0x41U, 0x41U, 0x40U, 0xdeU, 0x5dU, 0xaeU, 0x22U, 0x23U,
    0xb0U, 0x03U, 0x61U, 0xa3U, 0x96U, 0x17U, 0x7aU, 0x9cU,
    0xb4U, 0x10U, 0xffU, 0x61U, 0xf2U, 0x00U, 0x15U, 0xadU
};
}

// CRY-L05
FT_TEST(test_crypto_cry_l05)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-L06
FT_TEST(test_crypto_cry_l06)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("abc", 3U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-L07
FT_TEST(test_crypto_cry_l07)
{
    crypto_sha256 owner;
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    return (1);
}

// CRY-L01
FT_TEST(test_crypto_cry_l01)
{
    crypto_sha256 owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::update",
        "crypto_sha256::update", [&]() { (void)owner.update("x", 1U); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-L11
FT_TEST(test_crypto_cry_l11)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_sha256::update",
        "crypto_sha256::update", [&]() { (void)owner.update("x", 1U); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-SH-03
FT_TEST(test_crypto_cry_sh_03)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_sha256::update",
        "crypto_sha256::update", [&]() { (void)owner.update("x", 1U); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-L09
FT_TEST(test_crypto_cry_l09)
{
    crypto_sha256 owner;
    uint8_t digest[32]{};
    uint8_t expected[32];
    std::memset(expected, 0x5a, sizeof(expected));
    std::memcpy(digest, expected, sizeof(expected));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::final",
        "crypto_sha256::final", [&]() { (void)owner.final(digest); },
        [&]() { return (std::memcmp(digest, expected, sizeof(expected)) == 0); }));
    return (1);
}

// CRY-L10
FT_TEST(test_crypto_cry_l10)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    uint8_t expected[32];
    std::memset(expected, 0x5a, sizeof(expected));
    std::memcpy(digest, expected, sizeof(expected));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_sha256::final",
        "crypto_sha256::final", [&]() { (void)owner.final(digest); },
        [&]() { return (std::memcmp(digest, expected, sizeof(expected)) == 0); }));
    return (1);
}

// CRY-SH-02
FT_TEST(test_crypto_cry_sh_02)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint8_t digest[32]{};
    uint8_t expected[32];
    std::memset(expected, 0x5a, sizeof(expected));
    std::memcpy(digest, expected, sizeof(expected));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "crypto_sha256::final",
        "crypto_sha256::final", [&]() { (void)owner.final(digest); },
        [&]() { return (std::memcmp(digest, expected, sizeof(expected)) == 0); }));
    return (1);
}

// CRY-SH-01
FT_TEST(test_crypto_cry_sh_01)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "crypto_sha256::initialize",
        "crypto_sha256::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner.test_has_prefix()); }));
    return (1);
}

// CRY-SH-04
FT_TEST(test_crypto_cry_sh_04)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-05
FT_TEST(test_crypto_cry_sh_05)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-06
FT_TEST(test_crypto_cry_sh_06)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-07
FT_TEST(test_crypto_cry_sh_07)
{
    clean_exit = FT_FALSE;
    crypto_sha256::test_on_destroy = [](const crypto_sha256 &context) {
        clean_exit = context.test_state() == FT_CLASS_STATE_DESTROYED && context.test_state_is_wiped();
    };
    {
        crypto_sha256 owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    }
    crypto_sha256::test_on_destroy = ft_nullptr;
    FT_ASSERT(clean_exit);
    return (1);
}

// CRY-SH-08
FT_TEST(test_crypto_cry_sh_08)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    {
        uint8_t digest[32]{};
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("abc", 3U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-09
FT_TEST(test_crypto_cry_sh_09)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("x", 1U));
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-10
FT_TEST(test_crypto_cry_sh_10)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-11
FT_TEST(test_crypto_cry_sh_11)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-L08
FT_TEST(test_crypto_cry_l08)
{
    crypto_sha256 owner;
    crypto_sha256 source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::move",
        "crypto_sha256::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-SH-12
FT_TEST(test_crypto_cry_sh_12)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    crypto_sha256 source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::move",
        "crypto_sha256::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.test_has_prefix()); }));
    return (1);
}

// CRY-SH-13
FT_TEST(test_crypto_cry_sh_13)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_sha256 source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::move",
        "crypto_sha256::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-SH-14
FT_TEST(test_crypto_cry_sh_14)
{
    crypto_sha256 owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "crypto_sha256::move",
        "crypto_sha256::move", [&]() { (void)owner.move(owner); },
        [&]() { return (owner.test_state_is_wiped()); }));
    return (1);
}

// CRY-SH-15
FT_TEST(test_crypto_cry_sh_15)
{
    crypto_sha256 owner;
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    return (1);
}

// CRY-SH-16
FT_TEST(test_crypto_cry_sh_16)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    return (1);
}

// CRY-SH-17
FT_TEST(test_crypto_cry_sh_17)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    crypto_sha256 source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source.test_state());
    FT_ASSERT(source.test_state_is_wiped());
    return (1);
}

// CRY-SH-18
FT_TEST(test_crypto_cry_sh_18)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-19
FT_TEST(test_crypto_cry_sh_19)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.final(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-20
FT_TEST(test_crypto_cry_sh_20)
{
    crypto_sha256 owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("a", 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.update(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.update("bc", 2U));
    uint8_t digest[32]{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.final(digest));
    FT_ASSERT_EQ(0, std::memcmp(abc, digest, sizeof(abc)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.test_state());
    FT_ASSERT(owner.test_state_is_wiped());
    return (1);
}

// CRY-SH-21
FT_TEST(test_crypto_cry_sh_21)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, crypto_sha256_hash("abc", 3U, ft_nullptr));
    return (1);
}
