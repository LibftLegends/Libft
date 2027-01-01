#ifndef FT_ENGINE_LOD_HPP
# define FT_ENGINE_LOD_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_detail_band
{
    uint32_t enter;
    uint32_t leave;
    uint32_t interval;
    uint32_t mesh;
};

int32_t lod_select(const ft_detail_band *bands, ft_size_t count,
    uint32_t distance, ft_size_t &level) noexcept;

#endif
