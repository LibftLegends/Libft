#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "compatebility_system_test_hooks.hpp"
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <string>

namespace
{
thread_local int32_t calls = 0;
thread_local ft_bool arguments_match = FT_FALSE;
static constexpr char KEY[] = "LIBFT_CENV_NATIVE_FAILURE";

static int32_t fail_set(const char *name, const char *value, int32_t overwrite)
{
    ++calls;
    arguments_match = name && value && std::strcmp(name, KEY) == 0
        && std::strcmp(value, "replacement") == 0 && overwrite == 1;
#if defined(_WIN32) || defined(_WIN64)
    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
    return (ENOMEM);
#else
    errno = ENOMEM;
    return (-1);
#endif
}

static ft_bool check_set(const char *name, const char *value, int32_t expected)
{
    calls = 0;
    const auto previous = cmp_setenv_for_test;
    cmp_setenv_for_test = fail_set;
    const int32_t status = cmp_setenv(name, value, 1);
    cmp_setenv_for_test = previous;
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(0, calls);
    return (FT_TRUE);
}
}

// CENV-01
FT_TEST(test_cmp_environment_contract_null_name)
{
    FT_ASSERT(check_set(ft_nullptr, "v", FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// CENV-02
FT_TEST(test_cmp_environment_contract_null_value)
{
    FT_ASSERT(check_set("K", ft_nullptr, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

// CENV-03
FT_TEST(test_cmp_environment_contract_empty_name)
{
    FT_ASSERT(check_set("", "v", FT_ERR_INVALID_OPERATION));
    return (1);
}

// CENV-04
FT_TEST(test_cmp_environment_contract_delimiter)
{
    FT_ASSERT(check_set("A=B", "v", FT_ERR_INVALID_OPERATION));
    return (1);
}

// CENV-06
FT_TEST(test_cmp_environment_contract_set_failure)
{
    const char *old = std::getenv(KEY);
    const ft_bool present = old != ft_nullptr;
    std::string saved;
    if (present)
        saved = old;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_setenv(KEY, "original", 1));
    calls = 0;
    arguments_match = FT_FALSE;
    const auto previous = cmp_setenv_for_test;
    cmp_setenv_for_test = fail_set;
    const int32_t status = cmp_setenv(KEY, "replacement", 1);
    cmp_setenv_for_test = previous;
    const char *current = std::getenv(KEY);
    const ft_bool preserved = current && std::strcmp(current, "original") == 0;
    int32_t restored;
    if (present)
        restored = cmp_setenv(KEY, saved.c_str(), 1);
    else
        restored = cmp_unsetenv(KEY);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, restored);
    FT_ASSERT_EQ(1, calls);
    FT_ASSERT(arguments_match);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT(preserved);
    return (1);
}

// CENV-07
FT_TEST(test_cmp_environment_contract_unset_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_unsetenv(ft_nullptr));
    return (1);
}

// CENV-10
FT_TEST(test_cmp_environment_contract_put_null)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_putenv(ft_nullptr));
    return (1);
}
