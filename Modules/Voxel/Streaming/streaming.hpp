#ifndef FT_VOXEL_STREAMING_HPP
# define FT_VOXEL_STREAMING_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_chunk_window
{
    int64_t x;
    int64_t z;
    uint32_t radius;
};

typedef int32_t (*ft_chunk_transfer)(void *context, int64_t x, int64_t z, ft_bool load) noexcept;

int32_t voxel_stream_step(const ft_chunk_window *previous, const ft_chunk_window *target,
    ft_size_t budget, ft_chunk_transfer transfer, void *context,
    ft_size_t &cursor, ft_bool &complete) noexcept;

#endif
