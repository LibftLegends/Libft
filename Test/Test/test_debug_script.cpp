#include "../test_internal.hpp"
#include "../../Modules/Debug/debug.hpp"
#include "../../Modules/Debug/debug_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static const void *debug_address()
{
    return (reinterpret_cast<const void *>(&dbg_print_stack_trace));
}

struct debug_script
{
    int32_t calls;
    int32_t formats;
    const void *address;
    char *symbol;
    char *location;
    ft_size_t symbol_size;
    ft_size_t location_size;
    int32_t status;
    const char *path;
};

static thread_local debug_script g_script;

static int32_t debug_lookup(const void *address, char *symbol, ft_size_t symbol_size,
    char *location, ft_size_t location_size)
{
    g_script.calls++;
    g_script.address = address;
    g_script.symbol = symbol;
    g_script.location = location;
    g_script.symbol_size = symbol_size;
    g_script.location_size = location_size;
    std::snprintf(symbol, FT_UINT64_TO_NATIVE_SIZE_CAST(symbol_size), "%s", "fixture");
    std::snprintf(location, FT_UINT64_TO_NATIVE_SIZE_CAST(location_size), "%s", g_script.path);
    return (g_script.status);
}

static int32_t debug_format_failure(char *, std::size_t, const char *)
{
    g_script.formats++;
    return (-1);
}

static int32_t debug_check_lookup(const void *address, int32_t status, const char *path,
    ft_bool fail_format, ft_bool expect_fallback)
{
    char symbol[32]{};
    char location[1024]{};
    const ft_bool enabled = dbg_crash_stack_traces_enabled();
    ft_size_t capacity = sizeof(symbol);
    int32_t expected = status;

    dbg_disable_crash_stack_traces();
    g_script = {};
    g_script.status = status;
    g_script.path = path;
    debug_test_hooks::symbolize = debug_lookup;
    if (status == FT_ERR_OUT_OF_RANGE)
        capacity = 4U;
    if (fail_format)
    {
        debug_test_hooks::format = debug_format_failure;
        expected = FT_ERR_SYSTEM;
    }
    const int32_t result = dbg_symbolize_address(address, symbol, capacity, location, sizeof(location));
    const int32_t error = dbg_get_error();
    debug_test_hooks::symbolize = ft_nullptr;
    debug_test_hooks::format = ft_nullptr;
    if (enabled)
        (void)dbg_enable_crash_stack_traces();
    else
        dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(1, g_script.calls);
    FT_ASSERT(g_script.address == address);
    FT_ASSERT(g_script.symbol == symbol && g_script.location == location);
    FT_ASSERT_EQ(capacity, g_script.symbol_size);
    FT_ASSERT_EQ(sizeof(location), g_script.location_size);
    FT_ASSERT_EQ(expected, result);
    FT_ASSERT_EQ(expected, error);
    if (fail_format)
        FT_ASSERT_EQ(1, g_script.formats);
    if (status == FT_ERR_OUT_OF_RANGE)
        FT_ASSERT_EQ(0, std::memcmp(symbol, "fix", 4U));
    else
        FT_ASSERT_EQ(0, std::memcmp(symbol, "fixture", 8U));
    FT_ASSERT(std::memchr(location, 0, sizeof(location)) != ft_nullptr);
    if (expect_fallback)
    {
        const char *base = location;
        const char *cursor = location;
        while (*cursor != '\0')
        {
            if (*cursor == '/' || *cursor == '\\')
                base = cursor + 1;
            cursor++;
        }
        FT_ASSERT_EQ(0, ft_strcmp(base, "diagnostics_debug.cpp"));
    }
    else
        FT_ASSERT_EQ(0, ft_strcmp(location, path));
    return (1);
}

// DB-S01
FT_TEST(test_debug_empty_location_fallback)
{
    return (debug_check_lookup(debug_address(),
        FT_ERR_SUCCESS, "", FT_FALSE, FT_TRUE));
}

// DB-S02
FT_TEST(test_debug_truncated_symbol_fallback)
{
    return (debug_check_lookup(debug_address(),
        FT_ERR_OUT_OF_RANGE, "", FT_FALSE, FT_TRUE));
}

// DB-S03
FT_TEST(test_debug_system_error_no_fallback)
{
    return (debug_check_lookup(debug_address(),
        FT_ERR_SYSTEM, "", FT_FALSE, FT_FALSE));
}

// DB-S04
FT_TEST(test_debug_native_location_has_priority)
{
    return (debug_check_lookup(debug_address(),
        FT_ERR_SUCCESS, "native.cpp:42", FT_FALSE, FT_FALSE));
}

// DB-S05
FT_TEST(test_debug_other_address_no_fallback)
{
    return (debug_check_lookup(reinterpret_cast<const void *>(&dbg_get_error),
        FT_ERR_SUCCESS, "", FT_FALSE, FT_FALSE));
}

// DB-S06
FT_TEST(test_debug_formatter_failure)
{
    return (debug_check_lookup(debug_address(),
        FT_ERR_SUCCESS, "", FT_TRUE, FT_FALSE));
}
