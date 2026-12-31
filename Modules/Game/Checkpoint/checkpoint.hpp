#ifndef FT_GAME_CHECKPOINT_HPP
# define FT_GAME_CHECKPOINT_HPP

#include "../Level/level.hpp"
#include "../../Physics/Platformer/platformer.hpp"

struct ft_checkpoint
{
    uint64_t level;
    uint64_t revision;
    uint32_t room;
    uint32_t spawn;
    uint32_t health;
    uint64_t progress;
};

int32_t checkpoint_save(const ft_level_session &session, uint32_t spawn, uint32_t health,
    uint64_t progress, ft_checkpoint &saved) noexcept;
int32_t checkpoint_restore(const ft_checkpoint &saved, ft_level_session &session,
    ft_platformer &player, uint32_t &health, uint64_t &progress) noexcept;

#endif
