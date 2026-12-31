#ifndef FT_GRAPHICS_ANIMATION_CONTROLLER_HPP
# define FT_GRAPHICS_ANIMATION_CONTROLLER_HPP

#include "../Animation/animation.hpp"

struct ft_animation_transition
{
    uint64_t from;
    uint32_t signal;
    ft_animation_clip target;
    uint32_t event;
};

struct ft_animation_event
{
    uint64_t clip_id;
    uint32_t frame;
    uint32_t event;
    ft_bool entered;
    ft_bool finished;
};

int32_t animation_controller_step(ft_sprite_animation &player,
    const ft_animation_transition *rules, ft_size_t count,
    uint32_t signal, ft_animation_event &event) noexcept;

#endif
