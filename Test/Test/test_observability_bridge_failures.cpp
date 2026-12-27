#include "../test_internal.hpp"
#include "../../Modules/Observability/observability.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <process.h>

static intptr_t run_bridge_fixture(const wchar_t *id)
{
    wchar_t file[32768] = {};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-bridge-test",
            id, static_cast<const wchar_t *>(ft_nullptr)));
}

// OBS-BF-01
FT_TEST(test_observability_bridge_fault_plain_mutex)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"1"));
    return (1);
}

// OBS-BF-02
FT_TEST(test_observability_bridge_fault_map_entries)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"2"));
    return (1);
}

// OBS-BF-03
FT_TEST(test_observability_bridge_fault_map_occupancy)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"3"));
    return (1);
}

// OBS-BF-04
FT_TEST(test_observability_bridge_fault_outer_mutex)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"4"));
    return (1);
}

// OBS-BF-05
FT_TEST(test_observability_bridge_fault_native_mutex)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"5"));
    return (1);
}

// OBS-BF-06
FT_TEST(test_observability_bridge_fault_registry_growth)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"6"));
    return (1);
}

// OBS-BF-07
FT_TEST(test_observability_bridge_fault_replace_lock)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"7"));
    return (1);
}

// OBS-BF-08
FT_TEST(test_observability_bridge_fault_shutdown_lock)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"8"));
    return (1);
}

// OBS-BO-01
FT_TEST(test_observability_bridge_fault_grow_entries)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"9"));
    return (1);
}

// OBS-BO-02
FT_TEST(test_observability_bridge_fault_grow_occupancy)
{
    FT_ASSERT_EQ(0, run_bridge_fixture(L"10"));
    return (1);
}
#endif
