#include "test_printf_descriptor_probe.hpp"

// PRA-01
FT_TEST(test_printf_argument_empty_text)
{
    descriptor_probe probe;
    ft_size_t count = 7U;
    ft_putstr_fd("", 1, &count);
    FT_ASSERT_EQ(7U, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PRA-02
FT_TEST(test_printf_argument_prior_character)
{
    descriptor_probe probe;
    ft_size_t count = 7U;
    ft_putchar_fd('Z', 1, &count);
    FT_ASSERT_EQ(8U, count);
    FT_ASSERT(probe.matches("Z", 1U));
    FT_ASSERT_EQ(1U, probe.calls);
    return (1);
}

// PRA-03
FT_TEST(test_printf_argument_pointer_prefix_failure)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    probe.fail_on = 1U;
    ft_putptr_fd(&count, 1, &count);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(2U, probe.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(probe.rejected, "0x", 2U));
    return (1);
}

// PRA-04
FT_TEST(test_printf_argument_pointer_digits_failure)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    probe.fail_on = 2U;
    ft_putptr_fd(&count, 1, &count);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("0x", 2U));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT(probe.rejected_length > 0U);
    return (1);
}

// PRA-05
FT_TEST(test_printf_argument_sign_failure)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    probe.fail_on = 1U;
    ft_putnbr_fd(-42, 1, &count);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(probe.rejected, "-", 1U));
    return (1);
}

// PRA-06
FT_TEST(test_printf_argument_magnitude_failure)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    probe.fail_on = 2U;
    ft_putnbr_fd(-42, 1, &count);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("-", 1U));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(2U, probe.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(probe.rejected, "42", 2U));
    return (1);
}

// PRA-07
FT_TEST(test_printf_argument_zero_octal)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putoctal_fd(0U, 1, &count);
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT(probe.matches("0", 1U));
    return (1);
}

// PRA-08
FT_TEST(test_printf_argument_full_octal)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putoctal_fd(UINT64_MAX, 1, &count);
    FT_ASSERT_EQ(22U, count);
    FT_ASSERT(probe.matches("1777777777777777777777", 22U));
    return (1);
}

// PRA-09
FT_TEST(test_printf_argument_full_hex)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_puthex_fd(UINT64_MAX, 1, FT_FALSE, &count);
    FT_ASSERT_EQ(16U, count);
    FT_ASSERT(probe.matches("ffffffffffffffff", 16U));
    return (1);
}

// PRA-10
FT_TEST(test_printf_argument_default_float)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putfloat_fd(1.25, 1, &count, -1);
    char reference[64] = {};
    const int32_t size = std::snprintf(reference, sizeof(reference), "%.6f", 1.25);
    FT_ASSERT(size > 0 && size < 64);
    FT_ASSERT_EQ(static_cast<ft_size_t>(size), count);
    FT_ASSERT(probe.matches(reference, count));
    return (1);
}

// PRA-11
FT_TEST(test_printf_argument_default_scientific)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putscientific_fd(1.25, FT_FALSE, 1, &count, -1);
    char reference[64] = {};
    const int32_t size = std::snprintf(reference, sizeof(reference), "%.6e", 1.25);
    FT_ASSERT(size > 0 && size < 64);
    FT_ASSERT_EQ(static_cast<ft_size_t>(size), count);
    FT_ASSERT(probe.matches(reference, count));
    return (1);
}

// PRA-12
FT_TEST(test_printf_argument_zero_general)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putgeneral_fd(12.5, FT_FALSE, 1, &count, 0);
    char reference[64] = {};
    const int32_t size = std::snprintf(reference, sizeof(reference), "%.1g", 12.5);
    FT_ASSERT(size > 0 && size < 64);
    FT_ASSERT_EQ(static_cast<ft_size_t>(size), count);
    FT_ASSERT(probe.matches(reference, count));
    return (1);
}

// PRA-13
FT_TEST(test_printf_argument_default_general)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    ft_putgeneral_fd(12.5, FT_FALSE, 1, &count, -1);
    char reference[64] = {};
    const int32_t size = std::snprintf(reference, sizeof(reference), "%.6g", 12.5);
    FT_ASSERT(size > 0 && size < 64);
    FT_ASSERT_EQ(static_cast<ft_size_t>(size), count);
    FT_ASSERT(probe.matches(reference, count));
    return (1);
}

// PRA-14
FT_TEST(test_printf_argument_precision_denial)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    printf_allocator fixture;
    FT_ASSERT(fixture.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        fixture.memory, TEST_CMA_FAILURE_ALLOCATE));
    ft_putfloat_fd(1.25, 1, &count, 300);
    FT_ASSERT_EQ(1U, fixture.memory.allocation_attempts);
    FT_ASSERT_EQ(303U, fixture.memory.denied_size);
    FT_ASSERT_EQ(0U, fixture.memory.allocation_slots);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PRA-15
FT_TEST(test_printf_argument_float_failure)
{
    descriptor_probe probe;
    ft_size_t count = 0U;
    probe.fail_on = 1U;
    ft_putfloat_fd(1.25, 1, &count, 3);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(probe.rejected, "1.250", 5U));
    return (1);
}

// PRA-16
FT_TEST(test_printf_argument_empty_string)
{
    descriptor_probe probe;
    ft_size_t count = 7U;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    pf_write_ft_string_fd(value, 1, &count);
    FT_ASSERT_EQ(7U, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PRA-17
FT_TEST(test_printf_argument_stored_error)
{
    descriptor_probe probe;
    ft_size_t count = 7U;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.append(ft_nullptr, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, value.get_error());
    pf_write_ft_string_fd(value, 1, &count);
    FT_ASSERT_EQ(SIZE_MAX, count);
    FT_ASSERT(probe.matches("", 0U));
    FT_ASSERT_EQ(0U, probe.calls);
    return (1);
}

// PRA-18
FT_TEST(test_printf_argument_embedded_zero)
{
    descriptor_probe probe;
    ft_size_t count = 7U;
    ft_string value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.append("A\0B", 3U));
    FT_ASSERT_EQ(3U, value.size());
    pf_write_ft_string_fd(value, 1, &count);
    FT_ASSERT_EQ(10U, count);
    FT_ASSERT(probe.matches("A\0B", 3U));
    return (1);
}

// PRT-O07
FT_TEST(test_printf_descriptor_second_span_failure)
{
    descriptor_probe probe;
    probe.fail_on = 2U;
    char format[517];
    std::memset(format, 'a', 512U);
    std::memcpy(format + 512U, "%s%n", 5U);
    int32_t count = -42;
    int32_t (*format_fd)(int32_t, const char *, ...) = pf_printf_fd;
    FT_ASSERT_EQ(-1, format_fd(1, format, "tail", &count));
    FT_ASSERT_EQ(-42, count);
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT(probe.matches(format, 512U));
    FT_ASSERT_EQ(4U, probe.rejected_length);
    FT_ASSERT_EQ(0, std::memcmp(probe.rejected, "tail", 4U));
    return (1);
}
