#ifndef FT_GRAPHICS_PARTICLE_HPP
# define FT_GRAPHICS_PARTICLE_HPP

#include "../Camera/camera.hpp"

struct ft_particle
{
    ft_render_position position;
    ft_render_position velocity;
    double remaining;
    uint32_t color;
};

struct ft_particles
{
    ft_particle *data;
    ft_size_t capacity;
    ft_size_t count;
};

int32_t particle_emit(ft_particles &particles, ft_particle particle) noexcept;
int32_t particle_step(ft_particles &particles, double seconds, ft_render_position acceleration) noexcept;

#endif
