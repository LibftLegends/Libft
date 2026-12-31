#include "feedback.hpp"
#include <algorithm>

int32_t feedback_impact(ft_feedback &state, ft_feedback effect) noexcept
{
    if ((effect.flash && !effect.period) || (state.flash && !state.period))
        return (FT_ERR_INVALID_ARGUMENT);
    if (effect.particles > UINT32_MAX - state.particles)
        return (FT_ERR_OUT_OF_RANGE);
    state.freeze = (std::max)(effect.freeze, state.freeze);
    if (effect.flash && effect.flash >= state.flash)
    {
        state.flash = effect.flash;
        state.tint = effect.tint;
        state.period = effect.period;
    }
    state.particles += effect.particles;
    return (FT_ERR_SUCCESS);
}

int32_t feedback_step(ft_feedback &state, uint32_t base, ft_feedback_frame &frame) noexcept
{
    if (state.flash && !state.period)
        return (FT_ERR_INVALID_ARGUMENT);
    frame = {static_cast<ft_bool>(state.freeze != 0U), FT_FALSE, base, state.particles};
    state.particles = 0U;
    if (state.freeze)
        --state.freeze;
    if (state.flash)
    {
        --state.flash;
        if ((state.flash / state.period) % 2U == 0U)
        {
            frame.flashing = FT_TRUE;
            frame.color = (base & 0xff000000U) | (state.tint & 0x00ffffffU);
        }
    }
    return (FT_ERR_SUCCESS);
}
