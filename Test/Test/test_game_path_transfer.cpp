#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/Pathfinding/pathfinding.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

FT_TEST(test_game_path_step_transfer_mutex_and_coordinate_ownership)
{
    game_path_step source;
    game_path_step destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_coordinates(1U, SIZE_MAX, 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.enable_thread_safety());
    const auto *mutex = source._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT(source._mutex == nullptr);
    FT_ASSERT(destination._mutex == mutex);
    FT_ASSERT_EQ(1U, destination.get_x());
    FT_ASSERT_EQ(SIZE_MAX, destination.get_y());
    FT_ASSERT_EQ(3U, destination.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_FALSE, source.is_thread_safe());
    FT_ASSERT_EQ(0U, source.get_x());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT(destination._mutex == nullptr);
    return (1);
}

FT_TEST(test_game_path_step_transfer_lock_failure_keeps_source)
{
    game_path_step source;
    game_path_step destination;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_coordinates(3U, 4U, 5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(3U, source.get_x());
    FT_ASSERT_EQ(4U, source.get_y());
    FT_ASSERT_EQ(5U, source.get_z());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(5U, destination.get_z());
    return (1);
}

enum path_state
{
    PATH_FRESH,
    PATH_DESTROYED,
    PATH_LIVE,
    PATH_LOCKED
};

static int32_t populate_path(game_map3d &grid)
{
    return (grid.initialize(3U, 2U, 2U, 19));
}

static int32_t populate_path(game_path_step &step)
{
    const int32_t status = step.initialize();

    if (status != FT_ERR_SUCCESS)
        return (status);
    return (step.set_coordinates(SIZE_MAX, 23U, 41U));
}

static int32_t populate_path(game_pathfinding &finder)
{
    game_map3d grid;
    ft_vector<game_path_step> path;
    int32_t status = finder.initialize();

    if (status == FT_ERR_SUCCESS)
        status = grid.initialize(12U, 1U, 1U, 0);
    if (status == FT_ERR_SUCCESS)
        status = path.initialize();
    if (status == FT_ERR_SUCCESS)
        status = finder.recalculate_path(grid, 0U, 0U, 0U, 11U, 0U, 0U, path);
    return (status);
}

static int32_t verify_path(game_map3d &grid)
{
    FT_ASSERT_EQ(3U, grid.get_width());
    FT_ASSERT_EQ(2U, grid.get_height());
    FT_ASSERT_EQ(2U, grid.get_depth());
    FT_ASSERT_EQ(19, grid.get(2U, 1U, 1U));
    return (1);
}

static int32_t verify_path(game_path_step &step)
{
    FT_ASSERT_EQ(SIZE_MAX, step.get_x());
    FT_ASSERT_EQ(23U, step.get_y());
    FT_ASSERT_EQ(41U, step.get_z());
    return (1);
}

static int32_t verify_path(game_pathfinding &finder)
{
    FT_ASSERT_EQ(12U, finder._current_path.size());
    ft_size_t index = 0U;

    while (index < 12U)
    {
        FT_ASSERT_EQ(index, finder._current_path[index].get_x());
        FT_ASSERT_EQ(0U, finder._current_path[index].get_y());
        FT_ASSERT_EQ(0U, finder._current_path[index].get_z());
        ++index;
    }
    return (1);
}

template <typename Owner>
static int32_t prepare_path(Owner &value, path_state state)
{
    if (state == PATH_FRESH)
        return (1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_path(value));
    if (state == PATH_LOCKED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.enable_thread_safety());
    if (state == PATH_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    return (1);
}

template <typename Owner>
static int32_t check_path_transfer(path_state from, path_state to)
{
    Owner source;
    Owner destination;

    FT_ASSERT_EQ(1, prepare_path(source, from));
    FT_ASSERT_EQ(1, prepare_path(destination, to));
    if (from == PATH_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        if (to == PATH_LIVE || to == PATH_LOCKED)
            FT_ASSERT_EQ(1, verify_path(destination));
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    const auto *mutex = source._mutex;
    Owner::set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_IO, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._mutex == nullptr);
    FT_ASSERT(destination._mutex == mutex);
    if (from == PATH_DESTROYED)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_path(destination));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, populate_path(source));
    FT_ASSERT_EQ(1, verify_path(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1, verify_path(destination));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    return (1);
}

FT_TEST(test_game_path_step_fresh_self_transfer_aborts)
{
    game_path_step value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_path_step_transfer_fresh_to_fresh)
{
    return (check_path_transfer<game_path_step>(PATH_FRESH, PATH_FRESH));
}

FT_TEST(test_game_path_step_transfer_fresh_to_destroyed)
{
    return (check_path_transfer<game_path_step>(PATH_FRESH, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_transfer_fresh_to_live)
{
    return (check_path_transfer<game_path_step>(PATH_FRESH, PATH_LIVE));
}

FT_TEST(test_game_path_step_transfer_fresh_to_locked)
{
    return (check_path_transfer<game_path_step>(PATH_FRESH, PATH_LOCKED));
}

FT_TEST(test_game_path_step_transfer_destroyed_to_fresh)
{
    return (check_path_transfer<game_path_step>(PATH_DESTROYED, PATH_FRESH));
}

FT_TEST(test_game_path_step_transfer_destroyed_to_destroyed)
{
    return (check_path_transfer<game_path_step>(PATH_DESTROYED, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_transfer_destroyed_to_live)
{
    return (check_path_transfer<game_path_step>(PATH_DESTROYED, PATH_LIVE));
}

FT_TEST(test_game_path_step_transfer_destroyed_to_locked)
{
    return (check_path_transfer<game_path_step>(PATH_DESTROYED, PATH_LOCKED));
}

FT_TEST(test_game_path_step_transfer_live_to_fresh)
{
    return (check_path_transfer<game_path_step>(PATH_LIVE, PATH_FRESH));
}

FT_TEST(test_game_path_step_transfer_live_to_destroyed)
{
    return (check_path_transfer<game_path_step>(PATH_LIVE, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_transfer_live_to_live)
{
    return (check_path_transfer<game_path_step>(PATH_LIVE, PATH_LIVE));
}

FT_TEST(test_game_path_step_transfer_live_to_locked)
{
    return (check_path_transfer<game_path_step>(PATH_LIVE, PATH_LOCKED));
}

FT_TEST(test_game_path_step_transfer_locked_to_fresh)
{
    return (check_path_transfer<game_path_step>(PATH_LOCKED, PATH_FRESH));
}

FT_TEST(test_game_path_step_transfer_locked_to_destroyed)
{
    return (check_path_transfer<game_path_step>(PATH_LOCKED, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_transfer_locked_to_live)
{
    return (check_path_transfer<game_path_step>(PATH_LOCKED, PATH_LIVE));
}

FT_TEST(test_game_path_step_transfer_locked_to_locked)
{
    return (check_path_transfer<game_path_step>(PATH_LOCKED, PATH_LOCKED));
}

FT_TEST(test_game_pathfinding_fresh_self_transfer_aborts)
{
    game_pathfinding value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_pathfinding_transfer_fresh_to_fresh)
{
    return (check_path_transfer<game_pathfinding>(PATH_FRESH, PATH_FRESH));
}

FT_TEST(test_game_pathfinding_transfer_fresh_to_destroyed)
{
    return (check_path_transfer<game_pathfinding>(PATH_FRESH, PATH_DESTROYED));
}

FT_TEST(test_game_pathfinding_transfer_fresh_to_live)
{
    return (check_path_transfer<game_pathfinding>(PATH_FRESH, PATH_LIVE));
}

FT_TEST(test_game_pathfinding_transfer_fresh_to_locked)
{
    return (check_path_transfer<game_pathfinding>(PATH_FRESH, PATH_LOCKED));
}

FT_TEST(test_game_pathfinding_transfer_destroyed_to_fresh)
{
    return (check_path_transfer<game_pathfinding>(PATH_DESTROYED, PATH_FRESH));
}

FT_TEST(test_game_pathfinding_transfer_destroyed_to_destroyed)
{
    return (check_path_transfer<game_pathfinding>(PATH_DESTROYED, PATH_DESTROYED));
}

FT_TEST(test_game_pathfinding_transfer_destroyed_to_live)
{
    return (check_path_transfer<game_pathfinding>(PATH_DESTROYED, PATH_LIVE));
}

FT_TEST(test_game_pathfinding_transfer_destroyed_to_locked)
{
    return (check_path_transfer<game_pathfinding>(PATH_DESTROYED, PATH_LOCKED));
}

FT_TEST(test_game_pathfinding_transfer_live_to_fresh)
{
    return (check_path_transfer<game_pathfinding>(PATH_LIVE, PATH_FRESH));
}

FT_TEST(test_game_pathfinding_transfer_live_to_destroyed)
{
    return (check_path_transfer<game_pathfinding>(PATH_LIVE, PATH_DESTROYED));
}

FT_TEST(test_game_pathfinding_transfer_live_to_live)
{
    return (check_path_transfer<game_pathfinding>(PATH_LIVE, PATH_LIVE));
}

FT_TEST(test_game_pathfinding_transfer_live_to_locked)
{
    return (check_path_transfer<game_pathfinding>(PATH_LIVE, PATH_LOCKED));
}

FT_TEST(test_game_pathfinding_transfer_locked_to_fresh)
{
    return (check_path_transfer<game_pathfinding>(PATH_LOCKED, PATH_FRESH));
}

FT_TEST(test_game_pathfinding_transfer_locked_to_destroyed)
{
    return (check_path_transfer<game_pathfinding>(PATH_LOCKED, PATH_DESTROYED));
}

FT_TEST(test_game_pathfinding_transfer_locked_to_live)
{
    return (check_path_transfer<game_pathfinding>(PATH_LOCKED, PATH_LIVE));
}

FT_TEST(test_game_pathfinding_transfer_locked_to_locked)
{
    return (check_path_transfer<game_pathfinding>(PATH_LOCKED, PATH_LOCKED));
}

FT_TEST(test_game_map3d_fresh_self_transfer_aborts)
{
    game_map3d value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_map3d_transfer_fresh_to_fresh)
{
    return (check_path_transfer<game_map3d>(PATH_FRESH, PATH_FRESH));
}

FT_TEST(test_game_map3d_transfer_fresh_to_destroyed)
{
    return (check_path_transfer<game_map3d>(PATH_FRESH, PATH_DESTROYED));
}

FT_TEST(test_game_map3d_transfer_fresh_to_live)
{
    return (check_path_transfer<game_map3d>(PATH_FRESH, PATH_LIVE));
}

FT_TEST(test_game_map3d_transfer_fresh_to_locked)
{
    return (check_path_transfer<game_map3d>(PATH_FRESH, PATH_LOCKED));
}

FT_TEST(test_game_map3d_transfer_destroyed_to_fresh)
{
    return (check_path_transfer<game_map3d>(PATH_DESTROYED, PATH_FRESH));
}

FT_TEST(test_game_map3d_transfer_destroyed_to_destroyed)
{
    return (check_path_transfer<game_map3d>(PATH_DESTROYED, PATH_DESTROYED));
}

FT_TEST(test_game_map3d_transfer_destroyed_to_live)
{
    return (check_path_transfer<game_map3d>(PATH_DESTROYED, PATH_LIVE));
}

FT_TEST(test_game_map3d_transfer_destroyed_to_locked)
{
    return (check_path_transfer<game_map3d>(PATH_DESTROYED, PATH_LOCKED));
}

FT_TEST(test_game_map3d_transfer_live_to_fresh)
{
    return (check_path_transfer<game_map3d>(PATH_LIVE, PATH_FRESH));
}

FT_TEST(test_game_map3d_transfer_live_to_destroyed)
{
    return (check_path_transfer<game_map3d>(PATH_LIVE, PATH_DESTROYED));
}

FT_TEST(test_game_map3d_transfer_live_to_live)
{
    return (check_path_transfer<game_map3d>(PATH_LIVE, PATH_LIVE));
}

FT_TEST(test_game_map3d_transfer_live_to_locked)
{
    return (check_path_transfer<game_map3d>(PATH_LIVE, PATH_LOCKED));
}

FT_TEST(test_game_map3d_transfer_locked_to_fresh)
{
    return (check_path_transfer<game_map3d>(PATH_LOCKED, PATH_FRESH));
}

FT_TEST(test_game_map3d_transfer_locked_to_destroyed)
{
    return (check_path_transfer<game_map3d>(PATH_LOCKED, PATH_DESTROYED));
}

FT_TEST(test_game_map3d_transfer_locked_to_live)
{
    return (check_path_transfer<game_map3d>(PATH_LOCKED, PATH_LIVE));
}

FT_TEST(test_game_map3d_transfer_locked_to_locked)
{
    return (check_path_transfer<game_map3d>(PATH_LOCKED, PATH_LOCKED));
}

static int32_t check_step_copy(path_state from, path_state to)
{
    game_path_step source;
    game_path_step destination;

    FT_ASSERT_EQ(1, prepare_path(source, from));
    FT_ASSERT_EQ(1, prepare_path(destination, to));
    if (from == PATH_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.initialize(source);
            return ;
        }));
        return (1);
    }
    game_path_step::set_error(FT_ERR_IO);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_IO, destination.get_error());
    FT_ASSERT(destination._mutex == nullptr);
    if (from == PATH_DESTROYED)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
        FT_ASSERT_EQ(0U, destination.get_x());
    }
    else
    {
        FT_ASSERT_EQ(1, verify_path(destination));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_x(17U));
        FT_ASSERT_EQ(SIZE_MAX, destination.get_x());
        FT_ASSERT_EQ(17U, source.get_x());
    }
    return (1);
}

FT_TEST(test_game_path_step_copy_fresh_to_fresh)
{
    return (check_step_copy(PATH_FRESH, PATH_FRESH));
}

FT_TEST(test_game_path_step_copy_fresh_to_destroyed)
{
    return (check_step_copy(PATH_FRESH, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_copy_fresh_to_live)
{
    return (check_step_copy(PATH_FRESH, PATH_LIVE));
}

FT_TEST(test_game_path_step_copy_fresh_to_locked)
{
    return (check_step_copy(PATH_FRESH, PATH_LOCKED));
}

FT_TEST(test_game_path_step_copy_destroyed_to_fresh)
{
    return (check_step_copy(PATH_DESTROYED, PATH_FRESH));
}

FT_TEST(test_game_path_step_copy_destroyed_to_destroyed)
{
    return (check_step_copy(PATH_DESTROYED, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_copy_destroyed_to_live)
{
    return (check_step_copy(PATH_DESTROYED, PATH_LIVE));
}

FT_TEST(test_game_path_step_copy_destroyed_to_locked)
{
    return (check_step_copy(PATH_DESTROYED, PATH_LOCKED));
}

FT_TEST(test_game_path_step_copy_live_to_fresh)
{
    return (check_step_copy(PATH_LIVE, PATH_FRESH));
}

FT_TEST(test_game_path_step_copy_live_to_destroyed)
{
    return (check_step_copy(PATH_LIVE, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_copy_live_to_live)
{
    return (check_step_copy(PATH_LIVE, PATH_LIVE));
}

FT_TEST(test_game_path_step_copy_live_to_locked)
{
    return (check_step_copy(PATH_LIVE, PATH_LOCKED));
}

FT_TEST(test_game_path_step_copy_locked_to_fresh)
{
    return (check_step_copy(PATH_LOCKED, PATH_FRESH));
}

FT_TEST(test_game_path_step_copy_locked_to_destroyed)
{
    return (check_step_copy(PATH_LOCKED, PATH_DESTROYED));
}

FT_TEST(test_game_path_step_copy_locked_to_live)
{
    return (check_step_copy(PATH_LOCKED, PATH_LIVE));
}

FT_TEST(test_game_path_step_copy_locked_to_locked)
{
    return (check_step_copy(PATH_LOCKED, PATH_LOCKED));
}

FT_TEST(test_game_map3d_move_source_lock_failure_and_retry)
{
    game_map3d source;
    game_map3d destination;

    FT_ASSERT_EQ(1, prepare_path(source, PATH_LOCKED));
    FT_ASSERT_EQ(1, prepare_path(destination, PATH_LIVE));
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(1, verify_path(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_path(destination));
    return (1);
}

FT_TEST(test_game_pathfinding_move_source_lock_failure_and_retry)
{
    game_pathfinding source;
    game_pathfinding destination;

    FT_ASSERT_EQ(1, prepare_path(source, PATH_LOCKED));
    FT_ASSERT_EQ(1, prepare_path(destination, PATH_LIVE));
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(1, verify_path(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, verify_path(destination));
    return (1);
}

FT_TEST(test_game_path_step_initialize_source_lock_failure_and_retry)
{
    game_path_step source;
    game_path_step destination;

    FT_ASSERT_EQ(1, prepare_path(source, PATH_LOCKED));
    FT_ASSERT_EQ(1, prepare_path(destination, PATH_LIVE));
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.initialize(source);
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, destination.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(1, verify_path(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(1, verify_path(destination));
    return (1);
}
