#include "../../../Modules/Basic/limits.hpp"
#include "../../../Modules/Basic/basic.hpp"
#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/CPP_class/class_big_number.hpp"
#include <chrono>
#include <cstdio>

static void append_individual_digits(ft_big_number &number, const char *digits)
{
    while (*digits != '\0')
    {
        number.append_digit(*digits);
        digits += 1;
    }
    return ;
}

static void append_text(ft_big_number &number, const char *digits)
{
    number.append(digits);
    return ;
}

static void append_unsigned_blocks(ft_big_number &number, const char *)
{
    uint32_t index = 0U;
    while (index < 128U)
    {
        number.append_unsigned(UINT64_MAX);
        index += 1U;
    }
    return ;
}

static void append_mixed_unsigned(ft_big_number &number, const char *)
{
    constexpr uint64_t VALUES[] = {13U, 1001U, 0U, UINT32_MAX, UINT64_MAX, 5U};
    uint32_t batch = 0U;
    while (batch < 32U)
    {
        ft_size_t index = 0U;
        while (index < sizeof(VALUES) / sizeof(VALUES[0]))
        {
            number.append_unsigned(VALUES[index]);
            index += 1U;
        }
        batch += 1U;
    }
    return ;
}

static void append_small_unsigned(ft_big_number &number, const char *)
{
    uint32_t batch = 0U;
    while (batch < 128U)
    {
        number.append_unsigned(7U);
        number.append_unsigned(0U);
        number.append_unsigned(10U);
        number.append_unsigned(99U);
        ++batch;
    }
    return ;
}

static void append_own_suffix(ft_big_number &number, const char *)
{
    const ft_size_t suffix_start = number.size() / 2U;
    number.append(number.c_str() + suffix_start);
    return ;
}

static void assign_decimal(ft_big_number &number, const char *digits)
{
    number.assign(digits);
    return ;
}

static void assign_own_suffix(ft_big_number &number, const char *)
{
    const ft_size_t suffix_start = number.size() / 2U;
    number.assign(number.c_str() + suffix_start);
    return ;
}

static int32_t measure_append(const char *label, const char *digits, ft_size_t expected_length,
    void (*append)(ft_big_number &, const char *), uint32_t iterations = 48U,
    const char *prefix = ft_nullptr)
{
    ft_size_t allocations_before;
    ft_size_t allocations_after;
    ft_size_t frees;
    if (cma_get_stats(&allocations_before, &frees) != FT_ERR_SUCCESS)
        return (1);
    uint64_t checksum = 0U;
    uint32_t index = 0U;
    double elapsed = 0.0;
    while (index < iterations)
    {
        ft_big_number number;
        if (number.initialize() != FT_ERR_SUCCESS)
            return (1);
        if (prefix != ft_nullptr)
        {
            number.assign(prefix);
            if (ft_big_number::get_error() != FT_ERR_SUCCESS)
                return (1);
        }
        const auto started = std::chrono::steady_clock::now();
        append(number, digits);
        elapsed += std::chrono::duration<double, std::nano>(
            std::chrono::steady_clock::now() - started).count();
        if (ft_big_number::get_error() != FT_ERR_SUCCESS || number.size() != expected_length)
            return (1);
        const char *output = number.c_str();
        while (*output != '\0')
        {
            checksum = checksum * 31U + static_cast<uint8_t>(*output);
            output += 1;
        }
        index += 1U;
    }
    if (cma_get_stats(&allocations_after, &frees) != FT_ERR_SUCCESS)
        return (1);
    std::printf("%s: %.2f ns/batch, %.2f CMA allocations/batch, checksum %" FT_PRIu64 "\n",
        label, elapsed / iterations,
        static_cast<double>(allocations_after - allocations_before) / iterations, checksum);
    return (0);
}

int main(int argument_count, char **arguments)
{
    constexpr uint32_t DIGIT_COUNT = 2048U;
    char digits[DIGIT_COUNT + 1U];
    uint32_t index = 0U;
    while (index < DIGIT_COUNT)
    {
        digits[index] = static_cast<char>('0' + ((index + 1U) % 10U));
        index += 1U;
    }
    digits[index] = '\0';
    if (argument_count == 2 && ft_strcmp(arguments[1], "--unsigned-controls") == 0)
    {
        if (measure_append("unsigned appends", ft_nullptr, 128U * 20U,
                append_unsigned_blocks, 2048U)
            || measure_append("mixed unsigned appends", ft_nullptr, 32U * 38U,
                append_mixed_unsigned, 2048U))
            return (1);
        return (measure_append("short unsigned appends", ft_nullptr, 128U * 6U,
            append_small_unsigned, 2048U));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--assign-controls") == 0)
    {
        if (measure_append("assign-short", "12345678", 8U, assign_decimal, 8192U)
            || measure_append("assign-medium", "12345678901234567890", 20U, assign_decimal, 8192U)
            || measure_append("assign-wide", digits, DIGIT_COUNT, assign_decimal, 8192U, digits))
            return (1);
        return (measure_append("assign-borrowed-wide", ft_nullptr, DIGIT_COUNT / 2U,
            assign_own_suffix, 8192U, digits));
    }
    if (argument_count == 2 && ft_strcmp(arguments[1], "--text-controls") == 0)
    {
        char filtered[DIGIT_COUNT + 1U];
        ft_memcpy(filtered, digits, sizeof(filtered));
        index = 1U;
        while (index < DIGIT_COUNT)
        {
            filtered[index] = '.';
            index += 2U;
        }
        if (measure_append("external-short", "12345678", 8U, append_text, 1024U)
            || measure_append("external-mixed", filtered, DIGIT_COUNT / 2U, append_text, 1024U)
            || measure_append("external-clean", digits, DIGIT_COUNT, append_text, 1024U)
            || measure_append("borrowed-short", ft_nullptr, 12U, append_own_suffix, 1024U, "12345678"))
            return (1);
        return (measure_append("borrowed-wide", ft_nullptr, DIGIT_COUNT * 3U / 2U,
            append_own_suffix, 1024U, digits));
    }
    if (argument_count != 1)
        return (1);
    if (measure_append("individual digits", digits, DIGIT_COUNT, append_individual_digits)
        || measure_append("text append", digits, DIGIT_COUNT, append_text)
        || measure_append("unsigned appends", ft_nullptr, 128U * 20U, append_unsigned_blocks))
        return (1);
    return (measure_append("mixed unsigned appends", ft_nullptr, 32U * 38U, append_mixed_unsigned));
}
