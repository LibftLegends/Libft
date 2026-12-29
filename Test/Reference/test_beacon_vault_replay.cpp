// Compare an uninterrupted route with a fresh game loaded at a tick boundary.
#include "beacon_vault_route.hpp"
#include "../../Examples/beacon_vault/view.hpp"
#include <cinttypes>
#include <cstdio>
#include <cstring>

static ft_bool match_state(const vault &live, const vault &restored) noexcept
{
    uint32_t live_keys;
    uint32_t restored_keys;
    ft_simulation_snapshot first = {};
    ft_simulation_snapshot second = {};

    if (vault_keys(live, live_keys) != FT_ERR_SUCCESS
        || vault_keys(restored, restored_keys) != FT_ERR_SUCCESS
        || live.clock.capture(first) != FT_ERR_SUCCESS
        || restored.clock.capture(second) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (live.horizontal == restored.horizontal && live.depth == restored.depth
        && live_keys == restored_keys && first.next.index == second.next.index
        && first.next.actions.held == second.next.actions.held
        && first.next.actions.pressed == second.next.actions.pressed
        && first.next.actions.released == second.next.actions.released
        && first.pending_ticks == second.pending_ticks && first.fraction == second.fraction
        && first.paused == second.paused);
}

static ft_bool match_view(const vault &live, const vault &restored) noexcept
{
    ft_renderer first;
    ft_renderer second;
    ft_render_frame first_frame = {};
    ft_render_frame second_frame = {};
    vault_menu menu;

    menu.open = FT_FALSE;
    if (first.initialize({CANVAS, CANVAS, CANVAS}) != FT_ERR_SUCCESS
        || second.initialize({CANVAS, CANVAS, CANVAS}) != FT_ERR_SUCCESS
        || vault_draw(live, first, menu) != FT_ERR_SUCCESS
        || vault_draw(restored, second, menu) != FT_ERR_SUCCESS
        || first.capture(first_frame) != FT_ERR_SUCCESS
        || second.capture(second_frame) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    return (std::memcmp(first_frame.pixels, second_frame.pixels,
        CANVAS.width * CANVAS.height * sizeof(uint32_t)) == 0);
}

static ft_bool replay_route(const char *path, uint64_t side, uint32_t checkpoint) noexcept
{
    vault live;
    vault restored;
    ft_simulation_snapshot saved = {};
    uint32_t index = 0U;

    if (vault_initialize(live) != FT_ERR_SUCCESS)
        return (FT_FALSE);
    while (index < checkpoint)
    {
        if (live.clock.submit({vault_route_action(index, side), 0U, 0U}) != FT_ERR_SUCCESS
            || live.clock.step() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        ++index;
    }
    // Preserve a partial tick and a pending edge. Neither belongs in a BV1 save.
    if (live.clock.advance(5000000U, 0U) != FT_ERR_SUCCESS
        || live.clock.submit({side, side, 0U}) != FT_ERR_SUCCESS
        || live.clock.capture(saved) != FT_ERR_SUCCESS
        || saved.next.index != checkpoint || saved.next.actions.pressed != side
        || saved.fraction != 300000000U || vault_save(live, path) != FT_ERR_SUCCESS
        || vault_initialize(restored) != FT_ERR_SUCCESS
        || vault_load(restored, path) != FT_ERR_SUCCESS
        || restored.clock.completed_ticks() != 0U || match_state(live, restored)
        || restored.clock.restore(saved) != FT_ERR_SUCCESS
        || !match_state(live, restored) || !match_view(live, restored))
        return (FT_FALSE);
    while (index < ROUTE_FRAMES)
    {
        ft_simulation_snapshot before = {};
        ft_simulation_difference difference = {};
        const uint64_t held = vault_route_action(index, side);

        if (live.clock.submit({held, 0U, 0U}) != FT_ERR_SUCCESS
            || live.clock.capture(before) != FT_ERR_SUCCESS
            || live.clock.step() != FT_ERR_SUCCESS)
            return (FT_FALSE);
        const ft_simulation_record record = {FT_SIMULATION_VERSION, before.next, FT_FALSE, 0U};

        if (restored.clock.replay(record, difference) != FT_ERR_SUCCESS
            || !match_state(live, restored))
            return (FT_FALSE);
        ++index;
        if (vault_route_action(index, side) != held)
        {
            if (restored.clock.replay(record, difference) != FT_ERR_INVALID_ARGUMENT
                || !match_state(live, restored) || !match_view(live, restored))
                return (FT_FALSE);
        }
    }
    uint32_t keys;

    return (vault_keys(restored, keys) == FT_ERR_SUCCESS && vault_won(restored, keys)
        && restored.clock.completed_ticks() == ROUTE_FRAMES);
}

int main(int count, char **arguments)
{
    constexpr uint32_t CHECKPOINTS[] = {0, 180, 432, 747, 997, 1272, 1332};
    ft_size_t index = 0U;

    if (count != 2)
        return (2);
    FILE *scratch = std::fopen(arguments[1], "wbx");
    if (scratch == ft_nullptr || std::fclose(scratch) != 0)
        return (2);
    while (index < sizeof(CHECKPOINTS) / sizeof(CHECKPOINTS[0]))
    {
        if (!replay_route(arguments[1], WEST, CHECKPOINTS[index])
            || !replay_route(arguments[1], EAST, CHECKPOINTS[index]))
        {
            std::fprintf(stderr, "Vault replay failed after %" PRIu32 " ticks\n",
                CHECKPOINTS[index]);
            (void)std::remove(arguments[1]);
            return (1);
        }
        ++index;
    }
    if (std::remove(arguments[1]) != 0)
        return (1);
    std::puts("Both routes matched at seven restore points.");
    return (0);
}
