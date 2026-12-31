#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Graphics/AnimationController/animation_controller.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_graphics_animation_controller_attack)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 7U, event));
    FT_ASSERT_EQ(9U, event.event);
    FT_ASSERT_EQ(2U, event.clip_id);
    FT_ASSERT(event.entered);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 0U, event));
    FT_ASSERT_EQ(1U, event.frame);
    FT_ASSERT_EQ(0U, event.event);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 0U, event));
    FT_ASSERT(event.finished);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 0U, event));
    FT_ASSERT_EQ(1U, event.clip_id);
    FT_ASSERT_EQ(4U, event.event);
    FT_ASSERT(!event.finished);
    return (1);
}

FT_TEST(test_graphics_animation_controller_pause)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.set_paused(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 7U, event));
    FT_ASSERT(!event.entered);
    FT_ASSERT_EQ(1U, event.clip_id);
    FT_ASSERT_EQ(0U, event.frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_loop)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 8U, event));
    FT_ASSERT_EQ(1U, event.frame);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, animation_controller_step(player, rules, 2U, 8U, event));
    FT_ASSERT(event.entered);
    FT_ASSERT_EQ(0U, event.frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_duplicate)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    rules[1] = rules[0];
    event.event = 76U;
    FT_ASSERT(animation_controller_step(player, rules, 2U, 7U, event) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(76U, event.event);
    FT_ASSERT_EQ(1U, player.state().clip_id);
    FT_ASSERT_EQ(0U, player.state().frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_queued)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.queue(attack));
    event.event = 76U;
    FT_ASSERT(animation_controller_step(player, rules, 2U, 7U, event) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(76U, event.event);
    FT_ASSERT_EQ(1U, player.state().clip_id);
    FT_ASSERT_EQ(0U, player.state().frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_invalid)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    rules[0].target.frames = nullptr;
    event.event = 76U;
    FT_ASSERT(animation_controller_step(player, rules, 2U, 7U, event) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(76U, event.event);
    FT_ASSERT_EQ(1U, player.state().clip_id);
    FT_ASSERT_EQ(0U, player.state().frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_zero)
{
    ft_sprite_animation player;
    ft_animation_frame frames[] = {{{0, 0, 1, 1}, 1U}, {{1, 0, 1, 1}, 1U}};
    ft_animation_clip idle = {1U, frames, 2U, FT_TRUE};
    ft_animation_clip attack = {2U, frames, 2U, FT_FALSE};
    ft_animation_transition rules[] = {{1U, 7U, attack, 9U}, {2U, 0U, idle, 4U}};
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.initialize(idle));
    rules[0].from = 0U;
    event.event = 76U;
    FT_ASSERT(animation_controller_step(player, rules, 2U, 7U, event) != FT_ERR_SUCCESS);
    FT_ASSERT_EQ(76U, event.event);
    FT_ASSERT_EQ(1U, player.state().clip_id);
    FT_ASSERT_EQ(0U, player.state().frame);
    return (1);
}

FT_TEST(test_graphics_animation_controller_fresh)
{
    ft_sprite_animation player;
    ft_animation_event event = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)animation_controller_step(player, nullptr, 0U, 0U, event);
        return ;
    }));
    return (1);
}

FT_TEST(test_graphics_animation_controller_destroyed)
{
    ft_sprite_animation player;
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, player.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)animation_controller_step(player, nullptr, 0U, 0U, event);
        return ;
    }));
    return (1);
}

FT_TEST(test_graphics_animation_controller_failed)
{
    ft_sprite_animation player;
    ft_animation_event event = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, player.initialize({}));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)animation_controller_step(player, nullptr, 0U, 0U, event);
        return ;
    }));
    return (1);
}
