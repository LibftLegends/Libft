#include "vault.hpp"
#include <cstdio>

static ft_bool move_ticks(vault &room, uint64_t direction, uint32_t ticks,
    int32_t horizontal, int32_t depth, uint32_t expected) noexcept
{
    uint32_t keys;

    if (room.clock.submit({direction, 0U, 0U}) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    while (ticks > 0U)
    {
        const int32_t status = room.clock.step();
        if (status != FT_ERR_SUCCESS)
        {
            std::printf("Step failed %d at %d %d\n", status, room.horizontal, room.depth);
            return (FT_FALSE);
        }
        --ticks;
    }
    if (vault_keys(room, keys) != FT_ERR_SUCCESS || keys != expected
        || room.horizontal != horizontal || room.depth != depth)
    {
        std::printf("Unexpected position %d %d, keys %u\n", room.horizontal, room.depth, keys);
        return (FT_FALSE);
    }
    return (FT_TRUE);
}

static ft_bool solve(uint64_t side, int32_t sign, uint32_t first) noexcept
{
    vault room;
    const uint64_t opposite = side ^ WEST ^ EAST;

    const int32_t result = vault_initialize(room);
    if (result != FT_ERR_SUCCESS
        || !move_ticks(room, NORTH | SOUTH, 60, 0, 350, 0)
        || !move_ticks(room, NORTH, 120, 0, 85, 0)
        || !move_ticks(room, NORTH | side, 100, sign * 300, 85, 0)
        || !move_ticks(room, side, 65, sign * 625, 85, 0)
        || !move_ticks(room, NORTH, 87, sign * 625, -350, first)
        || !move_ticks(room, opposite, 100, sign * 325, -350, first)
        || !move_ticks(room, SOUTH, 50, sign * 325, -100, first)
        || !move_ticks(room, opposite, 65, 0, -100, first)
        || !move_ticks(room, NORTH, 100, 0, -475, first)
        || vault_won(room, first)
        || !move_ticks(room, SOUTH, 75, 0, -100, first)
        || !move_ticks(room, opposite, 125, -sign * 625, -100, first)
        || !move_ticks(room, NORTH, 50, -sign * 625, -350, 3)
        || !move_ticks(room, SOUTH, 50, -sign * 625, -100, 3)
        || !move_ticks(room, side, 125, 0, -100, 3)
        || !move_ticks(room, NORTH, 100, 0, -425, 3)
        || !vault_won(room, 3) || !move_ticks(room, SOUTH, 60, 0, -425, 3))
        return (FT_FALSE);
    return (FT_TRUE);
}

int main()
{
    if (!solve(WEST, -1, 1U) || !solve(EAST, 1, 2U))
        return (1);
    std::puts("Both routes passed.");
    return (0);
}
