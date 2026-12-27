#include "test_filesystem_requests.hpp"
#include "../../Modules/Filesystem/filesystem_test_hooks.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/CMA/CMA.hpp"

namespace
{
static ft_bool temp_shape(const ft_string &path, const char *prefix, const char *suffix)
{
    const char *start = std::strrchr(path.c_str(), '/');
    if (!start || std::strchr(path.c_str(), '\\'))
        return (FT_FALSE);
    ++start;
    const ft_size_t length = std::strlen(prefix);
    if (std::strncmp(start, prefix, length) != 0 || start[length] != '_')
        return (FT_FALSE);
    start += length + 1U;
    uint32_t parts = 0U;
    while (parts < 3U)
    {
        const char *begin = start;
        while ((*start >= '0' && *start <= '9') || (*start >= 'a' && *start <= 'z'))
            ++start;
        if (begin == start)
            return (FT_FALSE);
        ++parts;
        if (parts < 3U && *start++ != '-')
            return (FT_FALSE);
    }
    return (ft_strcmp(start, suffix) == 0);
}

static thread_local ft_size_t g_temp_calls;
static thread_local ft_size_t g_temp_start;
static thread_local int32_t g_temp_status;

static int32_t observe_temp(char **directory)
{
    ++g_temp_calls;
    g_temp_start = path_requests::active->count;
    g_temp_status = cmp_get_temp_directory(directory);
    return (g_temp_status);
}

static ft_bool temp_failure(ft_size_t deny, ft_bool long_extension = FT_FALSE)
{
    ft_string output;
    if (output.initialize("keep") != FT_ERR_SUCCESS)
        return (FT_FALSE);
    if (deny == 0U && output.enable_thread_safety() != FT_ERR_SUCCESS)
        return (FT_FALSE);
    char *native = ft_nullptr;
    if (cmp_get_temp_directory(&native) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const ft_size_t directory_size = std::strlen(native) + 1U;
    cma_free(native);
    char extension[257] = {};
    extension[0] = '.';
    std::memset(extension + 1, 'a', 255U);
    const char *suffix = ft_nullptr;
    if (long_extension)
        suffix = extension;
    g_temp_calls = 0U;
    g_temp_start = 0U;
    g_temp_status = FT_ERR_INVALID_STATE;
    path_requests trace;
    if (!trace.begin(deny))
        return (FT_FALSE);
    g_filesystem_hooks.temp = observe_temp;
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    if (deny == 0U)
        pt_recursive_mutex_fail_lock_for_test = output._mutex;
    const int32_t status = filesystem_temp_path("p", suffix, &output);
    pt_recursive_mutex_fail_lock_for_test = previous;
    g_filesystem_hooks = {};
    const ft_size_t outstanding = trace.memory.allocation_slots;
    if (test_cma_failure_controller_end(trace.memory) != FT_ERR_SUCCESS
        || outstanding != 0U || ft_strcmp(output.c_str(), "keep") != 0)
        return (FT_FALSE);
    if (deny == 0U)
        return (status == FT_ERR_SYS_MUTEX_LOCK_FAILED && g_temp_calls == 1U
            && g_temp_status == FT_ERR_SUCCESS && trace.count >= 5U);
    if (trace.count != deny || trace.sizes[0] != 3U || status != FT_ERR_NO_MEMORY)
        return (FT_FALSE);
    if (deny == 1U)
        return (g_temp_calls == 0U && trace.live_at_failure == 0U);
    if (!trace.growth[1] || trace.sizes[1] <= 3U)
        return (FT_FALSE);
    if (deny == 2U)
        return (g_temp_calls == 0U && trace.live_at_failure == 1U);
    if (suffix)
        return (g_temp_calls == 0U && trace.growth[2] && trace.sizes[2] > 256U
            && trace.live_at_failure == 1U);
    if (g_temp_calls != 1U || g_temp_start != 2U || trace.sizes[2] != directory_size)
        return (FT_FALSE);
    if (deny == 4U)
        return (g_temp_status == FT_ERR_SUCCESS && trace.sizes[3] == sizeof(ft_string)
            && trace.live_at_failure == 2U);
    return (g_temp_status == FT_ERR_NO_MEMORY && trace.live_at_failure == 1U);
}
}

// FSAPI-M01
FT_TEST(test_filesystem_temp_null_prefix)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path(ft_nullptr, "txt", &output));
    FT_ASSERT(temp_shape(output, "libft", ".txt"));
    return (1);
}

// FSAPI-M02
FT_TEST(test_filesystem_temp_empty_prefix)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("", "txt", &output));
    FT_ASSERT(temp_shape(output, "libft", ".txt"));
    return (1);
}

// FSAPI-M03
FT_TEST(test_filesystem_temp_null_extension)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("leaf", ft_nullptr, &output));
    FT_ASSERT(temp_shape(output, "leaf", ""));
    return (1);
}

// FSAPI-M04
FT_TEST(test_filesystem_temp_empty_extension)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("leaf", "", &output));
    FT_ASSERT(temp_shape(output, "leaf", ""));
    return (1);
}

// FST-07
FT_TEST(test_filesystem_temp_fail_prefix)
{
    FT_ASSERT(temp_failure(1U));
    return (1);
}

// FST-08
FT_TEST(test_filesystem_temp_fail_suffix)
{
    FT_ASSERT(temp_failure(2U));
    return (1);
}

// FST-09
FT_TEST(test_filesystem_temp_fail_extension)
{
    FT_ASSERT(temp_failure(3U, FT_TRUE));
    return (1);
}

// FSAPI-M08
FT_TEST(test_filesystem_temp_fail_directory_copy)
{
    FT_ASSERT(temp_failure(3U));
    return (1);
}

// FST-10
FT_TEST(test_filesystem_temp_fail_join_owner)
{
    FT_ASSERT(temp_failure(4U));
    return (1);
}

// FST-11
FT_TEST(test_filesystem_temp_fail_move_lock)
{
    FT_ASSERT(temp_failure(0U));
    return (1);
}

// FST-12
FT_TEST(test_filesystem_temp_extension_alias)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(".saved"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("leaf", output.c_str(), &output));
    FT_ASSERT(temp_shape(output, "leaf", ".saved"));
    return (1);
}

// FST-L01
FT_TEST(test_filesystem_temp_destroyed_output)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("old"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, filesystem_temp_path("leaf", "tmp", &output));
    FT_ASSERT(output.is_initialised());
    FT_ASSERT(temp_shape(output, "leaf", ".tmp"));
    return (1);
}
