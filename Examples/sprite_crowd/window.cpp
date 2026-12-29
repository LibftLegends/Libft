#include "crowd.hpp"
#include "../graphics_renderer/window/present.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <thread>

struct window_timing
{
    ft_render_window *window;
    int64_t present_ns;
};

static int32_t timed_present(void *context, const ft_render_frame &frame) noexcept
{
    window_timing &timing = *static_cast<window_timing *>(context);
    const auto start = std::chrono::steady_clock::now();
    const int32_t status = present_frame(timing.window, frame);
    const auto end = std::chrono::steady_clock::now();

    timing.present_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    return (status);
}

static void inspect(const population &world, const crowd_view &view, ft_render_point point)
{
    uint32_t index = world.count;

    while (index > 0U)
    {
        --index;
        const ft_sprite_instance &sprite = view.sprites[index];
        const int32_t column = point.x - sprite.destination.x;
        const int32_t row = point.y - sprite.destination.y;

        if (column < 0 || column >= view.extent || row < 0 || row >= view.extent)
            continue;
        if ((view.atlas[row * 2 * view.extent + column + sprite.source.x] >> 24U) == 0U)
            continue;
        const actor_stats &actor = world.actors[index];

        std::printf("Actor %" PRIu32 " health %" PRIu32 " energy %" PRIu32
            " cooldown %" PRIu32 " attacks %" PRIu32 "\n", actor.id, actor.health,
            actor.energy, actor.cooldown, actor.attacks);
        return ;
    }
    return ;
}

int main(int count, char **arguments)
{
    static population world;
    static crowd_view view;
    ft_render_window window;
    ft_renderer renderer;
    ft_simulation simulation;
    ft_simulation_callbacks callbacks = {};
    window_timing timing = {&window, 0};
    const ft_render_window_desc description = {1920, 1080, "Crowd", FT_RENDER_WINDOW_FLAG_RESIZABLE};
    const ft_bool benchmark = count == 2 && std::strcmp(arguments[1], "--benchmark") == 0;

    if (count != 1 && !benchmark)
        return (2);
    callbacks.update = population_update;
    if (population_prepare(world, CROWD_LIMIT) != FT_ERR_SUCCESS
        || crowd_prepare(view, 8) != FT_ERR_SUCCESS
        || simulation.initialize({60U, 0U, 1U}, callbacks, &world) != FT_ERR_SUCCESS
        || window.initialize() != FT_ERR_SUCCESS || window.initialize(description) != FT_ERR_SUCCESS
        || renderer.initialize({CROWD_CANVAS, {}, {}}, timed_present, &timing) != FT_ERR_SUCCESS)
        return (1);
    ft_dumb_controls_set_mouse_captured(FT_FALSE);
    if (benchmark)
        std::puts("frame,extent,update_draw_ns,copy_present_ns");
    uint64_t frame = 0U;
    auto previous = std::chrono::steady_clock::now();

    while (!benchmark || frame < 440U)
    {
        const auto start = std::chrono::steady_clock::now();
        ft_render_click click = {};

        if (window.poll_events(click) != FT_ERR_SUCCESS)
            return (1);
        ft_dumb_controls_poll();
        if (window.should_close() || ft_dumb_control_was_pressed(FT_DUMB_CONTROL_BACK))
            break ;
        const ft_render_framebuffer &buffer = window.framebuffer();
        const ft_render_size size = {buffer.width, buffer.height};

        if (size.width <= 0 || size.height <= 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            previous = std::chrono::steady_clock::now();
            continue;
        }
        if (renderer.resize({CROWD_CANVAS, size, size}) != FT_ERR_SUCCESS)
            return (1);
        ft_render_point point = {};

        if (!benchmark && click.pressed && frame != 0U
            && renderer.window_to_canvas({click.x, click.y}, point) == FT_ERR_SUCCESS)
            inspect(world, view, point);
        if ((benchmark && frame == 220U)
            || (!benchmark && ft_dumb_control_was_pressed(FT_DUMB_CONTROL_JUMP)))
        {
            if (crowd_prepare(view, 24 - view.extent) != FT_ERR_SUCCESS)
                return (1);
        }
        const auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(start - previous);

        previous = start;
        if (benchmark)
        {
            if (simulation.step() != FT_ERR_SUCCESS)
                return (1);
        }
        else if (simulation.advance(static_cast<uint64_t>(elapsed.count()), 5U) != FT_ERR_SUCCESS)
            return (1);
        if (crowd_draw(world, view, renderer) != FT_ERR_SUCCESS)
            return (1);
        const auto end = std::chrono::steady_clock::now();
        const int64_t total = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();

        if (benchmark && frame % 220U >= 20U)
            std::printf("%" PRIu64 ",%" PRId32 ",%" PRId64 ",%" PRId64 "\n",
                frame, view.extent, total - timing.present_ns, timing.present_ns);
        ++frame;
        std::this_thread::sleep_until(start + std::chrono::nanoseconds(FT_SIMULATION_SECOND / 60U));
    }
    if (benchmark && frame != 440U)
        return (1);
    return (0);
}
