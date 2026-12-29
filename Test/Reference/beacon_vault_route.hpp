#pragma once

#include "../../Examples/beacon_vault/vault.hpp"

constexpr uint32_t ROUTE_FRAMES = 1332U;

struct route_segment
{
    uint64_t held;
    uint32_t length;
};

// The two routes mirror each other at the central wall.
inline uint64_t vault_route_action(uint32_t index, uint64_t side) noexcept
{
    const uint64_t opposite = side ^ WEST ^ EAST;
    const route_segment route[] = {
        {NORTH | SOUTH, 60}, {NORTH, 120}, {NORTH | side, 100}, {side, 65},
        {NORTH, 87}, {opposite, 100}, {SOUTH, 50}, {opposite, 65},
        {NORTH, 100}, {SOUTH, 75}, {opposite, 125}, {NORTH, 50},
        {SOUTH, 50}, {side, 125}, {NORTH, 100}, {SOUTH, 60}
    };
    ft_size_t segment = 0U;

    while (segment < sizeof(route) / sizeof(route[0]))
    {
        if (index < route[segment].length)
            return (route[segment].held);
        index -= route[segment].length;
        ++segment;
    }
    return (0U);
}
