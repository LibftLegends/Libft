#include "crowd.hpp"

static void build_atlas(crowd_view &view, int32_t extent) noexcept
{
    int32_t row = 0;

    while (row < extent)
    {
        int32_t column = 0;

        while (column < extent)
        {
            const int32_t horizontal = 2 * column + 1 - extent;
            const int32_t vertical = 2 * row + 1 - extent;
            const int32_t distance = horizontal * horizontal + vertical * vertical;
            uint32_t opacity = 0xFF000000U;

            if (distance > extent * extent)
                opacity = 0U;
            else if (distance > (extent - 2) * (extent - 2))
                opacity = 0x80000000U;
            const int32_t pixel = row * 2 * extent + column;

            view.atlas[pixel] = opacity | 0x0069E3B2U;
            view.atlas[pixel + extent] = opacity | 0x00FF815CU;
            ++column;
        }
        ++row;
    }
    return ;
}

int32_t crowd_prepare(crowd_view &view, int32_t extent) noexcept
{
    if (extent < 8 || extent > CROWD_MAX_EXTENT || (extent & (extent - 1)) != 0)
        return (FT_ERR_INVALID_ARGUMENT);
    view.extent = extent;
    build_atlas(view, extent);
    return (FT_ERR_SUCCESS);
}

int32_t crowd_draw(const population &world, crowd_view &view, ft_renderer &renderer) noexcept
{
    const int32_t extent = view.extent;
    uint32_t index = 0U;

    while (index < world.count)
    {
        const actor_stats &actor = world.actors[index];
        int32_t tile = 0;

        if (actor.health < 40U || actor.cooldown > 20U)
            tile = extent;
        view.sprites[index] = {{tile, 0, extent, extent},
            {actor.position_x, actor.position_y, extent, extent}};
        ++index;
    }
    const ft_size_t stride = static_cast<ft_size_t>(2 * extent);
    const ft_sprite_view atlas = {view.atlas, stride * static_cast<ft_size_t>(extent),
        {2 * extent, extent}, stride};
    int32_t status = renderer.begin(0xFF182039U);

    if (status != FT_ERR_SUCCESS)
        return (status);
#ifdef CROWD_INDIVIDUAL_DRAWS
    index = 0U;

    while (status == FT_ERR_SUCCESS && index < world.count)
    {
        const ft_sprite_instance &sprite = view.sprites[index++];

        status = render2d_sprite(renderer, atlas, sprite.source, sprite.destination);
    }
#else
    status = render2d_batch(renderer, atlas, view.sprites, world.count);
#endif
    if (status != FT_ERR_SUCCESS)
    {
        (void)renderer.cancel();
        return (status);
    }
    return (renderer.finish());
}
