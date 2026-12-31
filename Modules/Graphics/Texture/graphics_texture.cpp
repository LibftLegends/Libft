#include "texture.hpp"
#include <cmath>

int32_t texture_upload(const ft_sprite_view &image, ft_texture_writer writer, void *context) noexcept
{
    if (!writer)
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = render2d_validate_image(image);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (writer(context, image));
}

struct texture_axis
{
    ft_size_t first;
    ft_size_t second;
    double weight;
};

static texture_axis sample_axis(double coordinate, int32_t size, ft_texture_sampler sampler) noexcept
{
    if (sampler.address == FT_TEXTURE_REPEAT)
        coordinate -= std::floor(coordinate);
    else if (coordinate < 0.0)
        coordinate = 0.0;
    else if (coordinate > 1.0)
        coordinate = 1.0;
    double position = coordinate * size;
    if (sampler.filter == FT_TEXTURE_LINEAR)
        position -= 0.5;
    const double base = std::floor(position);
    int64_t first = static_cast<int64_t>(base);
    int64_t second = first + 1;
    if (first < 0)
    {
        first = 0;
        if (sampler.address == FT_TEXTURE_REPEAT)
            first = size - 1;
    }
    if (first >= size)
        first = size - 1;
    if (second >= size)
    {
        second = size - 1;
        if (sampler.address == FT_TEXTURE_REPEAT)
            second = 0;
    }
    return (texture_axis{static_cast<ft_size_t>(first), static_cast<ft_size_t>(second), position - base});
}

static uint32_t filter_pixels(const uint32_t *pixels, double x, double y) noexcept
{
    const double weights[] = {(1.0 - x) * (1.0 - y), x * (1.0 - y), (1.0 - x) * y, x * y};
    double alpha = 0.0;
    double channels[3] = {};
    uint32_t corner = 0U;

    while (corner < 4U)
    {
        const double contribution = weights[corner] * (pixels[corner] >> 24U);
        alpha += contribution;
        uint32_t channel = 0U;
        while (channel < 3U)
        {
            channels[channel] += contribution * ((pixels[corner] >> (channel * 8U)) & 255U);
            ++channel;
        }
        ++corner;
    }
    if (alpha < 0.5)
        return (0U);
    uint32_t result = static_cast<uint32_t>(alpha + 0.5) << 24U;
    uint32_t channel = 0U;
    while (channel < 3U)
    {
        result |= static_cast<uint32_t>(channels[channel] / alpha + 0.5) << (channel * 8U);
        ++channel;
    }
    return (result);
}

int32_t texture_sample(const ft_sprite_view &image, ft_texture_sampler sampler,
    double u, double v, uint32_t &pixel) noexcept
{
    if (sampler.address > FT_TEXTURE_REPEAT || sampler.filter > FT_TEXTURE_LINEAR
        || !std::isfinite(u) || !std::isfinite(v))
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = render2d_validate_image(image);
    if (status != FT_ERR_SUCCESS)
        return (status);
    const texture_axis x = sample_axis(u, image.size.width, sampler);
    const texture_axis y = sample_axis(v, image.size.height, sampler);
    const uint32_t *top = image.pixels + y.first * image.stride;
    if (sampler.filter == FT_TEXTURE_NEAREST)
        pixel = top[x.first];
    else
    {
        const uint32_t *bottom = image.pixels + y.second * image.stride;
        const uint32_t pixels[] = {top[x.first], top[x.second], bottom[x.first], bottom[x.second]};
        pixel = filter_pixels(pixels, x.weight, y.weight);
    }
    return (FT_ERR_SUCCESS);
}
