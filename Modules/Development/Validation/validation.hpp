#ifndef FT_DEVELOPMENT_VALIDATION_HPP
# define FT_DEVELOPMENT_VALIDATION_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_asset_record
{
    uint64_t id;
    const char *path;
    uint32_t version;
    uint64_t dependency = 0U;
};

typedef int32_t (*ft_asset_check)(void *context, const ft_asset_record &asset) noexcept;

int32_t development_validate_assets(const ft_asset_record *records, ft_size_t count,
    ft_asset_check check, void *context, ft_size_t &failed) noexcept;

#endif
