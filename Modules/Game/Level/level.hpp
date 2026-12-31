#ifndef FT_GAME_LEVEL_HPP
# define FT_GAME_LEVEL_HPP

#include "../../Graphics/Tilemap/tilemap.hpp"

struct ft_level_spawn
{
    uint32_t id;
    ft_render_point position;
};

struct ft_level_exit
{
    uint32_t id;
    uint32_t room;
    uint32_t spawn;
};

struct ft_level_room
{
    uint32_t id;
    ft_render_rect bounds;
    const ft_level_spawn *spawns;
    ft_size_t spawn_count;
    const ft_level_exit *exits;
    ft_size_t exit_count;
    const ft_tilemap *map = nullptr;
};

struct ft_level
{
    uint64_t id;
    uint64_t revision;
    const ft_level_room *rooms;
    ft_size_t count;
};

struct ft_level_location
{
    uint32_t room;
    uint32_t spawn;
    ft_render_point position;
};

struct ft_level_session
{
    ft_level level;
    ft_level_location location;
};

int32_t level_load(const ft_level &level, uint32_t room, uint32_t spawn,
    ft_level_session &session) noexcept;
int32_t level_enter(ft_level_session &session, uint32_t room, uint32_t spawn) noexcept;
int32_t level_transition(ft_level_session &session, uint32_t exit_id) noexcept;
const ft_level_room *level_current(const ft_level_session &session) noexcept;

#endif
