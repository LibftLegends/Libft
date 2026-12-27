#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#if defined(__APPLE__) && defined(LIBFT_TEST_BUILD)
#include "../../Modules/Compatebility/render_macos_test.hpp"

// CRW-21
FT_TEST(test_cmp_render_macos_crw_21)
{
    mac_render_log log{};
    log.stage = 21;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.pixels);
    FT_ASSERT_EQ(0, log.display);
    FT_ASSERT_EQ(1, log.states);
    FT_ASSERT_EQ(0, log.colors);
    FT_ASSERT_EQ(0, log.windows);
    FT_ASSERT_EQ(0, log.delegates);
    FT_ASSERT_EQ(0, log.closes);
    return (1);
}

// CRW-22
FT_TEST(test_cmp_render_macos_crw_22)
{
    mac_render_log log{};
    log.stage = 22;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.pixels);
    FT_ASSERT_EQ(1, log.display);
    FT_ASSERT_EQ(1, log.states);
    FT_ASSERT_EQ(0, log.colors);
    FT_ASSERT_EQ(0, log.windows);
    FT_ASSERT_EQ(0, log.delegates);
    FT_ASSERT_EQ(0, log.closes);
    return (1);
}

// CRW-23
FT_TEST(test_cmp_render_macos_crw_23)
{
    mac_render_log log{};
    log.stage = 23;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.pixels);
    FT_ASSERT_EQ(1, log.display);
    FT_ASSERT_EQ(1, log.states);
    FT_ASSERT_EQ(1, log.colors);
    FT_ASSERT_EQ(1, log.windows);
    FT_ASSERT_EQ(0, log.delegates);
    FT_ASSERT_EQ(0, log.closes);
    return (1);
}

// CRW-24
FT_TEST(test_cmp_render_macos_crw_24)
{
    mac_render_log log{};
    log.stage = 24;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.pixels);
    FT_ASSERT_EQ(1, log.display);
    FT_ASSERT_EQ(1, log.states);
    FT_ASSERT_EQ(1, log.colors);
    FT_ASSERT_EQ(1, log.windows);
    FT_ASSERT_EQ(1, log.delegates);
    FT_ASSERT_EQ(1, log.closes);
    return (1);
}

// CRW-25
FT_TEST(test_cmp_render_macos_crw_25)
{
    mac_render_log log{};
    log.stage = 25;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(0, log.contexts);
    FT_ASSERT_EQ(0, log.images);
    FT_ASSERT_EQ(0, log.released);
    return (1);
}

// CRW-26
FT_TEST(test_cmp_render_macos_crw_26)
{
    mac_render_log log{};
    log.stage = 26;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.contexts);
    FT_ASSERT_EQ(0, log.images);
    FT_ASSERT_EQ(0, log.released);
    return (1);
}

// CRW-27
FT_TEST(test_cmp_render_macos_crw_27)
{
    mac_render_log log{};
    log.stage = 27;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(1, log.contexts);
    FT_ASSERT_EQ(1, log.images);
    FT_ASSERT_EQ(1, log.released);
    return (1);
}

// CRW-28
FT_TEST(test_cmp_render_macos_crw_28)
{
    mac_render_log log{};
    log.stage = 28;
    mac_render_exercise(log);
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, log.error);
    FT_ASSERT(log.unchanged);
    FT_ASSERT_EQ(2, log.screens);
    FT_ASSERT_EQ(0, log.changes);
    return (1);
}
#endif
