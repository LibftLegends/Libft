#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include <cstdio>

struct actor_stats
{
    int32_t position;
    int32_t speed;
    uint32_t health;
};

struct world
{
    ft_entity_registry *registry;
    actor_stats actors[2];
};

static int32_t update_actor(void *context, uint64_t, ft_entity_handle handle) noexcept
{
    world &level = *static_cast<world *>(context);
    actor_stats &actor = level.actors[handle.index];

    if (actor.health == 0U)
        return (level.registry->defer_remove(handle));
    actor.position += actor.speed;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_entity_registry registry;
    world level = {&registry, {}};
    ft_entity_handle player = {};
    ft_entity_handle defeated = {};
    ft_entity_handle replacement = {};
    uint64_t stable_id = 0U;

    if (registry.initialize(2U) != FT_ERR_SUCCESS
        || registry.create(10U, player) != FT_ERR_SUCCESS
        || registry.create(20U, defeated) != FT_ERR_SUCCESS)
        return (1);
    level.actors[player.index] = {5, 2, 100U};
    level.actors[defeated.index] = {13, -1, 0U};
    if (registry.visit(update_actor, &level) != FT_ERR_SUCCESS
        || registry.commit() != FT_ERR_SUCCESS
        || registry.create(30U, replacement) != FT_ERR_SUCCESS)
        return (1);
    level.actors[replacement.index] = {0, 1, 50U};
    if (registry.resolve(defeated, stable_id) != FT_ERR_NOT_FOUND
        || registry.resolve(replacement, stable_id) != FT_ERR_SUCCESS
        || stable_id != 30U || level.actors[player.index].position != 7)
        return (1);
    std::puts("Player moved to 7. Actor 30 replaced actor 20. The old handle expired.");
    if (registry.destroy() != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
