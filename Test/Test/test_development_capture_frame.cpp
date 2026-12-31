#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Development/Capture/capture.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_development_capture_fresh)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)development_capture(renderer, pixels, 3U, copy);
        return ;
    }));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_failed)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, renderer.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)development_capture(renderer, pixels, 3U, copy);
        return ;
    }));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_destroyed)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)development_capture(renderer, pixels, 3U, copy);
        return ;
    }));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_moved)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    ft_renderer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)development_capture(renderer, pixels, 3U, copy);
        return ;
    }));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_null)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, development_capture(renderer, nullptr, 3U, copy));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT(copy.pixels == nullptr);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(8U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 2U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_short)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_capture(renderer, pixels, 1U, copy));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT(copy.pixels == nullptr);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(8U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 2U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_oversize)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_capture(renderer, pixels, SIZE_MAX, copy));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT(copy.pixels == nullptr);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(8U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 2U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_zero)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, development_capture(renderer, pixels, 0U, copy));
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT(copy.pixels == nullptr);
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(8U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 2U, copy));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_after_redraw)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_after_resize)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{1, 2}, {1, 2}, {1, 2}}));
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_after_destroy)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_after_transfer)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    ft_renderer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_after_cancel)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(0xff112233U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.fill({1, 0, 1, 1}, 0xff778899U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT(copy.pixels == pixels);
    FT_ASSERT_EQ(1U, copy.number);
    FT_ASSERT_EQ(2, copy.layout.surface.framebuffer.width);
    FT_ASSERT_EQ(1, copy.layout.surface.framebuffer.height);
    FT_ASSERT_EQ(0xff112233U, pixels[0]);
    FT_ASSERT_EQ(0xff778899U, pixels[1]);
    FT_ASSERT_EQ(9U, pixels[2]);
    return (1);
}

FT_TEST(test_development_capture_unfinished)
{
    ft_renderer renderer;
    const ft_render_surface surface = {{2, 1}, {2, 1}, {2, 1}};
    uint32_t pixels[] = {7U, 8U, 9U};
    ft_render_frame copy = {{}, nullptr, 77U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(surface));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(5U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(7U, pixels[0]);
    FT_ASSERT_EQ(77U, copy.number);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(5U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(5U, pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, development_capture(renderer, pixels, 3U, copy));
    FT_ASSERT_EQ(6U, pixels[0]);
    FT_ASSERT_EQ(2U, copy.number);
    return (1);
}
