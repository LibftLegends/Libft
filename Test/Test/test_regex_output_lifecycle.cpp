#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/Regex/regex_test_hooks.hpp"

static thread_local ft_bool g_regex_replacement_started = FT_FALSE;

static void observe_replacement(regex_test_stage stage)
{
    if (stage == regex_test_stage::replace)
        g_regex_replacement_started = FT_TRUE;
    return ;
}

static ft_bool assignment_aborts(ft_string &output)
{
    g_regex_replacement_started = FT_FALSE;
    g_regex_before_operation = observe_replacement;
    const int32_t aborted = test_guard_abort([&]()
    {
        (void)regex_replace_all("a", "x", "a", &output);
    });
    g_regex_before_operation = ft_nullptr;
#if defined(_WIN32) || defined(_WIN64)
    // The Windows signal fixture executes in this thread. POSIX uses a child.
    FT_ASSERT(g_regex_replacement_started);
#endif
    return (aborted != 0);
}

// REG-O14
FT_TEST(test_regex_replace_fresh_assignment_aborts)
{
    ft_string output;
    FT_ASSERT(assignment_aborts(output));
    return (1);
}

// REG-L01
FT_TEST(test_regex_replace_destroyed_assignment_aborts)
{
    ft_string output;
    FT_ASSERT(test_guard_destroy(output));
    FT_ASSERT(assignment_aborts(output));
    return (1);
}

// REG-B13
FT_TEST(test_regex_replace_compile_error_precedes_assignment)
{
    ft_string output;
    FT_ASSERT(test_guard_destroy(output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, regex_replace_all("[", "x", "a", &output));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, output.get_lifecycle_state());
    return (1);
}
