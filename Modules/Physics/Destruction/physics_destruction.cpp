#include "destruction.hpp"

int32_t damage_terrain(ft_breakable &part, uint32_t amount,
    ft_break_action remove, void *context) noexcept
{
    if (!amount || !part.id || !remove)
        return (FT_ERR_INVALID_ARGUMENT);
    if (!part.durability)
        return (FT_ERR_NOT_FOUND);
    if (amount < part.durability)
    {
        part.durability -= amount;
        return (FT_ERR_SUCCESS);
    }
    int32_t status = remove(context, part);
    if (status == FT_ERR_SUCCESS)
        part.durability = 0;
    return (status);
}
