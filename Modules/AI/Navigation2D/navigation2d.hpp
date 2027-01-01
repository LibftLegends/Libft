#ifndef FT_AI_NAVIGATION2D_HPP
# define FT_AI_NAVIGATION2D_HPP

#include "../../Core/Errno/errno.hpp"


enum ft_traversal : uint32_t
{
    FT_WALK = 1, FT_JUMP = 2, FT_CLIMB = 4, FT_DROP = 8
};

struct ft_platform_link
{
    ft_size_t from;
    ft_size_t to;
    uint32_t action;
    uint32_t ticks;
};

struct ft_route_cost
{
    uint64_t ticks;
    ft_size_t first;
    ft_bool visited;
};

int32_t ai_platform_route(const ft_platform_link *links, ft_size_t count,
    ft_route_cost *scratch, ft_size_t nodes, ft_size_t start, ft_size_t goal,
    uint32_t abilities, ft_route_cost &result) noexcept;

#endif
