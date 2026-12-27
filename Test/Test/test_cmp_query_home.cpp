#include "../../Modules/CMA/CMA.hpp"
#include "../test_internal.hpp"
#include "compatebility_system_test_hooks.hpp"
#include "../../Modules/Compatebility/compatebility_query_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>

#if defined(_WIN32) || defined(_WIN64)
namespace
{
thread_local int32_t lookups = 0;
thread_local char profile[] = "Q:\\Profile";
thread_local char drive[] = "Z:";
thread_local char directory[] = "\\Alternate";

static char *lookup_home(const char *name)
{
    ++lookups;
    if (std::strcmp(name, "USERPROFILE") == 0)
        return (profile);
    if (std::strcmp(name, "HOMEDRIVE") == 0)
        return (drive);
    if (std::strcmp(name, "HOMEPATH") == 0)
        return (directory);
    return (ft_nullptr);
}
}

// CSY-26
FT_TEST(test_cmp_query_windows_profile_priority)
{
    const auto previous = g_cmp_query_native.call_su_getenv;
    lookups = 0;
    g_cmp_query_native.call_su_getenv = lookup_home;
    char *actual = cmp_get_home_directory();
    g_cmp_query_native.call_su_getenv = previous;
    const ft_bool matched = actual == profile;
    if (actual && !matched && actual != drive && actual != directory)
        cma_free(actual);
    FT_ASSERT(matched);
    FT_ASSERT_EQ(1, lookups);
    return (1);
}
#endif
