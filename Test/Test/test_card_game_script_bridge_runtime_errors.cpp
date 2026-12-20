#include "test_card_game_script_bridge_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t install_effect(card_game_script_bridge &bridge,
    const char *source, ft_bool use_catalog)
{
    uint32_t id = UINT32_MAX;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect(source, 901U, &id));
    if (use_catalog == FT_TRUE)
    {
        std::vector<uint8_t> bytes;
        uint64_t manifest = 0U;
        card_game_engine *engine = bridge._engine;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_script_catalog(bytes));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.get_manifest_hash(&manifest));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.destroy());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.initialize(*engine));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.load_script_catalog(bytes.data(),
            static_cast<uint32_t>(bytes.size()), manifest));
    }
    return (1);
}

static int32_t check_script_failure(card_game_engine &engine,
    card_game_script_bridge &bridge, int32_t expected)
{
    uint64_t before = 0U;
    uint64_t after = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.emit_event(901U, 1U, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_random_state(&before));
    FT_ASSERT_EQ(expected, engine.resolve_events());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_random_state(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT(bridge._active_context == ft_nullptr);
    FT_ASSERT(bridge._active_operations == ft_nullptr);
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 1U));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unknown_context_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "context_value(8);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_NOT_FOUND));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unknown_context_from_catalog)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "context_value(8);", FT_TRUE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_NOT_FOUND));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unset_context_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "context_value(7);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_STATE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unset_context_from_catalog)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "context_value(7);", FT_TRUE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_STATE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unknown_choice_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "choice_selected_id(3);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_NOT_FOUND));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unknown_choice_from_catalog)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "choice_selected_id(3);", FT_TRUE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_NOT_FOUND));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unresolved_choice_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    uint32_t choice = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.open_choice(0U, CARD_GAME_CHOICE_TARGET,
        100U, 0U, &choice));
    FT_ASSERT_EQ(1U, choice);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_choice_option(choice, {17U, 0U, 0U}));
    FT_ASSERT_EQ(1, install_effect(bridge, "choice_selected_id(1);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_STATE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_unresolved_choice_from_catalog)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    uint32_t choice = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.open_choice(0U, CARD_GAME_CHOICE_TARGET,
        100U, 0U, &choice));
    FT_ASSERT_EQ(1U, choice);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.add_choice_option(choice, {17U, 0U, 0U}));
    FT_ASSERT_EQ(1, install_effect(bridge, "choice_selected_id(1);", FT_TRUE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_STATE));
    return (1);
}

FT_TEST(test_card_game_script_bridge_zero_bound_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "random_bounded(0);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

FT_TEST(test_card_game_script_bridge_excess_bound_direct)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_context_key(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(1, install_effect(bridge, "random_bounded(4294967296);", FT_FALSE));
    FT_ASSERT_EQ(1, check_script_failure(engine, bridge, FT_ERR_INVALID_ARGUMENT));
    return (1);
}

#endif
