#include "combat2d.hpp"
#include <algorithm>
#include <cmath>

void combat2d_tick(ft_fighter &target) noexcept
{
    if (target.invulnerable)
        --target.invulnerable;
    return ;
}

int32_t combat2d_hit(ft_fighter &target, const ft_strike &attack, ft_hit_result &hit) noexcept
{
    if (!box2d_valid(target.hurtbox) || !box2d_valid(attack.hitbox) || !attack.id
        || !attack.damage || !std::isfinite(attack.knockback_x) || !std::isfinite(attack.knockback_y))
        return (FT_ERR_INVALID_ARGUMENT);
    hit = {};
    if (!target.health || target.invulnerable || target.last_attack == attack.id
        || !box2d_overlap(target.hurtbox, attack.hitbox))
        return (FT_ERR_SUCCESS);
    hit.damage = (std::min)(attack.damage, target.health);
    target.health -= hit.damage;
    hit.defeated = !target.health;
    target.invulnerable = attack.immunity;
    target.last_attack = attack.id;
    target.vx = attack.knockback_x;
    target.vy = attack.knockback_y;
    return (FT_ERR_SUCCESS);
}
