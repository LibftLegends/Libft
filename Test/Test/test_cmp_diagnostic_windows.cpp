#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include "../../Modules/Printf/printf.hpp"
#include <cstring>
#include <cerrno>
#if defined(_WIN32)
# include "test_cmp_diagnostic_process.hpp"

// CDI-21
FT_TEST(test_cmp_diagnostic_initialization_failure)
{
    FT_ASSERT_EQ(0, run_diagnostic_fixture(L"21"));
    return (1);
}

// CDI-22
FT_TEST(test_cmp_diagnostic_dll_raw_address)
{
    FT_ASSERT_EQ(0, run_diagnostic_fixture(L"22"));
    return (1);
}

// CDI-23
FT_TEST(test_cmp_diagnostic_incomplete_helper)
{
    FT_ASSERT_EQ(0, run_diagnostic_fixture(L"23"));
    return (1);
}
#endif
