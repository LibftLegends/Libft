#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Synchronisation/synchronisation.hpp"

FT_TEST(test_multiplayer_synchronisation_observe_reverse)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_observe(clock, 12U, 11U, 88U));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(5U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_observe_old)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sync_observe(clock, 4U, 12U, 200U));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(5U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_observe_duplicate)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sync_observe(clock, 5U, 10U, 110U));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(5U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_observe_regress)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, sync_observe(clock, 10U, 12U, 99U));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(5U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_observe_overflow)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, sync_observe(clock, 10U, 12U, UINT64_MAX));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(5U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}

FT_TEST(test_multiplayer_synchronisation_observe_malformed)
{
    ft_tick_sync clock = {10U, 102U, 5U, FT_TRUE};
    clock.round_trip = 11U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, sync_observe(clock, 10U, 12U, 120U));
    FT_ASSERT_EQ(10U, clock.received);
    FT_ASSERT_EQ(102U, clock.estimated);
    FT_ASSERT_EQ(11U, clock.round_trip);
    clock.round_trip = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, sync_observe(clock, 12U, 14U, 109U));
    FT_ASSERT_EQ(110U, clock.estimated);
    FT_ASSERT_EQ(2U, clock.round_trip);
    return (1);
}
