#include "test_card_game_script_bridge_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_script_bridge_register_script_effect_fresh)
{
    card_game_script_bridge bridge;

    uint32_t value = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.register_script_effect("session_phase();", 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(71U, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_script_effect_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    uint32_t value = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.register_script_effect("session_phase();", 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(71U, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_policy_manifest_hash_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_policy_manifest_hash(17U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_policy_manifest_hash_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_policy_manifest_hash(17U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_serialize_script_catalog_fresh)
{
    card_game_script_bridge bridge;

    std::vector<uint8_t> bytes(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.serialize_script_catalog(bytes);
        return ;
    }));
    FT_ASSERT_EQ(1U, bytes.size());
    FT_ASSERT_EQ(71U, bytes[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_serialize_script_catalog_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    std::vector<uint8_t> bytes(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.serialize_script_catalog(bytes);
        return ;
    }));
    FT_ASSERT_EQ(1U, bytes.size());
    FT_ASSERT_EQ(71U, bytes[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_script_catalog_fresh)
{
    card_game_script_bridge bridge;

    card_game_engine source_engine;
    card_game_script_bridge source;
    std::vector<uint8_t> bytes;
    FT_ASSERT_EQ(1, prepare_bridge(source_engine, source));
    uint64_t manifest = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_manifest_hash(&manifest));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_script_catalog(bytes));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.load_script_catalog(bytes.data(), static_cast<uint32_t>(bytes.size()), manifest);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_load_script_catalog_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    card_game_engine source_engine;
    card_game_script_bridge source;
    std::vector<uint8_t> bytes;
    FT_ASSERT_EQ(1, prepare_bridge(source_engine, source));
    uint64_t manifest = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_manifest_hash(&manifest));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_script_catalog(bytes));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.load_script_catalog(bytes.data(), static_cast<uint32_t>(bytes.size()), manifest);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_operation_limit_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_operation_limit(10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_operation_limit_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_operation_limit(10U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_context_key_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.register_context_key(7U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_register_context_key_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.register_context_key(7U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_context_value_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_context_value(7U, 5);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_set_context_value_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.set_context_value(7U, 5);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_clear_context_value_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.clear_context_value(7U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_clear_context_value_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.clear_context_value(7U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_serialize_context_values_fresh)
{
    card_game_script_bridge bridge;

    std::vector<uint8_t> bytes(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.serialize_context_values(bytes);
        return ;
    }));
    FT_ASSERT_EQ(1U, bytes.size());
    FT_ASSERT_EQ(71U, bytes[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_serialize_context_values_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    std::vector<uint8_t> bytes(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.serialize_context_values(bytes);
        return ;
    }));
    FT_ASSERT_EQ(1U, bytes.size());
    FT_ASSERT_EQ(71U, bytes[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_context_values_fresh)
{
    card_game_script_bridge bridge;

    card_game_engine source_engine;
    card_game_script_bridge source;
    std::vector<uint8_t> bytes;
    FT_ASSERT_EQ(1, prepare_bridge(source_engine, source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_context_values(bytes));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.restore_context_values(bytes.data(), static_cast<uint32_t>(bytes.size()));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_restore_context_values_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    card_game_engine source_engine;
    card_game_script_bridge source;
    std::vector<uint8_t> bytes;
    FT_ASSERT_EQ(1, prepare_bridge(source_engine, source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.serialize_context_values(bytes));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.restore_context_values(bytes.data(), static_cast<uint32_t>(bytes.size()));
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_registered_context_keys_fresh)
{
    card_game_script_bridge bridge;

    std::vector<uint32_t> keys(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_registered_context_keys(keys);
        return ;
    }));
    FT_ASSERT_EQ(1U, keys.size());
    FT_ASSERT_EQ(71U, keys[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_registered_context_keys_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    std::vector<uint32_t> keys(1U, 71U);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_registered_context_keys(keys);
        return ;
    }));
    FT_ASSERT_EQ(1U, keys.size());
    FT_ASSERT_EQ(71U, keys[0]);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_registered_effect_count_fresh)
{
    card_game_script_bridge bridge;

    uint32_t value = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_registered_effect_count(&value);
        return ;
    }));
    FT_ASSERT_EQ(71U, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_registered_effect_count_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    uint32_t value = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_registered_effect_count(&value);
        return ;
    }));
    FT_ASSERT_EQ(71U, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_manifest_hash_fresh)
{
    card_game_script_bridge bridge;

    uint64_t hash = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_manifest_hash(&hash);
        return ;
    }));
    FT_ASSERT_EQ(71U, hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_get_manifest_hash_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    uint64_t hash = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.get_manifest_hash(&hash);
        return ;
    }));
    FT_ASSERT_EQ(71U, hash);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_destroy_fresh)
{
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    return (1);
}

FT_TEST(test_card_game_script_bridge_destroy_twice)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    uint32_t id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 7U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, bridge._initialised_state);
    FT_ASSERT_EQ(0U, bridge._binding_count);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_initialize_twice)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    uint32_t id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 7U, &id));
    const auto *program = bridge._bindings[0].program;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.initialize(engine);
        return ;
    }));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    FT_ASSERT_EQ(1U, bridge._context_key_count);
    FT_ASSERT(bridge._bindings[0].program == program);
    return (1);
}

FT_TEST(test_card_game_script_bridge_initialize_engine_fresh)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.initialize(engine);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

FT_TEST(test_card_game_script_bridge_initialize_engine_destroyed)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, initialize_bridge_engine(engine));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)bridge.initialize(engine);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, bridge._initialised_state);
    FT_ASSERT(bridge._engine == ft_nullptr);
    return (1);
}

#endif
