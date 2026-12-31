#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/Texture/texture.hpp"
#include <limits>

struct texture_probe
{
    uint32_t calls = 0U;
    uint32_t last = 0U;
    int32_t status = FT_ERR_SUCCESS;
};

static int32_t write_image(void *context, const ft_sprite_view &image) noexcept
{
    texture_probe &probe = *static_cast<texture_probe *>(context);

    ++probe.calls;
    if (probe.status != FT_ERR_SUCCESS)
        return (probe.status);
    probe.last = image.pixels[image.stride + 1U];
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_graphics_texture_null)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.pixels = nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_zero_width)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.size.width = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_negative_width)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.size.width = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_zero_height)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.size.height = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_negative_height)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.size.height = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_stride)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.stride = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_no_stride)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.stride = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_short_first)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.count = 1U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_short_last)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.count = 4U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_count_limit)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.count = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_stride_limit)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.stride = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_height_limit)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    uint32_t output = 123U;
    image.size.height = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_sample(image, {}, 0, 0, output));
    FT_ASSERT_EQ(123U, output);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    image = {pixels, 5U, {2, 2}, 3U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_sample(image, {}, 1, 1, output));
    FT_ASSERT_EQ(5U, output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(5U, probe.last);
    return (1);
}

FT_TEST(test_graphics_texture_retry)
{
    uint32_t pixels[] = {1U, 2U, 3U, 4U, 5U};
    ft_sprite_view image = {pixels, 5U, {2, 2}, 3U};
    texture_probe probe;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, texture_upload(image, nullptr, &probe));
    FT_ASSERT_EQ(0U, probe.calls);
    probe.status = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, probe.last);
    probe.status = FT_ERR_SUCCESS;
    pixels[4] = 77U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(77U, probe.last);
    pixels[4] = 99U;
    FT_ASSERT_EQ(77U, probe.last);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, texture_upload(image, write_image, &probe));
    FT_ASSERT_EQ(99U, probe.last);
    return (1);
}
