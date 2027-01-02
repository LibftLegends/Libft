#include "../../Examples/beacon_vault/replay.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"
#include <cstdio>

static ft_bool record_room(FILE *file) noexcept
{
    vault room;

    if (vault_initialize(room) != FT_ERR_SUCCESS
        || vault_restore(room, -625, -350, 1U) != FT_ERR_SUCCESS
        || room.clock.advance(42000000U, 0U) != FT_ERR_SUCCESS
        || room.clock.submit({WEST, WEST, NORTH}) != FT_ERR_SUCCESS
        || room.clock.set_paused(FT_TRUE) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    ft_simulation_snapshot snapshot = {};

    if (room.clock.capture(snapshot) != FT_ERR_SUCCESS || snapshot.pending_ticks != 2U
        || snapshot.fraction != 520000000U || !snapshot.paused
        || vault_replay_begin(ft_nullptr, room) || vault_replay_finish(ft_nullptr, room)
        || !vault_replay_begin(file, room) || vault_replay_step(file, room, 16U)
        || vault_replay_step(ft_nullptr, room, WEST) || room.clock.completed_ticks() != 0U)
        return (FT_FALSE);
    return (vault_replay_step(file, room, EAST) && vault_replay_step(file, room, EAST)
        && vault_replay_step(file, room, 0U) && vault_replay_finish(file, room));
}

static ft_bool denied_then_recovered(FILE *file) noexcept
{
    vault_replay_result result = {91U, 22, -9, 3U, FT_TRUE};

    if (vault_replay_verify(ft_nullptr, result) || std::fseek(file, 0, SEEK_SET) != 0
        || cma_set_alloc_limit(1U) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const ft_bool accepted = vault_replay_verify(file, result);

    if (cma_set_alloc_limit(0U) != FT_ERR_SUCCESS || accepted || result.ticks != 91U
        || result.horizontal != 22 || result.depth != -9 || result.keys != 3U || !result.won)
        return (FT_FALSE);
    uint32_t iteration = 0U;

    while (iteration < 32U)
    {
        if (std::fseek(file, 0, SEEK_SET) != 0 || !vault_replay_verify(file, result)
            || result.ticks != 3U || result.keys != 1U || result.horizontal != -615
            || result.depth != -350 || result.won || vault_replay_verify(file, result)
            || result.ticks != 3U)
            return (FT_FALSE);
        ++iteration;
    }
    return (FT_TRUE);
}

int main(int count, char **arguments)
{
    if (count != 2)
        return (2);
    FILE *file = std::fopen(arguments[1], "w+bx");

    if (file == ft_nullptr)
        return (2);
    const ft_bool recorded = record_room(file);
    const ft_bool recovered = recorded && denied_then_recovered(file);
    const int32_t close_status = std::fclose(file);

    if (std::remove(arguments[1]) != 0 || close_status != 0 || !recovered)
    {
        std::fprintf(stderr, "recorded=%d recovered=%d\n", recorded, recovered);
        return (1);
    }
    return (0);
}
