#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Encoding/encoding.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CMA/cma_internal.hpp"

FT_TEST(test_encoding_utf8_euf_m01_validate)
{
    const char input[] = "\xC2\x41";

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_validate(input, sizeof(input) - 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m02_validate)
{
    const char input[] = "\xED\xA0\x80";

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_validate(input, sizeof(input) - 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m03_validate)
{
    const char input[] = "\xF4\x90\x80\x80";

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_validate(input, sizeof(input) - 1));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m04_next_codepoint)
{
    const char input[] = "\xC0\x80";
    ft_size_t index = 0;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(0xFFFFU, code_point);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m05_next_codepoint)
{
    const char input[] = "\xED\xA0\x80";
    ft_size_t index = 0;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(0xFFFFU, code_point);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m06_next_codepoint)
{
    const char input[] = "\xF4\x90\x80\x80";
    ft_size_t index = 0;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(0U, index);
    FT_ASSERT_EQ(0xFFFFU, code_point);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m07_next_codepoint)
{
    const char input[] = "\xE2\x82\xAC";
    ft_size_t index = 0;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_validate(ft_nullptr, 1));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(3U, index);
    FT_ASSERT_EQ(0x20ACU, code_point);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m08_next_codepoint)
{
    const char input[] = "\xF0\x9F\x99\x82";
    ft_size_t index = 0;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(4U, index);
    FT_ASSERT_EQ(0x1F642U, code_point);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    return (1);
}

FT_TEST(test_encoding_utf8_euf_m09_next_codepoint)
{
    const char input[] = "\x61\x00\x62";
    ft_size_t index = 1;
    uint32_t code_point = 0xFFFFU;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_utf8_next_codepoint(input, sizeof(input) - 1,
        &index, &code_point));
    FT_ASSERT_EQ(2U, index);
    FT_ASSERT_EQ(0U, code_point);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_get_error());
    return (1);
}
