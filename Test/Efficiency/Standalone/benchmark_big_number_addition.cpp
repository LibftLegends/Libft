#include "../../../Modules/CPP_class/class_big_number.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include <chrono>
#include <cstdio>

template <ft_bool SUBTRACT>
static int32_t measure_arithmetic(const char *name, const char *left_digits, const char *right_digits,
    ft_size_t iterations)
{
    ft_big_number left;
    ft_big_number right;
    ft_big_number result;
    if (left.initialize() != FT_ERR_SUCCESS || right.initialize() != FT_ERR_SUCCESS
        || result.initialize() != FT_ERR_SUCCESS)
        return (1);
    left.assign(left_digits);
    if (ft_big_number::get_error() != FT_ERR_SUCCESS)
        return (1);
    right.assign(right_digits);
    if (ft_big_number::get_error() != FT_ERR_SUCCESS)
        return (1);
    ft_size_t allocations_before = 0U;
    ft_size_t allocations_after = 0U;
    if (cma_get_stats(&allocations_before, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    const auto start = std::chrono::steady_clock::now();
    ft_size_t index = 0U;
    while (index < iterations)
    {
        if constexpr (SUBTRACT)
            result = left - right;
        else
            result = left + right;
        if (ft_big_number::get_error() != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count() / static_cast<double>(iterations);
    if (cma_get_stats(&allocations_after, ft_nullptr) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = result.is_negative();
    const char *digits = result.c_str();
    while (*digits != '\0')
        checksum = checksum * 31U + static_cast<uint8_t>(*digits++);
    std::printf("%s ns=%.2f allocations=%" FT_PRIu64 " checksum=%" FT_PRIu64 "\n",
        name, elapsed, allocations_after - allocations_before, checksum);
    return (0);
}

static int32_t measure_cancellation()
{
    constexpr ft_size_t WIDTH = 4096U;
    char left[WIDTH + 1U];
    char right[WIDTH + 1U];
    ft_memset(left, '4', WIDTH);
    left[WIDTH] = '\0';
    ft_memcpy(right, left, sizeof(right));
    left[WIDTH - 1U] = '5';
    const auto measure = measure_arithmetic<FT_TRUE>;
    if (measure("wide-cancel", left, right, 3000U)
        || measure("short-cancel", "12345679", "12345678", 24000U))
        return (1);
    left[WIDTH - 12U] = '5';
    if (measure("wide-tail", left, right, 3000U))
        return (1);
    left[0] = '5';
    if (measure("wide-no-cancel", left, right, 3000U))
        return (1);
    left[0] = '4';
    left[1] = '5';
    return (measure("one-leading-zero", left, right, 3000U));
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 2 && ft_strcmp(arguments[1], "--cancel-leading") == 0)
        return (measure_cancellation());
    ft_bool subtract = FT_FALSE;
    if (argument_count == 2 && ft_strcmp(arguments[1], "--subtract") == 0)
        subtract = FT_TRUE;
    else if (argument_count != 1)
        return (1);
    constexpr ft_size_t WIDTH = 4096U;
    char higher[WIDTH + 1U];
    char lower[WIDTH + 1U];
    ft_memset(higher, '9', WIDTH);
    ft_memset(lower, '4', WIDTH);
    higher[WIDTH] = '\0';
    lower[WIDTH] = '\0';
    if (subtract)
    {
        const auto measure = measure_arithmetic<FT_TRUE>;
        if (measure("equal-short", "99991234567890123456", "92345678901234567890", 24000U)
            || measure("equal-wide", higher, lower, 3000U)
            || measure("short-borrow", "99995000", "8", 24000U)
            || measure("short-tail", "123456789", "45", 24000U))
            return (1);
        ft_memset(higher + WIDTH - 4U, '0', 4U);
        if (measure("wide-prefix", higher, "17", 3000U)
            || measure("wide-prefix-negative", "17", higher, 3000U)
            || measure("zero-control", higher, "0", 9000U))
            return (1);
        ft_memset(higher, '0', WIDTH);
        higher[0] = '1';
        return (measure("full-borrow", higher, "1", 3000U));
    }
    const auto measure_add = measure_arithmetic<FT_FALSE>;
    if (measure_add("equal-short", "99991234567890123456", "92345678901234567890", 24000U)
        || measure_add("equal-wide", higher, lower, 3000U)
        || measure_add("full-carry", higher, "1", 3000U)
        || measure_add("short-carry", "99995999", "8", 24000U)
        || measure_add("short-tail", "123456789", "45", 24000U))
        return (1);
    ft_memset(higher + WIDTH - 4U, '0', 4U);
    if (measure_add("wide-prefix", higher, "17", 3000U)
        || measure_add("wide-prefix-reversed", "17", higher, 3000U))
        return (1);
    return (measure_add("zero-control", higher, "0", 9000U));
}
