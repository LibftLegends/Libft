#ifndef TEST_AI_DECISION_FIXTURE_HPP
# define TEST_AI_DECISION_FIXTURE_HPP

#include "../../Modules/AI/Decision/decision.hpp"

struct decision_probe
{
    ft_ai_utility options[3] = {{10, FT_TRUE}, {20, FT_TRUE}, {30, FT_TRUE}};
    ft_size_t calls = 0U;
    ft_size_t fail = SIZE_MAX;
    int32_t error = FT_ERR_INVALID_STATE;
};

static int32_t evaluate_choice(void *context, ft_size_t index, ft_ai_utility &utility) noexcept
{
    decision_probe &probe = *static_cast<decision_probe *>(context);

    if (index >= 3U || index != probe.calls || utility.available || utility.score != 0)
        return (FT_ERR_OUT_OF_RANGE);
    ++probe.calls;
    utility = probe.options[index];
    if (index == probe.fail)
        return (probe.error);
    return (FT_ERR_SUCCESS);
}

#endif
