#include "ability.hpp"

int32_t game_unlock(ft_ability &ability, uint64_t flags, uint32_t &points) noexcept
{
    if (ability.required & ability.blocked)
        return (FT_ERR_INVALID_ARGUMENT);
    if (ability.unlocked)
        return (FT_ERR_ALREADY_EXISTS);
    if ((flags & ability.required) != ability.required || (flags & ability.blocked)
        || points < ability.cost)
        return (FT_ERR_INVALID_OPERATION);
    points -= ability.cost;
    ability.unlocked = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

int32_t game_activate(ft_ability &ability, uint64_t tick) noexcept
{
    if (!ability.unlocked || tick < ability.ready)
        return (FT_ERR_INVALID_OPERATION);
    if (!ability.charges)
        return (FT_ERR_EMPTY);
    if (ability.cooldown > UINT64_MAX - tick)
        return (FT_ERR_OUT_OF_RANGE);
    ability.charges--;
    ability.ready = tick + ability.cooldown;
    return (FT_ERR_SUCCESS);
}
