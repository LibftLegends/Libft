#include "../../Examples/sprite_crowd/population.hpp"
#include <cstdio>

static ft_bool same_actor(const actor_stats &left, const actor_stats &right)
{
    return (left.id == right.id && left.position_x == right.position_x
        && left.position_y == right.position_y && left.velocity_x == right.velocity_x
        && left.velocity_y == right.velocity_y && left.health == right.health
        && left.energy == right.energy && left.cooldown == right.cooldown
        && left.attacks == right.attacks);
}

static ft_bool valid_actor(const actor_stats &actor, uint32_t index)
{
    const int32_t origin_x = static_cast<int32_t>(index % 125U) * 15 + 20;
    const int32_t origin_y = static_cast<int32_t>(index / 125U) * 13 + 19;

    return (actor.id == index + 1U && actor.position_x >= origin_x
        && actor.position_x <= origin_x + 6 && actor.position_y >= origin_y
        && actor.position_y <= origin_y + 4 && actor.health >= 1U
        && actor.health <= 100U && actor.energy <= 60U && actor.cooldown <= 30U);
}

static int32_t check_population()
{
    static population first;
    static population second;
    ft_simulation single;
    ft_simulation grouped;
    ft_simulation_callbacks callbacks = {};
    constexpr uint32_t CHANGED = 5719U;

    callbacks.update = population_update;
    if (population_prepare(first, 0U) != FT_ERR_SUCCESS
        || population_prepare(first, CROWD_LIMIT + 1U) != FT_ERR_INVALID_ARGUMENT
        || first.count != 0U || population_prepare(first, CROWD_LIMIT) != FT_ERR_SUCCESS
        || population_prepare(second, CROWD_LIMIT) != FT_ERR_SUCCESS
        || single.initialize({60U, 0U, 1U}, callbacks, &first) != FT_ERR_SUCCESS
        || grouped.initialize({60U, 0U, 1U}, callbacks, &second) != FT_ERR_SUCCESS)
        return (1);
    first.actors[CHANGED].health = 100U;
    first.actors[CHANGED].energy = 19U;
    first.actors[CHANGED].cooldown = 1U;
    if (single.step() != FT_ERR_SUCCESS || first.actors[CHANGED].health != 1U
        || first.actors[CHANGED].energy != 0U || first.actors[CHANGED].attacks != 1U
        || first.actors[CHANGED].cooldown != 10U + (CHANGED + 1U) % 21U)
        return (2);
    uint32_t group = 0U;

    while (group < 100U)
    {
        if (grouped.advance(100000000U, 6U) != FT_ERR_SUCCESS)
            return (3);
        while (single.completed_ticks() < grouped.completed_ticks())
        {
            if (single.step() != FT_ERR_SUCCESS)
                return (4);
        }
        uint32_t index = 0U;

        while (index < CROWD_LIMIT)
        {
            if (!valid_actor(first.actors[index], index)
                || (index != CHANGED && !same_actor(first.actors[index], second.actors[index]))
                || (group > 10U && first.actors[index].attacks == 0U))
                return (5);
            ++index;
        }
        ++group;
    }
    if (single.completed_ticks() != 600U || grouped.completed_ticks() != 600U)
        return (6);
    return (0);
}

int main()
{
    const int32_t status = check_population();

    if (status != 0)
        std::fprintf(stderr, "Crowd simulation check failed at step %d\n", status);
    return (status);
}
