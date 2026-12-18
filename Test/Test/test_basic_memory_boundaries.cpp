#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

// BMB-01
FT_TEST(test_basic_bmb_01_memcpy_s_overlap)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_OVERLAP, ft_memcpy_s(bytes + 1, 3, bytes + 2, 3));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "a\0\0\0ef", sizeof(bytes)));
    return (1);
}

// BMB-02
FT_TEST(test_basic_bmb_02_memcpy_s_touching_after)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memcpy_s(bytes + 3, 3, bytes, 3));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcabc", sizeof(bytes)));
    return (1);
}

// BMB-03
FT_TEST(test_basic_bmb_03_memcpy_s_touching_before)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memcpy_s(bytes, 3, bytes + 3, 3));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "defdef", sizeof(bytes)));
    return (1);
}

// BMB-04
FT_TEST(test_basic_bmb_04_memcpy_s_tail)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memcpy_s(bytes, 6, "xy", 2));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "xycdef", sizeof(bytes)));
    return (1);
}

// BMB-05
FT_TEST(test_basic_bmb_05_memcpy_s_zero_capacity)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_memcpy_s(bytes, 0, "xy", 2));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcdef", sizeof(bytes)));
    return (1);
}

// BMB-06
FT_TEST(test_basic_bmb_06_memmove_s_left_overlap)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memmove_s(bytes, 5, bytes + 1, 4));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "bcdeef", sizeof(bytes)));
    return (1);
}

// BMB-07
FT_TEST(test_basic_bmb_07_memmove_s_same_pointer)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memmove_s(bytes, 5, bytes, 4));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcdef", sizeof(bytes)));
    return (1);
}

// BMB-08
FT_TEST(test_basic_bmb_08_memmove_s_tail)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memmove_s(bytes, 6, "xy", 2));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "xycdef", sizeof(bytes)));
    return (1);
}

// BMB-09
FT_TEST(test_basic_bmb_09_memmove_s_zero_capacity)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ft_memmove_s(bytes, 0, "xy", 2));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcdef", sizeof(bytes)));
    return (1);
}

// BMB-10
FT_TEST(test_basic_bmb_10_memmove_s_zero_count)
{
    char bytes[] = "abcdef";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_memmove_s(bytes, 6, ft_nullptr, 0));
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abcdef", sizeof(bytes)));
    return (1);
}

// BMB-11
FT_TEST(test_basic_bmb_11_constant_time_null_left)
{
    FT_ASSERT_EQ(FT_FALSE, ft_constant_time_equal(ft_nullptr, "a", 1));
    return (1);
}

// BMB-12
FT_TEST(test_basic_bmb_12_constant_time_prefix)
{
    FT_ASSERT_EQ(FT_TRUE, ft_constant_time_equal("abx", "aby", 2));
    return (1);
}

// BMB-13
FT_TEST(test_basic_bmb_13_constant_time_binary_tail)
{
    FT_ASSERT_EQ(FT_FALSE, ft_constant_time_equal("a\0x", "a\0y", 3));
    return (1);
}

// BMB-14
FT_TEST(test_basic_bmb_14_constant_time_equal_differences)
{
    FT_ASSERT_EQ(FT_FALSE, ft_constant_time_equal("aa", "bb", 2));
    return (1);
}

// BMB-15
FT_TEST(test_basic_bmb_15_size_add_limit)
{
    ft_size_t result = 91U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_size_add_checked(FT_SYSTEM_SIZE_MAX - 1, 1, &result));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result);
    return (1);
}

// BMB-16
FT_TEST(test_basic_bmb_16_size_multiply_limit)
{
    ft_size_t result = 91U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_size_multiply_checked(FT_SYSTEM_SIZE_MAX, 1, &result));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result);
    return (1);
}

// BMB-17
FT_TEST(test_basic_bmb_17_size_multiply_limit)
{
    ft_size_t result = 91U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE,
        ft_size_multiply_checked(3, FT_SYSTEM_SIZE_MAX / 3 + 1, &result));
    FT_ASSERT_EQ(91U, result);
    return (1);
}

// BMB-18
FT_TEST(test_basic_bmb_18_align_up_limit)
{
    ft_size_t result = 91U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT,
        ft_align_up_checked(17, 0, &result));
    FT_ASSERT_EQ(91U, result);
    return (1);
}

// BMB-19
FT_TEST(test_basic_bmb_19_align_up_limit)
{
    ft_size_t result = 91U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS,
        ft_align_up_checked(FT_SYSTEM_SIZE_MAX, 1, &result));
    FT_ASSERT_EQ(FT_SYSTEM_SIZE_MAX, result);
    return (1);
}

// B-MEM-02a
FT_TEST(test_basic_b_mem_02a_memmem_null_haystack)
{
    FT_ASSERT(ft_memmem(ft_nullptr, 3, "a", 1) == ft_nullptr);
    return (1);
}

// B-MEM-02b
FT_TEST(test_basic_b_mem_02b_memmem_null_needle)
{
    FT_ASSERT(ft_memmem("abc", 3, ft_nullptr, 1) == ft_nullptr);
    return (1);
}

// B-MEM-03b.1
FT_TEST(test_basic_b_mem_03b_1_memswap_null)
{
    char bytes[] = "abc";
    FT_ASSERT(ft_memswap(bytes, ft_nullptr, 0) == bytes);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abc", sizeof(bytes)));
    return (1);
}

// B-MEM-03b.2
FT_TEST(test_basic_b_mem_03b_2_memswap_null)
{
    char bytes[] = "abc";
    FT_ASSERT(ft_memswap(ft_nullptr, bytes, 3) == ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abc", sizeof(bytes)));
    return (1);
}

// B-MEM-03b.3
FT_TEST(test_basic_b_mem_03b_3_memswap_null)
{
    char bytes[] = "abc";
    FT_ASSERT(ft_memswap(bytes, ft_nullptr, 3) == ft_nullptr);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abc", sizeof(bytes)));
    return (1);
}

// B-MEM-04a
FT_TEST(test_basic_b_mem_04a_fixed_copy_inline)
{
    char bytes[] = "0123456789abcdefghijklmnopqrstuv";
    char expected[sizeof(bytes)];
    std::memcpy(expected, bytes, sizeof(bytes));
    std::memmove(expected, expected + 1, 32);
    FT_ASSERT(ft_memcpy_fixed<32>(bytes, bytes + 1) == bytes);
    FT_ASSERT_EQ(0, std::memcmp(bytes, expected, sizeof(bytes)));
    return (1);
}

// B-MEM-04b
FT_TEST(test_basic_b_mem_04b_fixed_copy_fallback)
{
    char bytes[34] = {'x'};
    char expected[34];
    std::memset(expected, 'x', sizeof(expected));
    FT_ASSERT(ft_memcpy_fixed<33>(bytes + 1, bytes) == bytes + 1);
    FT_ASSERT_EQ(0, std::memcmp(bytes, expected, sizeof(bytes)));
    return (1);
}

// BR-19
FT_TEST(test_basic_br_19_multiply_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_size_multiply_checked(3, 5, ft_nullptr));
    return (1);
}

// BR-21
FT_TEST(test_basic_br_21_align_null_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, ft_align_up_checked(4, 3, ft_nullptr));
    return (1);
}

// B-MEM-03a
FT_TEST(test_basic_b_mem_03a_memswap_identical)
{
    char bytes[] = "abc";
    FT_ASSERT(ft_memswap(bytes, bytes, 3) == bytes);
    FT_ASSERT_EQ(0, std::memcmp(bytes, "abc", sizeof(bytes)));
    return (1);
}
