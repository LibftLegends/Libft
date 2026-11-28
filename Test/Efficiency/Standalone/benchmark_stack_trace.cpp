#include "../../../Modules/Compatebility/compatebility_stack_trace.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    constexpr ft_size_t PASSES = 24U;
    const void *address = reinterpret_cast<const void *>(&cmp_stack_trace_symbolize_address);
    char symbol[1024];
    char location[1024];
    if (cmp_stack_trace_symbolize_address(address, symbol, sizeof(symbol),
        location, sizeof(location)) != FT_ERR_SUCCESS
        || ft_strstr(symbol, "cmp_stack_trace_symbolize_address") == ft_nullptr
        || ft_strstr(location, "Compatebility_stack_trace") == ft_nullptr)
        return (1);
    ft_size_t index = 0;
    const auto start = std::chrono::steady_clock::now();
    while (index < PASSES)
    {
        if (cmp_stack_trace_symbolize_address(address, symbol, sizeof(symbol),
            location, sizeof(location)) != FT_ERR_SUCCESS)
            return (1);
        ++index;
    }
    const auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("symbolize=%.3f us\n",
        std::chrono::duration<double, std::micro>(elapsed).count() / PASSES);
#if defined(__linux__)
    FILE *output = std::tmpfile();
    if (output == ft_nullptr)
        return (1);
    void *frames[CMP_STACK_TRACE_MAX_FRAMES];
    index = 0;
    while (index < CMP_STACK_TRACE_MAX_FRAMES)
        frames[index++] = const_cast<void *>(address);
    constexpr ft_size_t BATCH_PASSES = 8U;
    index = 0;
    const auto batch_start = std::chrono::steady_clock::now();
    while (index < BATCH_PASSES)
    {
        cmp_stack_trace_print(output, frames, CMP_STACK_TRACE_MAX_FRAMES);
        ++index;
    }
    const auto batch_elapsed = std::chrono::steady_clock::now() - batch_start;
    std::fclose(output);
    std::printf("print-16=%.3f us\n",
        std::chrono::duration<double, std::micro>(batch_elapsed).count() / BATCH_PASSES);
#endif
    return (0);
}
