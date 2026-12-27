#include "test_printf_stream_probe.hpp"

static int32_t format_variadic(char *buffer, ft_size_t size, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    const int32_t result = pf_vsnprintf(buffer, size, format, args);
    va_end(args);
    return (result);
}

// PRT-B01
FT_TEST(test_printf_one_byte_buffer)
{
    char text[] = {'X', 'G'};
    FT_ASSERT_EQ(3, pf_snprintf(text, 1U, "%s", "abc"));
    FT_ASSERT_EQ('\0', text[0]);
    FT_ASSERT_EQ('G', text[1]);
    return (1);
}

// PRT-B02
FT_TEST(test_printf_variadic_one_byte_buffer)
{
    char text[] = {'X', 'G'};
    FT_ASSERT_EQ(3, format_variadic(text, 1U, "%s", "abc"));
    FT_ASSERT_EQ('\0', text[0]);
    FT_ASSERT_EQ('G', text[1]);
    return (1);
}

// PRT-O11
FT_TEST(test_printf_variadic_null_destination)
{
    FT_ASSERT_EQ(-1, format_variadic(ft_nullptr, 3U, "%s", "abc"));
    return (1);
}

// PFH-01
FT_TEST(test_printf_tell_one_byte)
{
    stream_probe probe;
    pf_set_ftell_function(stream_probe::tell);
    char text[] = {'X', 'G'};
    FT_ASSERT_EQ(3, format_variadic(text, 1U, "%s", "abc"));
    FT_ASSERT_EQ('\0', text[0]);
    FT_ASSERT_EQ('G', text[1]);
    FT_ASSERT_EQ(1U, probe.tells);
    return (1);
}

// PFH-02
FT_TEST(test_printf_tell_length_only)
{
    stream_probe probe;
    pf_set_ftell_function(stream_probe::tell);
    FT_ASSERT_EQ(3, format_variadic(ft_nullptr, 0U, "%s", "abc"));
    FT_ASSERT_EQ(1U, probe.tells);
    return (1);
}

// PFH-03
FT_TEST(test_printf_tell_embedded_zero)
{
    stream_probe probe;
    pf_set_ftell_function(stream_probe::tell);
    char text[] = "XXXXG";
    FT_ASSERT_EQ(3, format_variadic(text, 4U, "a%cb", 0));
    FT_ASSERT_EQ(0, std::memcmp(text, "a\0b\0G", 5U));
    FT_ASSERT_EQ(1U, probe.tells);
    return (1);
}

// PFH-04
FT_TEST(test_printf_reject_second_flush)
{
    stream_probe probe;
    probe.reject_flush = 2U;
    pf_set_fflush_function(stream_probe::flush);
    pf_set_ftell_function(stream_probe::tell);
    char text[] = "XXXXG";
    FT_ASSERT_EQ(-1, format_variadic(text, 4U, "%s", "abc"));
    FT_ASSERT_EQ('\0', text[0]);
    FT_ASSERT_EQ('G', text[4]);
    FT_ASSERT_EQ(2U, probe.flushes);
    FT_ASSERT_EQ(0U, probe.tells);
    return (1);
}

// PFH-05
FT_TEST(test_printf_null_flush)
{
    stream_probe probe;
    pf_set_fflush_function(stream_probe::flush);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, pf_flush_stream(ft_nullptr));
    FT_ASSERT_EQ(0U, probe.flushes);
    return (1);
}

// PFH-06
FT_TEST(test_printf_restore_flush)
{
    stream_probe probe;
    FT_ASSERT(probe.file != ft_nullptr);
    probe.reject_flush = 1U;
    pf_set_fflush_function(stream_probe::flush);
    pf_set_fflush_function(ft_nullptr);
    FT_ASSERT_EQ(3, ft_fprintf(probe.file, "%s", "abc"));
    FT_ASSERT_EQ(0U, probe.flushes);
    FT_ASSERT(probe.contains("abc"));
    return (1);
}

// PFH-07
FT_TEST(test_printf_restore_tell)
{
    stream_probe probe;
    pf_set_tmpfile_function(stream_probe::open);
    pf_set_ftell_function(stream_probe::reject_tell);
    pf_set_ftell_function(ft_nullptr);
    char text[4] = {};
    FT_ASSERT_EQ(3, format_variadic(text, sizeof(text), "%s", "abc"));
    FT_ASSERT_EQ(0, std::memcmp(text, "abc", 4U));
    FT_ASSERT_EQ(0U, probe.tells);
    FT_ASSERT_EQ(1U, probe.opens);
    return (1);
}
