#include "../../../Modules/Regex/regex.hpp"
#include <chrono>
#include <cstdio>
#include <string>

static double measure_compile(ft_bool alternating)
{
    constexpr ft_size_t ITERATIONS = 256;
    const char *patterns[] = {"([a-z]+)-([0-9][0-9])", "([A-Z]+)_([0-9][0-9])"};
    ft_size_t index = 0;
    ft_size_t pattern_index = 0;
    ft_size_t warm_groups = 0;
    if (regex_capture_count(patterns[0], &warm_groups) != FT_ERR_SUCCESS || warm_groups != 3U
        || regex_capture_count(patterns[1], &warm_groups) != FT_ERR_SUCCESS || warm_groups != 3U)
        return (-1.0);
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        ft_size_t groups = 0;
        if (regex_capture_count(patterns[pattern_index], &groups) != FT_ERR_SUCCESS || groups != 3U)
            return (-1.0);
        if (alternating == FT_TRUE)
            pattern_index ^= 1U;
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    return (std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
}

int main()
{
    constexpr ft_size_t ITERATIONS = 12;
    const double repeated = measure_compile(FT_FALSE);
    const double alternating = measure_compile(FT_TRUE);
    if (repeated < 0.0 || alternating < 0.0)
        return (1);

    std::string text(512 * 1024, 'x');
    text.back() = 'Z';
    ft_size_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < ITERATIONS)
    {
        ft_size_t count = 0;
        if (regex_count_matches("Z", text.c_str(), &count) != FT_ERR_SUCCESS || count != 1U)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("repeat=%.6f us alternate=%.6f us count=%.3f us\n", repeated, alternating,
        std::chrono::duration<double, std::micro>(elapsed).count() / ITERATIONS);
    return (0);
}
