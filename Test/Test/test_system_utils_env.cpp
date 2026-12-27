#include "../test_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include <cerrno>
#include <string>
#include <cstring>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_su_putenv_null_sets_ft_einval)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, su_putenv(ft_nullptr));
    return (1);
}

FT_TEST(test_su_putenv_success_clears_error)
{
    static char environment_entry[] = "FT_TEST_SU_PUTENV=1";
    cmp_clear_force_putenv_result();
    const char *name = "FT_TEST_SU_PUTENV";
    const char *previous = su_getenv(name);
    const ft_bool present = previous != ft_nullptr;
    std::string saved;
    if (present)
        saved = previous;
    const int32_t status = su_putenv(environment_entry);
    const char *actual = su_getenv(name);
    const ft_bool matches = actual && std::strcmp(actual, "1") == 0;
    int32_t restored;
    if (present)
        restored = cmp_setenv(name, saved.c_str(), 1);
    else
        restored = cmp_unsetenv(name);
    FT_ASSERT_EQ(0, restored);
    FT_ASSERT_EQ(0, status);
    FT_ASSERT(matches);
    return (1);
}

FT_TEST(test_su_putenv_forced_failure_overwrites_errno)
{
    static char environment_entry[] = "FT_TEST_SU_PUTENV_FAIL=1";
    cmp_set_force_putenv_result(-1, EACCES);
    const int32_t status = su_putenv(environment_entry);
    cmp_clear_force_putenv_result();
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, status);
    return (1);
}
