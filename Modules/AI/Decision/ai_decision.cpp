#include "decision.hpp"

int32_t ai_decide(ft_size_t count, ft_ai_evaluate evaluate, void *context,
    ft_size_t current, uint32_t margin, ft_ai_choice &output) noexcept
{
    if (count != 0U && evaluate == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (current != SIZE_MAX && current >= count)
        return (FT_ERR_OUT_OF_RANGE);
    ft_ai_choice best;
    ft_ai_utility incumbent;
    ft_size_t index = 0U;
    while (index < count)
    {
        ft_ai_utility utility;
        const int32_t status = evaluate(context, index, utility);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (utility.available != FT_FALSE && utility.available != FT_TRUE)
            return (FT_ERR_INVALID_ARGUMENT);
        if (index == current)
            incumbent = utility;
        if (utility.available && (best.index == SIZE_MAX || utility.score > best.score))
            best = {index, utility.score};
        ++index;
    }
    if (best.index == SIZE_MAX)
        return (FT_ERR_NOT_FOUND);
    if (incumbent.available && static_cast<int64_t>(best.score) - incumbent.score <= margin)
        best = {current, incumbent.score};
    output = best;
    return (FT_ERR_SUCCESS);
}
