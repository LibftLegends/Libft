#include "save_migration.hpp"

int32_t game_migrate(ft_save_buffer &save, uint32_t target, ft_save_upgrade upgrade,
    uint8_t *scratch, ft_size_t capacity) noexcept
{
    if (!save.bytes || save.size > save.capacity || target < save.version)
        return (FT_ERR_INVALID_ARGUMENT);
    if (target == save.version)
        return (FT_ERR_SUCCESS);
    if (!upgrade || !scratch || scratch == save.bytes)
        return (FT_ERR_INVALID_ARGUMENT);
    if (capacity < save.size)
        return (FT_ERR_FULL);
    ft_size_t index = 0;
    while (index < save.size)
    {
        scratch[index] = save.bytes[index];
        index++;
    }
    ft_size_t size = save.size;
    uint32_t version = save.version;
    while (version < target)
    {
        int32_t status = upgrade(version, scratch, capacity, size);
        if (status != FT_ERR_SUCCESS)
            return (status);
        if (size > capacity)
            return (FT_ERR_FULL);
        version++;
    }
    if (size > save.capacity)
        return (FT_ERR_FULL);
    index = 0;
    while (index < size)
    {
        save.bytes[index] = scratch[index];
        index++;
    }
    save.size = size;
    save.version = version;
    return (FT_ERR_SUCCESS);
}
