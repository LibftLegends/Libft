// A 24-second menu, play, checkpoint, restart, load and teardown cycle.
#include "../../../Examples/beacon_vault/menu.hpp"
#include "../../Reference/beacon_vault_route.hpp"
#include <charconv>
#include <chrono>
#include <cinttypes>
#include <cstdio>
#include <cstring>
#include <thread>

namespace
{
using session_clock = std::chrono::steady_clock;
constexpr uint32_t CYCLE_FRAMES = 1440U;

struct session_stats
{
    uint32_t publications;
    uint32_t rejected;
    ft_bool fail_next;
    int64_t longest;
    uint32_t slowest;
    uint32_t over_budget;
    int64_t save_time;
    int64_t load_time;
};

static int32_t present(void *context, const ft_render_frame &frame) noexcept
{
    auto &stats = *static_cast<session_stats *>(context);

    if (!frame.pixels || frame.number != stats.publications + 1U)
        return (FT_ERR_INVALID_STATE);
    if (stats.fail_next)
    {
        stats.fail_next = FT_FALSE;
        ++stats.rejected;
        return (FT_ERR_IO);
    }
    ++stats.publications;
    return (FT_ERR_SUCCESS);
}

static ft_bool expected_room(const vault &room, int32_t horizontal, int32_t depth,
    uint32_t keys) noexcept
{
    uint32_t actual = 0U;

    return (room.horizontal == horizontal && room.depth == depth
        && vault_keys(room, actual) == FT_ERR_SUCCESS && actual == keys);
}

static int64_t elapsed(session_clock::time_point start) noexcept
{
    return (std::chrono::duration_cast<std::chrono::nanoseconds>(
        session_clock::now() - start).count());
}

static ft_bool transition(vault &room, vault_menu &menu, uint32_t frame,
    const char *path, session_stats &stats) noexcept
{
    if (frame == 24U)
        return (!vault_confirm(room, menu, path) && !menu.open);
    if (frame == 456U)
    {
        // The freshly reserved scratch file is deliberately empty.
        menu = {};
        menu.selection = 2U;
        if (vault_confirm(room, menu, path) || !menu.open
            || std::strcmp(menu.message, "LOAD FAILED") != 0)
            return (FT_FALSE);
        menu.selection = 1U;
        const auto start = session_clock::now();

        if (vault_confirm(room, menu, path) || !menu.open
            || std::strcmp(menu.message, "SAVED") != 0)
            return (FT_FALSE);
        stats.save_time = elapsed(start);
    }
    if (frame == 480U)
    {
        menu.selection = 3U;
        if (vault_confirm(room, menu, path) || menu.open || !expected_room(room, 0, 350, 0U))
            return (FT_FALSE);
    }
    if (frame == 481U)
    {
        menu = {};
        menu.selection = 2U;
    }
    if (frame == 504U)
    {
        const auto start = session_clock::now();

        if (vault_confirm(room, menu, path) || menu.open)
            return (FT_FALSE);
        stats.load_time = elapsed(start);
    }
    if (frame == 1405U)
        menu = {};
    return (FT_TRUE);
}

static ft_bool resize(ft_renderer &renderer, uint32_t frame) noexcept
{
    ft_render_size size = CANVAS;

    if (frame == 120U)
        size = {641, 361};
    else if (frame == 720U)
        size = {480, 360};
    else if (frame != 360U && frame != 1200U)
        return (FT_TRUE);
    if (renderer.resize({CANVAS, size, size}) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    ft_render_frame capture = {};
    ft_render_point point = {};

    return (renderer.capture(capture) == FT_ERR_INVALID_STATE
        && renderer.window_to_canvas({size.width / 2, size.height / 2}, point) == FT_ERR_SUCCESS
        && point.x >= 159 && point.x <= 160 && point.y >= 89 && point.y <= 90);
}

static ft_bool draw(const vault &room, const vault_menu &menu, ft_renderer &renderer,
    uint32_t frame, session_stats &stats) noexcept
{
    if (frame == 180U || frame == 960U)
    {
        ft_render_frame before = {};
        ft_render_frame after = {};

        if (renderer.capture(before) != FT_ERR_SUCCESS)
            return (FT_FALSE);
        if (frame == 180U)
        {
            stats.fail_next = FT_TRUE;
            if (vault_draw(room, renderer, menu) != FT_ERR_IO)
                return (FT_FALSE);
        }
        else if (renderer.resize({CANVAS, CANVAS, {-1, 180}}) != FT_ERR_INVALID_ARGUMENT)
            return (FT_FALSE);
        if (renderer.capture(after) != FT_ERR_SUCCESS || before.number != after.number
            || before.pixels != after.pixels)
            return (FT_FALSE);
    }
    return (vault_draw(room, renderer, menu) == FT_ERR_SUCCESS);
}

static ft_bool tick(vault &room, uint32_t frame, uint64_t side) noexcept
{
    const uint64_t completed = room.clock.completed_ticks();

    if (frame < 24U || (frame >= 456U && frame <= 504U) || frame >= 1405U)
    {
        return (room.clock.set_paused(FT_TRUE) == FT_ERR_SUCCESS
            && room.clock.advance(16666667U, 1U) == FT_ERR_SUCCESS
            && room.clock.completed_ticks() == completed);
    }
    const uint64_t held = vault_route_action(static_cast<uint32_t>(completed), side);

    return (held != 0U && room.clock.set_paused(FT_FALSE) == FT_ERR_SUCCESS
        && room.clock.submit({held, 0U, 0U}) == FT_ERR_SUCCESS
        && room.clock.step() == FT_ERR_SUCCESS && room.clock.completed_ticks() == completed + 1U);
}

static ft_bool run_cycle(const char *path, uint64_t side, ft_bool paced,
    session_stats &stats, uint32_t &frame) noexcept
{
    vault room;
    vault_menu menu;
    ft_renderer renderer;
    uint32_t saved_pixels[CANVAS.width * CANVAS.height];
    int32_t first_position = -625;
    uint32_t first_key = 1U;

    if (side == EAST)
    {
        first_position = 625;
        first_key = 2U;
    }
    if (vault_initialize(room) != FT_ERR_SUCCESS
        || renderer.initialize({CANVAS, CANVAS, CANVAS}, present, &stats) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    const auto start = session_clock::now();

    while (frame < CYCLE_FRAMES)
    {
        if (paced)
            std::this_thread::sleep_until(start + std::chrono::nanoseconds(
                (frame + 1U) * FT_SIMULATION_SECOND / 60U));
        const auto begin = session_clock::now();

        if (!resize(renderer, frame) || !transition(room, menu, frame, path, stats)
            || !tick(room, frame, side) || !draw(room, menu, renderer, frame, stats))
            return (FT_FALSE);
        const int64_t duration = elapsed(begin);

        if (duration > stats.longest)
        {
            stats.longest = duration;
            stats.slowest = frame + 1U;
        }
        if (duration > 16666666)
            ++stats.over_budget;
        if (frame == 455U || frame == 456U || frame == 504U)
        {
            ft_render_frame pixels = {};

            if (!expected_room(room, first_position, -350, first_key)
                || room.clock.completed_ticks() != 432U
                || renderer.capture(pixels) != FT_ERR_SUCCESS
                || pixels.layout.surface.framebuffer.width != CANVAS.width
                || pixels.layout.surface.framebuffer.height != CANVAS.height)
                return (FT_FALSE);
            if (frame == 455U)
                std::memcpy(saved_pixels, pixels.pixels, sizeof(saved_pixels));
            else if (frame == 504U && std::memcmp(saved_pixels, pixels.pixels, sizeof(saved_pixels)))
                return (FT_FALSE);
        }
        ++frame;
    }
    menu.selection = 4U;
    return (menu.open && vault_confirm(room, menu, path)
        && expected_room(room, 0, -425, 3U) && vault_won(room, 3U)
        && room.clock.completed_ticks() == ROUTE_FRAMES && stats.publications == CYCLE_FRAMES
        && stats.rejected == 1U && renderer.destroy() == FT_ERR_SUCCESS);
}
}

int main(int count, char **arguments)
{
    if (count != 4 || (std::strcmp(arguments[1], "--check") != 0
        && std::strcmp(arguments[1], "--soak") != 0))
    {
        std::fputs("Usage: check_engine_session --check|--soak CYCLES UNUSED_PATH\n", stderr);
        return (2);
    }
    const ft_bool paced = std::strcmp(arguments[1], "--soak") == 0;
    uint32_t cycles = 0U;
    const char *end = arguments[2] + std::strlen(arguments[2]);
    const auto parsed = std::from_chars(arguments[2], end, cycles);

    if (parsed.ec != std::errc{} || parsed.ptr != end || cycles == 0U || cycles > 3600U)
        return (2);
    uint32_t cycle = 0U;

    while (cycle < cycles)
    {
        FILE *scratch = std::fopen(arguments[3], "wbx");

        if (!scratch)
            return (2);
        if (std::fclose(scratch) != 0)
        {
            (void)std::remove(arguments[3]);
            return (1);
        }
        session_stats stats = {};
        uint32_t frame = 0U;
        uint64_t side = WEST;

        if (cycle % 2U != 0U)
            side = EAST;
        const ft_bool passed = run_cycle(arguments[3], side, paced, stats, frame);
        if (std::remove(arguments[3]) != 0 || !passed)
        {
            std::fprintf(stderr, "Session failure at cycle %" PRIu32 ", frame %" PRIu32 "\n",
                cycle + 1U, frame + 1U);
            return (1);
        }
        ++cycle;
        if (std::printf("{\"cycle\":%" PRIu32 ",\"frames\":%" PRIu32 ",\"ticks\":%" PRIu32
            ",\"save_ns\":%" PRId64 ",\"load_ns\":%" PRId64 ",\"slowest_frame\":%" PRIu32
            ",\"longest_ns\":%" PRId64 ",\"over_budget\":%" PRIu32 "}\n",
            cycle, stats.publications, ROUTE_FRAMES, stats.save_time, stats.load_time,
            stats.slowest, stats.longest, stats.over_budget) < 0 || std::fflush(stdout) != 0)
            return (1);
    }
    return (0);
}
