#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_directory_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>
#include "test_filesystem_requests.hpp"
#include <cstdlib>
#include <string>
#include <filesystem>

#if !defined(_WIN32) && !defined(_WIN64)
namespace
{
struct temp_environment
{
    const char *names[3] = {"TMPDIR", "TEMP", "TMP"};
    std::string original[3];
    ft_bool present[3] = {};

    temp_environment()
    {
        ft_size_t i = 0;
        while (i < 3U)
        {
            const char *previous = std::getenv(names[i]);
            if (previous)
            {
                original[i] = previous;
                present[i] = FT_TRUE;
            }
            ++i;
        }
    }

    ft_bool select(const char *first, const char *second, const char *third)
    {
        const char *values[] = {first, second, third};
        ft_size_t i = 0;
        while (i < 3U)
        {
            if (values[i])
            {
                if (setenv(names[i], values[i], 1) != 0)
                    return (FT_FALSE);
            }
            else if (unsetenv(names[i]) != 0)
                return (FT_FALSE);
            ++i;
        }
        return (FT_TRUE);
    }

    ~temp_environment()
    {
        ft_size_t i = 0;
        while (i < 3U)
        {
            if (present[i])
                (void)setenv(names[i], original[i].c_str(), 1);
            else
                (void)unsetenv(names[i]);
            ++i;
        }
    }
};

static ft_bool temp_matches(const char *expected)
{
    char *result = ft_nullptr;
    const int32_t status = cmp_get_temp_directory(&result);
    const ft_bool match = status == FT_ERR_SUCCESS && result && std::strcmp(result, expected) == 0;
    cma_free(result);
    return (match);
}
}
#endif

// CPATH-01
FT_TEST(test_cmp_path_contract_canonical_no_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cmp_path_canonical(".", ft_nullptr));
    return (1);
}

// CPATH-02
FT_TEST(test_cmp_path_contract_canonical_null)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_path_canonical(ft_nullptr, &output));
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-03
FT_TEST(test_cmp_path_contract_canonical_empty)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_path_canonical("", &output));
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-04
FT_TEST(test_cmp_path_contract_canonical_missing)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    filesystem_fixture p;
    FT_ASSERT(p.create());
    const int32_t status = cmp_path_canonical(p.leaf, &output);
#if defined(_WIN32) || defined(_WIN64)
    FT_ASSERT_EQ(FT_ERR_IO, status);
#else
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, status);
#endif
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}
#if !defined(_WIN32) && !defined(_WIN64)

// CPATH-06
FT_TEST(test_cmp_path_contract_canonical_literal_backslash)
{
    filesystem_fixture p;
    FT_ASSERT(p.create());
    std::error_code error;
    FT_ASSERT(std::filesystem::create_directory(p.leaf, error));
    std::snprintf(p.peer, sizeof(p.peer), "%s/first\\inside", p.root);
    FT_ASSERT(p.seed(p.peer));
    FT_ASSERT(p.seed(p.nested));
    FT_ASSERT(!std::filesystem::equivalent(p.peer, p.nested, error) && !error);
    const std::string expected = std::filesystem::canonical(p.peer, error).string();
    FT_ASSERT(!error);
    char *output = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_path_canonical(p.peer, &output));
    FT_ASSERT(output != ft_nullptr);
    const ft_bool same_file = std::filesystem::equivalent(output, p.peer, error);
    const ft_bool exact = expected == output;
    cma_free(output);
    FT_ASSERT(same_file && !error);
    FT_ASSERT(exact);
    ft_string *wrapper = filesystem_canonical_path(p.peer);
    FT_ASSERT(wrapper != ft_nullptr);
    const ft_bool preserved = expected == wrapper->c_str();
    delete wrapper;
    FT_ASSERT(preserved);
    return (1);
}
#endif

// CPATH-07
FT_TEST(test_cmp_path_contract_native_no_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cmp_translate_path_to_native("a/b", ft_nullptr));
    return (1);
}

// CPATH-08
FT_TEST(test_cmp_path_contract_portable_null)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_translate_path_to_portable(ft_nullptr, &output));
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-09
FT_TEST(test_cmp_path_contract_native_allocation)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    path_requests requests;
    FT_ASSERT(requests.begin(1U));
    const int32_t status = cmp_translate_path_to_native("a/b", &output);
    FT_ASSERT(requests.verify({4U}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-10
FT_TEST(test_cmp_path_contract_portable_allocation)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
    path_requests requests;
    FT_ASSERT(requests.begin(1U));
    const int32_t status = cmp_translate_path_to_portable("a\\b", &output);
    FT_ASSERT(requests.verify({4U}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-11
FT_TEST(test_cmp_path_contract_normalize_null)
{
    cmp_normalize_slashes(ft_nullptr);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CPATH-12
FT_TEST(test_cmp_path_contract_ascii_fold)
{
    FT_ASSERT(cmp_path_equal("C:\\Data\\Chunk", "c:\\data\\chunk"));
    return (1);
}
#else

// CPATH-13
FT_TEST(test_cmp_path_contract_case_sensitive)
{
    FT_ASSERT(!cmp_path_equal("/tmp/Name", "/tmp/name"));
    return (1);
}
#endif

// CPATH-14
FT_TEST(test_cmp_path_contract_null_left)
{
    FT_ASSERT(!cmp_path_equal(ft_nullptr, "abc"));
    return (1);
}

// CPATH-15
FT_TEST(test_cmp_path_contract_null_right)
{
    FT_ASSERT(!cmp_path_equal("abc", ft_nullptr));
    return (1);
}
#if !defined(_WIN32) && !defined(_WIN64)

// CPATH-16
FT_TEST(test_cmp_path_contract_select_tmpdir)
{
    temp_environment environment;
    FT_ASSERT(environment.select("/a", "/b", "/c"));
    FT_ASSERT(temp_matches("/a"));
    return (1);
}

// CPATH-17
FT_TEST(test_cmp_path_contract_select_temp)
{
    temp_environment environment;
    FT_ASSERT(environment.select("", "/b", "/c"));
    FT_ASSERT(temp_matches("/b"));
    return (1);
}

// CPATH-18
FT_TEST(test_cmp_path_contract_select_tmp)
{
    temp_environment environment;
    FT_ASSERT(environment.select(ft_nullptr, "", "/c"));
    FT_ASSERT(temp_matches("/c"));
    return (1);
}

// CPATH-19
FT_TEST(test_cmp_path_contract_select_default)
{
    temp_environment environment;
    FT_ASSERT(environment.select("", ft_nullptr, ""));
    FT_ASSERT(temp_matches("/tmp"));
    return (1);
}
#endif

// CPATH-20
FT_TEST(test_cmp_path_contract_temp_allocation)
{
    char sentinel[] = "borrowed";
    char *output = sentinel;
#if defined(_WIN32) || defined(_WIN64)
    char path[MAX_PATH + 1] = {};
    const DWORD length = GetTempPathA(MAX_PATH + 1, path);
    FT_ASSERT(length > 0 && length <= MAX_PATH);
    const ft_size_t size = std::strlen(path) + 1U;
#else
    temp_environment environment;
    FT_ASSERT(environment.select("/first", "/second", "/last"));
    const ft_size_t size = sizeof("/first");
#endif
    path_requests requests;
    FT_ASSERT(requests.begin(1U));
    const int32_t status = cmp_get_temp_directory(&output);
    FT_ASSERT(requests.verify({size}, 0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(ft_nullptr, output);
    return (1);
}

// CPATH-23
FT_TEST(test_cmp_path_contract_temp_no_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, cmp_get_temp_directory(ft_nullptr));
    return (1);
}

#if defined(_WIN32) || defined(_WIN64)
namespace
{
struct canonical_probe
{
    cmp_directory_native_calls saved = g_cmp_directory_native;
    inline static thread_local canonical_probe *active = ft_nullptr;
    DWORD response = 0;
    HANDLE queried = INVALID_HANDLE_VALUE;
    int32_t queries = 0;
    int32_t closes = 0;
    ft_bool released = FT_FALSE;
    ft_bool valid = FT_FALSE;

    static DWORD WINAPI query(HANDLE handle, LPSTR buffer, DWORD capacity, DWORD flags)
    {
        ++active->queries;
        active->queried = handle;
        active->valid = buffer && capacity == 32768U && flags == FILE_NAME_NORMALIZED
            && GetFileType(handle) == FILE_TYPE_DISK;
        SetLastError(ERROR_ACCESS_DENIED);
        return (active->response);
    }

    static BOOL WINAPI finish(HANDLE handle)
    {
        ++active->closes;
        const BOOL result = CloseHandle(handle);
        active->released = handle == active->queried && result != FALSE;
        SetLastError(ERROR_FILE_NOT_FOUND);
        return (result);
    }

    canonical_probe()
    {
        active = this;
        g_cmp_directory_native.call_GetFinalPathNameByHandleA = query;
        g_cmp_directory_native.call_CloseHandle = finish;
    }

    ~canonical_probe()
    {
        g_cmp_directory_native = saved;
        active = ft_nullptr;
    }
};

static ft_bool check_canonical_failure(DWORD response, int32_t expected)
{
    filesystem_fixture p;
    FT_ASSERT(p.create());
    FT_ASSERT(p.seed(p.leaf));
    canonical_probe probe;
    probe.response = response;
    char sentinel[] = "borrowed";
    char *output = sentinel;
    path_requests requests;
    FT_ASSERT(requests.begin());
    const int32_t status = cmp_path_canonical(p.leaf, &output);
    FT_ASSERT(requests.verify({}, 0U));
    FT_ASSERT_EQ(expected, status);
    FT_ASSERT_EQ(ft_nullptr, output);
    FT_ASSERT_EQ(1, probe.queries);
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(1, probe.closes);
    FT_ASSERT(probe.released);
    return (FT_TRUE);
}
}

// FPATH-P02
FT_TEST(test_cmp_path_contract_canonical_capacity)
{
    FT_ASSERT(check_canonical_failure(32768U, FT_ERR_PATH_TOO_LONG));
    FT_ASSERT(check_canonical_failure(32769U, FT_ERR_PATH_TOO_LONG));
    return (1);
}

// FPATH-P03
FT_TEST(test_cmp_path_contract_canonical_query_failed)
{
    FT_ASSERT(check_canonical_failure(0U, FT_ERR_PERMISSION_DENIED));
    return (1);
}
#endif
