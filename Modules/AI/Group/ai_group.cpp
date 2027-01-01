#include "group.hpp"

int32_t ai_formation(const ft_ai_member *members, ft_size_t count,
    int32_t x, int32_t y, int32_t facing, ft_ai_destination *targets) noexcept
{
    if (!members || !targets || (facing != 1 && facing != -1))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_ai_member *leader = nullptr;
    ft_size_t index = 0;
    while (index < count)
    {
        const ft_ai_member &member = members[index++];
        if (!member.id || member.available > 1)
            return (FT_ERR_INVALID_ARGUMENT);
        if (member.available && (!leader || member.leadership > leader->leadership
            || (member.leadership == leader->leadership && member.id < leader->id)))
            leader = &member;
    }
    if (!leader)
        return (FT_ERR_NOT_FOUND);
    index = 0;
    while (index < count)
    {
        const ft_ai_member &member = members[index++];
        if (!member.available || &member == leader)
            continue;
        int64_t horizontal = x + static_cast<int64_t>(member.offset_x) * facing;
        int64_t vertical = static_cast<int64_t>(y) + member.offset_y;
        if (horizontal < INT32_MIN || horizontal > INT32_MAX
            || vertical < INT32_MIN || vertical > INT32_MAX)
            return (FT_ERR_OUT_OF_RANGE);
    }
    index = 0;
    while (index < count)
    {
        const ft_ai_member &member = members[index];
        if (!member.available)
            targets[index] = {};
        else if (&member == leader)
            targets[index] = {leader->id, x, y};
        else
            targets[index] = {leader->id,
                static_cast<int32_t>(x + static_cast<int64_t>(member.offset_x) * facing),
                y + member.offset_y};
        index++;
    }
    return (FT_ERR_SUCCESS);
}
