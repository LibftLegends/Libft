#include "population.hpp"

int32_t population_prepare(population &world, uint32_t count) noexcept
{
    if (count > CROWD_LIMIT)
        return (FT_ERR_INVALID_ARGUMENT);
    world.count = count;
    uint32_t index = 0U;

    while (index < count)
    {
        const int32_t column = static_cast<int32_t>(index % 125U);
        const int32_t row = static_cast<int32_t>(index / 125U);
        actor_stats &actor = world.actors[index];

        actor = {index + 1U, column * 15 + 20 + row % 7, row * 13 + 19 + column % 5,
            1, 1, 1U + index % 100U, index % 61U, index % 17U, 0U};
        if (index % 2U == 0U)
            actor.velocity_x = -1;
        if (index % 7U < 3U)
            actor.velocity_y = -1;
        ++index;
    }
    return (FT_ERR_SUCCESS);
}

static void bounce(int32_t &position, int32_t &velocity, int32_t origin, int32_t range) noexcept
{
    if (position + velocity < origin || position + velocity > origin + range)
        velocity = -velocity;
    position += velocity;
    return ;
}

int32_t population_update(void *context, const ft_simulation_tick &) noexcept
{
    population &world = *static_cast<population *>(context);
    uint32_t index = 0U;

    while (index < world.count)
    {
        actor_stats &actor = world.actors[index];
        const int32_t column = static_cast<int32_t>(index % 125U);
        const int32_t row = static_cast<int32_t>(index / 125U);

        bounce(actor.position_x, actor.velocity_x, column * 15 + 20, 6);
        bounce(actor.position_y, actor.velocity_y, row * 13 + 19, 4);
        if (actor.cooldown != 0U)
            --actor.cooldown;
        if (actor.energy < 60U)
            ++actor.energy;
        if (actor.cooldown == 0U && actor.energy >= 20U)
        {
            actor.energy -= 20U;
            actor.cooldown = 10U + actor.id % 21U;
            ++actor.attacks;
            actor.health = actor.health % 100U + 1U;
        }
        ++index;
    }
    return (FT_ERR_SUCCESS);
}
