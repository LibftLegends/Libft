#pragma once

#include "game.hpp"

inline uint64_t lantern_steer(const lantern_game &game, uint64_t scene) noexcept
{
    if (scene == MENU_SCENE)
        return (1ULL << ACCEPT);
    uint64_t actions = 0U;

    if (game.player.x < game.target.x)
        actions |= 1ULL << RIGHT;
    if (game.player.x > game.target.x)
        actions |= 1ULL << LEFT;
    if (game.player.y < game.target.y)
        actions |= 1ULL << DOWN;
    if (game.player.y > game.target.y)
        actions |= 1ULL << UP;
    return (actions);
}
