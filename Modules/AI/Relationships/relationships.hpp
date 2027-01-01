#ifndef FT_AI_RELATIONSHIPS_HPP
# define FT_AI_RELATIONSHIPS_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ai_bond
{
    uint64_t subject;
    int32_t trust;
    int32_t hostility;
    int32_t loyalty;
    int32_t reputation;
};

int32_t ai_influence(ft_ai_bond *bonds, ft_size_t count, ft_ai_bond change,
    ft_size_t &index) noexcept;

#endif
