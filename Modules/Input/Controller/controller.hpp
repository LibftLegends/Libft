#ifndef FT_INPUT_CONTROLLER_HPP
# define FT_INPUT_CONTROLLER_HPP

#include "../../Engine/Input/input.hpp"

constexpr uint32_t FT_CONTROLLER_AXES = 8U;
constexpr uint32_t FT_CONTROLLER_AXIS_BASE = 32U;

struct ft_controller_sample
{
    uint32_t buttons;
    int16_t axes[FT_CONTROLLER_AXES];
};

struct ft_controller_motion
{
    int32_t axes[FT_CONTROLLER_AXES];
};

int32_t input_controller_sample(ft_input &input, uint32_t instance,
    const ft_controller_sample &sample, int32_t dead_zone, int32_t threshold,
    ft_controller_motion &motion) noexcept;

#endif
