#include "checkpoint.hpp"
int32_t checkpoint_save(const ft_level_session &session, uint32_t spawn, uint32_t health,
    uint64_t progress, ft_checkpoint &saved) noexcept
{
    if (!health)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_level_session staged = session;
    const int32_t status = level_enter(staged, session.location.room, spawn);
    if (status)
        return (status);
    saved = {session.level.id, session.level.revision, staged.location.room, spawn, health, progress};
    return (FT_ERR_SUCCESS);
}

int32_t checkpoint_restore(const ft_checkpoint &saved, ft_level_session &session,
    ft_platformer &player, uint32_t &health, uint64_t &progress) noexcept
{
    if (!saved.level || !saved.health || !saved.revision)
        return (FT_ERR_INVALID_ARGUMENT);
    if (session.level.id != saved.level || session.level.revision != saved.revision)
        return (FT_ERR_INVALID_STATE);
    ft_level_session staged = session;
    const int32_t status = level_enter(staged, saved.room, saved.spawn);
    if (status)
        return (status);
    const ft_render_point point = staged.location.position;
    ft_platformer next = {{static_cast<double>(point.x), static_cast<double>(point.y),
        player.body.width, player.body.height}};
    if (!box2d_valid(next.body))
        return (FT_ERR_INVALID_ARGUMENT);
    const ft_render_rect bounds = level_current(staged)->bounds;
    if (next.body.x + next.body.width > static_cast<double>(bounds.x) + bounds.width
        || next.body.y + next.body.height > static_cast<double>(bounds.y) + bounds.height)
        return (FT_ERR_OUT_OF_RANGE);
    player = next;
    health = saved.health;
    progress = saved.progress;
    session = staged;
    return (FT_ERR_SUCCESS);
}
