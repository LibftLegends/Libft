#ifndef FT_ENGINE_PERSISTENCE_HPP
# define FT_ENGINE_PERSISTENCE_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_world_edit
{
    uint64_t object;
    uint64_t property;
    uint64_t value;
};

struct ft_edit_link
{
    ft_size_t head;
    ft_size_t next;
};

struct ft_world_journal
{
    ft_world_edit *entries;
    ft_size_t capacity;
    ft_size_t count;
    ft_edit_link *links = nullptr;
};

int32_t world_index(ft_world_journal &journal, ft_edit_link *links,
    ft_size_t capacity) noexcept;

int32_t world_read(const ft_world_journal &journal, uint64_t object,
    uint64_t property, uint64_t &value) noexcept;
int32_t world_write(ft_world_journal &journal, ft_world_edit edit) noexcept;
int32_t world_snapshot(const ft_world_journal &journal, uint8_t *buffer,
    ft_size_t capacity, ft_size_t &written) noexcept;
int32_t world_restore(ft_world_journal &journal, const uint8_t *buffer,
    ft_size_t length, ft_world_edit *scratch, ft_size_t capacity) noexcept;

#endif
