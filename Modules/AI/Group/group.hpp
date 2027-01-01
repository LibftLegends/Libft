#ifndef FT_AI_GROUP_HPP
# define FT_AI_GROUP_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ai_member
{
    uint64_t id;
    int32_t leadership;
    int32_t offset_x;
    int32_t offset_y;
    ft_bool available;
};

struct ft_ai_destination
{
    uint64_t leader;
    int32_t x;
    int32_t y;
};

int32_t ai_formation(const ft_ai_member *members, ft_size_t count,
    int32_t x, int32_t y, int32_t facing, ft_ai_destination *targets) noexcept;

#endif
