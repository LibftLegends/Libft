#include "../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstdio>

namespace
{
t_test_func cases[8]{};
const char *names[8]{};
int32_t count{};
}
int32_t ft_register_test(t_test_func fn, const char *, const char *, const char *name)
{
    if (count < 8)
    {
        cases[count] = fn;
        names[count] = name;
    }
    ++count;
    return (1);
}
ft_bool ft_test_assert_condition(ft_bool pass, const char *expr, const char *path, int32_t line)
{
    if (!pass)
        std::fprintf(stderr, "%s:%d %s\n", path, line, expr);
    return (pass);
}
ft_bool ft_test_assert_values_condition(ft_bool pass, const char *expr,
    const char *path, int32_t line, const char *expected, const char *actual)
{
    if (!pass)
        std::fprintf(stderr, "%s:%d %s expected %s got %s\n", path, line, expr, expected, actual);
    return (pass);
}
int main()
{
    if (count != 8)
        return (2);
    int32_t index = 0;
    int32_t passed = 0;
    while (index < count)
    {
        std::printf("Running %s\n", names[index]);
        std::fflush(stdout);
        if (cases[index]() == 1)
            ++passed;
        ++index;
    }
    std::printf("%d/8 passed\n", passed);
    return (passed != 8);
}
