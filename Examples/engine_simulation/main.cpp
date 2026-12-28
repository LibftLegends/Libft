#include "../../Modules/Engine/Core/engine.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"

struct player_state
{
    uint64_t position;
    ft_simulation_record history[5];
};

struct frame_context
{
    ft_simulation *simulation;
    const uint64_t *elapsed;
};

static int32_t move_player(void *context, const ft_simulation_tick &tick) noexcept
{
    player_state *player = static_cast<player_state *>(context);

    if (tick.index >= 5U)
        return (FT_ERR_OUT_OF_RANGE);
    player->position += tick.actions.held;
    if (tick.actions.pressed != 0U)
        player->position += 10U;
    return (FT_ERR_SUCCESS);
}

static uint64_t player_hash(const void *context) noexcept
{
    const player_state *player = static_cast<const player_state *>(context);

    return (player->position);
}

static void save_tick(void *context, const ft_simulation_record &entry) noexcept
{
    player_state *player = static_cast<player_state *>(context);

    player->history[entry.tick.index] = entry;
    return ;
}

static int32_t advance_frame(ft_engine &, void *context, uint64_t frame) noexcept
{
    frame_context *game = static_cast<frame_context *>(context);

    if (frame >= 3U)
        return (FT_ERR_OUT_OF_RANGE);
    return (game->simulation->advance(game->elapsed[frame], 4U));
}

static int32_t play_and_verify(ft_engine &engine, ft_simulation &simulation,
    player_state &player) noexcept
{
    ft_simulation_snapshot initial = {};
    ft_simulation_difference difference = {};
    uint64_t index = 0U;
    int32_t status;

    status = simulation.capture(initial);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = simulation.submit({1U, 1U, 0U});
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = engine.run(3U);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (simulation.completed_ticks() != 5U || player.position != 15U)
        return (FT_ERR_INVALID_STATE);
    player.position = 0U;
    status = simulation.restore(initial);
    if (status != FT_ERR_SUCCESS)
        return (status);
    while (index < 5U)
    {
        status = simulation.replay(player.history[index], difference);
        if (status != FT_ERR_SUCCESS)
            return (status);
        index++;
    }
    if (player.position != 15U)
        return (FT_ERR_INVALID_STATE);
    return (FT_ERR_SUCCESS);
}

int main()
{
    const uint64_t elapsed[] = {5000000U, 35000000U, 10000000U};
    player_state player = {};
    ft_simulation simulation;
    ft_simulation_callbacks rules = {};
    frame_context game = {&simulation, elapsed};
    ft_engine engine;
    ft_engine_callbacks callbacks = {};
    int32_t status;
    int32_t engine_cleanup;
    int32_t simulation_cleanup;

    rules.update = move_player;
    rules.state_hash = player_hash;
    rules.record = save_tick;
    callbacks.update = advance_frame;
    status = simulation.initialize({100U, 42U, 1U}, rules, &player);
    if (status != FT_ERR_SUCCESS)
        return (1);
    status = engine.initialize(callbacks, &game);
    if (status == FT_ERR_SUCCESS)
        status = play_and_verify(engine, simulation, player);
    engine_cleanup = engine.destroy();
    simulation_cleanup = simulation.destroy();
    if (status != FT_ERR_SUCCESS || engine_cleanup != FT_ERR_SUCCESS
        || simulation_cleanup != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
