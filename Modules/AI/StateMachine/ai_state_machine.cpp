#include "state_machine.hpp"

int32_t ai_transition(uint32_t state, uint32_t event, const ft_ai_rule *rules,
    ft_size_t count, void *context, uint32_t &next) noexcept
{
    if (count != 0U && rules == nullptr)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_ai_rule))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < count)
    {
        const ft_ai_rule rule = rules[index++];
        if (rule.edge.from != state || rule.edge.event != event)
            continue ;
        if (rule.guard)
        {
            ft_bool allowed = FT_FALSE;
            const int32_t status = rule.guard(context, rule.edge, allowed);
            if (status != FT_ERR_SUCCESS)
                return (status);
            if (allowed == FT_FALSE)
                continue ;
            if (allowed != FT_TRUE)
                return (FT_ERR_INVALID_ARGUMENT);
        }
        if (rule.action)
        {
            const int32_t status = rule.action(context, rule.edge);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
        next = rule.edge.to;
        return (FT_ERR_SUCCESS);
    }
    return (FT_ERR_NOT_FOUND);
}
