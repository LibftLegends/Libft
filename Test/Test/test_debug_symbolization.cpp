#include "../test_internal.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Printf/printf.hpp"
#include "../../Modules/Debug/debug.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#if defined(_WIN32) || defined(__linux__)
# include "../../Modules/Compatebility/compatebility_stack_trace.hpp"
#endif
#if defined(_WIN32)
# include <atomic>
# include <thread>
# include <windows.h>
# include "test_cmp_diagnostic_process.hpp"
#endif

#if defined(__linux__)
FT_TEST(test_debug_stack_trace_print_preserves_order_across_batches)
{
    constexpr ft_size_t FRAME_COUNT = CMP_STACK_TRACE_MAX_FRAMES + 3U;
    void *frames[FRAME_COUNT];
    ft_size_t index = 0;
    while (index < FRAME_COUNT)
    {
        frames[index] = reinterpret_cast<void *>(&dbg_print_stack_trace);
        ++index;
    }
    frames[3] = ft_nullptr;

    FILE *output = std::tmpfile();
    FT_ASSERT(output != ft_nullptr);
    cmp_stack_trace_print(output, frames, FRAME_COUNT);
    std::rewind(output);
    ft_size_t expected_index = 0;
    ft_bool ordered = FT_TRUE;
    ft_bool raw = FT_FALSE;
    char expected[64]{};
    (void)pf_snprintf(expected, sizeof(expected), "    #3 %p\n", frames[3]);
    char line[1024];
    while (std::fgets(line, sizeof(line), output) != ft_nullptr)
    {
        if (ft_strncmp(line, "    #", 5U) == 0)
        {
            char prefix[32];
            const int32_t length = std::snprintf(prefix, sizeof(prefix), "    #%zu ",
                ft_platform_cast<std::size_t>(expected_index));
            if (length < 0 || ft_strncmp(line, prefix, static_cast<ft_size_t>(length)) != 0)
                ordered = FT_FALSE;
            if (expected_index == 3U && ft_strcmp(expected, line) == 0)
                raw = FT_TRUE;
            ++expected_index;
        }
    }
    std::fclose(output);
    FT_ASSERT_EQ(FT_TRUE, ordered);
    FT_ASSERT_EQ(FT_TRUE, raw);
    FT_ASSERT_EQ(FRAME_COUNT, expected_index);
    return (1);
}
#endif

FT_TEST(test_debug_symbolize_address_reports_symbol_and_location)
{
    char symbol_buffer[256];
    char location_buffer[256];
    int32_t error_code;

    symbol_buffer[0] = '\0';
    location_buffer[0] = '\0';
    error_code = dbg_symbolize_address(
        reinterpret_cast<const void *>(&dbg_print_stack_trace),
        symbol_buffer, sizeof(symbol_buffer),
        location_buffer, sizeof(location_buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, error_code);
    FT_ASSERT(ft_strstr(symbol_buffer, "dbg_print_stack_trace") != ft_nullptr);
    FT_ASSERT(ft_strstr(location_buffer, "diagnostics_debug.cpp") != ft_nullptr);
    return (1);
}

#if defined(_WIN32)
FT_TEST(test_debug_symbolize_address_reuses_results_with_smaller_buffers)
{
    const void *address = reinterpret_cast<const void *>(&dbg_print_stack_trace);
    char symbol[256];
    char location[256];
    char short_symbol[5];
    char short_location[5];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, dbg_symbolize_address(address, symbol, sizeof(symbol),
        location, sizeof(location)));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, dbg_symbolize_address(address, short_symbol,
        sizeof(short_symbol), short_location, sizeof(short_location)));
    FT_ASSERT_EQ(0, ft_memcmp(symbol, short_symbol, sizeof(short_symbol) - 1U));
    FT_ASSERT_EQ(0, ft_memcmp(location, short_location, sizeof(short_location) - 1U));
    FT_ASSERT_EQ('\0', short_symbol[sizeof(short_symbol) - 1U]);
    FT_ASSERT_EQ('\0', short_location[sizeof(short_location) - 1U]);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, dbg_symbolize_address(address, symbol,
        sizeof(symbol), short_location, sizeof(short_location)));
    return (1);
}

FT_TEST(test_debug_symbolize_address_handles_cached_and_dll_frames_concurrently)
{
    const void *address = reinterpret_cast<const void *>(&dbg_print_stack_trace);
    const auto dll_symbol = GetProcAddress(GetModuleHandleA("kernel32.dll"), "GetCurrentProcessId");
    FT_ASSERT(dll_symbol != ft_nullptr);
    char symbol[256];
    char location[256];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cmp_stack_trace_symbolize_address(address, symbol, sizeof(symbol),
        location, sizeof(location)));
    FT_ASSERT(ft_strstr(symbol, "dbg_print_stack_trace") != ft_nullptr);
    FT_ASSERT(location[0] == '\0' || ft_strstr(location, "diagnostics_debug.cpp") != ft_nullptr);

    std::atomic<uint32_t> failures{0};
    auto read_repeatedly = [&]()
    {
        ft_size_t pass = 0;
        while (pass < 16U)
        {
            char thread_symbol[256];
            char thread_location[256];
            if (cmp_stack_trace_symbolize_address(address, thread_symbol, sizeof(thread_symbol),
                    thread_location, sizeof(thread_location)) != FT_ERR_SUCCESS
                || ft_strcmp(symbol, thread_symbol) != 0 || ft_strcmp(location, thread_location) != 0)
                failures.fetch_add(1U);
            if (cmp_stack_trace_symbolize_address(reinterpret_cast<const void *>(dll_symbol),
                    thread_symbol, sizeof(thread_symbol), thread_location,
                    sizeof(thread_location)) != FT_ERR_SUCCESS
                || thread_symbol[0] == '\0' || ft_strcmp(thread_symbol, "??") == 0)
                failures.fetch_add(1U);
            ++pass;
        }
        return ;
    };
    std::thread first(read_repeatedly);
    std::thread second(read_repeatedly);
    first.join();
    second.join();
    FT_ASSERT_EQ(0U, failures.load());
    FT_ASSERT_EQ(0, run_diagnostic_fixture(L"2"));
    return (1);
}
#endif
