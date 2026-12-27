#include "../test_internal.hpp"
#include "../../Modules/Compatebility/compatebility_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Compatebility/compatebility_diagnostic_test_hooks.hpp"
#include "../../Modules/Printf/printf.hpp"
#include <cstring>
#include <cerrno>
#if defined(_WIN32)

// CDI-25
FT_TEST(test_cmp_diagnostic_unsupported_syslog)
{
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, cmp_syslog_open("libft"));
    return (1);
}
#else
# include "test_cmp_diagnostic_sink.hpp"

// CDI-26
FT_TEST(test_cmp_diagnostic_initial_allocation)
{
    diagnostic_sink p;
    p.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_syslog_open("first"));
    FT_ASSERT_EQ(1, p.allocations);
    FT_ASSERT_EQ(0, p.opens);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-27
FT_TEST(test_cmp_diagnostic_failed_replacement)
{
    diagnostic_sink p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open("first"));
    p.fail = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, cmp_syslog_open("second"));
    FT_ASSERT_EQ(2, p.allocations);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(0, p.closes);
    cmp_syslog_write("after failure");
    FT_ASSERT_EQ(1, p.writes);
    FT_ASSERT_EQ(0, std::strcmp("first", p.recorded));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-28
FT_TEST(test_cmp_diagnostic_default_open)
{
    diagnostic_sink p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(ft_nullptr));
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(0, p.allocations);
    FT_ASSERT(p.identifier == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-29
FT_TEST(test_cmp_diagnostic_repeat_default)
{
    diagnostic_sink p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(ft_nullptr));
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(0, p.allocations);
    FT_ASSERT(p.identifier == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-30
FT_TEST(test_cmp_diagnostic_equal_identifiers)
{
    diagnostic_sink p;
    char first[] = "same";
    char second[] = "same";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(second));
    FT_ASSERT_EQ(1, p.allocations);
    FT_ASSERT_EQ(1, p.opens);
    FT_ASSERT_EQ(0, p.closes);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-31
FT_TEST(test_cmp_diagnostic_replace_with_default)
{
    diagnostic_sink p;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open("first"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(ft_nullptr));
    FT_ASSERT_EQ(0, std::strcmp("OCO", p.events));
    FT_ASSERT(p.identifier == ft_nullptr);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-32
FT_TEST(test_cmp_diagnostic_reopen_identifier)
{
    diagnostic_sink p;
    char id[] = "reuse";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(id));
    cmp_syslog_close();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open(id));
    FT_ASSERT_EQ(2, p.allocations);
    FT_ASSERT_EQ(0, std::strcmp("OCO", p.events));
    FT_ASSERT(p.identifier && p.identifier != id && std::strcmp(p.identifier, id) == 0);
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}

// CDI-33
FT_TEST(test_cmp_diagnostic_literal_percent)
{
    diagnostic_sink p;
    const char *text = "100% %d %s %%";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_syslog_open("literal"));
    cmp_syslog_write(text);
    FT_ASSERT_EQ(1, p.writes);
    FT_ASSERT_EQ(0, std::strcmp(text, p.message));
    FT_ASSERT_EQ(FT_TRUE, p.valid);
    return (1);
}
#endif
