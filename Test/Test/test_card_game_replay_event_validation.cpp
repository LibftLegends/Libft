#include "test_card_game_replay_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_replay_invalid_visibility)
{
    card_game_replay owner;

    card_game_replay_header header = replay_header();
    header.visibility_mode = static_cast<card_game_replay_visibility_mode>(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.initialize(header));
    FT_ASSERT(owner._events == ft_nullptr);
    FT_ASSERT_EQ(1, populate_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_append_zero_sequence)
{
    card_game_replay owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(replay_header()));
    card_game_replay_event event = replay_event(3U);
    event.sequence = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(0U, owner.event_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_zero_command)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = static_cast<card_game_command_type>(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unknown_command)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = static_cast<card_game_command_type>(99U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_excess_private_bytes)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.private_size = FT_CARD_GAME_REPLAY_PRIVATE_BYTES + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_zero_draw_count)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_DRAW_CARD;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_excess_draw_count)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_DRAW_CARD;
    event.draw_count = FT_CARD_GAME_MAX_DRAW_COUNT + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_excess_discard_count)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_DRAW_CARD;
    event.draw_count = 1U;
    event.required_discard_count = FT_CARD_GAME_MAX_REQUIRED_DISCARD_COUNT + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unexpected_draw)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.draw_count = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unexpected_discard)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.required_discard_count = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_missing_choice)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_CHOOSE_OPTION;
    event.target_instance = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_missing_option)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_CHOOSE_OPTION;
    event.card_id = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unexpected_source)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.source_instance_id = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unexpected_epoch)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.authoritative_epoch = 5U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_non_server_expiry)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_excess_expiry_results)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_RESOLVE_EXPIRED_CHOICES;
    event.player_id = CARD_GAME_SERVER_ACTOR_ID;
    event.result_value = FT_CARD_GAME_MAX_CHOICES + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_unexpected_result)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.result_value = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_same_sequence)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.sequence = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_decreasing_sequence)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.sequence = 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_effect_without_card_id)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_PLAY_EFFECT;
    event.source_instance_id = 9U;
    event.target_instance = 3U;
    event.destination_zone_id = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_effect_without_source_instance_id)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_PLAY_EFFECT;
    event.card_id = 12U;
    event.target_instance = 3U;
    event.destination_zone_id = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_effect_without_target_instance)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_PLAY_EFFECT;
    event.card_id = 12U;
    event.source_instance_id = 9U;
    event.destination_zone_id = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_append_effect_without_destination_zone_id)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(3U);
    event.command_type = CARD_GAME_INTENT_PLAY_EFFECT;
    event.card_id = 12U;
    event.source_instance_id = 9U;
    event.target_instance = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append(event));
    FT_ASSERT_EQ(1, check_replay(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append(replay_event(3U)));
    return (1);
}

FT_TEST(test_card_game_replay_command_wrong_rules)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_command_record record{};
    record.command.command_sequence = 3U;
    record.command.type = CARD_GAME_INTENT_END_TURN;
    record.rules_hash = 45U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.append_command_record(record));
    FT_ASSERT_EQ(1, check_replay(owner));
    record.rules_hash = 44U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_command_record(record));
    return (1);
}

FT_TEST(test_card_game_replay_reject_zero_outcome)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_result result{77U, 2U, 9U, 5U};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.set_result({0U, 1U, 2U, 3U}));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_result(&result));
    FT_ASSERT_EQ(77U, result.outcome);
    FT_ASSERT_EQ(9U, result.final_state_hash);
    return (1);
}

FT_TEST(test_card_game_replay_result_absent)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_result result{77U, 2U, 9U, 5U};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, owner.get_result(&result));
    FT_ASSERT_EQ(77U, result.outcome);
    FT_ASSERT_EQ(9U, result.final_state_hash);
    return (1);
}

FT_TEST(test_card_game_replay_get_header_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_header(ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_get_result_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_result(ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_get_event_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_event(0U, ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_serialized_size_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.serialized_size(ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_save_file_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.save_file(ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_load_file_null)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.load_file(ft_nullptr));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_event_past_end)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay_event event = replay_event(71U);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_event(owner.event_count(), &event));
    FT_ASSERT_EQ(71U, event.sequence);
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_project_zero_viewer)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay view;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.project_player_view(0U, view));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_project_alias)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.project_player_view(1U, owner));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

FT_TEST(test_card_game_replay_project_already_projected)
{
    card_game_replay owner;

    FT_ASSERT_EQ(1, populate_replay(owner));
    card_game_replay view;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.project_player_view(1U, view));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, view.project_player_view(2U, owner));
    FT_ASSERT_EQ(1, check_replay(owner));
    return (1);
}

#endif
