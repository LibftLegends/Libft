#ifndef FT_GAME_SAVE_MIGRATION_HPP
# define FT_GAME_SAVE_MIGRATION_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_save_buffer
{
    uint8_t *bytes;
    ft_size_t size;
    ft_size_t capacity;
    uint32_t version;
};

typedef int32_t (*ft_save_upgrade)(uint32_t, uint8_t *, ft_size_t, ft_size_t &) noexcept;

int32_t game_migrate(ft_save_buffer &save, uint32_t target, ft_save_upgrade upgrade,
    uint8_t *scratch, ft_size_t capacity) noexcept;

#endif
