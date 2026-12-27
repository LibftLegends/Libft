#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include "../../Modules/CMA/cma_internal.hpp"
#include <string>

#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

#if defined(_WIN32) || defined(_WIN64)
static void capture_environment_value(const char *name, std::string &storage, int &was_present)
{
    char    *current_value;

    current_value = su_getenv(name);
    if (current_value != ft_nullptr)
    {
        was_present = 1;
        storage = current_value;
    }
    else
    {
        was_present = 0;
        storage.clear();
    }
    return ;
}

static void restore_environment_value(const char *name, const std::string &storage, int was_present)
{
    if (was_present != 0)
    {
        if (cmp_setenv(name, storage.c_str(), 1) != 0)
            ft_test_fail("cmp_setenv(name, storage.c_str(), 1) == 0", __FILE__, __LINE__);
        return ;
    }
    if (cmp_unsetenv(name) != 0)
        ft_test_fail("cmp_unsetenv(name) == 0", __FILE__, __LINE__);
    return ;
}

// SU-PE-03
FT_TEST(test_system_utils_process_windows_home_denied)
{
    std::string profile;
    std::string drive;
    std::string path;
    int32_t has_profile;
    int32_t has_drive;
    int32_t has_path;
    capture_environment_value("USERPROFILE", profile, has_profile);
    capture_environment_value("HOMEDRIVE", drive, has_drive);
    capture_environment_value("HOMEPATH", path, has_path);
    const ft_bool ready = cmp_unsetenv("USERPROFILE") == 0
        && cmp_setenv("HOMEDRIVE", "Z:", 1) == 0
        && cmp_setenv("HOMEPATH", "\\ForcedPath", 1) == 0;
    const int32_t limit_status = cma_set_alloc_limit(1U);
    g_cma_malloc_failure_for_test = {};
    char *home = ft_nullptr;
    if (ready)
        home = su_get_home_directory();
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    const int32_t reset = cma_set_alloc_limit(0U);
    restore_environment_value("USERPROFILE", profile, has_profile);
    restore_environment_value("HOMEDRIVE", drive, has_drive);
    restore_environment_value("HOMEPATH", path, has_path);
    if (home)
        cma_free(home);
    FT_ASSERT(ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, limit_status);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, reset);
    FT_ASSERT_EQ(ft_nullptr, home);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(sizeof("Z:\\ForcedPath"), failure.size);
    return (1);
}
#endif

FT_TEST(test_su_get_home_directory_windows_missing_guard_sets_errno)
{
#if defined(_WIN32) || defined(_WIN64)
    std::string    original_userprofile;
    std::string    original_home_drive;
    std::string    original_home_path;
    int            original_userprofile_present;
    int            original_home_drive_present;
    int            original_home_path_present;
    char           *home_directory;

    capture_environment_value("USERPROFILE", original_userprofile,
                              original_userprofile_present);
    capture_environment_value("HOMEDRIVE", original_home_drive,
                              original_home_drive_present);
    capture_environment_value("HOMEPATH", original_home_path,
                              original_home_path_present);
    FT_ASSERT_EQ(0, cmp_unsetenv("USERPROFILE"));
    FT_ASSERT_EQ(0, cmp_setenv("HOMEDRIVE", "C:", 1));
    FT_ASSERT_EQ(0, cmp_unsetenv("HOMEPATH"));
    home_directory = su_get_home_directory();
    FT_ASSERT_EQ(ft_nullptr, home_directory);
    FT_ASSERT_EQ(0, cmp_unsetenv("HOMEDRIVE"));
    FT_ASSERT_EQ(0, cmp_setenv("HOMEPATH", "\\OnlyPath", 1));
    FT_ASSERT_EQ(ft_nullptr, su_get_home_directory());
    restore_environment_value("USERPROFILE", original_userprofile,
                              original_userprofile_present);
    restore_environment_value("HOMEDRIVE", original_home_drive,
                              original_home_drive_present);
    restore_environment_value("HOMEPATH", original_home_path,
                              original_home_path_present);
    return (1);
#else
    return (1);
#endif
}

FT_TEST(test_su_get_home_directory_windows_concatenates_success)
{
#if defined(_WIN32) || defined(_WIN64)
    std::string    original_userprofile;
    std::string    original_home_drive;
    std::string    original_home_path;
    int            original_userprofile_present;
    int            original_home_drive_present;
    int            original_home_path_present;
    std::string    forced_home_drive;
    std::string    forced_home_path;
    std::string    expected_home_directory;
    char           *home_directory;

    forced_home_drive = "Z:";
    forced_home_path = "\\ForcedPath";
    forced_home_path.append(256, 'x');
    expected_home_directory = forced_home_drive + forced_home_path;
    capture_environment_value("USERPROFILE", original_userprofile,
                              original_userprofile_present);
    capture_environment_value("HOMEDRIVE", original_home_drive,
                              original_home_drive_present);
    capture_environment_value("HOMEPATH", original_home_path,
                              original_home_path_present);
    FT_ASSERT_EQ(0, cmp_unsetenv("USERPROFILE"));
    FT_ASSERT_EQ(0, cmp_setenv("HOMEDRIVE", forced_home_drive.c_str(), 1));
    FT_ASSERT_EQ(0, cmp_setenv("HOMEPATH", forced_home_path.c_str(), 1));
    home_directory = su_get_home_directory();
    FT_ASSERT(home_directory != ft_nullptr);
    FT_ASSERT_EQ(0, std::strcmp(home_directory,
                                expected_home_directory.c_str()));
    cma_free(home_directory);
    restore_environment_value("USERPROFILE", original_userprofile,
                              original_userprofile_present);
    restore_environment_value("HOMEDRIVE", original_home_drive,
                              original_home_drive_present);
    restore_environment_value("HOMEPATH", original_home_path,
                              original_home_path_present);
    return (1);
#else
    return (1);
#endif
}
