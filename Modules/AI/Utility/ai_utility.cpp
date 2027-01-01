#include "utility.hpp"

struct ai_scoring
{
    ft_ai_needs needs;
    const ft_ai_option *options;
};

static int32_t evaluate_need(void *context, ft_size_t index, ft_ai_utility &score) noexcept
{
    const ai_scoring &input = *static_cast<const ai_scoring *>(context);
    const ft_ai_option &option = input.options[index];
    if (!option.available)
        return (FT_ERR_SUCCESS);
    const ft_ai_needs &weights = option.weights;
    int64_t value = option.base + static_cast<int64_t>(weights.hunger) * input.needs.hunger
        + static_cast<int64_t>(weights.fatigue) * input.needs.fatigue
        + static_cast<int64_t>(weights.danger) * input.needs.danger
        + static_cast<int64_t>(weights.exposure) * input.needs.exposure;
    if (value < INT32_MIN || value > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    score = {static_cast<int32_t>(value), option.available};
    return (FT_ERR_SUCCESS);
}

int32_t ai_prioritize(ft_ai_needs needs, const ft_ai_option *options, ft_size_t count,
    ft_size_t current, uint32_t margin, ft_ai_choice &choice) noexcept
{
    if (!options || ai_advance_needs(needs, {}, 0) != FT_ERR_SUCCESS)
        return (FT_ERR_INVALID_ARGUMENT);
    ai_scoring scoring{needs, options};
    return (ai_decide(count, evaluate_need, &scoring, current, margin, choice));
}
