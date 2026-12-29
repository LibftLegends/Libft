#include "test_graphics_renderer_helpers.hpp"

struct render_probe
{
    ft_renderer *renderer;
    int32_t result;
    uint32_t calls;
    uint32_t color;
    uint64_t number;
    int32_t previous;
    uint32_t prior_color;
    ft_bool violation;
};

static int32_t receive_frame(void *context, const ft_render_frame &frame) noexcept
{
    render_probe &probe = *static_cast<render_probe *>(context);
    ft_renderer &renderer = *probe.renderer;
    ft_renderer other;
    ft_render_frame previous = {};
    ft_render_point point = {};

    ++probe.calls;
    probe.number = frame.number;
    probe.color = frame.pixels[0];
    probe.previous = renderer.capture(previous);
    if (probe.previous == FT_ERR_SUCCESS)
        probe.prior_color = previous.pixels[0];
    if (renderer.window_to_canvas({0, 0}, point) != FT_ERR_SUCCESS
        || renderer.layout().viewport.width != 4
        || renderer.require(FT_RENDER_PRESENT) != FT_ERR_SUCCESS
        || renderer.begin(9U) != FT_ERR_INVALID_STATE
        || renderer.finish() != FT_ERR_INVALID_STATE
        || renderer.fill({}, 1U) != FT_ERR_INVALID_STATE
        || renderer.resize(TEST_SURFACE) != FT_ERR_INVALID_STATE
        || renderer.cancel() != FT_ERR_INVALID_STATE
        || renderer.destroy() != FT_ERR_INVALID_STATE
        || other.move(renderer) != FT_ERR_INVALID_STATE
        || other.initialize(TEST_SURFACE) != FT_ERR_SUCCESS
        || renderer.move(other) != FT_ERR_INVALID_STATE)
        probe.violation = FT_TRUE;
    return (probe.result);
}

FT_TEST(test_graphics_renderer_present_failure_and_retry)
{
    ft_renderer renderer;
    render_probe probe = {};
    ft_render_frame frame = {};

    probe.renderer = &renderer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE, receive_frame, &probe));
    probe.result = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(8U));
    FT_ASSERT_EQ(FT_ERR_IO, renderer.finish());
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(1U, probe.number);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.previous);
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.capture(frame));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, renderer.finish());
    probe.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(11U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    FT_ASSERT_EQ(1U, probe.number);
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(FT_FALSE, probe.violation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(11U, frame.pixels[0]);
    return (1);
}

FT_TEST(test_graphics_renderer_present_error_preserves_committed_pixels)
{
    ft_renderer renderer;
    render_probe probe = {};
    ft_render_frame frame = {};

    probe.renderer = &renderer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE, receive_frame, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.finish());
    probe.result = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(4U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, renderer.finish());
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.previous);
    FT_ASSERT_EQ(2U, probe.prior_color);
    FT_ASSERT_EQ(4U, probe.color);
    FT_ASSERT_EQ(FT_FALSE, probe.violation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.capture(frame));
    FT_ASSERT_EQ(2U, frame.pixels[0]);
    FT_ASSERT_EQ(1U, frame.number);
    return (1);
}

FT_TEST(test_graphics_renderer_presenter_follows_move_and_cancel_skips_callback)
{
    ft_renderer renderer;
    render_probe probe = {};
    ft_render_frame frame = {};

    probe.renderer = &renderer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE, receive_frame, &probe));
    ft_renderer destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.cancel());
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.begin(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(renderer));
    probe.renderer = &destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.finish());
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(FT_FALSE, probe.violation);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.capture(frame));
    FT_ASSERT_EQ(6U, frame.pixels[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize(TEST_SURFACE));
    FT_ASSERT_EQ(FT_ERR_UNSUPPORTED_TYPE, renderer.require(FT_RENDER_PRESENT));
    return (1);
}
