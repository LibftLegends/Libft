#include "particle2d.hpp"

static int32_t clamp_pixel(int64_t value) noexcept
{
    if (value > INT32_MAX)
        return (INT32_MAX);
    if (value < INT32_MIN)
        return (INT32_MIN);
    return (static_cast<int32_t>(value));
}

static int32_t scatter(uint32_t &seed, int32_t speed, uint32_t spread) noexcept
{
    seed = seed * 1664525U + 1013904223U;
    return (clamp_pixel(static_cast<int64_t>(speed) + seed % (spread * 2U + 1U) - spread));
}

int32_t emit_sparks(ft_emitter &emitter, ft_spark prototype, uint32_t spread,
    uint32_t amount) noexcept
{
    if (!emitter.particles || !prototype.life || emitter.count > emitter.capacity || spread > INT32_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    if (amount > emitter.capacity - emitter.count)
        return (FT_ERR_FULL);
    while (amount)
    {
        ft_spark &item = emitter.particles[emitter.count++];
        item = prototype;
        item.velocity.x = scatter(emitter.seed, prototype.velocity.x, spread);
        item.velocity.y = scatter(emitter.seed, prototype.velocity.y, spread);
        amount--;
    }
    return (FT_ERR_SUCCESS);
}

int32_t step_sparks(ft_emitter &emitter, ft_render_point acceleration) noexcept
{
    if (!emitter.particles || emitter.count > emitter.capacity)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t index = 0;
    ft_size_t saved = 0;
    while (index < emitter.count)
    {
        ft_spark item = emitter.particles[index++];
        if (item.life <= 1)
            continue;
        item.life--;
        item.velocity.x = clamp_pixel(static_cast<int64_t>(item.velocity.x) + acceleration.x);
        item.velocity.y = clamp_pixel(static_cast<int64_t>(item.velocity.y) + acceleration.y);
        item.position.x = clamp_pixel(static_cast<int64_t>(item.position.x) + item.velocity.x);
        item.position.y = clamp_pixel(static_cast<int64_t>(item.position.y) + item.velocity.y);
        emitter.particles[saved++] = item;
    }
    emitter.count = saved;
    return (FT_ERR_SUCCESS);
}
