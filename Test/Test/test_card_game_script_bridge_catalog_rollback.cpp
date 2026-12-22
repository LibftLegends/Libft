#include "test_card_game_script_bridge_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

static int32_t register_existing_callbacks(card_game_engine &engine, uint32_t count)
{
    uint32_t index = 0U;

    while (index < count)
    {
        uint32_t id = UINT32_MAX;
        const int32_t status = engine.register_effect_callback(
            [](const card_game_engine &, const card_game_effect_context &,
                card_game_operation_buffer &, void *) noexcept -> int32_t
            {
                return (FT_ERR_SUCCESS);
            }, ft_nullptr, 20U, &id);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
        FT_ASSERT_EQ(index, id);
        ++index;
    }
    return (1);
}

static int32_t prepare_catalog(std::vector<uint8_t> &bytes, uint64_t &manifest)
{
    card_game_engine engine;
    card_game_script_bridge bridge;
    uint32_t id = UINT32_MAX;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 9U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("card_actor_id();", 10U, &id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.serialize_script_catalog(bytes));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.get_manifest_hash(&manifest));
    return (1);
}

FT_TEST(test_card_game_script_bridge_rollback_partial_registration)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    std::vector<uint8_t> bytes;
    uint64_t manifest = 0U;
    uint64_t before = 0U;
    uint64_t after = 0U;
    uint32_t id = UINT32_MAX;
    const uint32_t existing = FT_CARD_GAME_MAX_EFFECTS - 1U;

    FT_ASSERT_EQ(1, prepare_catalog(bytes, manifest));
    FT_ASSERT_EQ(1, register_existing_callbacks(engine, existing));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_rules_hash(&before));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, bridge.load_script_catalog(bytes.data(),
        static_cast<uint32_t>(bytes.size()), manifest));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_rules_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 11U, &id));
    FT_ASSERT_EQ(existing, id);
    return (1);
}

FT_TEST(test_card_game_script_bridge_rollback_manifest_mismatch)
{
    card_game_engine engine;
    card_game_script_bridge bridge;

    FT_ASSERT_EQ(1, prepare_bridge(engine, bridge));
    std::vector<uint8_t> bytes;
    uint64_t manifest = 0U;
    uint64_t before = 0U;
    uint64_t after = 0U;
    uint32_t id = UINT32_MAX;
    const uint32_t existing = 1U;

    FT_ASSERT_EQ(1, prepare_catalog(bytes, manifest));
    FT_ASSERT_EQ(1, register_existing_callbacks(engine, existing));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_rules_hash(&before));
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, bridge.load_script_catalog(bytes.data(),
        static_cast<uint32_t>(bytes.size()), manifest ^ 1U));
    FT_ASSERT_EQ(1, check_bridge_count(bridge, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_rules_hash(&after));
    FT_ASSERT_EQ(before, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, bridge.register_script_effect("session_phase();", 11U, &id));
    FT_ASSERT_EQ(existing, id);
    return (1);
}

#endif
