#include "../../Modules/AI/Communication/communication.hpp"
#include "../../Modules/AI/Group/group.hpp"
#include "../../Modules/AI/Navigation2D/navigation2d.hpp"
#include "../../Modules/AI/Relationships/relationships.hpp"
#include "../../Modules/AI/Schedule/schedule.hpp"
#include "../../Modules/AI/Utility/utility.hpp"
#include <cstdio>

namespace
{
constexpr uint64_t PLAYER = 1;
constexpr uint64_t FOX = 2;
constexpr uint64_t DOG = 3;
constexpr uint32_t RESCUE = 1;
constexpr uint32_t SIGHTING = 2;
constexpr uint32_t FORAGE = 1;
constexpr uint32_t RETURN_HOME = 2;

static int32_t return_home(ft_ai_listener &fox, uint64_t &tick)
{
    const ft_ai_routine day[] = {{0, 24, FORAGE, 0}, {18, 10, RETURN_HOME, 1}};
    uint32_t action = 0;
    uint32_t remaining = 0;
    if (ai_routine_at(day, 2, 24, tick, action, remaining) || action != RETURN_HOME)
        return (1);
    // The fox can jump onto the bank and walk home, or climb the long way.
    const ft_platform_link trail[] = {{0, 1, FT_JUMP, 2}, {1, 2, FT_WALK, 3},
        {0, 2, FT_CLIMB, 8}};
    const int32_t positions[] = {0, 4, 10};
    ft_route_cost scratch[3]{};
    ft_size_t position = 0;
    while (position != 2)
    {
        ft_route_cost route{};
        if (ai_platform_route(trail, 3, scratch, 3, position, 2,
                FT_WALK | FT_JUMP | FT_CLIMB, route)
            || route.first >= 3 || route.ticks > remaining)
            return (2);
        const ft_platform_link &link = trail[route.first];
        position = link.to;
        tick += link.ticks;
        remaining -= link.ticks;
        fox.x = positions[position];
    }
    return (0);
}

static int32_t warn_family(const ft_ai_listener &fox, ft_ai_listener *family, uint64_t &tick)
{
    ft_ai_memory sighting{};
    if (ai_recall(fox.memory, DOG, SIGHTING, tick, sighting))
        return (3);
    ft_size_t cursor = 0;
    // The second listener still has a food location in its only memory slot.
    if (ai_broadcast(fox, family, 3, 5, sighting, tick, cursor) != FT_ERR_FULL || cursor != 1)
        return (4);
    ++tick;
    if (ai_broadcast(fox, family, 3, 5, sighting, tick, cursor) || cursor != 3)
        return (5);
    ft_ai_member group[3]{};
    ft_size_t index = 0;
    while (index < 3)
    {
        ft_ai_memory report{};
        const int32_t status = ai_recall(family[index].memory, DOG, SIGHTING, tick, report);
        if (status != FT_ERR_SUCCESS && status != FT_ERR_NOT_FOUND)
            return (6);
        if (!status && (report.observed != sighting.observed || report.x != sighting.x))
            return (7);
        group[index] = {family[index].id, 10 - static_cast<int32_t>(index), -1, 0,
            static_cast<ft_bool>(status == FT_ERR_SUCCESS)};
        ++index;
    }
    // Only informed family members move into formation away from the dog.
    ft_ai_destination targets[3]{};
    int32_t facing = 1;
    if (sighting.x > fox.x)
        facing = -1;
    if (ai_formation(group, 3, fox.x + facing * 3, fox.y, facing, targets)
        || targets[0].leader != family[0].id || targets[1].leader != family[0].id
        || targets[0].x != 7 || targets[1].x != 8 || targets[2].leader)
        return (8);
    index = 0;
    while (index < 3)
    {
        if (targets[index].leader)
            family[index].x = targets[index].x;
        ++index;
    }
    return (0);
}

static int32_t respond(const ft_ai_listener &fox, const ft_ai_bond &bond,
    ft_ai_needs needs, uint64_t tick, uint64_t &pursued)
{
    ft_ai_memory rescue{};
    ft_ai_memory dog{};
    const int32_t known = ai_recall(fox.memory, pursued, RESCUE, tick, rescue);
    const int32_t threat = ai_recall(fox.memory, DOG, SIGHTING, tick, dog);
    if ((known && known != FT_ERR_NOT_FOUND) || (threat && threat != FT_ERR_NOT_FOUND))
        return (9);
    const ft_bool can_help = !known && !threat && bond.subject == pursued;
    // A trusted rescuer can outweigh the urge to hide, unless fatigue is high.
    const ft_ai_option options[] = {
        {{0, 1, 1, 0}, 0, FT_TRUE},
        {{0, -1, 0, 0}, bond.trust + bond.loyalty - bond.hostility, can_help}
    };
    ft_ai_choice choice{};
    if (ai_prioritize(needs, options, 2, 0, 25, choice))
        return (10);
    if (choice.index == 1)
        pursued = fox.id;
    return (0);
}
}

int main()
{
    ft_ai_memory memories[2]{};
    ft_ai_listener fox{FOX, 0, 0, {memories, 2}};
    ft_ai_bond bond{};
    ft_size_t slot = 0;
    uint64_t tick = 18;
    if (ai_remember(fox.memory, {PLAYER, RESCUE, 0, 0, tick, 48}, tick)
        || ai_influence(&bond, 1, {PLAYER, 600, 0, 200, 50}, slot)
        || ai_remember(fox.memory, {DOG, SIGHTING, 14, 0, tick, 10}, tick))
        return (11);
    int32_t status = return_home(fox, tick);
    if (status || tick != 23 || fox.x != 10)
        return (12);
    ft_ai_memory reports[3]{};
    ft_ai_listener family[] = {{4, 11, 0, {reports, 1}}, {5, 13, 4, {reports + 1, 1}},
        {6, 16, 0, {reports + 2, 1}}};
    if (ai_remember(family[1].memory, {7, SIGHTING, 6, 0, tick, 1}, tick))
        return (13);
    status = warn_family(fox, family, tick);
    if (status)
        return (status);
    ft_ai_needs needs{};
    if (ai_advance_needs(needs, {0, 10, 50, 0}, 6))
        return (14);
    uint64_t pursued = PLAYER;
    if (respond(fox, bond, needs, tick, pursued) || pursued != FOX)
        return (15);
    std::puts("Tick 24: two foxes retreat and the rescued fox distracts the dog.");
    // Replay the decision with one condition changed at a time.
    pursued = PLAYER;
    const ft_ai_bond neutral{PLAYER, 0, 0, 0, 0};
    if (respond(fox, neutral, needs, tick, pursued) || pursued != PLAYER)
        return (16);
    ft_ai_needs tired = needs;
    if (ai_advance_needs(tired, {0, 500, 0, 0}, 1)
        || respond(fox, bond, tired, tick, pursued) || pursued != PLAYER)
        return (17);
    ft_ai_listener stranger = fox;
    stranger.memory = {memories + 1, 1};
    if (respond(stranger, bond, needs, tick, pursued) || pursued != PLAYER)
        return (19);
    ft_ai_memory report{};
    if (ai_recall(family[1].memory, DOG, SIGHTING, 27, report)
        || respond(fox, bond, needs, 27, pursued) || pursued != FOX)
        return (20);
    pursued = PLAYER;
    if (ai_recall(family[1].memory, DOG, SIGHTING, 28, report) != FT_ERR_NOT_FOUND
        || respond(fox, bond, needs, 28, pursued) || pursued != PLAYER)
        return (18);
    std::puts("Low trust, a forgotten rescue, fatigue and expired warnings each prevent help.");
    return (0);
}
