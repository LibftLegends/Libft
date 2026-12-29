#include "crowd.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <charconv>
#include <cstring>

static uint64_t checksum(const population &world, const ft_render_frame &frame)
{
    uint64_t value = 0U;
    const ft_render_size size = frame.layout.surface.framebuffer;
    const ft_size_t area = static_cast<ft_size_t>(size.width) * static_cast<ft_size_t>(size.height);
    ft_size_t index = 0U;

    while (index < area)
        value = value * 31U + frame.pixels[index++];
    index = 0U;
    while (index < world.count)
    {
        const actor_stats &actor = world.actors[index++];

        value = value * 31U + actor.id;
        value = value * 31U + actor.health;
        value = value * 31U + actor.energy;
        value = value * 31U + actor.cooldown;
        value = value * 31U + actor.attacks;
    }
    return (value);
}

static int32_t measure(uint32_t count, int32_t extent, ft_render_size size, uint32_t frames)
{
    static population world;
    static crowd_view view;
    ft_renderer renderer;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = population_update;
    if (population_prepare(world, count) != FT_ERR_SUCCESS
        || crowd_prepare(view, extent) != FT_ERR_SUCCESS
        || renderer.initialize({CROWD_CANVAS, size, size}) != FT_ERR_SUCCESS
        || simulation.initialize({60U, 0U, 1U}, callbacks, &world) != FT_ERR_SUCCESS)
        return (1);
    uint64_t index = 0U;

    while (index < 10ULL + frames)
    {
        const auto start = std::chrono::steady_clock::now();
        if (simulation.step() != FT_ERR_SUCCESS)
            return (1);
        const auto updated = std::chrono::steady_clock::now();
        if (crowd_draw(world, view, renderer) != FT_ERR_SUCCESS)
            return (1);
        const auto end = std::chrono::steady_clock::now();

        if (index >= 10U)
        {
            const int64_t update_time = std::chrono::duration_cast<std::chrono::nanoseconds>(
                updated - start).count();
            const int64_t draw_time = std::chrono::duration_cast<std::chrono::nanoseconds>(
                end - updated).count();

            std::printf("%" PRIu32 ",%" PRId32 ",%" PRId32 ",%" PRIu64 ",%" PRId64 ",%" PRId64 "\n",
                count, extent, size.height, index - 10U, update_time, draw_time);
        }
        ++index;
    }
    ft_render_frame frame = {};

    if (renderer.capture(frame) != FT_ERR_SUCCESS)
        return (1);
    std::fprintf(stderr, "%" PRIu32 ",%" PRId32 ",%" PRId32 ",%" PRIu64 "\n",
        count, extent, size.height, checksum(world, frame));
    return (0);
}

int main(int count, char **arguments)
{
    uint32_t frames = 100U;

    if (count > 3 || (count == 3 && std::strcmp(arguments[2], "--large") != 0))
        return (2);
    if (count >= 2)
    {
        const char *end = arguments[1] + std::strlen(arguments[1]);
        const auto parsed = std::from_chars(arguments[1], end, frames);

        if (parsed.ec != std::errc{} || parsed.ptr != end || frames == 0U)
            return (2);
    }
    std::puts("actors,extent,height,frame,update_ns,draw_ns");
    if (count == 3)
    {
        int32_t extent = 32;

        while (extent <= CROWD_MAX_EXTENT)
        {
            if (measure(CROWD_LIMIT, extent, CROWD_CANVAS, frames) != 0)
                return (1);
            extent *= 2;
        }
        return (0);
    }
    if (measure(1000U, 8, CROWD_CANVAS, frames) || measure(5000U, 8, CROWD_CANVAS, frames)
        || measure(CROWD_LIMIT, 8, CROWD_CANVAS, frames)
        || measure(CROWD_LIMIT, 16, CROWD_CANVAS, frames)
        || measure(CROWD_LIMIT, 8, {3840, 2160}, frames)
        || measure(CROWD_LIMIT, 16, {3840, 2160}, frames)
        || measure(CROWD_LIMIT, 8, {1280, 720}, frames)
        || measure(CROWD_LIMIT, 16, {1280, 720}, frames)
        || measure(CROWD_LIMIT, 8, {2560, 1440}, frames)
        || measure(CROWD_LIMIT, 16, {2560, 1440}, frames))
        return (1);
    return (0);
}
