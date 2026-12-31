#include "render_target.hpp"

int32_t render_target_resolve(const ft_sprite_view &source, ft_render_target destination,
    const ft_color_matrix &matrix) noexcept
{
    int32_t status = render2d_validate_image(source);
    if (status)
        return (status);
    status = render2d_validate_image({destination.pixels, destination.count,
        destination.size, destination.stride});
    if (status)
        return (status);
    status = render_target_validate_matrix(matrix);
    if (status)
        return (status);
    const uintptr_t input = reinterpret_cast<uintptr_t>(source.pixels);
    const uintptr_t output = reinterpret_cast<uintptr_t>(destination.pixels);
    if ((input <= output && output - input < source.count * sizeof(uint32_t))
        || (input > output && input - output < destination.count * sizeof(uint32_t)))
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t row = 0;
    while (row < destination.size.height)
    {
        const ft_size_t input_row = static_cast<ft_size_t>(
            static_cast<int64_t>(row) * source.size.height / destination.size.height);
        uint32_t *line = destination.pixels + static_cast<ft_size_t>(row) * destination.stride;
        int32_t column = 0;
        while (column < destination.size.width)
        {
            const ft_size_t input_column = static_cast<ft_size_t>(
                static_cast<int64_t>(column) * source.size.width / destination.size.width);
            line[column++] = source.pixels[input_row * source.stride + input_column];
        }
        ++row;
    }
    return (post_process_color(destination.pixels, destination.count, destination.size,
        destination.stride, matrix));
}
