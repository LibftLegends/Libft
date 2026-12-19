#include "test_card_game_choice_ledger_fixture.hpp"

#ifdef LIBFT_TEST_BUILD

FT_TEST(test_card_game_choice_ledger_apply_excess_count)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    snapshot.count = FT_CARD_GAME_MAX_CHOICES + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_zero_next)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    snapshot.next_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_null_storage)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    snapshot.choices = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_zero_choice)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.choice_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_invalid_kind)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.kind = static_cast<card_game_choice_kind>(0U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_excess_options)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.option_count = FT_CARD_GAME_MAX_CHOICE_OPTIONS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_invalid_resolved)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.resolved = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_zero_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.options[0].option_id = 0U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_duplicate_option)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.options[1].option_id = choice.options[0].option_id;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_resolved_without_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.resolved = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_missing_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.resolved = FT_TRUE;
    choice.selected_option_id = 99U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_apply_pending_with_selection)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    choice.selected_option_id = 3U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.apply_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshot_mismatch_next_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    ++snapshot.next_id;
    FT_ASSERT_EQ(FT_FALSE, owner.matches_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshot_mismatch_count)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    snapshot.count = 0U;
    FT_ASSERT_EQ(FT_FALSE, owner.matches_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshot_mismatch_record)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    FT_ASSERT_EQ(FT_TRUE, owner.matches_snapshot(snapshot));
    ++choice.options[0].value_a;
    FT_ASSERT_EQ(FT_FALSE, owner.matches_snapshot(snapshot));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_empty_snapshot_mismatch_next_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    card_game_choice_snapshot snapshot{0U, 2U, ft_nullptr};
    FT_ASSERT_EQ(FT_FALSE, owner.matches_snapshot(snapshot));
    FT_ASSERT_EQ(0U, owner.size());
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshots_differ_null_storage)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot other = snapshot;
    other.choices = ft_nullptr;
    FT_ASSERT_EQ(FT_FALSE, owner.snapshots_equal(snapshot, other));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshots_differ_next_id)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot other = snapshot;
    ++other.next_id;
    FT_ASSERT_EQ(FT_FALSE, owner.snapshots_equal(snapshot, other));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_snapshots_differ_record)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot other = snapshot;
    card_game_choice modified = choice;
    modified.player_id = 2U;
    other.choices = &modified;
    FT_ASSERT_EQ(FT_FALSE, owner.snapshots_equal(snapshot, other));
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_release_null_snapshot)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, card_game_choice_ledger::release_snapshot(ft_nullptr));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_zero_next_into_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot output{};
    const auto *storage = output.choices;
    snapshot.next_id = 0U;
    const int32_t status = owner.clone_snapshot(snapshot, &output);
    const ft_bool preserved = output.choices == storage && output.count == 0U
        && output.next_id == 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_zero_next_into_live)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot output{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(&output));
    const auto *storage = output.choices;
    snapshot.next_id = 0U;
    const int32_t status = owner.clone_snapshot(snapshot, &output);
    const ft_bool preserved = output.choices == storage && output.count == 1U
        && output.next_id == 2U && owner.matches_snapshot(output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_null_storage_into_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot output{};
    const auto *storage = output.choices;
    snapshot.choices = ft_nullptr;
    const int32_t status = owner.clone_snapshot(snapshot, &output);
    const ft_bool preserved = output.choices == storage && output.count == 0U
        && output.next_id == 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_null_storage_into_live)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot output{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(&output));
    const auto *storage = output.choices;
    snapshot.choices = ft_nullptr;
    const int32_t status = owner.clone_snapshot(snapshot, &output);
    const ft_bool preserved = output.choices == storage && output.count == 1U
        && output.next_id == 2U && owner.matches_snapshot(output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_excess_count_into_live)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice choice{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get(1U, &choice));
    card_game_choice_snapshot snapshot{1U, 2U, &choice};
    card_game_choice_snapshot output{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(&output));
    const auto *storage = output.choices;
    snapshot.count = FT_CARD_GAME_MAX_CHOICES + 1U;
    const int32_t status = owner.clone_snapshot(snapshot, &output);
    const ft_bool preserved = output.choices == storage && output.count == 1U
        && output.next_id == 2U && owner.matches_snapshot(output);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&output));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    FT_ASSERT_EQ(1, check_pending_choice(owner));
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_self_populated)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(1, populate_choice(owner));
    card_game_choice_snapshot snapshot{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(&snapshot));
    const auto *storage = snapshot.choices;
    const int32_t status = owner.clone_snapshot(snapshot, &snapshot);
    const ft_bool preserved = snapshot.choices == storage && owner.matches_snapshot(snapshot);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    return (1);
}

FT_TEST(test_card_game_choice_ledger_clone_self_empty)
{
    card_game_choice_ledger owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    card_game_choice_snapshot snapshot{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(&snapshot));
    const auto *storage = snapshot.choices;
    const int32_t status = owner.clone_snapshot(snapshot, &snapshot);
    const ft_bool preserved = snapshot.choices == storage && owner.matches_snapshot(snapshot);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.release_snapshot(&snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(FT_TRUE, preserved);
    return (1);
}

#endif
