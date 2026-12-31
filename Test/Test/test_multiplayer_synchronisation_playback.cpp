#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Synchronisation/synchronisation.hpp"

FT_TEST(test_multiplayer_synchronisation_playback_mid)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 10U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(1U, pair.first);
    FT_ASSERT_EQ(2U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0.5, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_late)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 11U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(1U, pair.first);
    FT_ASSERT_EQ(2U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0.75, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_exact)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 12U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(2U, pair.first);
    FT_ASSERT_EQ(2U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_last)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 28U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(3U, pair.first);
    FT_ASSERT_EQ(3U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_extrapolate)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 30U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(3U, pair.first);
    FT_ASSERT_EQ(3U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_delay)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 13U, 4U, ticks, 4U, pair));
    FT_ASSERT_EQ(1U, pair.first);
    FT_ASSERT_EQ(2U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0.25, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_early)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 10U, 60U, ticks, 4U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_start)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 10U, 52U, ticks, 4U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_floor)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 11U, 250U, ticks, 4U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_wide)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(5U, clock.round_trip);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 20U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(2U, pair.first);
    FT_ASSERT_EQ(3U, pair.second);
    FT_ASSERT_DOUBLE_EQ(0.5, pair.fraction);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_reset)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    clock = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sync_playback(clock, 10U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_back)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sync_playback(clock, 9U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_null)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_playback(clock, 10U, 0U, nullptr, 4U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_empty)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_playback(clock, 10U, 0U, ticks, 0U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_oversize)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sync_playback(clock, 10U, 0U, ticks, SIZE_MAX, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_overflow)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sync_playback(clock, UINT64_MAX, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_duplicate)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    const uint64_t invalid[] = {100U, 104U, 104U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_playback(clock, 10U, 0U, invalid, 3U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_reverse)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    const uint64_t invalid[] = {100U, 104U, 1U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_playback(clock, 10U, 0U, invalid, 3U, pair));
    FT_ASSERT_EQ(8U, pair.first);
    FT_ASSERT_EQ(9U, pair.second);
    FT_ASSERT_DOUBLE_EQ(-1, pair.fraction);
    clock = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 0U, 0U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 0U, 0U, ticks, 1U, pair));
    FT_ASSERT_EQ(0U, pair.first);
    FT_ASSERT_EQ(0U, pair.second);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_playback_large)
{
    ft_tick_sync clock = {};
    const uint64_t ticks[] = {50U, 100U, 104U, 120U};
    ft_tick_pair pair = {8U, 9U, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 5U, 10U, 100U));
    const uint64_t end[] = {UINT64_MAX - 4U, UINT64_MAX};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 11U, 11U, UINT64_MAX - 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 11U, 0U, end, 2U, pair));
    FT_ASSERT_DOUBLE_EQ(0.5, pair.fraction);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_playback(clock, 11U, 0U, ticks, 4U, pair));
    FT_ASSERT_EQ(3U, pair.first);
    return (1);
}
