#ifndef FT_DEVELOPMENT_ASSET_VALIDATION_HPP
# define FT_DEVELOPMENT_ASSET_VALIDATION_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Development/Validation/validation.hpp"

struct ft_asset_metadata
{
    uint32_t kind;
    uint32_t revision;
    uint64_t bytes;
};

typedef int32_t (*ft_probe_asset)(void *, const ft_asset_record &, ft_asset_metadata &) noexcept;

int32_t validate_asset_content(const ft_asset_record *records,
    const ft_asset_metadata *expected, ft_size_t count, ft_probe_asset probe,
    void *context, ft_size_t &failed) noexcept;

#endif
