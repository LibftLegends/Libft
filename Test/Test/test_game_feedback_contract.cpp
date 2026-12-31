#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/Feedback/feedback.hpp"

FT_TEST(test_game_feedback_ticks)
{
    ft_feedback state = {};
    ft_feedback effect = {2U, 3U, 4U, 0xff0000U, 1U};
    ft_feedback_frame frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, feedback_impact(state, effect));
    uint32_t i = 0U;
    while (i < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, feedback_step(state, 0x800000ffU, frame));
        FT_ASSERT_EQ(i < 2U, frame.frozen);
        FT_ASSERT_EQ(i == 0U || i == 2U, frame.flashing);
        if (frame.flashing)
            FT_ASSERT_EQ(0x80ff0000U, frame.color);
        else
            FT_ASSERT_EQ(0x800000ffU, frame.color);
        if (i)
            FT_ASSERT_EQ(0U, frame.burst);
        else
            FT_ASSERT_EQ(4U, frame.burst);
        ++i;
    }
    return (1);
}

FT_TEST(test_game_feedback_merge)
{
    ft_feedback state = {};
    ft_feedback effect = {2U, 3U, 4U, 0xff0000U, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, feedback_impact(state, effect));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, feedback_impact(state, {5U, 2U, 3U, 0U, 2U}));
    FT_ASSERT_EQ(5U, state.freeze);
    FT_ASSERT_EQ(3U, state.flash);
    FT_ASSERT_EQ(7U, state.particles);
    FT_ASSERT_EQ(effect.tint, state.tint);
    return (1);
}

FT_TEST(test_game_feedback_overflow)
{
    ft_feedback state = {};
    ft_feedback effect = {2U, 3U, 4U, 0xff0000U, 1U};
    state.particles = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, feedback_impact(state, effect));
    FT_ASSERT_EQ(0U, state.freeze);
    FT_ASSERT_EQ(UINT32_MAX, state.particles);
    return (1);
}

FT_TEST(test_game_feedback_invalid)
{
    ft_feedback state = {};
    ft_feedback effect = {2U, 3U, 4U, 0xff0000U, 1U};
    effect.period = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, feedback_impact(state, effect));
    ft_feedback_frame frame = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, feedback_step(effect, 0U, frame));
    FT_ASSERT_EQ(2U, effect.freeze);
    FT_ASSERT_EQ(0U, state.flash);
    return (1);
}
