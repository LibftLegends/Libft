#include "level.hpp"
static const ft_level_room *find_room(const ft_level &level, uint32_t id) noexcept
{
    if (!level.rooms || !id || level.count > PTRDIFF_MAX / sizeof(ft_level_room))
        return (nullptr);
    ft_size_t index = 0U;
    while (index < level.count)
    {
        if (level.rooms[index].id == id)
            return (&level.rooms[index]);
        ++index;
    }
    return (nullptr);
}

static const ft_level_spawn *find_spawn(const ft_level_room *room, uint32_t id) noexcept
{
    if (!room || !room->spawns || !id || room->spawn_count > PTRDIFF_MAX / sizeof(ft_level_spawn))
        return (nullptr);
    ft_size_t index = 0U;
    while (index < room->spawn_count)
    {
        if (room->spawns[index].id == id)
            return (&room->spawns[index]);
        ++index;
    }
    return (nullptr);
}

const ft_level_room *level_current(const ft_level_session &session) noexcept
{
    return (find_room(session.level, session.location.room));
}

int32_t level_enter(ft_level_session &session, uint32_t room, uint32_t spawn) noexcept
{
    if (!session.level.id || !session.level.revision)
        return (FT_ERR_INVALID_STATE);
    const ft_level_spawn *point = find_spawn(find_room(session.level, room), spawn);
    if (!point)
        return (FT_ERR_NOT_FOUND);
    session.location = {room, spawn, point->position};
    return (FT_ERR_SUCCESS);
}

static int32_t check_map(const ft_tilemap &map) noexcept
{
    if (!map.layers || !map.layer_count || map.cell.width <= 0 || map.cell.height <= 0
        || (!map.tiles && map.tile_count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (map.layer_count > PTRDIFF_MAX / sizeof(ft_tile_layer)
        || map.tile_count > PTRDIFF_MAX / sizeof(ft_tile_definition))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < map.tile_count)
    {
        const ft_tile_definition &tile = map.tiles[index++];
        if (!tile.frames || !tile.ticks || tile.source.width <= 0 || tile.source.height <= 0
            || tile.source.x < 0 || tile.source.y < 0
            || tile.frames > static_cast<uint32_t>((INT32_MAX - tile.source.x) / tile.source.width))
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0U;
    while (index < map.layer_count)
    {
        const ft_tile_layer &layer = map.layers[index++];
        if (!layer.cells || layer.grid.width <= 0 || layer.grid.height <= 0)
            return (FT_ERR_INVALID_ARGUMENT);
        const ft_size_t width = static_cast<ft_size_t>(layer.grid.width);
        if (layer.count > PTRDIFF_MAX / sizeof(uint32_t)
            || layer.count / width < static_cast<ft_size_t>(layer.grid.height))
            return (FT_ERR_OUT_OF_RANGE);
        ft_size_t cell = 0U;
        while (cell < width * static_cast<ft_size_t>(layer.grid.height))
        {
            if (layer.cells[cell++] > map.tile_count)
                return (FT_ERR_OUT_OF_RANGE);
        }
    }
    return (FT_ERR_SUCCESS);
}

static int32_t check_room(const ft_level &level, const ft_level_room &room) noexcept
{
    const ft_render_rect bounds = room.bounds;
    if (!room.id || !room.spawn_count || !room.spawns || (room.exit_count && !room.exits)
        || bounds.width <= 0 || bounds.height <= 0 || find_room(level, room.id) != &room)
        return (FT_ERR_INVALID_ARGUMENT);
    if (room.spawn_count > PTRDIFF_MAX / sizeof(ft_level_spawn)
        || room.exit_count > PTRDIFF_MAX / sizeof(ft_level_exit)
        || bounds.x > INT32_MAX - bounds.width || bounds.y > INT32_MAX - bounds.height)
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < room.spawn_count)
    {
        const ft_level_spawn &point = room.spawns[index++];
        if (find_spawn(&room, point.id) != &point || point.position.x < bounds.x
            || point.position.x >= bounds.x + bounds.width || point.position.y < bounds.y
            || point.position.y >= bounds.y + bounds.height)
            return (FT_ERR_INVALID_ARGUMENT);
    }
    index = 0U;
    while (index < room.exit_count)
    {
        const ft_level_exit &door = room.exits[index];
        if (!door.id || !find_spawn(find_room(level, door.room), door.spawn))
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t previous = 0U;
        while (previous < index)
        {
            if (room.exits[previous++].id == door.id)
                return (FT_ERR_ALREADY_EXISTS);
        }
        ++index;
    }
    if (room.map)
        return (check_map(*room.map));
    return (FT_ERR_SUCCESS);
}

int32_t level_load(const ft_level &level, uint32_t room, uint32_t spawn,
    ft_level_session &session) noexcept
{
    if (!level.id || !level.revision || !level.rooms || !level.count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (level.count > PTRDIFF_MAX / sizeof(ft_level_room))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < level.count)
    {
        const int32_t status = check_room(level, level.rooms[index++]);
        if (status)
            return (status);
    }
    ft_level_session staged = {level, {}};
    const int32_t status = level_enter(staged, room, spawn);
    if (!status)
        session = staged;
    return (status);
}

int32_t level_transition(ft_level_session &session, uint32_t exit_id) noexcept
{
    const ft_level_room *room = level_current(session);
    if (!room || (room->exit_count && !room->exits)
        || room->exit_count > PTRDIFF_MAX / sizeof(ft_level_exit))
        return (FT_ERR_INVALID_STATE);
    ft_size_t index = 0U;
    while (index < room->exit_count)
    {
        const ft_level_exit &door = room->exits[index++];
        if (door.id == exit_id)
            return (level_enter(session, door.room, door.spawn));
    }
    return (FT_ERR_NOT_FOUND);
}
