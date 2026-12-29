#include "../../Modules/Engine/Entity/entity_registry.hpp"
#include <cstdio>

constexpr uint32_t CAPACITY = 61U;
constexpr uint32_t ID_COUNT = 127U;

struct reference_actor
{
    ft_entity_handle handle;
    ft_bool alive;
    ft_bool pending;
    ft_bool seen;
};

static ft_bool matches(ft_entity_handle left, ft_entity_handle right)
{
    return (left.index == right.index && left.generation == right.generation);
}

static int32_t check_visit(void *context, uint64_t stable_id, ft_entity_handle handle) noexcept
{
    if (stable_id == 0U || stable_id > ID_COUNT)
        return (FT_ERR_OUT_OF_RANGE);
    reference_actor &actor = static_cast<reference_actor *>(context)[stable_id - 1U];

    if (!actor.alive || actor.seen || !matches(actor.handle, handle))
        return (FT_ERR_INVALID_STATE);
    actor.seen = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

static ft_bool check_registry(ft_entity_registry &registry, reference_actor *actors)
{
    uint32_t index = 0U;

    if (registry.visit(check_visit, actors) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    while (index < ID_COUNT)
    {
        reference_actor &actor = actors[index];
        ft_entity_handle handle = {};
        uint64_t stable_id = 0U;
        const int32_t found = registry.find(index + 1U, handle);
        const int32_t resolved = registry.resolve(actor.handle, stable_id);

        if (actor.seen != actor.alive)
            return (FT_FALSE);
        if (actor.alive && (found != FT_ERR_SUCCESS || resolved != FT_ERR_SUCCESS
            || stable_id != index + 1U || !matches(handle, actor.handle)))
            return (FT_FALSE);
        if (!actor.alive && (found != FT_ERR_NOT_FOUND || resolved != FT_ERR_NOT_FOUND))
            return (FT_FALSE);
        actor.seen = FT_FALSE;
        ++index;
    }
    return (FT_TRUE);
}

int main()
{
    ft_entity_registry registry;
    reference_actor actors[ID_COUNT] = {};
    uint32_t random_state = 42U;
    uint32_t count = 0U;
    uint32_t step = 0U;

    if (registry.initialize(CAPACITY) != FT_ERR_SUCCESS)
        return (1);
    while (step < 100000U)
    {
        random_state = random_state * 1664525U + 1013904223U;
        const uint32_t command = random_state >> 27U;
        uint32_t index = random_state % ID_COUNT;
        reference_actor &actor = actors[index];

        if (command < 2U)
        {
            if (command == 0U && registry.commit() != FT_ERR_SUCCESS)
                return (1);
            if (command == 1U && registry.cancel() != FT_ERR_SUCCESS)
                return (1);
            index = 0U;
            while (index < ID_COUNT)
            {
                if (actors[index].pending && command == 0U)
                {
                    actors[index].alive = FT_FALSE;
                    --count;
                }
                actors[index++].pending = FT_FALSE;
            }
        }
        else if (command == 2U)
        {
            ft_entity_registry temporary;

            if (temporary.move(registry) != FT_ERR_SUCCESS || registry.move(temporary) != FT_ERR_SUCCESS)
                return (1);
        }
        else if (command < 18U)
        {
            ft_entity_handle handle = {};
            const int32_t status = registry.create(index + 1U, handle);

            if (actor.alive && status != FT_ERR_ALREADY_EXISTS)
                return (1);
            if (!actor.alive && count == CAPACITY && status != FT_ERR_FULL)
                return (1);
            if (!actor.alive && count < CAPACITY)
            {
                if (status != FT_ERR_SUCCESS || handle.index >= CAPACITY || matches(handle, actor.handle))
                    return (1);
                actor.handle = handle;
                actor.alive = FT_TRUE;
                ++count;
            }
        }
        else
        {
            const int32_t status = registry.defer_remove(actor.handle);

            if ((actor.alive && status != FT_ERR_SUCCESS) || (!actor.alive && status != FT_ERR_NOT_FOUND))
                return (1);
            actor.pending = actor.alive;
        }
        if (registry.size() != count || (step % 19U == 0U && !check_registry(registry, actors)))
            return (1);
        ++step;
    }
    if (!check_registry(registry, actors) || registry.destroy() != FT_ERR_SUCCESS)
        return (1);
    std::puts("100000 registry operations matched the flat reference");
    return (0);
}
