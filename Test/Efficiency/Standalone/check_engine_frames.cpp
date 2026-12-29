// Fixed workloads for the code-first engine performance review.
#include "../../../Examples/lanterns/pilot.hpp"
#include "../../../Examples/beacon_vault/view.hpp"
#include "../../Reference/beacon_vault_route.hpp"
#include <charconv>
#include <chrono>
#include <thread>
#include <cinttypes>
#include <cstdio>
#include <cstring>

using frame_clock = std::chrono::steady_clock;

struct frame_sample
{
    frame_clock::time_point start;
    frame_clock::time_point submitted;
    frame_clock::time_point stepped;
    frame_clock::time_point drawn;
    uint64_t held;
    uint32_t progress;
    int32_t horizontal;
    int32_t vertical;
    uint64_t image;
};

constexpr uint32_t LANTERN_FRAMES = 10000U;
constexpr uint32_t VAULT_FRAMES = 8U * ROUTE_FRAMES;
static frame_sample samples[VAULT_FRAMES];

static ft_bool checkpoint(const ft_renderer &renderer, uint32_t number,
    ft_render_size size, frame_sample &sample) noexcept
{
    ft_render_frame frame = {};

    if (renderer.capture(frame) != FT_ERR_SUCCESS || frame.number != number
        || frame.layout.surface.framebuffer.width != size.width
        || frame.layout.surface.framebuffer.height != size.height || !frame.pixels)
        return (FT_FALSE);
    int32_t index = 0;

    while (index < size.width * size.height)
    {
        sample.image = sample.image * 31U + frame.pixels[index];
        ++index;
    }
    return (FT_TRUE);
}

// Only the endurance run is paced. Back off after a stall without dropping ticks.
static void pace(frame_clock::time_point &deadline) noexcept
{
    deadline += std::chrono::nanoseconds(1000000000 / 60);
    const auto now = frame_clock::now();

    if (now < deadline)
        std::this_thread::sleep_until(deadline);
    else
        deadline = now;
    return ;
}

static ft_bool lanterns(ft_bool paced = FT_FALSE) noexcept
{
    ft_renderer renderer;
    lantern_game game = {};
    ft_scene_manager scenes;
    ft_input input;
    ft_simulation simulation;

    game.renderer = &renderer;
    if (renderer.initialize({LABEL_CANVAS, LABEL_CANVAS, LABEL_CANVAS}) != FT_ERR_SUCCESS
        || lantern_start(game, scenes, input, simulation, 42U) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    uint32_t index = 0U;

    auto deadline = frame_clock::now();
    while (index < LANTERN_FRAMES)
    {
        frame_sample &sample = samples[index];

        if (paced)
            pace(deadline);
        sample.start = frame_clock::now();
        sample.held = lantern_steer(game, scenes.active_id());
        if (lantern_sample(input, sample.held) != FT_ERR_SUCCESS
            || input.submit(simulation) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.submitted = frame_clock::now();
        if (simulation.step() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.stepped = frame_clock::now();
        if (scenes.present() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.drawn = frame_clock::now();
        sample.image = 0U;
        sample.horizontal = game.player.x;
        sample.vertical = game.player.y;
        sample.progress = game.wins;
        ++index;
        if ((index == 1U || index % 1000U == 0U)
            && !checkpoint(renderer, index, LABEL_CANVAS, sample))
            return (FT_FALSE);
    }
    return (simulation.completed_ticks() == LANTERN_FRAMES && game.wins == 55U);
}

static ft_bool vault_route(uint32_t offset, uint64_t side, ft_bool paced) noexcept
{
    vault room;
    ft_renderer renderer;
    vault_menu menu;

    menu.open = FT_FALSE;
    if (vault_initialize(room) != FT_ERR_SUCCESS
        || renderer.initialize({CANVAS, CANVAS, CANVAS}) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    uint32_t index = 0U;
    uint32_t keys = 0U;

    auto deadline = frame_clock::now();
    while (index < ROUTE_FRAMES)
    {
        frame_sample &sample = samples[offset + index];

        const uint64_t held = vault_route_action(index, side);
        if (held == 0U)
            return (FT_FALSE);
        if (paced)
            pace(deadline);
        sample.start = frame_clock::now();
        sample.held = held;
        if (room.clock.submit({sample.held, 0U, 0U}) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.submitted = frame_clock::now();
        if (room.clock.step() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.stepped = frame_clock::now();
        if (vault_draw(room, renderer, menu) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.drawn = frame_clock::now();
        sample.image = 0U;
        if (vault_keys(room, keys) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        sample.progress = keys;
        sample.horizontal = room.horizontal;
        sample.vertical = room.depth;
        ++index;
        if (vault_route_action(index, side) != held
            && !checkpoint(renderer, index, CANVAS, sample))
            return (FT_FALSE);
    }
    return (room.clock.completed_ticks() == ROUTE_FRAMES && vault_won(room, keys)
        && room.horizontal == 0 && room.depth == -425);
}

static ft_bool beacon_vault(ft_bool paced = FT_FALSE) noexcept
{
    uint32_t offset = 0U;

    while (offset < VAULT_FRAMES)
    {
        if (!vault_route(offset, WEST, paced)
            || !vault_route(offset + ROUTE_FRAMES, EAST, paced))
            return (FT_FALSE);
        offset += 2U * ROUTE_FRAMES;
    }
    return (FT_TRUE);
}

static int64_t nanoseconds(frame_clock::duration elapsed) noexcept
{
    return (std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count());
}

static int32_t report(uint32_t count) noexcept
{
    uint32_t index = 0U;

    std::puts("frame,input_ns,tick_ns,draw_ns,held,x,y,progress,image");
    while (index < count)
    {
        const frame_sample &sample = samples[index];

        if (std::printf("%" PRIu32 ",%" PRId64 ",%" PRId64 ",%" PRId64
            ",%" PRIu64 ",%" PRId32 ",%" PRId32 ",%" PRIu32 ",%" PRIu64 "\n",
            index + 1U, nanoseconds(sample.submitted - sample.start),
            nanoseconds(sample.stepped - sample.submitted),
            nanoseconds(sample.drawn - sample.stepped),
            sample.held, sample.horizontal, sample.vertical,
            sample.progress, sample.image) < 0)
            return (1);
        ++index;
    }
    if (std::fflush(stdout) != 0 || std::ferror(stdout))
        return (1);
    return (0);
}

static int32_t cycles_run(const char *text, ft_bool paced) noexcept
{
    uint32_t cycles = 0U;
    const char *end = text + std::strlen(text);
    const auto parsed = std::from_chars(text, end, cycles);

    if (parsed.ec != std::errc{} || parsed.ptr != end || cycles == 0U || cycles > 250U)
        return (2);
    while (cycles > 0U)
    {
        if (!lanterns(paced) || report(LANTERN_FRAMES) != 0
            || !beacon_vault(paced) || report(VAULT_FRAMES) != 0)
            return (1);
        --cycles;
    }
    return (0);
}

int main(int count, char **arguments)
{
    if (count == 3 && std::strcmp(arguments[1], "--soak") == 0)
        return (cycles_run(arguments[2], FT_TRUE));
    if (count == 3 && std::strcmp(arguments[1], "--check-cycles") == 0)
        return (cycles_run(arguments[2], FT_FALSE));
    const ft_bool check = count == 3 && std::strcmp(arguments[2], "--check") == 0;

    if ((count != 2 && !check) || (std::strcmp(arguments[1], "lanterns") != 0
        && std::strcmp(arguments[1], "vault") != 0))
    {
        std::fputs("Usage: check_engine_frames lanterns|vault [--check] or --soak|--check-cycles CYCLES\n", stderr);
        return (2);
    }
    const ft_bool use_vault = std::strcmp(arguments[1], "vault") == 0;
    const auto start = frame_clock::now();

    while (!check && frame_clock::now() - start < std::chrono::seconds(30))
    {
        if ((use_vault && !beacon_vault()) || (!use_vault && !lanterns()))
            return (1);
    }
    if (use_vault)
    {
        if (!beacon_vault())
            return (1);
        return (report(VAULT_FRAMES));
    }
    if (!lanterns())
        return (1);
    return (report(LANTERN_FRAMES));
}
