#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Event/event.hpp"
#include "../../Modules/Engine/Simulation/simulation.hpp"
#include "../../Modules/Memory/CMA/cma.hpp"

namespace
{
struct world
{
    ft_event_queue events;
    uint64_t collected;
    uint64_t committed;
    int32_t result;
};

static int32_t pickup(void *context, const ft_simulation_tick &tick) noexcept
{
    world &game = *static_cast<world *>(context);

    return (game.events.post({1U, tick.index, 3U}));
}

static int32_t deliver(void *context, const ft_simulation_tick &) noexcept
{
    return (static_cast<world *>(context)->events.dispatch());
}

static int32_t increment(void *context, const ft_event &event) noexcept
{
    world &game = *static_cast<world *>(context);

    if (game.result != FT_ERR_SUCCESS)
        return (game.result);
    game.collected += event.value;
    return (FT_ERR_SUCCESS);
}

static int32_t commit(void *context, const ft_simulation_tick &) noexcept
{
    world &game = *static_cast<world *>(context);

    game.committed = game.collected;
    return (FT_ERR_SUCCESS);
}
}

FT_TEST(test_engine_event_simulation_delivery_before_commit)
{
    world game = {};
    ft_simulation clock;
    ft_simulation_callbacks callbacks = {};

    callbacks.update = pickup;
    callbacks.events = deliver;
    callbacks.commit = commit;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game.events.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game.events.subscribe(1U, increment, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.initialize({60U, 0U, 1U}, callbacks, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.advance(50000000U, 3U));
    FT_ASSERT_EQ(9U, game.committed);
    FT_ASSERT_EQ(3U, clock.completed_ticks());
    FT_ASSERT_EQ(0U, game.events.pending());
    return (1);
}

FT_TEST(test_engine_event_simulation_error_skips_commit_until_restored)
{
    world game = {};
    ft_simulation clock;
    ft_simulation_snapshot snapshot = {};
    ft_simulation_callbacks callbacks = {};

    callbacks.update = pickup;
    callbacks.events = deliver;
    callbacks.commit = commit;
    game.result = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game.events.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, game.events.subscribe(1U, increment, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.initialize({60U, 0U, 1U}, callbacks, &game));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.capture(snapshot));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, clock.step());
    FT_ASSERT_EQ(0U, clock.completed_ticks());
    FT_ASSERT_EQ(0U, game.committed);
    FT_ASSERT_EQ(0U, game.events.pending());
    game.result = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, clock.step());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.restore(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, clock.step());
    FT_ASSERT_EQ(3U, game.committed);
    return (1);
}

FT_TEST(test_engine_event_simulation_queue_with_restricted_allocator)
{
    world game = {};
    ft_event_queue moved;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const ft_bool worked = game.events.initialize() == FT_ERR_SUCCESS
        && game.events.subscribe(1U, increment, &game) == FT_ERR_SUCCESS
        && game.events.post({1U, 0U, 9U}) == FT_ERR_SUCCESS
        && moved.move(game.events) == FT_ERR_SUCCESS
        && moved.dispatch() == FT_ERR_SUCCESS
        && moved.unsubscribe(1U, increment, &game) == FT_ERR_SUCCESS
        && moved.destroy() == FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT(worked);
    FT_ASSERT_EQ(9U, game.collected);
    return (1);
}
