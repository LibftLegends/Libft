#include "../test_internal.hpp"
#include "../../Modules/Debug/debug.hpp"
#include "../../Modules/Debug/debug_test_hooks.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <cstring>

static const void *debug_address()
{
    return (reinterpret_cast<const void *>(&dbg_print_stack_trace));
}

static int32_t debug_seed_error()
{
    char symbol[8]{};
    char location[8]{};

    return (dbg_symbolize_address(ft_nullptr, symbol, sizeof(symbol), location, sizeof(location)));
}

// DB-Q01
FT_TEST(test_debug_enable_resets_error)
{
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_FALSE, dbg_crash_stack_traces_enabled());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, dbg_get_error());
    const int32_t result = dbg_enable_crash_stack_traces();
    const ft_bool enabled = dbg_crash_stack_traces_enabled();
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    return (1);
}

// DB-Q02
FT_TEST(test_debug_enable_twice_resets_error)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dbg_enable_crash_stack_traces());
    FT_ASSERT_EQ(FT_TRUE, dbg_crash_stack_traces_enabled());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, dbg_get_error());
    const int32_t result = dbg_enable_crash_stack_traces();
    const ft_bool enabled = dbg_crash_stack_traces_enabled();
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    FT_ASSERT_EQ(FT_TRUE, enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    return (1);
}

// DB-Q03
FT_TEST(test_debug_disable_resets_error)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dbg_enable_crash_stack_traces());
    FT_ASSERT_EQ(FT_TRUE, dbg_crash_stack_traces_enabled());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, dbg_get_error());
    dbg_disable_crash_stack_traces();
    const ft_bool enabled = dbg_crash_stack_traces_enabled();
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    return (1);
}

// DB-Q04
FT_TEST(test_debug_disable_twice_resets_error)
{
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_FALSE, dbg_crash_stack_traces_enabled());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, dbg_get_error());
    dbg_disable_crash_stack_traces();
    const ft_bool enabled = dbg_crash_stack_traces_enabled();
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_FALSE, enabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error);
    return (1);
}

// DB-Q05
FT_TEST(test_debug_symbolize_null_address)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(ft_nullptr, symbol, sizeof(symbol),
        location, sizeof(location));
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, error);
    const char original_symbol[1024] = "symbol";
    const char original_location[1024] = "location";
    FT_ASSERT_EQ(0, std::memcmp(symbol, original_symbol, sizeof(symbol)));
    FT_ASSERT_EQ(0, std::memcmp(location, original_location, sizeof(location)));
    return (1);
}

// DB-Q06
FT_TEST(test_debug_symbolize_null_symbol)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), ft_nullptr, sizeof(symbol),
        location, sizeof(location));
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, error);
    const char original_symbol[1024] = "symbol";
    const char original_location[1024] = "location";
    FT_ASSERT_EQ(0, std::memcmp(symbol, original_symbol, sizeof(symbol)));
    FT_ASSERT_EQ(0, std::memcmp(location, original_location, sizeof(location)));
    return (1);
}

// DB-Q07
FT_TEST(test_debug_symbolize_null_location)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), symbol, sizeof(symbol),
        ft_nullptr, sizeof(location));
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, error);
    const char original_symbol[1024] = "symbol";
    const char original_location[1024] = "location";
    FT_ASSERT_EQ(0, std::memcmp(symbol, original_symbol, sizeof(symbol)));
    FT_ASSERT_EQ(0, std::memcmp(location, original_location, sizeof(location)));
    return (1);
}

// DB-Q08
FT_TEST(test_debug_symbolize_zero_symbol_capacity)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), symbol, 0U,
        location, sizeof(location));
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, error);
    const char original_symbol[1024] = "symbol";
    const char original_location[1024] = "location";
    FT_ASSERT_EQ(0, std::memcmp(symbol, original_symbol, sizeof(symbol)));
    FT_ASSERT_EQ(0, std::memcmp(location, original_location, sizeof(location)));
    return (1);
}

// DB-Q09
FT_TEST(test_debug_symbolize_zero_location_capacity)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), symbol, sizeof(symbol),
        location, 0U);
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, error);
    const char original_symbol[1024] = "symbol";
    const char original_location[1024] = "location";
    FT_ASSERT_EQ(0, std::memcmp(symbol, original_symbol, sizeof(symbol)));
    FT_ASSERT_EQ(0, std::memcmp(location, original_location, sizeof(location)));
    return (1);
}

// DB-Q10
FT_TEST(test_debug_symbolize_one_byte_symbol)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), symbol, 1U,
        location, sizeof(location));
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ('\0', symbol[0]);
    FT_ASSERT_EQ('y', symbol[1]);
    return (1);
}

// DB-Q11
FT_TEST(test_debug_symbolize_one_byte_location)
{
    char symbol[1024] = "symbol";
    char location[1024] = "location";
    const int32_t result = dbg_symbolize_address(debug_address(), symbol, sizeof(symbol),
        location, 1U);
    const int32_t error = dbg_get_error();

    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(result, error);
    FT_ASSERT_EQ('\0', location[0]);
    FT_ASSERT_EQ('o', location[1]);
    return (1);
}

// DB-Q12
FT_TEST(test_debug_last_error_after_invalid_address)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    return (1);
}

// DB-Q13
FT_TEST(test_debug_error_string_after_invalid_address)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    const int32_t comparison = ft_strcmp(dbg_get_error_str(), ft_strerror(FT_ERR_INVALID_ARGUMENT));
    const int32_t error = dbg_get_error();
    dbg_disable_crash_stack_traces();
    FT_ASSERT_EQ(0, comparison);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, error);
    return (1);
}

// DB-S07
FT_TEST(test_debug_success_replaces_previous_error)
{
    char symbol[1024]{};
    char location[1024]{};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, debug_seed_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, dbg_get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dbg_symbolize_address(debug_address(), symbol, sizeof(symbol),
        location, sizeof(location)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dbg_get_error());
    FT_ASSERT_EQ(0, ft_strcmp(dbg_get_error_str(), ft_strerror(FT_ERR_SUCCESS)));
    return (1);
}
