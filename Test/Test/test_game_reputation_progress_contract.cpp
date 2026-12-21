#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_reputation.hpp"

static int32_t populate_progress(game_reputation &owner)
{
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    owner.set_total_rep(100);
    owner.set_current_rep(30);
    owner.set_milestone(2, 60);
    owner.set_rep(4, 17);
    return (1);
}

static int32_t check_progress(game_reputation &owner)
{
    FT_ASSERT_EQ(100, owner.get_total_rep());
    FT_ASSERT_EQ(30, owner.get_current_rep());
    FT_ASSERT_EQ(60, owner.get_milestone(2));
    FT_ASSERT_EQ(17, owner.get_rep(4));
    return (1);
}

// GAME-PRE-058
FT_TEST(test_game_reputation_progress_contract_enable_thread_safety_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GAME-PRE-059
FT_TEST(test_game_reputation_progress_contract_lock_fresh)
{
    game_reputation owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GAME-PRE-060
FT_TEST(test_game_reputation_progress_contract_unlock_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GAME-PRE-061
FT_TEST(test_game_reputation_progress_contract_get_milestones_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_milestones();
        return ;
    }));
    return (1);
}

// GAME-PRE-062
FT_TEST(test_game_reputation_progress_contract_get_milestones_const_fresh)
{
    game_reputation owner;

    const game_reputation &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_milestones();
        return ;
    }));
    return (1);
}

// GAME-PRE-063
FT_TEST(test_game_reputation_progress_contract_set_milestones_fresh)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_milestones(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-064
FT_TEST(test_game_reputation_progress_contract_get_reps_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_reps();
        return ;
    }));
    return (1);
}

// GAME-PRE-065
FT_TEST(test_game_reputation_progress_contract_get_reps_const_fresh)
{
    game_reputation owner;

    const game_reputation &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_reps();
        return ;
    }));
    return (1);
}

// GAME-PRE-066
FT_TEST(test_game_reputation_progress_contract_set_reps_fresh)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reps(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-067
FT_TEST(test_game_reputation_progress_contract_get_rep_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-068
FT_TEST(test_game_reputation_progress_contract_set_rep_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rep(1, 2);
        return ;
    }));
    return (1);
}

// GAME-PRE-069
FT_TEST(test_game_reputation_progress_contract_get_error_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error();
        return ;
    }));
    return (1);
}

// GAME-PRE-070
FT_TEST(test_game_reputation_progress_contract_get_error_str_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_error_str();
        return ;
    }));
    return (1);
}

// GAME-PRE-071
FT_TEST(test_game_reputation_progress_contract_enable_thread_safety_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

// GAME-PRE-072
FT_TEST(test_game_reputation_progress_contract_lock_destroyed)
{
    game_reputation owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    return (1);
}

// GAME-PRE-073
FT_TEST(test_game_reputation_progress_contract_unlock_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    return (1);
}

// GAME-PRE-074
FT_TEST(test_game_reputation_progress_contract_get_total_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_total_rep();
        return ;
    }));
    return (1);
}

// GAME-PRE-075
FT_TEST(test_game_reputation_progress_contract_set_total_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_total_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-076
FT_TEST(test_game_reputation_progress_contract_add_total_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_total_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-077
FT_TEST(test_game_reputation_progress_contract_sub_total_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_total_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-078
FT_TEST(test_game_reputation_progress_contract_get_current_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_rep();
        return ;
    }));
    return (1);
}

// GAME-PRE-079
FT_TEST(test_game_reputation_progress_contract_set_current_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_current_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-080
FT_TEST(test_game_reputation_progress_contract_add_current_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_current_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-081
FT_TEST(test_game_reputation_progress_contract_sub_current_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.sub_current_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-082
FT_TEST(test_game_reputation_progress_contract_get_milestones_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_milestones();
        return ;
    }));
    return (1);
}

// GAME-PRE-083
FT_TEST(test_game_reputation_progress_contract_get_milestones_const_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_reputation &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_milestones();
        return ;
    }));
    return (1);
}

// GAME-PRE-084
FT_TEST(test_game_reputation_progress_contract_set_milestones_destroyed)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_milestones(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-085
FT_TEST(test_game_reputation_progress_contract_get_milestone_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_milestone(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-086
FT_TEST(test_game_reputation_progress_contract_set_milestone_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_milestone(1, 2);
        return ;
    }));
    return (1);
}

// GAME-PRE-087
FT_TEST(test_game_reputation_progress_contract_get_reps_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_reps();
        return ;
    }));
    return (1);
}

// GAME-PRE-088
FT_TEST(test_game_reputation_progress_contract_get_reps_const_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    const game_reputation &view = owner;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_reps();
        return ;
    }));
    return (1);
}

// GAME-PRE-089
FT_TEST(test_game_reputation_progress_contract_set_reps_destroyed)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reps(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-090
FT_TEST(test_game_reputation_progress_contract_get_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_rep(1);
        return ;
    }));
    return (1);
}

// GAME-PRE-091
FT_TEST(test_game_reputation_progress_contract_set_rep_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_rep(1, 2);
        return ;
    }));
    return (1);
}

// GAME-PRE-092
FT_TEST(test_game_reputation_progress_contract_initialize_map_input_fresh)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-093
FT_TEST(test_game_reputation_progress_contract_initialize_map_input_destroyed)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(input);
        return ;
    }));
    return (1);
}

// GAME-PRE-094
FT_TEST(test_game_reputation_progress_contract_set_milestones_input_fresh)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_milestones(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-095
FT_TEST(test_game_reputation_progress_contract_set_milestones_input_destroyed)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_milestones(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-096
FT_TEST(test_game_reputation_progress_contract_set_reps_input_fresh)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reps(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-097
FT_TEST(test_game_reputation_progress_contract_set_reps_input_destroyed)
{
    game_reputation owner;
    ft_map<int32_t, int32_t> input;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_reps(input);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-098
FT_TEST(test_game_reputation_progress_contract_initialize_copy_u_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-099
FT_TEST(test_game_reputation_progress_contract_initialize_copy_d_to_u)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-100
FT_TEST(test_game_reputation_progress_contract_initialize_copy_d_to_d)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-101
FT_TEST(test_game_reputation_progress_contract_initialize_copy_d_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-102
FT_TEST(test_game_reputation_progress_contract_initialize_copy_self)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-103
FT_TEST(test_game_reputation_progress_contract_initialize_rvalue_u_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize(static_cast<game_reputation &&>(source));
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-104
FT_TEST(test_game_reputation_progress_contract_initialize_rvalue_d_to_u)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_reputation &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-105
FT_TEST(test_game_reputation_progress_contract_initialize_rvalue_d_to_d)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_reputation &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-106
FT_TEST(test_game_reputation_progress_contract_initialize_rvalue_d_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_reputation &&>(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-107
FT_TEST(test_game_reputation_progress_contract_initialize_rvalue_self)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(static_cast<game_reputation &&>(owner)));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-108
FT_TEST(test_game_reputation_progress_contract_move_u_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.move(source);
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-109
FT_TEST(test_game_reputation_progress_contract_move_d_to_u)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-110
FT_TEST(test_game_reputation_progress_contract_move_d_to_d)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-111
FT_TEST(test_game_reputation_progress_contract_move_d_to_i)
{
    game_reputation owner;
    game_reputation source;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_destroy(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    return (1);
}

// GAME-PRE-112
FT_TEST(test_game_reputation_progress_contract_move_self)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-113
FT_TEST(test_game_reputation_progress_contract_initialize_live)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.initialize();
        return ;
    }));
    FT_ASSERT_EQ(1, check_progress(owner));
    return (1);
}

// GAME-PRE-114
FT_TEST(test_game_reputation_progress_contract_destroy_fresh)
{
    game_reputation owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// GAME-PRE-115
FT_TEST(test_game_reputation_progress_contract_destroy_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    return (1);
}

// GAME-PRE-116
FT_TEST(test_game_reputation_progress_contract_initialize_destroyed)
{
    game_reputation owner;

    FT_ASSERT_EQ(1, populate_progress(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0, owner.get_total_rep());
    FT_ASSERT_EQ(0, owner.get_current_rep());
    FT_ASSERT_EQ(0U, owner.get_milestones().size());
    FT_ASSERT_EQ(0U, owner.get_reps().size());
    return (1);
}
