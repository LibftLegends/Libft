#include "../../Modules/Engine/Simulation/simulation.hpp"
#include <iostream>

static int32_t count_updates(void *context, const ft_simulation_tick &tick) noexcept
{
    uint64_t *count = static_cast<uint64_t *>(context);

    if (tick.index != *count)
        return (FT_ERR_INVALID_STATE);
    (*count)++;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    uint32_t rate;
    uint64_t elapsed;
    uint64_t limit;
    uint64_t ticks;
    uint64_t debt;
    uint64_t fraction;
    uint64_t count = 0U;
    uint64_t cases = 0U;
    uint32_t overflow;
    int32_t expected;
    ft_simulation_snapshot snapshot = {};

    callbacks.update = count_updates;
    while (std::cin >> rate >> elapsed >> limit >> ticks >> debt >> fraction >> overflow)
    {
        if (rate != 0U)
        {
            count = 0U;
            if (simulation.destroy() != FT_ERR_SUCCESS
                || simulation.initialize({rate, 0U, 0U}, callbacks, &count) != FT_ERR_SUCCESS)
                return (2);
        }
        cases++;
        expected = FT_ERR_SUCCESS;
        if (overflow != 0U)
            expected = FT_ERR_OUT_OF_RANGE;
        if (simulation.advance(elapsed, limit) != expected
            || simulation.capture(snapshot) != FT_ERR_SUCCESS
            || snapshot.pending_ticks != debt || snapshot.fraction != fraction
            || snapshot.next.index != ticks || count != ticks)
        {
            std::cerr << "Mismatch at case " << cases << std::endl;
            return (3);
        }
    }
    if (!std::cin.eof() || cases != 58000U)
    {
        std::cerr << "Incomplete timing stream after " << cases << " cases" << std::endl;
        return (4);
    }
    std::cout << cases << " clock checks passed" << std::endl;
    return (simulation.destroy());
}
