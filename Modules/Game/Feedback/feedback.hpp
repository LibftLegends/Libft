#ifndef FT_GAME_FEEDBACK_HPP
# define FT_GAME_FEEDBACK_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_feedback
{
    uint32_t freeze;
    uint32_t flash;
    uint32_t particles;
    uint32_t tint;
    uint32_t period;
};

struct ft_feedback_frame
{
    ft_bool frozen;
    ft_bool flashing;
    uint32_t color;
    uint32_t burst;
};

int32_t feedback_impact(ft_feedback &state, ft_feedback effect) noexcept;
int32_t feedback_step(ft_feedback &state, uint32_t base, ft_feedback_frame &frame) noexcept;

#endif
