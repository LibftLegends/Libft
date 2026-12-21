#include "test_card_game_engine_guard_fixture.hpp"

static int32_t guard_effect(card_game_engine &, uint32_t, uint32_t,
    void *) noexcept
{
    return (FT_ERR_SUCCESS);
}

static int32_t guard_callback(const card_game_engine &,
    const card_game_effect_context &, card_game_operation_buffer &,
    void *user_data) noexcept
{
    *static_cast<uint32_t *>(user_data) += 1U;
    return (FT_ERR_SUCCESS);
}

static int32_t check_register_card(ft_bool destroyed)
{
    card_game_engine engine;
    const card_game_card_definition card{91U, CARD_GAME_CREATURE, 1U,
        2, 3, CARD_GAME_NO_EFFECT};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_card(card);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_card_uninitialised)
{
    return (check_register_card(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_card_destroyed)
{
    return (check_register_card(FT_TRUE));
}

static int32_t check_register_card_with_type(ft_bool destroyed)
{
    card_game_engine engine;
    const card_game_card_definition card{91U, CARD_GAME_CREATURE, 1U,
        2, 3, CARD_GAME_NO_EFFECT};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_card_with_type(card, 4U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_card_with_type_uninitialised)
{
    return (check_register_card_with_type(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_card_with_type_destroyed)
{
    return (check_register_card_with_type(FT_TRUE));
}

static int32_t check_register_card_type(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_card_type({4U, 3U, 2U});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_card_type_uninitialised)
{
    return (check_register_card_type(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_card_type_destroyed)
{
    return (check_register_card_type(FT_TRUE));
}

static int32_t check_get_card_type(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_card_type_definition type{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    type.type_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_card_type(4U, &type);
        return ;
    }));
    FT_ASSERT_EQ(99U, type.type_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_card_type_uninitialised)
{
    return (check_get_card_type(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_card_type_destroyed)
{
    return (check_get_card_type(FT_TRUE));
}

static int32_t check_register_effect(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_effect(guard_effect, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_effect_uninitialised)
{
    return (check_register_effect(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_effect_destroyed)
{
    return (check_register_effect(FT_TRUE));
}

static int32_t check_register_effect_callback(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_effect_callback(
        guard_callback, &calls, 7U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_uninitialised)
{
    return (check_register_effect_callback(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_destroyed)
{
    return (check_register_effect_callback(FT_TRUE));
}

static int32_t check_register_effect_callback_with_priority(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_effect_callback_with_priority(
        guard_callback, &calls, 7U, 2U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_with_priority_uninitialised)
{
    return (check_register_effect_callback_with_priority(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_with_priority_destroyed)
{
    return (check_register_effect_callback_with_priority(FT_TRUE));
}

static int32_t check_register_effect_callback_with_usage_limit(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_effect_callback_with_usage_limit(
        guard_callback, &calls, 7U, 2U, 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_with_usage_limit_uninitialised)
{
    return (check_register_effect_callback_with_usage_limit(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_effect_callback_with_usage_limit_destroyed)
{
    return (check_register_effect_callback_with_usage_limit(FT_TRUE));
}

static int32_t check_unregister_effect_callback(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t calls = 0U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.unregister_effect_callback(0U, guard_callback, &calls));
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_unregister_effect_callback_uninitialised)
{
    return (check_unregister_effect_callback(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_unregister_effect_callback_destroyed)
{
    return (check_unregister_effect_callback(FT_TRUE));
}

static int32_t check_register_host_intent_type(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_host_intent_type(
        {601U, 1U, 2U, {CARD_GAME_HOST_INTENT_U32, CARD_GAME_HOST_INTENT_U32}});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_host_intent_type_uninitialised)
{
    return (check_register_host_intent_type(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_host_intent_type_destroyed)
{
    return (check_register_host_intent_type(FT_TRUE));
}

static int32_t check_get_pending_host_intent_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_pending_host_intent_count(&value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_pending_host_intent_count_uninitialised)
{
    return (check_get_pending_host_intent_count(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_pending_host_intent_count_destroyed)
{
    return (check_get_pending_host_intent_count(FT_TRUE));
}

static int32_t check_get_next_host_intent_sequence(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t state = 123U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_next_host_intent_sequence(&state);
        return ;
    }));
    FT_ASSERT_EQ(123U, state);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_next_host_intent_sequence_uninitialised)
{
    return (check_get_next_host_intent_sequence(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_next_host_intent_sequence_destroyed)
{
    return (check_get_next_host_intent_sequence(FT_TRUE));
}

static int32_t check_inspect_pending_host_intent(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_host_intent_record record{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    record.sequence = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.inspect_pending_host_intent(0U, &record);
        return ;
    }));
    FT_ASSERT_EQ(99U, record.sequence);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_inspect_pending_host_intent_uninitialised)
{
    return (check_inspect_pending_host_intent(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_inspect_pending_host_intent_destroyed)
{
    return (check_inspect_pending_host_intent(FT_TRUE));
}

static int32_t check_peek_pending_host_intent(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_host_intent_record record{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    record.sequence = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.peek_pending_host_intent(&record);
        return ;
    }));
    FT_ASSERT_EQ(99U, record.sequence);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_peek_pending_host_intent_uninitialised)
{
    return (check_peek_pending_host_intent(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_peek_pending_host_intent_destroyed)
{
    return (check_peek_pending_host_intent(FT_TRUE));
}

static int32_t check_acknowledge_host_intent(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.acknowledge_host_intent(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_acknowledge_host_intent_uninitialised)
{
    return (check_acknowledge_host_intent(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_acknowledge_host_intent_destroyed)
{
    return (check_acknowledge_host_intent(FT_TRUE));
}

static int32_t check_register_phase(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_phase({1U, 1U, 0U, 0U, UINT32_MAX});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_phase_uninitialised)
{
    return (check_register_phase(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_phase_destroyed)
{
    return (check_register_phase(FT_TRUE));
}

static int32_t check_register_zone(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_zone({41U, 8U, 1U, FT_TRUE});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_zone_uninitialised)
{
    return (check_register_zone(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_zone_destroyed)
{
    return (check_register_zone(FT_TRUE));
}

static int32_t check_configure_draw_policy(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.configure_draw_policy(
        {41U, 42U, FT_TRUE, 601U, 1U, 602U, 1U});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_configure_draw_policy_uninitialised)
{
    return (check_configure_draw_policy(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_configure_draw_policy_destroyed)
{
    return (check_configure_draw_policy(FT_TRUE));
}

static int32_t check_get_zone(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_zone_definition zone{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    zone.zone_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_zone(41U, &zone);
        return ;
    }));
    FT_ASSERT_EQ(99U, zone.zone_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_zone_uninitialised)
{
    return (check_get_zone(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_zone_destroyed)
{
    return (check_get_zone(FT_TRUE));
}

static int32_t check_start_match_default(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.start_match(2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_start_match_default_uninitialised)
{
    return (check_start_match_default(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_start_match_default_destroyed)
{
    return (check_start_match_default(FT_TRUE));
}

static int32_t check_start_match_configured(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.start_match(2U, {0U, 20U, 5U, 0U, FT_FALSE, FT_FALSE});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_start_match_configured_uninitialised)
{
    return (check_start_match_configured(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_start_match_configured_destroyed)
{
    return (check_start_match_configured(FT_TRUE));
}

static int32_t check_register_start_override(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.register_start_override(
        {1U, 0U, CARD_GAME_START_HEALTH, CARD_GAME_START_OVERRIDE_ADD, 2U, 1U});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_register_start_override_uninitialised)
{
    return (check_register_start_override(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_register_start_override_destroyed)
{
    return (check_register_start_override(FT_TRUE));
}
