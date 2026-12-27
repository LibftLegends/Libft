#include "../test_internal.hpp"
#include "test_cmp_terminal_width_fixture.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/ReadLine/readline_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_readline_terminal_width_matches_current_platform_width_or_falls_back)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, rl_get_terminal_width(ft_nullptr));
    // CTI-S02
    width_probe p;
    p.fail = FT_TRUE;
    int32_t actual_width = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_get_terminal_width(&actual_width));
    FT_ASSERT_EQ(80, actual_width);
    FT_ASSERT(p.valid && p.queries == 1);
    p.fail = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, rl_get_terminal_width(&actual_width));
    FT_ASSERT_EQ(73, actual_width);
    FT_ASSERT(p.valid && p.queries == 2);
    return (1);
}
