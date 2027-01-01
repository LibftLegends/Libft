#include "batching.hpp"

int32_t batch_visible(const ft_batch_item *items, ft_size_t count, ft_render_rect view,
    ft_sprite_instance *scratch, ft_size_t capacity, ft_batch_submit submit,
    void *context, ft_size_t &cursor) noexcept
{
    if ((!items && count) || !submit || !scratch || !capacity || cursor > count
        || view.width <= 0 || view.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    while (cursor < count)
    {
        ft_size_t end = cursor;
        ft_size_t used = 0;
        uint64_t atlas = 0;
        while (end < count && used < capacity)
        {
            const ft_batch_item &item = items[end];
            ft_bool visible = FT_FALSE;
            int32_t status = cull_visible(view, item.sprite.destination, visible);
            if (status != FT_ERR_SUCCESS || !item.atlas)
                return (FT_ERR_INVALID_ARGUMENT);
            if (visible && used && item.atlas != atlas)
                break ;
            if (visible)
            {
                atlas = item.atlas;
                scratch[used++] = item.sprite;
            }
            end++;
        }
        if (used)
        {
            int32_t status = submit(context, atlas, scratch, used);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
        cursor = end;
    }
    return (FT_ERR_SUCCESS);
}
