#include "../test_internal.hpp"
#include "../../Modules/Compression/compression.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <memory>

#include "../../Modules/Compression/compression_base64_internal.hpp"

using compression_bytes = std::unique_ptr<uint8_t, decltype(&cma_free)>;

// CBB-M01
FT_TEST(test_compression_base64_one_byte)
{
    const uint8_t input[] = "f";
    std::size_t size = 27U;
    compression_bytes result(ft_base64_encode(input, 1U, &size), cma_free);
    FT_ASSERT(result.get() != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(result.get(), "Zg==", size));
    FT_ASSERT_EQ(0, result.get()[size]);
    return (1);
}

// CBB-M02
FT_TEST(test_compression_base64_full_group)
{
    const uint8_t input[] = "foo";
    std::size_t size = 27U;
    compression_bytes result(ft_base64_encode(input, 3U, &size), cma_free);
    FT_ASSERT(result.get() != ft_nullptr);
    FT_ASSERT_EQ(4U, size);
    FT_ASSERT_EQ(0, std::memcmp(result.get(), "Zm9v", size));
    FT_ASSERT_EQ(0, result.get()[size]);
    return (1);
}

// CBB-M03
FT_TEST(test_compression_base64_unpadded_pair)
{
    const uint8_t input[] = "Zm8";
    std::size_t size = 27U;
    compression_bytes result(ft_base64_decode(input, 3U, &size), cma_free);
    FT_ASSERT(result.get() != ft_nullptr);
    FT_ASSERT_EQ(2U, size);
    FT_ASSERT_EQ(0, std::memcmp(result.get(), "fo", size));
    return (1);
}

// CBB-M04
FT_TEST(test_compression_base64_whitespace)
{
    const uint8_t input[] = " \r\n\t\f\v";
    std::size_t size = 27U;
    compression_bytes result(ft_base64_decode(input, 6U, &size), cma_free);
    FT_ASSERT(result.get() != ft_nullptr);
    FT_ASSERT_EQ(0U, size);
    FT_ASSERT_EQ(0, result.get()[size]);
    return (1);
}

// CBB-M05
FT_TEST(test_compression_base64_caller_exact)
{
    const uint8_t input[] = "foo";
    char text[] = "XXXXXG";
    FT_ASSERT_EQ(FT_TRUE, compression_base64_encode_into(input, 3U, text, 5U));
    FT_ASSERT_EQ(0, std::memcmp(text, "Zm9v\0G", 6U));
    return (1);
}

// CBB-M06
FT_TEST(test_compression_base64_caller_missing_terminator)
{
    const uint8_t input[] = "foo";
    char text[] = "XXXXG";
    FT_ASSERT_EQ(FT_FALSE, compression_base64_encode_into(input, 3U, text, 4U));
    FT_ASSERT_EQ(0, std::memcmp(text, "XXXXG", 5U));
    return (1);
}

// CBB-M07
FT_TEST(test_compression_base64_caller_null_source)
{
    char text[] = "XXXXXG";
    FT_ASSERT_EQ(FT_FALSE, compression_base64_encode_into(ft_nullptr, 3U, text, 5U));
    FT_ASSERT_EQ(0, std::memcmp(text, "XXXXXG", 6U));
    return (1);
}

// CBB-M08
FT_TEST(test_compression_base64_caller_null_output)
{
    const uint8_t input[] = "foo";
    FT_ASSERT_EQ(FT_FALSE, compression_base64_encode_into(input, 3U, ft_nullptr, 5U));
    return (1);
}

// CBB-M09
FT_TEST(test_compression_base64_caller_empty)
{
    const uint8_t input[] = "foo";
    char text[] = "XG";
    FT_ASSERT_EQ(FT_TRUE, compression_base64_encode_into(input, 0U, text, 1U));
    FT_ASSERT_EQ(0, std::memcmp(text, "\0G", 2U));
    return (1);
}
