#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/AI/BehaviourTree/behavior_tree.hpp"
#include "../../Modules/Core/Errno/errno_internal.hpp"
#include <new>

enum behavior_state
{
    BEHAVIOR_FRESH,
    BEHAVIOR_DESTROYED,
    BEHAVIOR_EMPTY,
    BEHAVIOR_POPULATED
};

static void attach_node(game_behavior_tree &tree, const ft_sharedptr<game_behavior_node> &node)
{
    tree.set_root(node);
    return ;
}

static void attach_node(game_behavior_composite &branch,
    const ft_sharedptr<game_behavior_node> &node)
{
    branch.add_child(node);
    return ;
}

template <typename Owner>
static int32_t prepare_behavior(Owner &value, behavior_state state,
    ft_sharedptr<game_behavior_node> &node)
{
    if (state == BEHAVIOR_FRESH)
        return (1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    if (state == BEHAVIOR_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.destroy());
    if (state == BEHAVIOR_POPULATED)
    {
        game_behavior_tree_action *action = new (std::nothrow) game_behavior_tree_action();

        FT_ASSERT(action != nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, node.initialize(action));
        action->set_callback(ft_function<int32_t(game_behavior_context &)>(
            [](game_behavior_context &)
            {
                return (FT_BEHAVIOR_STATUS_RUNNING);
            }));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, action->get_error());
        attach_node(value, node);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
        FT_ASSERT_EQ(2, node.use_count());
    }
    return (1);
}

template <typename Owner>
static int32_t check_behavior_transfer(behavior_state from, behavior_state to)
{
    game_behavior_context context;
    ft_sharedptr<game_behavior_node> incoming;
    ft_sharedptr<game_behavior_node> replaced;
    Owner source;
    Owner destination;

    FT_ASSERT_EQ(1, prepare_behavior(source, from, incoming));
    FT_ASSERT_EQ(1, prepare_behavior(destination, to, replaced));
    if (from == BEHAVIOR_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        if (to == BEHAVIOR_POPULATED)
            FT_ASSERT_EQ(2, replaced.use_count());
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)source.tick(context);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    if (to == BEHAVIOR_POPULATED)
        FT_ASSERT_EQ(1, replaced.use_count());
    if (from == BEHAVIOR_DESTROYED)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.tick(context);
            return ;
        }));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    }
    if (from == BEHAVIOR_POPULATED)
    {
        FT_ASSERT_EQ(2, incoming.use_count());
        FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, destination.tick(context));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());
    }
    else
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.initialize();
            return ;
        }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    if (from == BEHAVIOR_POPULATED)
        FT_ASSERT_EQ(1, incoming.use_count());
    return (1);
}

FT_TEST(test_game_behavior_tree_fresh_self_move_aborts)
{
    game_behavior_tree value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_behavior_tree_transfer_fresh_to_fresh)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_FRESH, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_tree_transfer_fresh_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_FRESH, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_tree_transfer_fresh_to_empty)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_FRESH, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_tree_transfer_fresh_to_populated)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_FRESH, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_tree_transfer_destroyed_to_fresh)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_DESTROYED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_tree_transfer_destroyed_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_DESTROYED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_tree_transfer_destroyed_to_empty)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_DESTROYED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_tree_transfer_destroyed_to_populated)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_DESTROYED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_tree_transfer_empty_to_fresh)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_EMPTY, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_tree_transfer_empty_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_EMPTY, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_tree_transfer_empty_to_empty)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_EMPTY, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_tree_transfer_empty_to_populated)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_EMPTY, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_tree_transfer_populated_to_fresh)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_POPULATED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_tree_transfer_populated_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_POPULATED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_tree_transfer_populated_to_empty)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_POPULATED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_tree_transfer_populated_to_populated)
{
    return (check_behavior_transfer<game_behavior_tree>(
        BEHAVIOR_POPULATED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_selector_fresh_self_move_aborts)
{
    game_behavior_selector value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_behavior_selector_transfer_fresh_to_fresh)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_FRESH, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_selector_transfer_fresh_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_FRESH, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_selector_transfer_fresh_to_empty)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_FRESH, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_selector_transfer_fresh_to_populated)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_FRESH, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_selector_transfer_destroyed_to_fresh)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_DESTROYED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_selector_transfer_destroyed_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_DESTROYED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_selector_transfer_destroyed_to_empty)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_DESTROYED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_selector_transfer_destroyed_to_populated)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_DESTROYED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_selector_transfer_empty_to_fresh)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_EMPTY, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_selector_transfer_empty_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_EMPTY, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_selector_transfer_empty_to_empty)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_EMPTY, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_selector_transfer_empty_to_populated)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_EMPTY, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_selector_transfer_populated_to_fresh)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_POPULATED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_selector_transfer_populated_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_POPULATED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_selector_transfer_populated_to_empty)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_POPULATED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_selector_transfer_populated_to_populated)
{
    return (check_behavior_transfer<game_behavior_selector>(
        BEHAVIOR_POPULATED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_sequence_fresh_self_move_aborts)
{
    game_behavior_sequence value;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)value.move(value);
        return ;
    }));
    return (1);
}

FT_TEST(test_game_behavior_sequence_transfer_fresh_to_fresh)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_FRESH, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_sequence_transfer_fresh_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_FRESH, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_sequence_transfer_fresh_to_empty)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_FRESH, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_sequence_transfer_fresh_to_populated)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_FRESH, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_sequence_transfer_destroyed_to_fresh)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_DESTROYED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_sequence_transfer_destroyed_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_DESTROYED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_sequence_transfer_destroyed_to_empty)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_DESTROYED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_sequence_transfer_destroyed_to_populated)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_DESTROYED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_sequence_transfer_empty_to_fresh)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_EMPTY, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_sequence_transfer_empty_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_EMPTY, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_sequence_transfer_empty_to_empty)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_EMPTY, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_sequence_transfer_empty_to_populated)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_EMPTY, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_sequence_transfer_populated_to_fresh)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_POPULATED, BEHAVIOR_FRESH));
}

FT_TEST(test_game_behavior_sequence_transfer_populated_to_destroyed)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_POPULATED, BEHAVIOR_DESTROYED));
}

FT_TEST(test_game_behavior_sequence_transfer_populated_to_empty)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_POPULATED, BEHAVIOR_EMPTY));
}

FT_TEST(test_game_behavior_sequence_transfer_populated_to_populated)
{
    return (check_behavior_transfer<game_behavior_sequence>(
        BEHAVIOR_POPULATED, BEHAVIOR_POPULATED));
}

FT_TEST(test_game_behavior_tree_move_lock_failure_retains_source_until_retry)
{
    game_behavior_context context;
    game_behavior_tree source;
    game_behavior_tree destination;
    ft_sharedptr<game_behavior_node> incoming;
    ft_sharedptr<game_behavior_node> replaced;

    FT_ASSERT_EQ(1, prepare_behavior(source, BEHAVIOR_POPULATED, incoming));
    FT_ASSERT_EQ(1, prepare_behavior(destination, BEHAVIOR_POPULATED, replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_root().enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    const int32_t error = destination.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(2, incoming.use_count());
    FT_ASSERT_EQ(1, replaced.use_count());
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, source.tick(context));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.get_root();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, destination.tick(context));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1, incoming.use_count());
    return (1);
}

FT_TEST(test_game_behavior_selector_move_lock_failure_retains_source_until_retry)
{
    game_behavior_context context;
    game_behavior_selector source;
    game_behavior_selector destination;
    ft_sharedptr<game_behavior_node> incoming;
    ft_sharedptr<game_behavior_node> replaced;

    FT_ASSERT_EQ(1, prepare_behavior(source, BEHAVIOR_POPULATED, incoming));
    FT_ASSERT_EQ(1, prepare_behavior(destination, BEHAVIOR_POPULATED, replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_children().enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    const int32_t error = destination.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(2, incoming.use_count());
    FT_ASSERT_EQ(1, replaced.use_count());
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, source.tick(context));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.get_children();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, destination.tick(context));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1, incoming.use_count());
    return (1);
}

FT_TEST(test_game_behavior_sequence_move_lock_failure_retains_source_until_retry)
{
    game_behavior_context context;
    game_behavior_sequence source;
    game_behavior_sequence destination;
    ft_sharedptr<game_behavior_node> incoming;
    ft_sharedptr<game_behavior_node> replaced;

    FT_ASSERT_EQ(1, prepare_behavior(source, BEHAVIOR_POPULATED, incoming));
    FT_ASSERT_EQ(1, prepare_behavior(destination, BEHAVIOR_POPULATED, replaced));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_children().enable_thread_safety());
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SYS_MUTEX_LOCK_FAILED,
        std::memory_order_release);
    const int32_t result = destination.move(source);
    const int32_t error = destination.get_error();
    pt_recursive_mutex_lock_override_error_code.store(FT_ERR_SUCCESS,
        std::memory_order_release);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(2, incoming.use_count());
    FT_ASSERT_EQ(1, replaced.use_count());
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, source.tick(context));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.get_children();
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_RUNNING, destination.tick(context));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(1, incoming.use_count());
    return (1);
}

FT_TEST(test_game_behavior_tree_move_and_cleanup_preserve_tick_error)
{
    game_behavior_tree source;
    game_behavior_tree destination;
    game_behavior_context context;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    {
        game_behavior_tree temporary;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, temporary.initialize());
        FT_ASSERT_EQ(FT_BEHAVIOR_STATUS_FAILURE, source.tick(context));
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.get_error());
    return (1);
}

FT_TEST(test_game_behavior_selector_move_and_cleanup_preserve_child_error)
{
    game_behavior_selector source;
    game_behavior_selector destination;
    ft_sharedptr<game_behavior_node> empty;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, empty.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    {
        game_behavior_sequence temporary;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, temporary.initialize());
        source.add_child(empty);
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, destination.get_error());
    return (1);
}
