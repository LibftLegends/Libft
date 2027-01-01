#ifndef FT_DEVELOPMENT_HOT_RELOAD_HPP
# define FT_DEVELOPMENT_HOT_RELOAD_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Engine/Resource/resource.hpp"

struct ft_live_asset
{
    uint64_t id;
    uint64_t revision;
    void *payload;
    ft_resource_provider provider;
};

typedef int32_t (*ft_reload_check)(const void *, const void *) noexcept;

int32_t reload_asset(ft_live_asset &asset, uint64_t revision, ft_reload_check check) noexcept;
void reload_clear(ft_live_asset &asset) noexcept;

#endif
