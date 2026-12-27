#include "../test_internal.hpp"
#include "../../Modules/Regex/regex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>
#include <locale>
#include "../../Modules/Regex/regex_test_hooks.hpp"
#include <new>
#include <thread>

namespace
{
struct regex_fault
{
    regex_test_stage target;
    ft_bool unexpected;
    ft_size_t hits = 0U;
    inline static thread_local regex_fault *active = ft_nullptr;

    static void inject(regex_test_stage stage)
    {
        if (stage != active->target)
            return ;
        ++active->hits;
        g_regex_before_operation = ft_nullptr;
        if (active->unexpected)
            throw stage;
        throw std::bad_alloc();
    }

    regex_fault(regex_test_stage stage, ft_bool use_unexpected)
        : target(stage), unexpected(use_unexpected)
    {
        active = this;
        g_regex_before_operation = inject;
    }

    ~regex_fault()
    {
        g_regex_before_operation = ft_nullptr;
        active = ft_nullptr;
    }
};

static ft_bool regex_compile_failure_in_thread(ft_bool unexpected)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::miss, unexpected);
    const int32_t result = regex_is_match("(ab)", "ab", &matched);
    int32_t expected = FT_ERR_NO_MEMORY;
    if (unexpected)
        expected = FT_ERR_INTERNAL;
    return (result == expected && !matched && fault.hits == 1U
        && regex_is_match("(ab)", "ab", &matched) == FT_ERR_SUCCESS && matched);
}
}

// REG-F01
FT_TEST(test_regex_denied_cold_compile)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    ft_bool passed = FT_FALSE;
    std::thread worker([&passed]()
    {
        passed = regex_compile_failure_in_thread(FT_FALSE);
    });
    worker.join();
    FT_ASSERT(passed);
    return (1);
}

// REG-F02
FT_TEST(test_regex_denied_cache_hit)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_validate_pattern("ab"));
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::hit, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_is_match("ab", "ab", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("ab", "ab", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F03
FT_TEST(test_regex_denied_cache_insert)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    ft_size_t count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(b)(c)", &count));
    FT_ASSERT_EQ(3U, count);
    count = 97U;
    regex_fault fault(regex_test_stage::insert, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_capture_count("(d)(e)(f)", &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(a)", &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(b)(c)", &count));
    FT_ASSERT_EQ(3U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_count("(d)(e)(f)", &count));
    FT_ASSERT_EQ(4U, count);
    return (1);
}

// REG-F05
FT_TEST(test_regex_denied_match)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::match, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_is_match("a+", "aaa", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("a+", "aaa", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F06
FT_TEST(test_regex_denied_search)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::search, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_search("a+", "baaa", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a+", "baaa", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F07a
FT_TEST(test_regex_denied_iterator_start)
{
    ft_size_t count = 97U;
    regex_fault fault(regex_test_stage::iterator, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

// REG-F07b
FT_TEST(test_regex_denied_iterator_advance)
{
    ft_size_t count = 97U;
    regex_fault fault(regex_test_stage::advance, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

// REG-F08
FT_TEST(test_regex_denied_replace)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    regex_fault fault(regex_test_stage::replace, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_replace_all("a", "x", "a-a", &output));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(0, ft_strcmp("keep", output.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "x", "a-a", &output));
    FT_ASSERT_EQ(0, ft_strcmp("x-x", output.c_str()));
    return (1);
}

// REG-F09
FT_TEST(test_regex_denied_capture)
{
    regex_capture_group slots[2] = {{FT_FALSE, 31U, 41U}, {FT_FALSE, 32U, 42U}};
    ft_size_t count = 97U;
    regex_fault fault(regex_test_stage::capture, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_capture_groups("(a)", "a", slots, 2U, &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    ft_size_t index = 0U;
    while (index < 2U)
    {
        FT_ASSERT(!slots[index].matched);
        FT_ASSERT_EQ(31U + index, slots[index].start_index);
        FT_ASSERT_EQ(41U + index, slots[index].length);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups("(a)", "a", slots, 2U, &count));
    FT_ASSERT_EQ(2U, count);
    index = 0U;
    while (index < 2U)
    {
        FT_ASSERT(slots[index].matched);
        FT_ASSERT_EQ(0U, slots[index].start_index);
        FT_ASSERT_EQ(1U, slots[index].length);
        ++index;
    }
    return (1);
}

// REG-F10
FT_TEST(test_regex_denied_counted_compile)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::uncached, FT_FALSE);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, regex_is_match("a{2}", "aa", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("a{2}", "aa", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F11
FT_TEST(test_regex_unexpected_compile)
{
    FT_ASSERT(std::locale() == std::locale::classic());
    ft_bool passed = FT_FALSE;
    std::thread worker([&passed]()
    {
        passed = regex_compile_failure_in_thread(FT_TRUE);
    });
    worker.join();
    FT_ASSERT(passed);
    return (1);
}

// REG-F12
FT_TEST(test_regex_unexpected_match)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::match, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, regex_is_match("a+", "aaa", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_is_match("a+", "aaa", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F13
FT_TEST(test_regex_unexpected_search)
{
    ft_bool matched = FT_FALSE;
    regex_fault fault(regex_test_stage::search, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, regex_search("a+", "baaa", &matched));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT(!matched);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_search("a+", "baaa", &matched));
    FT_ASSERT(matched);
    return (1);
}

// REG-F14
FT_TEST(test_regex_unexpected_advance)
{
    ft_size_t count = 97U;
    regex_fault fault(regex_test_stage::advance, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_count_matches("a", "a-a", &count));
    FT_ASSERT_EQ(2U, count);
    return (1);
}

// REG-F15
FT_TEST(test_regex_unexpected_replace)
{
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("keep"));
    regex_fault fault(regex_test_stage::replace, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, regex_replace_all("a", "x", "a-a", &output));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(0, ft_strcmp("keep", output.c_str()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_replace_all("a", "x", "a-a", &output));
    FT_ASSERT_EQ(0, ft_strcmp("x-x", output.c_str()));
    return (1);
}

// REG-F16
FT_TEST(test_regex_unexpected_capture)
{
    regex_capture_group slots[2] = {{FT_FALSE, 31U, 41U}, {FT_FALSE, 32U, 42U}};
    ft_size_t count = 97U;
    regex_fault fault(regex_test_stage::capture, FT_TRUE);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, regex_capture_groups("(a)", "a", slots, 2U, &count));
    FT_ASSERT_EQ(1U, fault.hits);
    FT_ASSERT_EQ(97U, count);
    ft_size_t index = 0U;
    while (index < 2U)
    {
        FT_ASSERT(!slots[index].matched);
        FT_ASSERT_EQ(31U + index, slots[index].start_index);
        FT_ASSERT_EQ(41U + index, slots[index].length);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, regex_capture_groups("(a)", "a", slots, 2U, &count));
    FT_ASSERT_EQ(2U, count);
    index = 0U;
    while (index < 2U)
    {
        FT_ASSERT(slots[index].matched);
        FT_ASSERT_EQ(0U, slots[index].start_index);
        FT_ASSERT_EQ(1U, slots[index].length);
        ++index;
    }
    return (1);
}
