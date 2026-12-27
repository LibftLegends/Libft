#include "../test_internal.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include <cmath>

#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_parser_argument_fixture.hpp"

namespace
{
template <typename Operation>
int32_t wrapper_failure(Operation operation, const char *lhs, const char *rhs,
    const char *expected, ft_bool explicit_status, ft_size_t ordinal,
    int32_t lock_operand, ft_bool arithmetic)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    first.assign(lhs);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    second.assign(rhs);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    const char *left_data = first._digits;
    const char *right_data = second._digits;
    pt_recursive_mutex *target = ft_nullptr;
    if (lock_operand == 1)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, first.enable_thread_safety());
        target = first._mutex;
    }
    if (lock_operand == 2)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, second.enable_thread_safety());
        target = second._mutex;
    }
    if (lock_operand)
    {
        FT_ASSERT(target != ft_nullptr);
    }
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t status = FT_ERR_INVALID_ARGUMENT;
    std::unique_ptr<ft_big_number> result;
    if (arithmetic)
    {
        result.reset(operation(first, second, status));
        FT_ASSERT(result.get() != ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
        FT_ASSERT_EQ(0, std::strcmp(expected, result->c_str()));
        result.reset();
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
        FT_ASSERT(heap.control.allocation_attempts >= ordinal);
        FT_ASSERT_EQ(sizeof(ft_big_number), heap.control.request_bytes[0]);
        ft_size_t index = 1U;
        while (index < ordinal)
        {
            FT_ASSERT_EQ(16U, heap.control.request_bytes[index]);
            ++index;
        }
    }
    const auto base = heap.control.allocation_attempts;
    FT_ASSERT(base + ordinal <= 32U);
    status = FT_ERR_INVALID_ARGUMENT;
    int32_t error = FT_ERR_NO_MEMORY;
    if (target)
        error = FT_ERR_SYS_MUTEX_LOCK_FAILED;
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(ordinal));
    }
    math_lock_trace trace(target, ft_nullptr, target, error);
    result.reset(operation(first, second, status));
    const int32_t diagnostic = first.get_error();
    trace.stop();
    FT_ASSERT_EQ(error, diagnostic);
    if (explicit_status)
    {
        FT_ASSERT_EQ(error, status);
    }
    FT_ASSERT_EQ(base + ordinal, heap.control.allocation_attempts);
    if (target)
    {
        FT_ASSERT(trace.matches("a"));
    }
    else
    {
        ft_size_t bytes = 16U;
        if (ordinal == 1U)
            bytes = sizeof(ft_big_number);
        if (!arithmetic && ordinal == 3U)
            bytes = 19U;
        FT_ASSERT_EQ(bytes, heap.control.denied_size);
        FT_ASSERT_EQ(bytes, heap.control.request_bytes[base + ordinal - 1U]);
    }
    if (!target && ordinal == 1U)
    {
        FT_ASSERT(result.get() == ft_nullptr);
    }
    else
    {
        FT_ASSERT(result.get() != ft_nullptr);
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
        FT_ASSERT_EQ(0, std::strcmp("0", result->c_str()));
    }
    result.reset();
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT(first._digits == left_data && second._digits == right_data);
    const char *magnitude = lhs;
    if (*lhs == '-')
        ++magnitude;
    FT_ASSERT_EQ(0, std::strcmp(magnitude, first.c_str()));
    FT_ASSERT_EQ((*lhs == '-'), first.is_negative());
    FT_ASSERT_EQ(0, std::strcmp(rhs, second.c_str()));
    FT_ASSERT_EQ(FT_FALSE, second.is_negative());
    result.reset(operation(first, second, status));
    FT_ASSERT(result.get() != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    if (explicit_status)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    }
    FT_ASSERT_EQ(FT_FALSE, result->is_negative());
    FT_ASSERT_EQ(0, std::strcmp(expected, result->c_str()));
    result.reset();
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
}

// MBN-G01
FT_TEST(test_math_math_big_gcd_status_first_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_gcd first operand",
        "math_big_gcd first operand", [&]() {
            (void)math_big_gcd(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G02
FT_TEST(test_math_math_big_gcd_status_first_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_gcd first operand",
        "math_big_gcd first operand", [&]() {
            (void)math_big_gcd(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G03
FT_TEST(test_math_math_big_gcd_status_second_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_gcd second operand",
        "math_big_gcd second operand", [&]() {
            (void)math_big_gcd(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G04
FT_TEST(test_math_math_big_gcd_status_second_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_gcd second operand",
        "math_big_gcd second operand", [&]() {
            (void)math_big_gcd(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G05
FT_TEST(test_math_math_big_gcd_plain_first_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_gcd first operand",
        "math_big_gcd first operand", [&]() {
            (void)math_big_gcd(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G06
FT_TEST(test_math_math_big_gcd_plain_first_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_gcd first operand",
        "math_big_gcd first operand", [&]() {
            (void)math_big_gcd(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G07
FT_TEST(test_math_math_big_gcd_plain_second_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_gcd second operand",
        "math_big_gcd second operand", [&]() {
            (void)math_big_gcd(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G08
FT_TEST(test_math_math_big_gcd_plain_second_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_gcd second operand",
        "math_big_gcd second operand", [&]() {
            (void)math_big_gcd(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G09
FT_TEST(test_math_math_big_lcm_status_first_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_lcm first operand",
        "math_big_lcm first operand", [&]() {
            (void)math_big_lcm(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G10
FT_TEST(test_math_math_big_lcm_status_first_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_lcm first operand",
        "math_big_lcm first operand", [&]() {
            (void)math_big_lcm(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G11
FT_TEST(test_math_math_big_lcm_status_second_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_lcm second operand",
        "math_big_lcm second operand", [&]() {
            (void)math_big_lcm(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G12
FT_TEST(test_math_math_big_lcm_status_second_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    int32_t status = FT_ERR_INTERNAL;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_lcm second operand",
        "math_big_lcm second operand", [&]() {
            (void)math_big_lcm(first, second, status);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G13
FT_TEST(test_math_math_big_lcm_plain_first_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_lcm first operand",
        "math_big_lcm first operand", [&]() {
            (void)math_big_lcm(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G14
FT_TEST(test_math_math_big_lcm_plain_first_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    second.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_lcm first operand",
        "math_big_lcm first operand", [&]() {
            (void)math_big_lcm(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G15
FT_TEST(test_math_math_big_lcm_plain_second_uninitialised)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_big_lcm second operand",
        "math_big_lcm second operand", [&]() {
            (void)math_big_lcm(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-G16
FT_TEST(test_math_math_big_lcm_plain_second_destroyed)
{
    ft_big_number first;
    ft_big_number second;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, second.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.initialize());
    first.assign("6");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_big_lcm second operand",
        "math_big_lcm second operand", [&]() {
            (void)math_big_lcm(first, second);
        }, []() { return (FT_TRUE); }));
    return (1);
}

// MBN-F01
FT_TEST(test_math_gcd_status_wrapper_denied_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "6", "100000000000000002", "6", FT_TRUE, 2U, 0, FT_FALSE));
    return (1);
}

// MBN-F02
FT_TEST(test_math_lcm_status_wrapper_denied_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "6", "100000000000000002", "100000000000000002", FT_TRUE, 2U, 0, FT_FALSE));
    return (1);
}

// MBN-F03
FT_TEST(test_math_gcd_plain_wrapper_denied_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "6", "100000000000000002", "6", FT_FALSE, 1U, 0, FT_FALSE));
    return (1);
}

// MBN-F04
FT_TEST(test_math_lcm_plain_wrapper_denied_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "6", "100000000000000002", "100000000000000002", FT_FALSE, 1U, 0, FT_FALSE));
    return (1);
}

// MBN-F05
FT_TEST(test_math_gcd_plain_wrapper_denied_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "6", "100000000000000002", "6", FT_FALSE, 2U, 0, FT_FALSE));
    return (1);
}

// MBN-F06
FT_TEST(test_math_lcm_plain_wrapper_denied_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "6", "100000000000000002", "100000000000000002", FT_FALSE, 2U, 0, FT_FALSE));
    return (1);
}

// MBN-F07
FT_TEST(test_math_gcd_plain_wrapper_denied_3)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "6", "100000000000000002", "6", FT_FALSE, 3U, 0, FT_FALSE));
    return (1);
}

// MBN-F08
FT_TEST(test_math_lcm_plain_wrapper_denied_3)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "6", "100000000000000002", "100000000000000002", FT_FALSE, 3U, 0, FT_FALSE));
    return (1);
}

// MBN-F09
FT_TEST(test_math_gcd_status_wrapper_lock_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "6", "100000000000000002", "6", FT_TRUE, 1U, 1, FT_FALSE));
    return (1);
}

// MBN-F10
FT_TEST(test_math_gcd_status_wrapper_lock_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "6", "100000000000000002", "6", FT_TRUE, 2U, 2, FT_FALSE));
    return (1);
}

// MBN-F11
FT_TEST(test_math_lcm_status_wrapper_lock_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "6", "100000000000000002", "100000000000000002", FT_TRUE, 1U, 1, FT_FALSE));
    return (1);
}

// MBN-F12
FT_TEST(test_math_lcm_status_wrapper_lock_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "6", "100000000000000002", "100000000000000002", FT_TRUE, 2U, 2, FT_FALSE));
    return (1);
}

// MBN-F13
FT_TEST(test_math_gcd_plain_wrapper_lock_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "6", "100000000000000002", "6", FT_FALSE, 1U, 1, FT_FALSE));
    return (1);
}

// MBN-F14
FT_TEST(test_math_gcd_plain_wrapper_lock_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "6", "100000000000000002", "6", FT_FALSE, 2U, 2, FT_FALSE));
    return (1);
}

// MBN-F15
FT_TEST(test_math_lcm_plain_wrapper_lock_1)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "6", "100000000000000002", "100000000000000002", FT_FALSE, 1U, 1, FT_FALSE));
    return (1);
}

// MBN-F16
FT_TEST(test_math_lcm_plain_wrapper_lock_2)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "6", "100000000000000002", "100000000000000002", FT_FALSE, 2U, 2, FT_FALSE));
    return (1);
}

// MBAR-01
FT_TEST(test_math_gcd_status_arithmetic_denied_4)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "12", "8", "4", FT_TRUE, 4U, 0, FT_TRUE));
    return (1);
}

// MBAR-02
FT_TEST(test_math_gcd_status_arithmetic_denied_5)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "12", "8", "4", FT_TRUE, 5U, 0, FT_TRUE));
    return (1);
}

// MBAR-03
FT_TEST(test_math_gcd_status_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "12", "8", "4", FT_TRUE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-04
FT_TEST(test_math_gcd_status_negative_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "-12", "8", "4", FT_TRUE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-05
FT_TEST(test_math_gcd_status_negative_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_gcd(first, second, status));
    }, "-12", "8", "4", FT_TRUE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-06
FT_TEST(test_math_gcd_plain_arithmetic_denied_4)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "12", "8", "4", FT_FALSE, 4U, 0, FT_TRUE));
    return (1);
}

// MBAR-07
FT_TEST(test_math_gcd_plain_arithmetic_denied_5)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "12", "8", "4", FT_FALSE, 5U, 0, FT_TRUE));
    return (1);
}

// MBAR-08
FT_TEST(test_math_gcd_plain_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "12", "8", "4", FT_FALSE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-09
FT_TEST(test_math_gcd_plain_negative_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "-12", "8", "4", FT_FALSE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-10
FT_TEST(test_math_gcd_plain_negative_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_gcd(first, second));
    }, "-12", "8", "4", FT_FALSE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-11
FT_TEST(test_math_lcm_status_arithmetic_denied_4)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 4U, 0, FT_TRUE));
    return (1);
}

// MBAR-12
FT_TEST(test_math_lcm_status_arithmetic_denied_5)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 5U, 0, FT_TRUE));
    return (1);
}

// MBAR-13
FT_TEST(test_math_lcm_status_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-14
FT_TEST(test_math_lcm_status_negative_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "-12", "8", "24", FT_TRUE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-15
FT_TEST(test_math_lcm_status_negative_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "-12", "8", "24", FT_TRUE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-16
FT_TEST(test_math_lcm_status_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-17
FT_TEST(test_math_lcm_status_arithmetic_denied_8)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 8U, 0, FT_TRUE));
    return (1);
}

// MBAR-18
FT_TEST(test_math_lcm_status_arithmetic_denied_9)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 9U, 0, FT_TRUE));
    return (1);
}

// MBAR-19
FT_TEST(test_math_lcm_status_arithmetic_denied_10)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "12", "8", "24", FT_TRUE, 10U, 0, FT_TRUE));
    return (1);
}

// MBAR-20
FT_TEST(test_math_lcm_status_negative_arithmetic_denied_10)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &status) {
        return (math_big_lcm(first, second, status));
    }, "-12", "8", "24", FT_TRUE, 10U, 0, FT_TRUE));
    return (1);
}

// MBAR-21
FT_TEST(test_math_lcm_plain_arithmetic_denied_4)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 4U, 0, FT_TRUE));
    return (1);
}

// MBAR-22
FT_TEST(test_math_lcm_plain_arithmetic_denied_5)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 5U, 0, FT_TRUE));
    return (1);
}

// MBAR-23
FT_TEST(test_math_lcm_plain_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-24
FT_TEST(test_math_lcm_plain_negative_arithmetic_denied_6)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "-12", "8", "24", FT_FALSE, 6U, 0, FT_TRUE));
    return (1);
}

// MBAR-25
FT_TEST(test_math_lcm_plain_negative_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "-12", "8", "24", FT_FALSE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-26
FT_TEST(test_math_lcm_plain_arithmetic_denied_7)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 7U, 0, FT_TRUE));
    return (1);
}

// MBAR-27
FT_TEST(test_math_lcm_plain_arithmetic_denied_8)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 8U, 0, FT_TRUE));
    return (1);
}

// MBAR-28
FT_TEST(test_math_lcm_plain_arithmetic_denied_9)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 9U, 0, FT_TRUE));
    return (1);
}

// MBAR-29
FT_TEST(test_math_lcm_plain_arithmetic_denied_10)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "12", "8", "24", FT_FALSE, 10U, 0, FT_TRUE));
    return (1);
}

// MBAR-30
FT_TEST(test_math_lcm_plain_negative_arithmetic_denied_10)
{
    FT_ASSERT(wrapper_failure([](const ft_big_number &first,
        const ft_big_number &second, int32_t &) {
        return (math_big_lcm(first, second));
    }, "-12", "8", "24", FT_FALSE, 10U, 0, FT_TRUE));
    return (1);
}
