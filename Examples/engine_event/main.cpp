#include "../../Modules/Engine/Event/event.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"
#include <cstdio>

constexpr uint64_t KEY_PICKED_UP = 1U;
constexpr uint64_t DOOR_OPENED = 2U;
constexpr uint64_t PLAYER = 17U;
constexpr uint64_t EXIT_DOOR = 23U;

struct door
{
    ft_event_queue *events;
    uint64_t keys;
};

struct display
{
    uint64_t keys;
    ft_bool open;
};

struct room
{
    ft_event_queue events;
    door exit;
    display hud;
    ft_bool can_leave;
};

static int32_t unlock(void *context, const ft_event &event) noexcept
{
    door &gate = *static_cast<door *>(context);

    if (event.source != PLAYER)
        return (FT_ERR_SUCCESS);
    const uint64_t keys = gate.keys | event.value;

    if (keys == 3U && gate.keys != keys)
    {
        const int32_t status = gate.events->post({DOOR_OPENED, EXIT_DOOR, 0U});

        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    gate.keys = keys;
    return (FT_ERR_SUCCESS);
}

static int32_t show(void *context, const ft_event &event) noexcept
{
    display &hud = *static_cast<display *>(context);

    if (event.type == KEY_PICKED_UP && event.source == PLAYER)
        hud.keys |= event.value;
    if (event.type == DOOR_OPENED && event.source == EXIT_DOOR)
        hud.open = FT_TRUE;
    return (FT_ERR_SUCCESS);
}

static int32_t update(void *context, const ft_simulation_tick &tick) noexcept
{
    room &game = *static_cast<room *>(context);

    if (tick.index < 2U)
        return (game.events.post({KEY_PICKED_UP, PLAYER, 1ULL << tick.index}));
    return (FT_ERR_SUCCESS);
}

static int32_t deliver(void *context, const ft_simulation_tick &) noexcept
{
    return (static_cast<room *>(context)->events.dispatch());
}

static int32_t commit(void *context, const ft_simulation_tick &) noexcept
{
    room &game = *static_cast<room *>(context);

    game.can_leave = game.exit.keys == 3U;
    return (FT_ERR_SUCCESS);
}

int main()
{
    room game = {};
    ft_simulation clock;
    ft_simulation_callbacks callbacks = {};

    game.exit.events = &game.events;
    callbacks.update = update;
    callbacks.events = deliver;
    callbacks.commit = commit;
    if (game.events.initialize() != FT_ERR_SUCCESS
        || game.events.subscribe(KEY_PICKED_UP, unlock, &game.exit) != FT_ERR_SUCCESS
        || game.events.subscribe(KEY_PICKED_UP, show, &game.hud) != FT_ERR_SUCCESS
        || game.events.subscribe(DOOR_OPENED, show, &game.hud) != FT_ERR_SUCCESS
        || clock.initialize({60U, 42U, 1U}, callbacks, &game) != FT_ERR_SUCCESS)
        return (1);
    if (clock.step() != FT_ERR_SUCCESS || game.can_leave || game.hud.keys != 1U
        || game.events.pending() != 0U)
        return (1);
    if (clock.step() != FT_ERR_SUCCESS || !game.can_leave || game.hud.keys != 3U
        || game.hud.open || game.events.pending() != 1U)
        return (1);
    if (clock.step() != FT_ERR_SUCCESS || !game.hud.open || game.events.pending() != 0U)
        return (1);
    std::puts("Two keys unlocked the door. The HUD received the next batch.");
    return (0);
}
