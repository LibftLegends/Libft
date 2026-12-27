#include "../test_internal.hpp"
#include "../../Modules/Printf/printf_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <cstring>
#include <cerrno>
#include "../../Modules/Printf/printf_engine.hpp"
#include <new>
#include <type_traits>

using bounded_formatter = int32_t (*)(char *, ft_size_t, const char *, ...);
static const bounded_formatter format_bounded = pf_snprintf;

// PFE-01
FT_TEST(test_printf_negative_width)
{
    char text[12] = {};
    FT_ASSERT_EQ(6, format_bounded(text, sizeof(text), "[%*d]", -4, 7));
    FT_ASSERT_EQ(0, std::memcmp(text, "[7   ]", 7U));
    return (1);
}

// PFE-02
FT_TEST(test_printf_negative_precision)
{
    char text[12] = {};
    FT_ASSERT_EQ(5, format_bounded(text, sizeof(text), "[%.*s]", -1, "abc"));
    FT_ASSERT_EQ(0, std::memcmp(text, "[abc]", 6U));
    return (1);
}

// PFE-03
FT_TEST(test_printf_positional_negative_width)
{
    char text[12] = {};
    FT_ASSERT_EQ(6, format_bounded(text, sizeof(text), "[%2$*1$d]", -4, 7));
    FT_ASSERT_EQ(0, std::memcmp(text, "[7   ]", 7U));
    return (1);
}

// PFE-04
FT_TEST(test_printf_positional_negative_precision)
{
    char text[12] = {};
    FT_ASSERT_EQ(5, format_bounded(text, sizeof(text), "[%2$.*1$s]", -1, "abc"));
    FT_ASSERT_EQ(0, std::memcmp(text, "[abc]", 6U));
    return (1);
}

// PFE-05
FT_TEST(test_printf_positional_precision)
{
    char text[12] = {};
    FT_ASSERT_EQ(4, format_bounded(text, sizeof(text), "[%2$.*1$s]", 2, "abc"));
    FT_ASSERT_EQ(0, std::memcmp(text, "[ab]", 5U));
    return (1);
}

enum class write_action { accept, reject, no_memory, unexpected, decrement };

struct engine_probe
{
    write_action action;
    ft_size_t count = 7U;
    uint32_t calls = 0U;
    ft_bool exact = FT_FALSE;
};

struct writer_exception {};

static int32_t probe_write(const char *data, ft_size_t bytes, void *context, ft_size_t *count)
{
    engine_probe &probe = *static_cast<engine_probe *>(context);
    ++probe.calls;
    probe.exact = bytes == 3U && std::memcmp(data, "abc", 3U) == 0;
    if (probe.action == write_action::reject)
        return (FT_ERR_IO);
    if (probe.action == write_action::no_memory)
        throw std::bad_alloc();
    if (probe.action == write_action::unexpected)
        throw writer_exception();
    if (probe.action == write_action::decrement)
        --*count;
    else
        *count += bytes;
    return (FT_ERR_SUCCESS);
}

static int32_t invoke_engine(engine_probe &probe, t_pf_engine_write_callback writer,
    ft_size_t *count, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    const int32_t result = pf_engine_format(format, args, writer, &probe, count);
    va_end(args);
    return (result);
}

// PFE-06
FT_TEST(test_printf_engine_unfinished)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, probe_write, &probe.count, "abc%"));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-07
FT_TEST(test_printf_engine_mixed_positions)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, probe_write, &probe.count, "%1$d%d", 1, 2));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-08
FT_TEST(test_printf_engine_null_format)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, probe_write, &probe.count, ft_nullptr));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-09
FT_TEST(test_printf_engine_null_writer)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, ft_nullptr, &probe.count, "abc"));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-10
FT_TEST(test_printf_engine_null_count)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, probe_write, ft_nullptr, "abc"));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-11
FT_TEST(test_printf_engine_empty)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invoke_engine(probe, probe_write, &probe.count, ""));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    return (1);
}

// PFE-12
FT_TEST(test_printf_engine_rejected_literal)
{
    engine_probe probe{write_action::reject};
    FT_ASSERT_EQ(FT_ERR_IO, invoke_engine(probe, probe_write, &probe.count, "abc"));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

// PFE-13
FT_TEST(test_printf_engine_rejected_prefix)
{
    engine_probe probe{write_action::reject};
    FT_ASSERT_EQ(FT_ERR_IO, invoke_engine(probe, probe_write, &probe.count, "abc%d", 5));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

// PFE-14
FT_TEST(test_printf_engine_allocation_exception)
{
    engine_probe probe{write_action::no_memory};
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, invoke_engine(probe, probe_write, &probe.count, "abc"));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

// PFE-15
FT_TEST(test_printf_engine_sentinel_exception)
{
    engine_probe probe{write_action::unexpected};
    FT_ASSERT_EQ(FT_ERR_INTERNAL, invoke_engine(probe, probe_write, &probe.count, "abc"));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(7U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

// PFE-16
FT_TEST(test_printf_engine_decreasing_count)
{
    engine_probe probe{write_action::decrement};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, invoke_engine(probe, probe_write, &probe.count, "abc"));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(6U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

// PFE-17
FT_TEST(test_printf_engine_prior_count)
{
    engine_probe probe{write_action::accept};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, invoke_engine(probe, probe_write, &probe.count, "abc"));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(10U, probe.count);
    FT_ASSERT(probe.exact);
    return (1);
}

template <typename Target>
static int32_t check_store(const char *format)
{
    Target targets[] = {17, -1, 29};
    char text[8] = {};
    FT_ASSERT_EQ(3, format_bounded(text, sizeof(text), format, &targets[1]));
    FT_ASSERT_EQ(0, std::memcmp(text, "abc", 4U));
    FT_ASSERT_EQ(17, targets[0]);
    FT_ASSERT_EQ(3, targets[1]);
    FT_ASSERT_EQ(29, targets[2]);
    return (1);
}

// PFE-18
FT_TEST(test_printf_store_hhn)
{
    FT_ASSERT(check_store<signed char>("abc%hhn"));
    return (1);
}

// PFE-19
FT_TEST(test_printf_store_hn)
{
    FT_ASSERT(check_store<short>("abc%hn"));
    return (1);
}

// PFE-20
FT_TEST(test_printf_store_lln)
{
    FT_ASSERT(check_store<long long>("abc%lln"));
    return (1);
}

// PFE-21
FT_TEST(test_printf_store_zn)
{
    FT_ASSERT(check_store<std::make_signed_t<std::size_t>>("abc%zn"));
    return (1);
}

// PFE-22
FT_TEST(test_printf_store_positional_hhn)
{
    FT_ASSERT(check_store<signed char>("abc%1$hhn"));
    return (1);
}

// PFE-23
FT_TEST(test_printf_store_positional_hn)
{
    FT_ASSERT(check_store<short>("abc%1$hn"));
    return (1);
}

// PFE-24
FT_TEST(test_printf_store_positional_lln)
{
    FT_ASSERT(check_store<long long>("abc%1$lln"));
    return (1);
}

// PFE-25
FT_TEST(test_printf_store_positional_zn)
{
    FT_ASSERT(check_store<std::make_signed_t<std::size_t>>("abc%1$zn"));
    return (1);
}

// PFE-26
FT_TEST(test_printf_store_positional_jn)
{
    FT_ASSERT(check_store<std::intmax_t>("abc%1$jn"));
    return (1);
}

// PFE-27
FT_TEST(test_printf_store_positional_tn)
{
    FT_ASSERT(check_store<std::ptrdiff_t>("abc%1$tn"));
    return (1);
}
