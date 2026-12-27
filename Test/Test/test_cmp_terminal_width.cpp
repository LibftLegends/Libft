#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Errno/errno.hpp"
#include <cerrno>
#include <cstring>
#include "test_cmp_terminal_width_fixture.hpp"
#include "../../Modules/ReadLine/readline_internal.hpp"

// CTI-17
FT_TEST(test_cmp_terminal_contract_width_null)
{
    width_probe p;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cmp_readline_terminal_width(ft_nullptr));
    FT_ASSERT(p.handles == 0 && p.queries == 0);
    return (1);
}
#if defined(_WIN32) || defined(_WIN64)

// CTI-18
FT_TEST(test_cmp_terminal_contract_width_visible)
{
    width_probe p;
    int32_t width = 93;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_terminal_width(&width));
    FT_ASSERT_EQ(73, width);
    FT_ASSERT(p.valid && p.queries == 1);
    FT_ASSERT_EQ(1, p.handles);
    return (1);
}

// CTI-19
FT_TEST(test_cmp_terminal_contract_width_output_missing)
{
    width_probe p;
    int32_t width = 93;
    p.no_handle = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_terminal_width(&width));
    FT_ASSERT_EQ(0, width);
    FT_ASSERT(p.valid && p.queries == 0);
    FT_ASSERT_EQ(1, p.handles);
    return (1);
}

// CTI-20
FT_TEST(test_cmp_terminal_contract_width_info_failure)
{
    width_probe p;
    int32_t width = 93;
    p.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_TERMINATED, cmp_readline_terminal_width(&width));
    FT_ASSERT_EQ(0, width);
    FT_ASSERT(p.valid && p.queries == 1);
    FT_ASSERT_EQ(1, p.handles);
    return (1);
}
#else

// CTI-21
FT_TEST(test_cmp_terminal_contract_width_ioctl)
{
    width_probe p;
    int32_t width = 93;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_readline_terminal_width(&width));
    FT_ASSERT_EQ(73, width);
    FT_ASSERT(p.valid && p.queries == 1);
    return (1);
}

// CTI-22
FT_TEST(test_cmp_terminal_contract_width_ioctl_failure)
{
    width_probe p;
    int32_t width = 93;
    p.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_readline_terminal_width(&width));
    FT_ASSERT_EQ(0, width);
    FT_ASSERT(p.valid && p.queries == 1);
    return (1);
}
#endif

// CTI-23
FT_TEST(test_cmp_terminal_contract_zero_columns)
{
    width_probe p;
    p.width = 0;
    int32_t width = 93;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_get_terminal_width(&width));
    FT_ASSERT_EQ(80, width);
    FT_ASSERT(p.valid && p.queries == 1);
    return (1);
}
