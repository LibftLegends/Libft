#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/BehaviourTree/behavior_table.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"

enum record_state
{
    RECORD_FRESH,
    RECORD_DESTROYED,
    RECORD_LIVE,
    RECORD_LOCKED
};

static int32_t populate_record(game_behavior_action &action, int32_t id)
{
    return (action.initialize(id, 1.25, 2.75));
}

static int32_t populate_record(game_behavior_profile &profile, int32_t id)
{
    game_behavior_action action;
    int32_t status = profile.initialize();

    if (status != FT_ERR_SUCCESS)
        return (status);
    profile.set_profile_id(id);
    status = populate_record(action, id);
    if (status != FT_ERR_SUCCESS)
        return (status);
    return (profile.get_actions().push_back(action));
}

static int32_t populate_record(game_behavior_table &table, int32_t id)
{
    game_behavior_profile profile;
    int32_t status = table.initialize();

    if (status == FT_ERR_SUCCESS)
        status = populate_record(profile, id);
    if (status == FT_ERR_SUCCESS)
        status = table.register_profile(profile);
    return (status);
}

static int32_t verify_record(game_behavior_action &action, int32_t id)
{
    FT_ASSERT_EQ(id, action.get_action_id());
    FT_ASSERT_DOUBLE_EQ(1.25, action.get_weight());
    FT_ASSERT_DOUBLE_EQ(2.75, action.get_cooldown_seconds());
    return (1);
}

static int32_t verify_record(game_behavior_profile &profile, int32_t id)
{
    FT_ASSERT_EQ(id, profile.get_profile_id());
    FT_ASSERT_EQ(1U, profile.get_actions().size());
    return (verify_record(profile.get_actions()[0], id));
}

static int32_t verify_record(game_behavior_table &table, int32_t id)
{
    game_behavior_profile profile;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, profile.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, table.fetch_profile(id, profile));
    FT_ASSERT_EQ(1U, table.get_profiles().size());
    return (verify_record(profile, id));
}

template <typename Record>
static int32_t setup_record(Record &value, record_state state, int32_t id)
{
    if (state == RECORD_FRESH)
        return (1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_record(value, id));
    if (state == RECORD_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    if (state == RECORD_LOCKED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    return (1);
}

template <typename Record>
static int32_t check_record_transfer(record_state from, record_state to, ft_bool copy)
{
    Record source;
    Record destination;

    FT_ASSERT_EQ(1, setup_record(source, from, 31));
    FT_ASSERT_EQ(1, setup_record(destination, to, 19));
    if (from == RECORD_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            if (copy)
                (void)destination.initialize(source);
            else
                (void)destination.move(source);
            return ;
        }));
        if (to == RECORD_LIVE || to == RECORD_LOCKED)
            FT_ASSERT_EQ(1, verify_record(destination, 19));
        return (1);
    }
    if (copy)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(source));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    }
    else
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    }
    if (from == RECORD_DESTROYED)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_record(destination, 31));
    }
    FT_ASSERT_EQ(1, verify_record(destination, 31));
    if (copy && from != RECORD_DESTROYED)
    {
        FT_ASSERT_EQ(1, verify_record(source, 31));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_record(source, 41));
    FT_ASSERT_EQ(1, verify_record(source, 41));
    FT_ASSERT_EQ(1, verify_record(destination, 31));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_game_behavior_action_copy_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_live_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_action_move_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_FRESH, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_live_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LIVE, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_action>(
        RECORD_LOCKED, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_copy_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_live_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_move_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_FRESH, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_live_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LIVE, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_profile>(
        RECORD_LOCKED, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_copy_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_live_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_FRESH, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_LIVE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_LOCKED, FT_TRUE));
}

FT_TEST(test_game_behavior_table_move_record_fresh_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_fresh_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_fresh_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_fresh_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_FRESH, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_destroyed_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_destroyed_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_destroyed_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_destroyed_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_DESTROYED, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_live_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_live_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_live_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_live_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LIVE, RECORD_LOCKED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_locked_to_fresh)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_FRESH, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_locked_to_destroyed)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_DESTROYED, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_locked_to_live)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_LIVE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_record_locked_to_locked)
{
    return (check_record_transfer<game_behavior_table>(
        RECORD_LOCKED, RECORD_LOCKED, FT_FALSE));
}

template <typename Record>
static int32_t check_record_diagnostic(ft_bool copy, ft_bool destroyed)
{
    Record source;
    Record destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    if (destroyed)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    Record::set_error(FT_ERR_IO);
    if (copy)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    else
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_IO, destination.get_error());
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_IO), destination.get_error_str());
    return (1);
}

template <typename Record>
static int32_t check_record_cleanup()
{
    Record observer;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, observer.initialize());
    {
        Record temporary;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, temporary.initialize());
        Record::set_error(FT_ERR_IO);
    }
    FT_ASSERT_EQ(FT_ERR_IO, observer.get_error());
    return (1);
}

FT_TEST(test_game_behavior_action_cleanup_preserves_diagnostic)
{
    return (check_record_cleanup<game_behavior_action>());
}

FT_TEST(test_game_behavior_action_copy_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_action>(FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_copy_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_action>(FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_behavior_action_move_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_action>(FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_behavior_action_move_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_action>(FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_cleanup_preserves_diagnostic)
{
    return (check_record_cleanup<game_behavior_profile>());
}

FT_TEST(test_game_behavior_profile_copy_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_profile>(FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_copy_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_profile>(FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_behavior_profile_move_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_profile>(FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_behavior_profile_move_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_profile>(FT_FALSE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_cleanup_preserves_diagnostic)
{
    return (check_record_cleanup<game_behavior_table>());
}

FT_TEST(test_game_behavior_table_copy_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_table>(FT_TRUE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_copy_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_table>(FT_TRUE, FT_FALSE));
}

FT_TEST(test_game_behavior_table_move_destroyed_diagnostic)
{
    return (check_record_diagnostic<game_behavior_table>(FT_FALSE, FT_TRUE));
}

FT_TEST(test_game_behavior_table_move_live_diagnostic)
{
    return (check_record_diagnostic<game_behavior_table>(FT_FALSE, FT_FALSE));
}
