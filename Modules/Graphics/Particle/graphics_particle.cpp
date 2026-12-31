#include "particle.hpp"
#include <cmath>

static int32_t validate_storage(const ft_particles &particles) noexcept
{
    if (!particles.data && particles.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    if (particles.capacity > PTRDIFF_MAX / sizeof(ft_particle)
        || particles.count > particles.capacity)
        return (FT_ERR_OUT_OF_RANGE);
    return (FT_ERR_SUCCESS);
}

static ft_bool finite_vector(ft_render_position value) noexcept
{
    return (std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z));
}

static ft_bool valid_particle(const ft_particle &particle) noexcept
{
    return (finite_vector(particle.position) && finite_vector(particle.velocity)
        && std::isfinite(particle.remaining) && particle.remaining > 0.0);
}

int32_t particle_emit(ft_particles &particles, ft_particle particle) noexcept
{
    const int32_t status = validate_storage(particles);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!valid_particle(particle))
        return (FT_ERR_INVALID_ARGUMENT);
    if (particles.count == particles.capacity)
        return (FT_ERR_OUT_OF_RANGE);
    particles.data[particles.count++] = particle;
    return (FT_ERR_SUCCESS);
}

static void integrate_axis(double &position, double &velocity, double acceleration, double seconds) noexcept
{
    position = std::fma(std::fma(acceleration, seconds * 0.5, velocity), seconds, position);
    velocity = std::fma(acceleration, seconds, velocity);
    return ;
}

static ft_particle advance_particle(ft_particle value, ft_render_position acceleration, double seconds) noexcept
{
    integrate_axis(value.position.x, value.velocity.x, acceleration.x, seconds);
    integrate_axis(value.position.y, value.velocity.y, acceleration.y, seconds);
    integrate_axis(value.position.z, value.velocity.z, acceleration.z, seconds);
    value.remaining -= seconds;
    return (value);
}

int32_t particle_step(ft_particles &particles, double seconds, ft_render_position acceleration) noexcept
{
    const int32_t status = validate_storage(particles);
    if (status != FT_ERR_SUCCESS)
        return (status);
    if (!std::isfinite(seconds) || seconds < 0.0 || !finite_vector(acceleration))
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0U;
    while (index < particles.count)
    {
        const ft_particle &particle = particles.data[index++];
        if (!valid_particle(particle))
            return (FT_ERR_INVALID_ARGUMENT);
        if (particle.remaining > seconds && !valid_particle(advance_particle(particle, acceleration, seconds)))
            return (FT_ERR_OUT_OF_RANGE);
    }
    index = 0U;
    ft_size_t live = 0U;
    while (index < particles.count)
    {
        const ft_particle particle = particles.data[index++];
        if (particle.remaining > seconds)
            particles.data[live++] = advance_particle(particle, acceleration, seconds);
    }
    particles.count = live;
    return (FT_ERR_SUCCESS);
}
