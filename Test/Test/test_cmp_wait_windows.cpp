#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "../../Modules/Compatebility/compatebility_wait_test_hooks.hpp"
#if defined(_WIN32) || defined(_WIN64)
# include <process.h>

static intptr_t run_wait_fixture(const wchar_t *id)
{
    wchar_t file[32768] = {};
    const DWORD count = GetModuleFileNameW(ft_nullptr, file, 32768);
    if (!count || count >= 32768U)
        return (-1);
    return (_wspawnl(_P_WAIT, file, L"libft-regression", L"--libft-wait-test",
            id, static_cast<const wchar_t *>(ft_nullptr)));
}

// CWT-01
FT_TEST(test_cmp_wait_contract_null_wake_all)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"1"));
    return (1);
}

// CWT-02
FT_TEST(test_cmp_wait_contract_untimed_address)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"2"));
    return (1);
}

// CWT-03
FT_TEST(test_cmp_wait_contract_spurious_success)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"3"));
    return (1);
}

// CWT-04
FT_TEST(test_cmp_wait_contract_native_error)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"4"));
    return (1);
}

// CWT-05
FT_TEST(test_cmp_wait_contract_zero_error)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"5"));
    return (1);
}

// CWT-06
FT_TEST(test_cmp_wait_contract_final_timeout)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"6"));
    return (1);
}

// CWT-07
FT_TEST(test_cmp_wait_contract_timeout_value_change)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"7"));
    return (1);
}

// CWT-08
FT_TEST(test_cmp_wait_contract_finite_slices)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"8"));
    return (1);
}

// CWT-09
FT_TEST(test_cmp_wait_contract_missing_library)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"9"));
    return (1);
}

// CWT-10
FT_TEST(test_cmp_wait_contract_missing_symbol)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"10"));
    return (1);
}

// CWT-11
FT_TEST(test_cmp_wait_contract_polling_deadline)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"11"));
    return (1);
}

// CWT-12
FT_TEST(test_cmp_wait_contract_wake_one_address)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"12"));
    return (1);
}

// CWT-13
FT_TEST(test_cmp_wait_contract_wake_all_address)
{
    FT_ASSERT_EQ(0, run_wait_fixture(L"13"));
    return (1);
}
#endif
