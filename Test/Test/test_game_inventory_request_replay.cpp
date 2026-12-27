#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/game_inventory.hpp"
#include <limits>

static constexpr uint64_t request_id = std::numeric_limits<uint64_t>::max();
static constexpr uint64_t request_scope = request_id - 1U;

static int32_t prepare_replay_inventory(game_inventory &source)
{
    ft_sharedptr<game_item> stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack->initialize());
    stack->set_item_id(73);
    stack->set_max_stack(5);
    stack->set_stack_size(3);
    stack->set_width(1);
    stack->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.add_item(stack));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_revision(11U));
    return (1);
}

static int32_t check_transfer_conflict(ft_bool stale, ft_bool redirect,
    int32_t slot, int32_t amount, uint64_t from_revision, uint64_t to_revision)
{
    game_inventory source;
    game_inventory destination;
    game_inventory alternate;
    game_inventory_transfer_result original = {};
    game_inventory_transfer_result result = {};
    game_inventory *target = &destination;
    uint64_t expected = 11U;
    int32_t status = FT_ERR_SUCCESS;
    int32_t moved = 1;

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, alternate.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, alternate.restore_revision(17U));
    if (stale)
    {
        expected = 10U;
        status = FT_ERR_INVALID_STATE;
        moved = 0;
    }
    FT_ASSERT_EQ(status, source.transfer_to(destination, 0, 1, expected, 17U,
        request_scope, request_id, &original));
    if (redirect)
        target = &alternate;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.transfer_to(*target, slot, amount,
        from_revision, to_revision, request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result.result_code);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(status, source.transfer_to(destination, 0, 1, expected, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(request_scope, result.transaction_scope_id);
    FT_ASSERT_EQ(request_id, result.transaction_id);
    FT_ASSERT_EQ(original.source_revision, result.source_revision);
    FT_ASSERT_EQ(original.destination_revision, result.destination_revision);
    FT_ASSERT_EQ(status, result.result_code);
    FT_ASSERT_EQ(moved, result.transferred_quantity);
    FT_ASSERT_EQ(3 - moved, source.count_item(73));
    FT_ASSERT_EQ(moved, destination.count_item(73));
    FT_ASSERT_EQ(0, alternate.count_item(73));
    return (1);
}

static int32_t check_quantity_conflict(ft_bool stale, int32_t item_id,
    int32_t quantity, uint64_t revision)
{
    game_inventory source;
    game_inventory_quantity_result original = {};
    game_inventory_quantity_result result = {};
    uint64_t expected = 11U;
    int32_t status = FT_ERR_SUCCESS;
    int32_t removed = 1;

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    if (stale)
    {
        expected = 10U;
        status = FT_ERR_INVALID_STATE;
        removed = 0;
    }
    FT_ASSERT_EQ(status, source.remove_item_quantity(73, 1, expected,
        request_scope, request_id, &original));
    result.transaction_id = 71U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.remove_item_quantity(item_id,
        quantity, revision, request_scope, request_id, &result));
    FT_ASSERT_EQ(71U, result.transaction_id);
    FT_ASSERT_EQ(status, source.remove_item_quantity(73, 1, expected,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(request_scope, result.transaction_scope_id);
    FT_ASSERT_EQ(request_id, result.transaction_id);
    FT_ASSERT_EQ(original.inventory_revision, result.inventory_revision);
    FT_ASSERT_EQ(status, result.result_code);
    FT_ASSERT_EQ(73, result.item_id);
    FT_ASSERT_EQ(1, result.requested_quantity);
    FT_ASSERT_EQ(removed, result.removed_quantity);
    FT_ASSERT_EQ(3 - removed, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_transfer_changed_destination)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_FALSE, FT_TRUE, 0, 1, 11U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_transfer_changed_slot)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_FALSE, FT_FALSE, 1, 1, 11U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_transfer_changed_amount)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_FALSE, FT_FALSE, 0, 2, 11U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_transfer_changed_source_revision)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_FALSE, FT_FALSE, 0, 1, 13U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_transfer_changed_destination_revision)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_FALSE, FT_FALSE, 0, 1, 11U, 18U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_quantity_changed_item)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_FALSE, 74, 1, 11U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_quantity_changed_amount)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_FALSE, 73, 2, 11U));
    return (1);
}

FT_TEST(test_game_inventory_replay_committed_quantity_changed_revision)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_FALSE, 73, 1, 12U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_transfer_changed_destination)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_TRUE, FT_TRUE, 0, 1, 10U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_transfer_changed_slot)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_TRUE, FT_FALSE, 1, 1, 10U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_transfer_changed_amount)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_TRUE, FT_FALSE, 0, 2, 10U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_transfer_changed_source_revision)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_TRUE, FT_FALSE, 0, 1, 13U, 17U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_transfer_changed_destination_revision)
{
    FT_ASSERT_EQ(1, check_transfer_conflict(FT_TRUE, FT_FALSE, 0, 1, 10U, 18U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_quantity_changed_item)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_TRUE, 74, 1, 10U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_quantity_changed_amount)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_TRUE, 73, 2, 10U));
    return (1);
}

FT_TEST(test_game_inventory_replay_failed_quantity_changed_revision)
{
    FT_ASSERT_EQ(1, check_quantity_conflict(FT_TRUE, 73, 1, 12U));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_snapshot_success)
{
    game_inventory source;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(2, source.count_item(73));
    snapshot.revision = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_snapshot(snapshot));
    result = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.result_code);
    FT_ASSERT_EQ(12U, result.inventory_revision);
    FT_ASSERT_EQ(1, result.removed_quantity);
    FT_ASSERT_EQ(3, source.count_item(73));
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(10U, revision);
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_snapshot_failure)
{
    game_inventory source;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(snapshot));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(3, source.count_item(73));
    snapshot.revision = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_snapshot(snapshot));
    result = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result.result_code);
    FT_ASSERT_EQ(11U, result.inventory_revision);
    FT_ASSERT_EQ(0, result.removed_quantity);
    FT_ASSERT_EQ(3, source.count_item(73));
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(10U, revision);
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_restore_revision_invalidates_failure)
{
    game_inventory source;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_revision(10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(1, result.removed_quantity);
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_high_id_bits)
{
    game_inventory source;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 12U,
        request_scope, request_id - (1ULL << 32U), &result));
    FT_ASSERT_EQ(1, source.count_item(73));
    FT_ASSERT_EQ(13U, result.inventory_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(12U, result.inventory_revision);
    FT_ASSERT_EQ(1, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_high_scope_bits)
{
    game_inventory source;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 12U,
        request_scope - (1ULL << 32U), request_id, &result));
    FT_ASSERT_EQ(1, source.count_item(73));
    FT_ASSERT_EQ(13U, result.inventory_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(12U, result.inventory_revision);
    FT_ASSERT_EQ(1, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_snapshot_success)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(snapshot));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(2, source.count_item(73));
    snapshot.revision = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_snapshot(snapshot));
    result = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result.result_code);
    FT_ASSERT_EQ(12U, result.source_revision);
    FT_ASSERT_EQ(1, result.transferred_quantity);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(1, destination.count_item(73));
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(10U, revision);
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_snapshot_failure)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_snapshot(snapshot));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(3, source.count_item(73));
    snapshot.revision = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_snapshot(snapshot));
    result = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, result.result_code);
    FT_ASSERT_EQ(11U, result.source_revision);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(10U, revision);
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_restore_revision_invalidates_failure)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.restore_revision(10U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(1, result.transferred_quantity);
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_high_id_bits)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 12U, 18U,
        request_scope, request_id - (1ULL << 32U), &result));
    FT_ASSERT_EQ(1, source.count_item(73));
    FT_ASSERT_EQ(13U, result.source_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(12U, result.source_revision);
    FT_ASSERT_EQ(1, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_high_scope_bits)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 12U, 18U,
        request_scope - (1ULL << 32U), request_id, &result));
    FT_ASSERT_EQ(1, source.count_item(73));
    FT_ASSERT_EQ(13U, result.source_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &result));
    FT_ASSERT_EQ(12U, result.source_revision);
    FT_ASSERT_EQ(1, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_conflict_after_cached_failure)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_quantity_result debit = {};
    game_inventory_transfer_result transfer = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.transfer_to(destination, 0, 1, 10U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id - 1U, &debit));
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_retry_before_cache_entry)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result transfer = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &transfer);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(2, source.count_item(73));
    FT_ASSERT_EQ(1, destination.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_transfer_reinitialize_forgets_request)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result transfer = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.transfer_to(destination, 0, 1, revision, 18U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(0, source.count_item(73));
    FT_ASSERT_EQ(1, destination.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_conflict_after_cached_failure)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_quantity_result debit = {};
    game_inventory_transfer_result transfer = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(17U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id, &transfer));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1, 10U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, 0, 1, 11U, 17U,
        request_scope, request_id - 1U, &transfer));
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_retry_before_cache_entry)
{
    game_inventory source;
    game_inventory_quantity_result debit = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &debit);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_reinitialize_forgets_request)
{
    game_inventory source;
    game_inventory_quantity_result debit = {};

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    uint64_t revision = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.remove_item_quantity(73, 1, revision,
        request_scope, request_id, &debit));
    FT_ASSERT_EQ(0, source.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_replay_quantity_capacity_keeps_oldest_request)
{
    game_inventory source;
    game_inventory_quantity_result result = {};
    uint64_t id = 2U;

    FT_ASSERT_EQ(1, prepare_replay_inventory(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, 1U, &result));
    while (id <= 4096U)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_STATE, source.remove_item_quantity(73, 1,
            11U, request_scope, id, &result));
        ++id;
    }
    result.transaction_id = 71U;
    FT_ASSERT_EQ(FT_ERR_FULL, source.remove_item_quantity(73, 1, 12U,
        request_scope, id, &result));
    FT_ASSERT_EQ(71U, result.transaction_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.remove_item_quantity(73, 1, 11U,
        request_scope, 1U, &result));
    FT_ASSERT_EQ(1U, result.transaction_id);
    FT_ASSERT_EQ(12U, result.inventory_revision);
    FT_ASSERT_EQ(1, result.removed_quantity);
    FT_ASSERT_EQ(2, source.count_item(73));
    return (1);
}
