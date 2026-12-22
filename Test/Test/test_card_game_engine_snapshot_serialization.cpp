#include "test_card_game_engine_snapshot_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t check_serialization_failure(ft_size_t call)
{
    card_game_engine engine;
    std::vector<uint8_t> expected;
    std::vector<uint8_t> output{7U, 15U, 23U};
    const std::vector<uint8_t> original = output;
    const auto *storage = output.data();
    const auto capacity = output.capacity();

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_snapshot(expected));
    ft_size_t bytes = expected.size();
    if (call < 10U)
        bytes = SNAPSHOT_STAGE_BYTES[call - 1U];
    FT_ASSERT_EQ(1, check_snapshot_allocation(call, bytes, [&]()
    {
        return (engine.serialize_snapshot(output));
    }));
    FT_ASSERT(output.data() == storage);
    FT_ASSERT_EQ(capacity, output.capacity());
    FT_ASSERT(output == original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.serialize_snapshot(output));
    FT_ASSERT(output == expected);
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_candidate)
{
    FT_ASSERT_EQ(1, check_serialization_failure(1U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_events)
{
    FT_ASSERT_EQ(1, check_serialization_failure(2U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_host_intents)
{
    FT_ASSERT_EQ(1, check_serialization_failure(3U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_zone_entries)
{
    FT_ASSERT_EQ(1, check_serialization_failure(4U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_pools)
{
    FT_ASSERT_EQ(1, check_serialization_failure(5U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_units)
{
    FT_ASSERT_EQ(1, check_serialization_failure(6U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_allowances)
{
    FT_ASSERT_EQ(1, check_serialization_failure(7U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_choices)
{
    FT_ASSERT_EQ(1, check_serialization_failure(8U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_usage_limits)
{
    FT_ASSERT_EQ(1, check_serialization_failure(9U));
    return (1);
}

FT_TEST(test_card_game_engine_serialize_snapshot_denied_wire_storage)
{
    FT_ASSERT_EQ(1, check_serialization_failure(10U));
    return (1);
}

FT_TEST(test_card_game_engine_get_snapshot_null_output_before_allocation)
{
    card_game_engine engine;
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t result = engine.get_snapshot(ft_nullptr);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    return (1);
}

FT_TEST(test_card_game_engine_create_delta_null_output_before_allocation)
{
    card_game_engine engine;
    test_cma_failure_controller controller;
    card_game_snapshot baseline;

    FT_ASSERT_EQ(1, populate_snapshot_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_snapshot(&baseline));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t result = engine.create_delta(baseline, ft_nullptr);
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    return (1);
}

#endif
