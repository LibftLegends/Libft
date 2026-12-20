#include "test_card_game_script_bridge_fixture.hpp"

#include "test_cma_failure_injection.hpp"

#ifdef LIBFT_TEST_BUILD

template <typename Operation>
static int32_t deny_bridge_allocation(ft_size_t size, Operation operation)
{
    test_cma_failure_controller controller;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
        controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    const int32_t result = operation();
    const ft_size_t live = controller.allocation_slots;
    const int32_t cleanup = test_cma_failure_controller_end(controller);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cleanup);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(size, controller.denied_size);
    FT_ASSERT_EQ(0U, live);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_null_source)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    const int32_t status = bridge.register_script_effect(ft_nullptr, 9U, &id);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(UINT32_MAX, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_zero_event)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    const int32_t status = bridge.register_script_effect("session_phase();", 0U, &id);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(UINT32_MAX, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_null_effect_id)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    const int32_t status = bridge.register_script_effect("session_phase();", 9U, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(UINT32_MAX, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_malformed_source)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    const int32_t status = bridge.register_script_effect("let x = ;", 9U, &id);
    FT_ASSERT_NEQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(UINT32_MAX, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_program_allocation_failure)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    FT_ASSERT_EQ(1, deny_bridge_allocation(sizeof(scripting_program), [&]()
    {
        return (bridge.register_script_effect("session_phase();", 9U, &id));
    }));
    FT_ASSERT_EQ(UINT32_MAX, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(0U, id);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_operation_limit_zero)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_operation_limit(71U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bridge.set_operation_limit(0U));
    FT_ASSERT_EQ(71U, bridge._scripting.get_operation_limit());
    return (1);
}

FT_TEST(test_card_game_script_bridge_operation_limit_excess)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_operation_limit(71U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, bridge.set_operation_limit(FT_SCRIPTING_MAX_OPERATIONS + 1U));
    FT_ASSERT_EQ(71U, bridge._scripting.get_operation_limit());
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_zero_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.register_context_key(0U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_duplicate_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.register_context_key(7U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_decreasing_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.register_context_key(6U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_zero_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.set_context_value(0U, 1));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_clear_zero_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.clear_context_value(0U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_clear_unknown_key)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.set_context_value(7U, 31));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, bridge.clear_context_value(11U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT_EQ(7U, bridge._context_values[0].key_id);
    FT_ASSERT_EQ(FT_TRUE, bridge._context_values[0].is_set);
    FT_ASSERT_EQ(31, bridge._context_values[0].value);
    return (1);
}

FT_TEST(test_card_game_script_bridge_context_key_capacity)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = 1U;
    while (id <= FT_CARD_GAME_SCRIPT_MAX_CONTEXT_KEYS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(id));
        ++id;
    }
    FT_ASSERT_EQ(FT_ERR_FULL, bridge.register_context_key(id));
    std::vector<uint32_t> keys;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.get_registered_context_keys(keys));
    FT_ASSERT_EQ(FT_CARD_GAME_SCRIPT_MAX_CONTEXT_KEYS, keys.size());
    FT_ASSERT_EQ(id - 1U, keys.back());
    return (1);
}

FT_TEST(test_card_game_script_bridge_null_registered_effect_count)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.get_registered_effect_count(ft_nullptr));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_catalog_allocation_preserves_output)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    std::vector<uint8_t> output(1U, 57U);
    const auto *storage = output.data();
    FT_ASSERT_EQ(1, deny_bridge_allocation(20U, [&]()
    {
        return (bridge.serialize_script_catalog(output));
    }));
    FT_ASSERT(output.data() == storage);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(57U, output[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_script_catalog(output));
    FT_ASSERT_EQ(20U, output.size());
    return (1);
}

FT_TEST(test_card_game_script_bridge_keys_allocation_preserves_output)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    std::vector<uint32_t> output(1U, 57U);
    const auto *storage = output.data();
    FT_ASSERT_EQ(1, deny_bridge_allocation(sizeof(uint32_t), [&]()
    {
        return (bridge.get_registered_context_keys(output));
    }));
    FT_ASSERT(output.data() == storage);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(57U, output[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.get_registered_context_keys(output));
    FT_ASSERT_EQ(7U, output[0]);
    return (1);
}

FT_TEST(test_card_game_script_bridge_context_allocation_preserves_output)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    std::vector<uint8_t> output(1U, 57U);
    const auto *storage = output.data();
    FT_ASSERT_EQ(1, deny_bridge_allocation(36U, [&]()
    {
        return (bridge.serialize_context_values(output));
    }));
    FT_ASSERT(output.data() == storage);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(57U, output[0]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_context_values(output));
    FT_ASSERT_EQ(36U, output.size());
    return (1);
}

#endif
