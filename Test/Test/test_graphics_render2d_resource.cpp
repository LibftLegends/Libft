#include "test_graphics_renderer_helpers.hpp"
#include "../../Modules/Graphics/Render2D/render2d.hpp"
#include "../../Modules/Engine/Resource/resource.hpp"
#include <new>

static int32_t load_color(void *context, uint64_t, const void *, void *&asset) noexcept
{
    asset = new (std::nothrow) uint32_t(*static_cast<const uint32_t *>(context));
    if (asset == nullptr)
        return (FT_ERR_NO_MEMORY);
    return (FT_ERR_SUCCESS);
}

static void release_color(void *, void *asset) noexcept
{
    delete static_cast<uint32_t *>(asset);
    return ;
}

FT_TEST(test_graphics_render2d_reload_and_unload_between_draws)
{
    uint32_t color = 0xFF992233U;
    ft_resource_cache cache;
    ft_resource_handle handle = {};
    ft_renderer renderer;
    ft_render_frame frame = {};
    const void *asset = nullptr;
    const ft_render_rect cell = {0, 0, 1, 1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, {load_color, release_color, &color}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, asset));
    const ft_sprite_view original = {static_cast<const uint32_t *>(asset), 1U, {1, 1}, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, original, cell, cell));
    color = 0xFF336699U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.reload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.borrow(handle, asset));
    const ft_sprite_view replacement = {static_cast<const uint32_t *>(asset), 1U, {1, 1}, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, render2d_sprite(renderer, replacement, cell, {1, 0, 1, 1}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(0xFF992233U, frame.pixels[0]);
    FT_ASSERT_EQ(color, frame.pixels[1]);
    return (1);
}
