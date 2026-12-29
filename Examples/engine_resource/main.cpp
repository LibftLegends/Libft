#include "../../Modules/Engine/Resource/resource.hpp"
#include <new>

constexpr uint64_t ATLAS = 1U;
constexpr uint64_t ICON = 2U;

struct menu_asset
{
    const menu_asset *atlas;
    uint32_t width;
};

static int32_t load_menu(void *, uint64_t id, const void *dependency,
    void *&asset) noexcept
{
    const menu_asset *atlas = static_cast<const menu_asset *>(dependency);

    if (id == ATLAS && atlas == nullptr)
        asset = new (std::nothrow) menu_asset{nullptr, 256U};
    else if (id == ICON && atlas != nullptr)
        asset = new (std::nothrow) menu_asset{atlas, atlas->width / 8U};
    else
        return (FT_ERR_NOT_FOUND);
    if (asset == nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

static void release_menu(void *, void *asset) noexcept
{
    delete static_cast<menu_asset *>(asset);
    return ;
}

int main()
{
    ft_resource_cache cache;
    ft_resource_handle atlas = {};
    ft_resource_handle icon = {};
    const void *asset = nullptr;

    if (cache.initialize(2U, {load_menu, release_menu, nullptr}) != FT_ERR_SUCCESS)
        return (1);
    if (cache.load(ATLAS, atlas) != FT_ERR_SUCCESS
        || cache.load(ICON, icon, atlas) != FT_ERR_SUCCESS
        || cache.borrow(icon, asset) != FT_ERR_SUCCESS)
        return (2);
    const menu_asset *image = static_cast<const menu_asset *>(asset);

    if (image->width != 32U || image->atlas->width != 256U)
        return (3);
    if (cache.unload(icon) != FT_ERR_SUCCESS || cache.reload(atlas) != FT_ERR_SUCCESS)
        return (4);
    return (cache.destroy());
}
