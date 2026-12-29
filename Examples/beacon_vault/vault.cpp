#include "vault.hpp"
#include <new>
#include <cmath>

int32_t vault_keys(const vault &room, uint32_t &keys) noexcept
{
    keys = 0U;
    uint32_t item = 1U;

    while (item <= 2U)
    {
        const int32_t count = room.inventory.count_item(static_cast<int32_t>(item));
        const int32_t status = room.inventory.get_error();

        if (status != FT_ERR_SUCCESS)
            return (status);
        if (count > 0)
            keys |= item;
        ++item;
    }
    return (FT_ERR_SUCCESS);
}

ft_bool vault_won(const vault &room, uint32_t keys) noexcept
{
    return (keys == 3U && std::abs(room.horizontal) <= 80 && room.depth <= -425);
}

// The two unique keys always occupy their original slots, in either pickup order.
static int32_t replace_keys(vault &room, uint32_t keys) noexcept
{
    game_inventory_snapshot snapshot = {};

    snapshot.capacity = 2U;
    snapshot.weight_limit = 2;
    snapshot.next_slot = 2;
    uint32_t item = 1U;
    while (item <= 2U)
    {
        if ((keys & item) != 0U)
        {
            game_inventory_item_snapshot entry = {};

            entry.item_id = static_cast<int32_t>(item);
            entry.slot = entry.item_id - 1;
            entry.stack_size = 1;
            entry.max_stack = 1;
            entry.width = 1;
            entry.height = 1;
            try
            {
                snapshot.items.push_back(entry);
            }
            catch (const std::bad_alloc &)
            {
                return (FT_ERR_NO_MEMORY);
            }
            ++snapshot.used_slots;
            ++snapshot.current_weight;
        }
        ++item;
    }
    return (room.inventory.restore_snapshot(snapshot));
}

static ft_physics_body player(int32_t horizontal, int32_t depth) noexcept
{
    return (ft_physics_body{{static_cast<double>(horizontal), 40.0,
        static_cast<double>(depth)}, {25.0, 40.0, 25.0}});
}

static uint32_t pickup(int32_t horizontal, int32_t depth) noexcept
{
    if (std::abs(depth + 350) > 45 || std::abs(std::abs(horizontal) - 625) > 45)
        return (0U);
    if (horizontal < 0)
        return (1U);
    return (2U);
}

int32_t vault_restore(vault &room, int32_t horizontal, int32_t depth, uint32_t keys) noexcept
{
    if (horizontal < -775 || horizontal > 775 || depth < -475 || depth > 475
        || keys > 3U || (pickup(horizontal, depth) & ~keys) != 0U)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_character_motion motion = {};
    int32_t status = physics_move_character(player(horizontal, depth), {},
        room.obstacles, WALL_COUNT, motion);

    if (status == FT_ERR_SUCCESS)
        status = replace_keys(room, keys);
    if (status == FT_ERR_SUCCESS)
    {
        room.horizontal = horizontal;
        room.depth = depth;
    }
    return (status);
}

static int32_t walk(void *context, const ft_simulation_tick &tick) noexcept
{
    vault &room = *static_cast<vault *>(context);
    const uint64_t input = tick.actions.held;
    const int32_t horizontal = ((input & EAST) != 0U) - ((input & WEST) != 0U);
    const int32_t depth = ((input & SOUTH) != 0U) - ((input & NORTH) != 0U);

    if (horizontal == 0 && depth == 0)
        return (FT_ERR_SUCCESS);
    uint32_t keys;
    int32_t status = vault_keys(room, keys);

    if (status != FT_ERR_SUCCESS || vault_won(room, keys))
        return (status);
    double speed = 5.0;
    if (horizontal != 0 && depth != 0)
        speed = 3.0;
    ft_character_motion motion = {};

    status = physics_move_character(player(room.horizontal, room.depth),
        {horizontal * speed, 0.0, depth * speed}, room.obstacles, WALL_COUNT, motion);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const int32_t next_horizontal = static_cast<int32_t>(motion.center.x);
    const int32_t next_depth = static_cast<int32_t>(motion.center.z);
    const uint32_t found = pickup(next_horizontal, next_depth);

    if ((keys | found) != keys)
        status = replace_keys(room, keys | found);
    if (status == FT_ERR_SUCCESS)
    {
        room.horizontal = next_horizontal;
        room.depth = next_depth;
    }
    return (status);
}

int32_t vault_initialize(vault &room) noexcept
{
    ft_size_t index = 0U;
    int32_t status = room.inventory.initialize(2U, 2);

    while (status == FT_ERR_SUCCESS && index < WALL_COUNT)
    {
        const vault_wall &wall = WALLS[index];

        status = room.obstacles[index].minimum.initialize(wall.left, 0, wall.back);
        if (status == FT_ERR_SUCCESS)
            status = room.obstacles[index].maximum.initialize(wall.right, 75, wall.front);
        ++index;
    }
    if (status != FT_ERR_SUCCESS)
        return (status);
    ft_simulation_callbacks callbacks = {};

    callbacks.update = walk;
    return (room.clock.initialize({60U, 42U, 1U}, callbacks, &room));
}
