#include "../test_internal.hpp"
#include "test_filesystem_directory_fixture.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/File/file_utils.hpp"
#include "../../Modules/Compatebility/compatebility_directory_test_hooks.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <fcntl.h>
#include "test_filesystem_requests.hpp"

#if defined(_WIN32) || defined(_WIN64)
namespace
{
struct temp_probe
{
    cmp_directory_native_calls saved = g_cmp_directory_native;
    inline static thread_local temp_probe *active = ft_nullptr;
    char high[12] = "highest";
    char mid[12] = "middle";
    char low[12] = "lowest";
    char *values[3] = {high, mid, low};
    char native[MAX_PATH + 1] = "native";
    DWORD length = 0;
    int32_t queries = 0;
    int32_t lookups = 0;
    ft_bool ordered = FT_TRUE;

    static DWORD WINAPI query(DWORD capacity, LPSTR target)
    {
        ++active->queries;
        if (capacity != MAX_PATH + 1 || active->lookups != 0)
        {
            active->ordered = FT_FALSE;
            return (0);
        }
        std::memcpy(target, active->native, MAX_PATH);
        target[MAX_PATH] = '!';
        return (active->length);
    }

    static char *lookup(const char *name)
    {
        const char *names[] = {"TMPDIR", "TEMP", "TMP"};
        const int32_t index = active->lookups++;
        if (index >= 3 || std::strcmp(name, names[index]) != 0)
        {
            active->ordered = FT_FALSE;
            return (ft_nullptr);
        }
        return (active->values[index]);
    }

    temp_probe()
    {
        active = this;
        g_cmp_directory_native.call_GetTempPathA = query;
        g_cmp_directory_native.call_su_getenv = lookup;
    }

    ~temp_probe()
    {
        g_cmp_directory_native = saved;
        active = ft_nullptr;
    }

    ft_bool check(const char *expected, int32_t count)
    {
        char *output = native;
        const int32_t status = cmp_get_temp_directory(&output);
        const ft_bool owned = output && output != native && output != high
            && output != mid && output != low;
        ft_bool ok = status == FT_ERR_NO_MEMORY && output == ft_nullptr;
        if (expected)
            ok = status == FT_ERR_SUCCESS && owned && std::strcmp(output, expected) == 0;
        if (owned)
            cma_free(output);
        return (ok && ordered && queries == 1 && lookups == count);
    }
};
}

// CPT-01
FT_TEST(test_cmp_temp_contract_tmpdir)
{
    temp_probe p;
    FT_ASSERT(p.check(p.high, 1));
    return (1);
}

// CPT-02
FT_TEST(test_cmp_temp_contract_temp)
{
    temp_probe p;
    p.high[0] = '\0';
    FT_ASSERT(p.check(p.mid, 2));
    return (1);
}

// CPT-03
FT_TEST(test_cmp_temp_contract_tmp)
{
    temp_probe p;
    p.values[0] = ft_nullptr;
    p.mid[0] = '\0';
    FT_ASSERT(p.check(p.low, 3));
    return (1);
}

// CPT-04
FT_TEST(test_cmp_temp_contract_default)
{
    temp_probe p;
    p.values[0] = ft_nullptr;
    p.values[1] = ft_nullptr;
    p.values[2] = ft_nullptr;
    FT_ASSERT(p.check(".", 3));
    return (1);
}

// CPT-05
FT_TEST(test_cmp_temp_contract_native)
{
    temp_probe p;
    p.length = 6;
    FT_ASSERT(p.check(p.native, 0));
    return (1);
}

// CPT-06
FT_TEST(test_cmp_temp_contract_maximum)
{
    temp_probe p;
    std::memset(p.native, 'x', MAX_PATH);
    p.length = MAX_PATH;
    FT_ASSERT(p.check(p.native, 0));
    return (1);
}

// CPT-07
FT_TEST(test_cmp_temp_contract_too_long)
{
    temp_probe p;
    p.length = MAX_PATH + 1;
    FT_ASSERT(p.check(p.high, 1));
    return (1);
}

// CPT-08
FT_TEST(test_cmp_temp_contract_allocation)
{
    temp_probe p;
    path_requests requests;
    FT_ASSERT(requests.begin(1U));
    const ft_bool result = p.check(ft_nullptr, 1);
    FT_ASSERT(requests.verify({std::strlen(p.high) + 1U}, 0U));
    FT_ASSERT(result);
    return (1);
}
#endif

// CPT-09
FT_TEST(test_cmp_temp_contract_prefix)
{
    FT_ASSERT(!cmp_path_equal("abc", "abcd"));
    FT_ASSERT(!cmp_path_equal("abcd", "abc"));
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CPT-10
FT_TEST(test_cmp_temp_contract_separators)
{
    FT_ASSERT(!cmp_path_equal("a/b", "a\\b"));
    return (1);
}
#endif
