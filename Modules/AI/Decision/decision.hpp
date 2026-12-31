#ifndef FT_AI_DECISION_HPP
# define FT_AI_DECISION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_ai_utility
{
    int32_t score = 0;
    ft_bool available = FT_FALSE;
};

typedef int32_t (*ft_ai_evaluate)(void *context, ft_size_t index, ft_ai_utility &utility) noexcept;

struct ft_ai_choice
{
    ft_size_t index = SIZE_MAX;
    int32_t score = 0;
};

int32_t ai_decide(ft_size_t count, ft_ai_evaluate evaluate, void *context,
    ft_size_t current, uint32_t margin, ft_ai_choice &output) noexcept;

#endif
