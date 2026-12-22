#include "test_card_game_engine_guard_fixture.hpp"

static int32_t check_open_choice(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.open_choice(0U, CARD_GAME_CHOICE_MODE, 10U, 1U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_open_choice_uninitialised)
{
    return (check_open_choice(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_open_choice_destroyed)
{
    return (check_open_choice(FT_TRUE));
}

static int32_t check_add_choice_option(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.add_choice_option(1U, {1U, 2U, 0U});
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_add_choice_option_uninitialised)
{
    return (check_add_choice_option(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_add_choice_option_destroyed)
{
    return (check_add_choice_option(FT_TRUE));
}

static int32_t check_choose_option(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.choose_option(1U, 0U, 1U, 2U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_choose_option_uninitialised)
{
    return (check_choose_option(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_choose_option_destroyed)
{
    return (check_choose_option(FT_TRUE));
}

static int32_t check_resolve_expired_choices(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.resolve_expired_choices(10U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_resolve_expired_choices_uninitialised)
{
    return (check_resolve_expired_choices(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_resolve_expired_choices_destroyed)
{
    return (check_resolve_expired_choices(FT_TRUE));
}

static int32_t check_resolve_all_pending_choices_to_default(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.resolve_all_pending_choices_to_default(&value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_resolve_all_pending_choices_to_default_uninitialised)
{
    return (check_resolve_all_pending_choices_to_default(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_resolve_all_pending_choices_to_default_destroyed)
{
    return (check_resolve_all_pending_choices_to_default(FT_TRUE));
}

static int32_t check_get_choice(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_choice choice{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    choice.choice_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_choice(1U, &choice);
        return ;
    }));
    FT_ASSERT_EQ(99U, choice.choice_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_choice_uninitialised)
{
    return (check_get_choice(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_choice_destroyed)
{
    return (check_get_choice(FT_TRUE));
}

static int32_t check_query_pending_choices(ft_bool destroyed)
{
    card_game_engine engine;
    std::vector<card_game_pending_choice_view> choices(1U);

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.query_pending_choices(0U, choices);
        return ;
    }));
    FT_ASSERT_EQ(1U, choices.size());
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_query_pending_choices_uninitialised)
{
    return (check_query_pending_choices(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_query_pending_choices_destroyed)
{
    return (check_query_pending_choices(FT_TRUE));
}

static int32_t check_query_legal_actions(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_legal_actions actions{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    actions.player_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.query_legal_actions(0U, &actions);
        return ;
    }));
    FT_ASSERT_EQ(99U, actions.player_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_query_legal_actions_uninitialised)
{
    return (check_query_legal_actions(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_query_legal_actions_destroyed)
{
    return (check_query_legal_actions(FT_TRUE));
}

static int32_t check_set_player_mana(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.set_player_mana(0U, 3U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_set_player_mana_uninitialised)
{
    return (check_set_player_mana(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_set_player_mana_destroyed)
{
    return (check_set_player_mana(FT_TRUE));
}

static int32_t check_modify_player_health(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.modify_player_health(0U, -1);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_modify_player_health_uninitialised)
{
    return (check_modify_player_health(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_modify_player_health_destroyed)
{
    return (check_modify_player_health(FT_TRUE));
}

static int32_t check_play_card(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.play_card(0U, 91U, 0U, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_play_card_uninitialised)
{
    return (check_play_card(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_play_card_destroyed)
{
    return (check_play_card(FT_TRUE));
}

static int32_t check_end_turn(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.end_turn();
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_end_turn_uninitialised)
{
    return (check_end_turn(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_end_turn_destroyed)
{
    return (check_end_turn(FT_TRUE));
}

static int32_t check_emit_event(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.emit_event(7U, 1U, 0U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_emit_event_uninitialised)
{
    return (check_emit_event(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_emit_event_destroyed)
{
    return (check_emit_event(FT_TRUE));
}

static int32_t check_resolve_events(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.resolve_events();
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_resolve_events_uninitialised)
{
    return (check_resolve_events(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_resolve_events_destroyed)
{
    return (check_resolve_events(FT_TRUE));
}

static int32_t check_advance_phase(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.advance_phase();
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_advance_phase_uninitialised)
{
    return (check_advance_phase(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_advance_phase_destroyed)
{
    return (check_advance_phase(FT_TRUE));
}

static int32_t check_get_player_health(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_player_health(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_player_health_uninitialised)
{
    return (check_get_player_health(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_player_health_destroyed)
{
    return (check_get_player_health(FT_TRUE));
}

static int32_t check_get_player_mana(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_player_mana(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_player_mana_uninitialised)
{
    return (check_get_player_mana(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_player_mana_destroyed)
{
    return (check_get_player_mana(FT_TRUE));
}

static int32_t check_get_board_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_board_count(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_board_count_uninitialised)
{
    return (check_get_board_count(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_board_count_destroyed)
{
    return (check_get_board_count(FT_TRUE));
}

static int32_t check_get_deck_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_deck_count(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_deck_count_uninitialised)
{
    return (check_get_deck_count(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_deck_count_destroyed)
{
    return (check_get_deck_count(FT_TRUE));
}

static int32_t check_get_hand_count(ft_bool destroyed)
{
    card_game_engine engine;
    uint32_t value = 99U;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.get_hand_count(0U, &value);
        return ;
    }));
    FT_ASSERT_EQ(99U, value);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_get_hand_count_uninitialised)
{
    return (check_get_hand_count(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_get_hand_count_destroyed)
{
    return (check_get_hand_count(FT_TRUE));
}

static int32_t check_hand_inspect(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.hand_inspect(0U, 0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_hand_inspect_uninitialised)
{
    return (check_hand_inspect(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_hand_inspect_destroyed)
{
    return (check_hand_inspect(FT_TRUE));
}

static int32_t check_draw_to_hand(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.draw_to_hand(0U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_draw_to_hand_uninitialised)
{
    return (check_draw_to_hand(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_draw_to_hand_destroyed)
{
    return (check_draw_to_hand(FT_TRUE));
}

static int32_t check_hand_remove_instance(ft_bool destroyed)
{
    card_game_engine engine;
    card_game_deck_card entry{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    entry.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.hand_remove_instance(0U, 1U, &entry);
        return ;
    }));
    FT_ASSERT_EQ(99U, entry.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_hand_remove_instance_uninitialised)
{
    return (check_hand_remove_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_hand_remove_instance_destroyed)
{
    return (check_hand_remove_instance(FT_TRUE));
}

static int32_t check_discard_hand_instance(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.discard_hand_instance(0U, 1U, 41U);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_discard_hand_instance_uninitialised)
{
    return (check_discard_hand_instance(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_discard_hand_instance_destroyed)
{
    return (check_discard_hand_instance(FT_TRUE));
}

static int32_t check_mulligan_hand(ft_bool destroyed)
{
    card_game_engine engine;
    uint64_t state = 123U;
    uint32_t instance_id = 1U;
    card_game_card_instance instance{};

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    instance.instance_id = 99U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.mulligan_hand(0U, &instance_id, 1U, &state);
        return ;
    }));
    FT_ASSERT_EQ(123U, state);
    FT_ASSERT_EQ(1U, instance_id);
    FT_ASSERT_EQ(99U, instance.instance_id);
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_mulligan_hand_uninitialised)
{
    return (check_mulligan_hand(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_mulligan_hand_destroyed)
{
    return (check_mulligan_hand(FT_TRUE));
}

static int32_t check_play_card_from_hand(ft_bool destroyed)
{
    card_game_engine engine;

    FT_ASSERT_EQ(1, prepare_inactive_engine(engine, destroyed));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)engine.play_card_from_hand(0U, 1U, 0U, ft_nullptr);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, engine.is_initialised());
    return (1);
}

FT_TEST(test_card_game_engine_guard_play_card_from_hand_uninitialised)
{
    return (check_play_card_from_hand(FT_FALSE));
}

FT_TEST(test_card_game_engine_guard_play_card_from_hand_destroyed)
{
    return (check_play_card_from_hand(FT_TRUE));
}

FT_TEST(test_card_game_engine_guard_live_play_paths)
{
    card_game_engine engine;
    card_game_deck_card drawn{};
    uint32_t count = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.initialize({3U, 4U, 20U, 5U, 10U, 10U}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.register_card(
        {91U, CARD_GAME_CREATURE, 1U, 2, 3, CARD_GAME_NO_EFFECT}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.start_match(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.deck_push_top_instance(0U, 1U, 91U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.draw_to_hand(0U, &drawn));
    FT_ASSERT_EQ(1U, drawn.instance_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.play_card_from_hand(0U, 1U, 0U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.play_card(0U, 91U, 0U, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.get_board_count(0U, &count));
    FT_ASSERT_EQ(2U, count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, engine.destroy());
    return (1);
}
