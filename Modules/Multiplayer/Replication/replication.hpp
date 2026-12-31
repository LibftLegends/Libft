#ifndef FT_MULTIPLAYER_REPLICATION_HPP
# define FT_MULTIPLAYER_REPLICATION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_replica
{
    uint64_t id = 0U;
    uint64_t tick = 0U;
    uint64_t fields[64] = {};
};

int32_t replica_encode(const ft_replica *baseline, const ft_replica &snapshot,
    uint8_t *bytes, ft_size_t capacity, ft_size_t &written) noexcept;
int32_t replica_apply(ft_replica &state, const uint8_t *bytes, ft_size_t length) noexcept;

#endif
