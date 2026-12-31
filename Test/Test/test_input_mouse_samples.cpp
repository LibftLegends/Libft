#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Input/Mouse/mouse.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_input_mouse_release)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    sample.buttons = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_all_bits)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 31U}, 1U));
    sample.buttons = UINT32_MAX;
    sample.wheel_x = INT32_MIN;
    sample.wheel_y = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(9223372036854775811ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775811ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_other_device)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_other_instance)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 2U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_focus)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    sample.position = {-1, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    sample.position = {2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_suspended)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {}, {}}));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(8, pointer.canvas.x);
    FT_ASSERT_EQ(7, pointer.canvas.y);
    FT_ASSERT_EQ(FT_TRUE, pointer.inside);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.resize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(1, pointer.canvas.x);
    FT_ASSERT_EQ(1, pointer.canvas.y);
    return (1);
}

FT_TEST(test_input_mouse_first)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {2, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0, pointer.canvas.x);
    FT_ASSERT_EQ(0, pointer.canvas.y);
    FT_ASSERT_EQ(1U, pointer.inside);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_last)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {9, 7};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(3, pointer.canvas.x);
    FT_ASSERT_EQ(3, pointer.canvas.y);
    FT_ASSERT_EQ(1U, pointer.inside);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_left_bar)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {1, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0, pointer.canvas.x);
    FT_ASSERT_EQ(0, pointer.canvas.y);
    FT_ASSERT_EQ(0U, pointer.inside);
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_right_bar)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {10, 3};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0, pointer.canvas.x);
    FT_ASSERT_EQ(0, pointer.canvas.y);
    FT_ASSERT_EQ(0U, pointer.inside);
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_below)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {4, 8};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0, pointer.canvas.x);
    FT_ASSERT_EQ(0, pointer.canvas.y);
    FT_ASSERT_EQ(0U, pointer.inside);
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_above)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    sample.position = {4, -1};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_canvas(input, 1U, sample, renderer, pointer));
    FT_ASSERT_EQ(0, pointer.canvas.x);
    FT_ASSERT_EQ(0, pointer.canvas.y);
    FT_ASSERT_EQ(0U, pointer.inside);
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_wheel_left)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 32U}, 1U));
    sample.wheel_x = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    sample.wheel_x = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(2ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_wheel_right)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 33U}, 1U));
    sample.wheel_x = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    sample.wheel_x = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(2ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_wheel_down)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 34U}, 1U));
    sample.wheel_y = -1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    sample.wheel_y = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(2ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_wheel_up)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 35U}, 1U));
    sample.wheel_y = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    sample.wheel_y = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(2ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_renderer_fresh)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_canvas(input, 1U, sample, renderer, pointer);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_mouse_renderer_destroyed)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_canvas(input, 1U, sample, renderer, pointer);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_mouse_renderer_moved)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    ft_renderer renderer;
    ft_mouse_pointer pointer = {{8, 7}, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, renderer.initialize({{4, 4}, {12, 8}, {24, 16}}));
    ft_renderer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(renderer));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_canvas(input, 1U, sample, renderer, pointer);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_mouse_disconnect_and_recover)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_MOUSE, 1U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_move_and_reuse)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(1ULL, owner.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_destroy_and_rebind)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 11U}, 63U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_mouse_sample(input, 1U, sample));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_mouse_fresh_aborts)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_sample(input, 1U, sample);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_mouse_destroyed_aborts)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_sample(input, 1U, sample);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_mouse_moved_aborts)
{
    ft_input input;
    ft_mouse_sample sample = {{4, 3}, 1U << 10U, 0, 0};
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_mouse_sample(input, 1U, sample);
        return ;
    }));
    return (1);
}
