#include "../../Modules/Engine/Prefab/prefab.hpp"
#include <cstdio>

constexpr uint64_t SCOUT = 41U;
constexpr uint64_t HEALTH = 1U;
constexpr uint64_t SPEED = 2U;
constexpr uint64_t POSITION = 3U;
constexpr ft_prefab_field DEFAULTS[] = {
    {HEALTH, 30, 1, 100},
    {SPEED, 3, -10, 10},
    {POSITION, 0, -1000, 1000}
};
constexpr ft_prefab_definition PATROL = {SCOUT, 1U, 0U, DEFAULTS, 3U};

struct actor
{
    int64_t health;
    int64_t speed;
    int64_t position;
};

static int32_t spawn(ft_entity_registry &entities, actor (&actors)[2],
    const ft_prefab_request &request, ft_entity_handle &handle) noexcept
{
    ft_prefab_instance instance = {};
    const int32_t status = engine_spawn_prefab(entities, PATROL, request, instance);

    if (status != FT_ERR_SUCCESS)
        return (status);
    // The game owns these slots. The definition fixes the order for revision 1.
    actors[instance.entity.index] = {instance.values[0].value,
        instance.values[1].value, instance.values[2].value};
    handle = instance.entity;
    return (FT_ERR_SUCCESS);
}

static int32_t move_actor(void *context, uint64_t, ft_entity_handle handle) noexcept
{
    actor &current = static_cast<actor *>(context)[handle.index];

    current.position += current.speed;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_entity_registry entities;
    actor actors[2] = {};
    ft_entity_handle scout = {};
    ft_entity_handle captain = {};
    const ft_prefab_value changes[] = {{POSITION, 12}, {HEALTH, 80}, {SPEED, -2}};

    if (entities.initialize(2U) != FT_ERR_SUCCESS
        || spawn(entities, actors, {100U, 1U, nullptr, 0U}, scout) != FT_ERR_SUCCESS
        || spawn(entities, actors, {101U, 1U, changes, 3U}, captain) != FT_ERR_SUCCESS
        || entities.visit(move_actor, actors) != FT_ERR_SUCCESS)
        return (1);
    if (actors[scout.index].position != 3 || actors[scout.index].health != 30
        || actors[captain.index].position != 10 || actors[captain.index].health != 80)
        return (1);
    actors[captain.index].health = 0;
    if (entities.defer_remove(captain) != FT_ERR_SUCCESS || entities.commit() != FT_ERR_SUCCESS)
        return (1);
    ft_entity_handle recruit = {};
    uint64_t id = 0U;

    if (spawn(entities, actors, {102U, 1U, nullptr, 0U}, recruit) != FT_ERR_SUCCESS
        || entities.resolve(captain, id) != FT_ERR_NOT_FOUND
        || actors[recruit.index].health != 30 || actors[recruit.index].position != 0
        || actors[scout.index].position != 3)
        return (1);
    std::puts("Two patrol variants moved. The replacement inherited only the defaults.");
    return (0);
}
