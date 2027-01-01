#include "headless.hpp"

int32_t headless_advance(ft_headless_run &run, const uint64_t *held,
    ft_size_t count, ft_headless_step step, void *context) noexcept
{
    if (!run.config.tick_rate || !step || (!held && count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > UINT64_MAX - run.next)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0;
    while (index < count)
    {
        uint64_t input = held[index++];
        ft_simulation_tick tick{run.next,run.config,
            {input, input & ~run.held, run.held & ~input}};
        uint64_t digest = run.digest;
        int32_t status = step(context, tick, digest);
        if (status)
            return (status);
        run.digest = digest;
        run.held = input;
        run.next++;
    }
    return (FT_ERR_SUCCESS);
}
