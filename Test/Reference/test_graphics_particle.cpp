#include "../../Modules/Graphics/Particle/particle.hpp"
#include <cmath>
#include <cstdio>

int main()
{
    ft_particle slots[64] = {};
    ft_particles particles = {slots, 64U, 0U};
    uint32_t tick = 0U;

    while (tick < 4096U)
    {
        if (particle_emit(particles, {{1, 2, 3}, {4, 5, 6}, 1, tick}) != FT_ERR_SUCCESS
            || particle_step(particles, 1.0 / 64.0, {2, -4, 6}) != FT_ERR_SUCCESS)
            return (1);
        uint32_t live = tick + 1U;
        if (live > 63U)
            live = 63U;
        if (particles.count != live)
            return (1);
        uint32_t index = 0U;
        while (index < live)
        {
            const ft_particle &particle = slots[index];
            const double seconds = (live - index) / 64.0;
            const double square = seconds * seconds;
            if (particle.color != tick + 1U - live + index
                || !(std::abs(particle.position.x - (1 + 4 * seconds + square)) < 1e-10)
                || !(std::abs(particle.position.y - (2 + 5 * seconds - 2 * square)) < 1e-10)
                || !(std::abs(particle.position.z - (3 + 6 * seconds + 3 * square)) < 1e-10)
                || !(std::abs(particle.remaining - (1 - seconds)) < 1e-10))
                return (1);
            ++index;
        }
        ++tick;
    }
    std::printf("4096 particle ticks verified\n");
    return (0);
}
