#ifndef FT_AI_UTILITY_HPP
# define FT_AI_UTILITY_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../AI/Needs/needs.hpp"
#include "../../AI/Decision/decision.hpp"

struct ft_ai_option
{
    ft_ai_needs weights;
    int32_t base;
    ft_bool available;
};

int32_t ai_prioritize(ft_ai_needs needs, const ft_ai_option *options, ft_size_t count,
    ft_size_t current, uint32_t margin, ft_ai_choice &choice) noexcept;

#endif
