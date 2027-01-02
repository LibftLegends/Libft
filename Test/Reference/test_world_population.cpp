#include "../../Modules/Engine/EntityStreaming/entity_streaming.hpp"
#include <chrono>
#include <cstdio>

static constexpr ft_size_t POPULATION = 100000;
static ft_world_actor roster[POPULATION];
static ft_actor_link actors_index[POPULATION];
static ft_world_edit edits[POPULATION];
static ft_edit_link edits_index[POPULATION];

static int32_t transfer(void *, const ft_world_actor &actor, uint64_t &state) noexcept
{
    if (actor.active)
        state++;
    return (FT_ERR_SUCCESS);
}

int main()
{
    ft_actor_set actors{roster, POPULATION, nullptr, transfer, transfer};
    ft_world_journal journal{edits, POPULATION, 0};
    ft_region_slot slot{};
    ft_region_pool pool{&slot, 1, {}};
    slot.phase.store(FT_REGION_RESIDENT);
    ft_size_t index = 0;
    while (index < POPULATION)
    {
        roster[index] = {index + 1, {static_cast<int32_t>(index % 10000), 0, 0}, index, 0};
        index++;
    }
    auto start = std::chrono::steady_clock::now();
    if (actor_index(actors, actors_index, POPULATION) || world_index(journal, edits_index, POPULATION))
        return (1);
    ft_region_window target{};
    int32_t step = 0;
    while (step < 20000)
    {
        target.center.x = step % 10000;
        if (actor_sync(actors, pool, &target, journal, FT_FALSE))
            return (1);
        slot.key = target.center;
        if (actor_sync(actors, pool, &target, journal, FT_TRUE) || actors.active_count != 10)
            return (1);
        step++;
    }
    if (actor_sync(actors, pool, nullptr, journal, FT_FALSE) || actors.active_count
        || journal.count != POPULATION)
        return (1);
    index = 0;
    while (index < POPULATION)
    {
        ft_size_t position = 0;
        uint64_t state = 0;
        if (actor_find(actors, index + 1, position) || position != index || roster[index].active
            || world_read(journal, index + 1, 0, state) || state != index + 2)
            return (1);
        index++;
    }
    auto elapsed = std::chrono::steady_clock::now() - start;
    std::printf("100000 actors, 20000 region visits and verification in %.3f ms\n",
        std::chrono::duration<double, std::milli>(elapsed).count());
    return (0);
}
