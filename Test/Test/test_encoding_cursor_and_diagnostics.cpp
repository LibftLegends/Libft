#include "test_encoding_allocation_probe.hpp"
#include <thread>

// EN-M42a
FT_TEST(test_encoding_cursor_null_input)
{
    ft_size_t index = 1U;
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_utf8_next_codepoint(
        ft_nullptr, 2U, &index, &codepoint));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M42b
FT_TEST(test_encoding_cursor_null_index)
{
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_utf8_next_codepoint(
        "ab", 2U, ft_nullptr, &codepoint));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_get_error());
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M42c
FT_TEST(test_encoding_cursor_null_output)
{
    ft_size_t index = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_utf8_next_codepoint(
        "ab", 2U, &index, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    return (1);
}

// EN-M43
FT_TEST(test_encoding_cursor_at_end)
{
    ft_size_t index = 1U;
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_utf8_next_codepoint(
        "x", 1U, &index, &codepoint));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M44a
FT_TEST(test_encoding_cursor_bad_lead)
{
    ft_size_t index = 1U;
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_next_codepoint(
        "x\xff", 2U, &index, &codepoint));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M44b
FT_TEST(test_encoding_cursor_bad_continuation)
{
    ft_size_t index = 1U;
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_next_codepoint(
        "x\xc2!", 3U, &index, &codepoint));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M45
FT_TEST(test_encoding_cursor_truncated)
{
    ft_size_t index = 1U;
    uint32_t codepoint = 0x1234U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_utf8_next_codepoint(
        "x\xe2\x82", 3U, &index, &codepoint));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, encoding_get_error());
    FT_ASSERT_EQ(1U, index);
    FT_ASSERT_EQ(0x1234U, codepoint);
    return (1);
}

// EN-M46
FT_TEST(test_encoding_diagnostic_text_recovers)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, encoding_utf8_validate(ft_nullptr, 1U));
    FT_ASSERT_EQ(0, ft_strcmp(encoding_get_error_str(), ft_strerror(FT_ERR_INVALID_ARGUMENT)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_utf8_validate("a", 1U));
    FT_ASSERT_EQ(0, ft_strcmp(encoding_get_error_str(), ft_strerror(FT_ERR_SUCCESS)));
    return (1);
}

// ER-M21
FT_TEST(test_encoding_diagnostic_thread_isolation)
{
    int32_t worker_result = FT_ERR_SUCCESS;
    int32_t worker_error = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, encoding_utf8_validate("a", 1U));
    std::thread worker([&worker_result, &worker_error]()
    {
        worker_result = encoding_utf8_validate(ft_nullptr, 1U);
        worker_error = encoding_get_error();
        return ;
    });
    worker.join();
    const int32_t after = encoding_get_error();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, worker_result);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, worker_error);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, after);
    return (1);
}
