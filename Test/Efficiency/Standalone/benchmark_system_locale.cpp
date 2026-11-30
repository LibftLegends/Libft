#include "../../../Modules/System_utils/system_utils.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include "../../../Modules/CPP_class/class_string.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <locale>
#include <stdexcept>
#include <string>

static int32_t measure_default_fixture()
{
    constexpr uint32_t ITERATIONS = 8192U;
    const char *text = "Mixed Case Text With Enough Bytes To Exceed Small String Storage";
    ft_string output;
    if (output.initialize() != FT_ERR_SUCCESS)
        return (1);
    uint32_t iteration = 0U;
    ft_size_t checksum = 0U;
    const auto start = std::chrono::steady_clock::now();
    while (iteration < ITERATIONS)
    {
        int32_t order;
        if (su_locale_casefold(text, "C", output) != 0
            || su_locale_compare(output.c_str(), "z", "C", &order) != 0
            || order >= 0 || output.c_str()[0] != 'm')
            return (1);
        checksum += output.size();
        ++iteration;
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    std::printf("case fold and compare %.2f ns/op, checksum %" PRIu64 "\n",
        elapsed / ITERATIONS, checksum);
    return (0);
}

static int32_t measure_locale(const char *fixture, const char *name,
    const std::string &input, const std::string &expected)
{
    constexpr uint32_t PASSES = 20000U;
    ft_string output;
    if (output.initialize() != FT_ERR_SUCCESS
        || su_locale_casefold(input.c_str(), name, output) != 0 || !(output == expected.c_str()))
        return (1);
    uint64_t checksum = 0U;
    const auto start = std::chrono::steady_clock::now();
    for (uint32_t pass = 0U; pass < PASSES; ++pass)
    {
        int32_t order = 0;
        if (su_locale_casefold(input.c_str(), name, output) != 0
            || su_locale_compare(output.c_str(), expected.c_str(), name, &order) != 0
            || order != 0)
            return (1);
        checksum += output.size();
    }
    const double elapsed = std::chrono::duration<double, std::nano>(
        std::chrono::steady_clock::now() - start).count();
    if (!(output == expected.c_str()))
        return (1);
    std::printf("%s ns=%.3f checksum=%" FT_PRIu64 "\n",
        fixture, elapsed / PASSES, checksum);
    return (0);
}

static const char *supported_named_locale()
{
    const char *const names[] = {"en_US.UTF-8", "en-US", "English_United States.1252", "POSIX"};
    for (const char *name : names)
    {
        try
        {
            const std::locale selected(name);
            return (name);
        }
        catch (const std::runtime_error &)
        {
        }
    }
    return (ft_nullptr);
}

static int32_t measure_locale_fixtures()
{
    const std::string short_text = "Mixed Case Text With Enough Bytes To Exceed Small String Storage";
    const std::string short_expected = "mixed case text with enough bytes to exceed small string storage";
    if (measure_locale("classic-short", "C", short_text, short_expected) != 0
        || measure_locale("classic-long", "C", std::string(4096U, 'A'), std::string(4096U, 'a')) != 0
        || measure_locale("ambient-short", ft_nullptr, short_text, short_expected) != 0
        || measure_locale("empty-name", "", short_text, short_expected) != 0)
        return (1);
    const char *named = supported_named_locale();
    if (named != ft_nullptr)
    {
        std::printf("named locale %s\n", named);
        return (measure_locale("supported-named", named, short_text, short_expected));
    }
    std::puts("named-unavailable");
    return (0);
}

int main(int argument_count, char **arguments)
{
    if (argument_count == 1)
        return (measure_default_fixture());
    if (argument_count == 2 && ft_strcmp(arguments[1], "--fixtures") == 0)
        return (measure_locale_fixtures());
    return (1);
}
