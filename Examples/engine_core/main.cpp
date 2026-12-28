#include "../../Modules/Engine/Core/engine.hpp"

struct game_state
{
    uint32_t position;
    uint32_t goal;
};

static int32_t advance_player(ft_engine &engine, void *context, uint64_t) noexcept
{
    game_state *game = static_cast<game_state *>(context);

    game->position++;
    if (game->position == game->goal)
        return (engine.request_stop());
    return (FT_ERR_SUCCESS);
}

int main()
{
    game_state game = {0U, 5U};
    ft_engine_callbacks callbacks = {};
    ft_engine engine;
    int32_t status;
    int32_t cleanup_status;

    callbacks.update = advance_player;
    status = engine.initialize(callbacks, &game);
    if (status != FT_ERR_SUCCESS)
        return (1);
    status = engine.step();
    if (status == FT_ERR_SUCCESS)
        status = engine.run();
    if (status == FT_ERR_SUCCESS && (game.position != game.goal
            || engine.completed_steps() != game.goal))
        status = FT_ERR_INVALID_STATE;
    cleanup_status = engine.destroy();
    if (status != FT_ERR_SUCCESS || cleanup_status != FT_ERR_SUCCESS)
        return (1);
    return (0);
}
