#include "../../Modules/Development/Inspector/inspector.hpp"
#include <cinttypes>
#include <cstdio>
#include <cstring>

struct player_state
{
    int64_t score;
};

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    player_state &player = *static_cast<player_state *>(context);

    if (tick.actions.pressed & 1U)
        player.score += 10;
    return (FT_ERR_SUCCESS);
}

static int32_t inspect_player(const void *context, const ft_inspection_query &query,
    ft_inspection_value &value) noexcept
{
    if (std::strcmp(query.entity, "player") != 0 || std::strcmp(query.property, "score") != 0)
        return (FT_ERR_NOT_FOUND);
    value.kind = FT_INSPECTION_SIGNED;
    value.signed_value = static_cast<const player_state *>(context)->score;
    return (FT_ERR_SUCCESS);
}

int main()
{
    player_state player = {};
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    ft_inspection_sample sample = {};

    callbacks.update = update;
    if (simulation.initialize({60U, 42U, 1U}, callbacks, &player) != FT_ERR_SUCCESS
        || simulation.submit({1U, 1U, 0U}) != FT_ERR_SUCCESS
        || simulation.step() != FT_ERR_SUCCESS)
        return (1);
    if (development_inspect(simulation, {inspect_player, &player}, {"player", "score"}, sample)
        != FT_ERR_SUCCESS || sample.value.kind != FT_INSPECTION_SIGNED)
        return (1);
    std::printf("Tick %" PRIu64 " player score %" PRId64 "\n",
        sample.completed_ticks, sample.value.signed_value);
    if (sample.completed_ticks != 1U || sample.value.signed_value != 10)
        return (1);
    return (0);
}
