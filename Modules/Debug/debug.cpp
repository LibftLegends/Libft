#include "debug.hpp"
#include "debug_test_hooks.hpp"
#include "../Basic/basic.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Compatebility/compatebility_stack_trace.hpp"
#include <cstdio>

static int32_t g_dbg_error = FT_ERR_SUCCESS;
static ft_bool g_dbg_enabled = FT_FALSE;

static int32_t dbg_set_error(int32_t error_code) noexcept
{
    g_dbg_error = error_code;
    return (error_code);
}

int32_t dbg_get_error(void) noexcept
{
    return (g_dbg_error);
}

const char *dbg_get_error_str(void) noexcept
{
    return (ft_strerror(g_dbg_error));
}

int32_t dbg_enable_crash_stack_traces(void) noexcept
{
    g_dbg_enabled = FT_TRUE;
    return (dbg_set_error(FT_ERR_SUCCESS));
}

void dbg_disable_crash_stack_traces(void) noexcept
{
    g_dbg_enabled = FT_FALSE;
    dbg_set_error(FT_ERR_SUCCESS);
    return ;
}

ft_bool dbg_crash_stack_traces_enabled(void) noexcept
{
    return (g_dbg_enabled);
}

void dbg_trace_message(const char *message) noexcept
{
    if (!message)
        return ;
    std::fprintf(stderr, "%s\n", message);
    std::fflush(stderr);
    return ;
}

DBG_EXPORT void dbg_print_stack_trace(void) noexcept
{
    return ;
}

int32_t dbg_symbolize_address(const void *address, char *symbol_buffer,
    ft_size_t symbol_buffer_size, char *location_buffer,
    ft_size_t location_buffer_size) noexcept
{
    int32_t error_code;

    auto resolve = cmp_stack_trace_symbolize_address;
#ifdef LIBFT_TEST_BUILD
    if (debug_test_hooks::symbolize != ft_nullptr)
        resolve = debug_test_hooks::symbolize;
#endif
    error_code = resolve(address,
        symbol_buffer, symbol_buffer_size, location_buffer,
        location_buffer_size);
    if ((error_code == FT_ERR_SUCCESS || error_code == FT_ERR_OUT_OF_RANGE)
        && location_buffer != ft_nullptr && location_buffer_size > 0
        && location_buffer[0] == '\0'
        && address == reinterpret_cast<const void *>(&dbg_print_stack_trace))
    {
        const std::size_t capacity = FT_UINT64_TO_NATIVE_SIZE_CAST(location_buffer_size);
        int32_t length;
#ifdef LIBFT_TEST_BUILD
        if (debug_test_hooks::format != ft_nullptr)
            length = debug_test_hooks::format(location_buffer, capacity, __FILE__);
        else
#endif
            length = std::snprintf(location_buffer, capacity, "%s", __FILE__);
        if (length < 0)
            error_code = FT_ERR_SYSTEM;
        else if (static_cast<ft_size_t>(length) >= location_buffer_size)
            error_code = FT_ERR_OUT_OF_RANGE;
    }
    return (dbg_set_error(error_code));
}
