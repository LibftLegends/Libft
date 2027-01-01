#ifndef FT_GRAPHICS_BATCHING_HPP
# define FT_GRAPHICS_BATCHING_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../Graphics/Culling/culling.hpp"
#include "../../Graphics/Render2D/render2d.hpp"

struct ft_batch_item
{
    uint64_t atlas;
    ft_sprite_instance sprite;
};

typedef int32_t (*ft_batch_submit)(void *, uint64_t, const ft_sprite_instance *, ft_size_t) noexcept;

int32_t batch_visible(const ft_batch_item *items, ft_size_t count, ft_render_rect view,
    ft_sprite_instance *scratch, ft_size_t capacity, ft_batch_submit submit,
    void *context, ft_size_t &cursor) noexcept;

#endif
