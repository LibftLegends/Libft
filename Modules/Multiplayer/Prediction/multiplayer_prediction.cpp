#include "prediction.hpp"

int32_t prediction_reconcile(const ft_replica &confirmed, const ft_predicted_input *history,
    ft_size_t count, ft_predict_step step, void *context, ft_replica &output) noexcept
{
    if (!confirmed.id || !confirmed.tick || (!history && count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_predicted_input))
        return (FT_ERR_OUT_OF_RANGE);
    uint64_t last = 0U;
    uint64_t expected = confirmed.tick;
    ft_size_t index = 0U;
    ft_size_t first = 0U;
    while (index < count)
    {
        const uint64_t tick = history[index++].tick;
        if (tick <= last)
            return (FT_ERR_INVALID_ARGUMENT);
        last = tick;
        if (tick <= confirmed.tick)
            first = index;
        else
        {
            if (tick - expected != 1U)
                return (FT_ERR_INVALID_STATE);
            expected = tick;
        }
    }
    if (first < count && !step)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_replica next = confirmed;
    while (first < count)
    {
        const ft_predicted_input &input = history[first++];
        const int32_t status = step(context, input, next.fields);
        if (status != FT_ERR_SUCCESS)
            return (status);
        next.tick = input.tick;
    }
    output = next;
    return (FT_ERR_SUCCESS);
}
