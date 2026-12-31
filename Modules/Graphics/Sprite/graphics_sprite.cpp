#include "sprite.hpp"
#include <algorithm>
#include <cmath>

static double snapped(double value) noexcept
{
    if (std::abs(value - std::round(value)) < 1e-10)
        return (std::round(value));
    return (value);
}

int32_t sprite_bake(const ft_sprite_view &atlas, ft_sprite_pose pose,
    uint32_t *pixels, ft_size_t capacity, ft_sprite_view &image, ft_render_point &pivot) noexcept
{
    const int32_t status = render2d_validate_image(atlas);
    if (status)
        return (status);
    const ft_render_rect source = pose.source;
    if (!pixels || !std::isfinite(pose.radians) || source.width <= 0 || source.height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (source.x < 0 || source.y < 0 || source.x > atlas.size.width - source.width
        || source.y > atlas.size.height - source.height || pose.pivot.x < 0 || pose.pivot.x > source.width
        || pose.pivot.y < 0 || pose.pivot.y > source.height || capacity > PTRDIFF_MAX / sizeof(uint32_t))
        return (FT_ERR_OUT_OF_RANGE);
    const uintptr_t input_address = reinterpret_cast<uintptr_t>(atlas.pixels);
    const uintptr_t output_address = reinterpret_cast<uintptr_t>(pixels);
    if ((input_address <= output_address && output_address - input_address < atlas.count * sizeof(uint32_t))
        || (output_address < input_address && input_address - output_address < capacity * sizeof(uint32_t)))
        return (FT_ERR_INVALID_ARGUMENT);
    double basis_xx = snapped(std::cos(pose.radians));
    double basis_yx = snapped(std::sin(pose.radians));
    double basis_yy = basis_xx;
    double basis_xy = -basis_yx;
    if (pose.flip_x)
    {
        basis_xx = -basis_xx;
        basis_yx = -basis_yx;
    }
    if (pose.flip_y)
    {
        basis_yy = -basis_yy;
        basis_xy = -basis_xy;
    }
    double left = 0.0;
    double top = 0.0;
    double right = 0.0;
    double bottom = 0.0;
    uint32_t corner = 0U;
    while (corner < 4U)
    {
        const double local_x = static_cast<int32_t>(corner & 1U) * source.width - pose.pivot.x;
        const double local_y = static_cast<int32_t>(corner >> 1U) * source.height - pose.pivot.y;
        const double sample_x = snapped(basis_xx * local_x + basis_xy * local_y);
        const double sample_y = snapped(basis_yx * local_x + basis_yy * local_y);
        left = (std::min)(left, std::floor(sample_x));
        right = (std::max)(right, std::ceil(sample_x));
        top = (std::min)(top, std::floor(sample_y));
        bottom = (std::max)(bottom, std::ceil(sample_y));
        ++corner;
    }
    if (right - left > INT32_MAX || bottom - top > INT32_MAX)
        return (FT_ERR_OUT_OF_RANGE);
    const int32_t width = static_cast<int32_t>(right - left);
    const int32_t height = static_cast<int32_t>(bottom - top);
    const ft_size_t stride = static_cast<ft_size_t>(width);
    if (!stride || capacity / stride < static_cast<ft_size_t>(height))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    int32_t row = 0;
    while (row < height)
    {
        const double local_y = row + top + 0.5;
        int32_t column = 0;
        while (column < width)
        {
            const double local_x = column + left + 0.5;
            const double sample_x = basis_xx * local_x + basis_yx * local_y + pose.pivot.x;
            const double sample_y = basis_xy * local_x + basis_yy * local_y + pose.pivot.y;
            uint32_t pixel = 0U;
            if (sample_x >= 0.0 && sample_x < source.width && sample_y >= 0.0 && sample_y < source.height)
                pixel = atlas.pixels[(source.y + static_cast<ft_size_t>(sample_y)) * atlas.stride
                    + source.x + static_cast<ft_size_t>(sample_x)];
            pixels[index++] = pixel;
            ++column;
        }
        ++row;
    }
    image = {pixels, index, {width, height}, stride};
    pivot = {static_cast<int32_t>(-left), static_cast<int32_t>(-top)};
    return (FT_ERR_SUCCESS);
}

int32_t sprite_order(ft_sprite_draw *draws, ft_size_t count) noexcept
{
    if (!draws && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(*draws))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 1U;
    while (index < count)
    {
        const ft_sprite_draw value = draws[index];
        ft_size_t place = index++;
        while (place && draws[place - 1U].layer > value.layer)
        {
            draws[place] = draws[place - 1U];
            --place;
        }
        draws[place] = value;
    }
    return (FT_ERR_SUCCESS);
}
