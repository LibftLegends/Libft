#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"
#include "test_game_allocation_fixture.hpp"

static int32_t seed_failure_inventory(game_inventory &owner, int32_t identifier,
    int32_t &slot, uint64_t &revision)
{
    ft_sharedptr<game_item> stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack->initialize());
    stack->set_item_id(identifier);
    stack->set_max_stack(5);
    stack->set_stack_size(3);
    stack->set_width(1);
    stack->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_item(stack));
    slot = 0;
    FT_ASSERT(owner.get_items().find(slot) != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    return (1);
}

FT_TEST(test_game_inventory_failure_initialize_default)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.initialize());
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.get_capacity());
    FT_ASSERT_EQ(0U, owner.get_items().size());
    return (1);
}

FT_TEST(test_game_inventory_failure_mutex_wrapper)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_inventory>(FT_FALSE));
    return (1);
}

FT_TEST(test_game_inventory_failure_copy_handle_storage)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    ft_sharedptr<game_item> *copy = ft_nullptr;

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.copy_item_at_revision(slot, revision, &copy));
    }, sizeof(ft_sharedptr<game_item>)));
    FT_ASSERT(copy == ft_nullptr);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_item_at_revision(slot, revision, &copy));
    FT_ASSERT(copy != ft_nullptr);
    const int32_t identifier = (*copy)->get_item_id();
    delete copy;
    FT_ASSERT_EQ(73, identifier);
    return (1);
}

FT_TEST(test_game_inventory_failure_initialize_configured)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.initialize(11U, 100));
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(11U, 100));
    FT_ASSERT_EQ(11U, owner.get_capacity());
    FT_ASSERT_EQ(0U, owner.get_items().size());
    return (1);
}

FT_TEST(test_game_inventory_failure_mutex_native)
{
    FT_ASSERT_EQ(1, check_game_mutex_retry<game_inventory>(FT_TRUE));
    return (1);
}

FT_TEST(test_game_inventory_failure_copy_handle_mutex)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    ft_sharedptr<game_item> *copy = ft_nullptr;

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    auto *entry = owner.get_items().find(slot);
    FT_ASSERT(entry != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, entry->value.enable_thread_safety());
    FT_ASSERT_EQ(1, check_game_allocation_failure(2U, [&]()
    {
        return (owner.copy_item_at_revision(slot, revision, &copy));
    }, sizeof(pt_recursive_mutex)));
    FT_ASSERT(copy == ft_nullptr);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_item_at_revision(slot, revision, &copy));
    FT_ASSERT(copy != ft_nullptr);
    const int32_t identifier = (*copy)->get_item_id();
    delete copy;
    FT_ASSERT_EQ(73, identifier);
    return (1);
}

FT_TEST(test_game_inventory_failure_snapshot_growth)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    game_inventory_snapshot output = {};

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    output.revision = 42U;
    output.capacity = 16U;
    output.items.push_back({});
    output.items[0].item_id = 91;
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.get_snapshot(output));
    }, sizeof(game_inventory_item_snapshot)));
    FT_ASSERT_EQ(42U, output.revision);
    FT_ASSERT_EQ(16U, output.capacity);
    FT_ASSERT_EQ(1U, output.items.size());
    FT_ASSERT_EQ(91, output.items[0].item_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(output));
    FT_ASSERT_EQ(revision, output.revision);
    FT_ASSERT_EQ(1U, output.items.size());
    FT_ASSERT_EQ(73, output.items[0].item_id);
    return (1);
}

FT_TEST(test_game_inventory_failure_snapshot_owner_lock)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    std::vector<game_inventory_item_snapshot> output;
    uint64_t captured = 42U;

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    output.push_back({});
    output[0].item_id = 91;
    auto *entry = owner.get_items().find(slot);
    FT_ASSERT(entry != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const int32_t result = owner.get_snapshot(output, &captured);
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(42U, captured);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(91, output[0].item_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(output, &captured));
    FT_ASSERT_EQ(revision, captured);
    FT_ASSERT_EQ(1U, output.size());
    FT_ASSERT_EQ(73, output[0].item_id);
    return (1);
}

static int32_t check_restore_allocation(ft_size_t call, ft_size_t bytes)
{
    game_inventory owner;
    game_inventory replacement;
    int32_t slot = -1;
    uint64_t revision = 0U;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(1, seed_failure_inventory(replacement, 91, slot, revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.get_snapshot(snapshot));
    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    FT_ASSERT_EQ(1, check_game_allocation_failure(call, [&]()
    {
        return (owner.restore_snapshot(snapshot));
    }, bytes));
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(0, owner.count_item(91));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.restore_snapshot(snapshot));
    FT_ASSERT_EQ(0, owner.count_item(73));
    FT_ASSERT_EQ(3, owner.count_item(91));
    return (1);
}

static int32_t check_transfer_allocation(ft_size_t call, ft_size_t bytes)
{
    game_inventory source;
    game_inventory destination;
    uint64_t source_revision = 0U;
    uint64_t destination_revision = 0U;
    int32_t slot = -1;
    int32_t other_slot = -1;

    FT_ASSERT_EQ(1, seed_failure_inventory(source, 73, slot, source_revision));
    FT_ASSERT_EQ(1, seed_failure_inventory(destination, 91, other_slot, destination_revision));
    FT_ASSERT_EQ(1, check_game_allocation_failure(call, [&]()
    {
        return (source.transfer_to(destination, slot, 1, source_revision, destination_revision));
    }, bytes));
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&after));
    FT_ASSERT_EQ(source_revision, after);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&after));
    FT_ASSERT_EQ(destination_revision, after);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(3, destination.count_item(91));
    FT_ASSERT_EQ(0, destination.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.transfer_to(destination, slot, 1,
        source_revision, destination_revision));
    FT_ASSERT_EQ(2, source.count_item(73));
    FT_ASSERT_EQ(1, destination.count_item(73));
    FT_ASSERT_EQ(3, destination.count_item(91));
    return (1);
}

FT_TEST(test_game_inventory_failure_restore_map)
{
    FT_ASSERT_EQ(1, check_restore_allocation(1U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_item> >)));
    return (1);
}

FT_TEST(test_game_inventory_failure_restore_item)
{
    FT_ASSERT_EQ(1, check_restore_allocation(2U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_restore_control)
{
    FT_ASSERT_EQ(1, check_restore_allocation(3U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}

FT_TEST(test_game_inventory_failure_restore_backup_map)
{
    FT_ASSERT_EQ(1, check_restore_allocation(4U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_item> >)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_source_map)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(1U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_item> >)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_source_item)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(2U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_source_control)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(3U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_destination_map)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(4U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_item> >)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_destination_item)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(5U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_destination_control)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(6U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_split_item)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(7U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_split_control)
{
    FT_ASSERT_EQ(1, check_transfer_allocation(8U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}

FT_TEST(test_game_inventory_failure_quantity_request_cache)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    result.transaction_id = 17U;
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.remove_item_quantity(73, 1, revision, 42U, 5U, &result));
    }));
    FT_ASSERT_EQ(17U, result.transaction_id);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.remove_item_quantity(73, 1, revision, 42U, 5U, &result));
    FT_ASSERT_EQ(1, result.removed_quantity);
    FT_ASSERT_EQ(2, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_failure_transfer_request_cache)
{
    game_inventory owner;
    int32_t slot = -1;
    uint64_t revision = 0U;
    game_inventory destination;
    game_inventory_transfer_result result = {};
    uint64_t other = 0U;

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&other));
    FT_ASSERT_EQ(1, check_game_allocation_failure(1U, [&]()
    {
        return (owner.transfer_to(destination, slot, 1, revision, other, 42U, 5U, &result));
    }));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result.result_code);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(0, destination.count_item(73));
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.transfer_to(destination, slot, 1, revision, other, 42U, 5U, &result));
    FT_ASSERT_EQ(1, result.transferred_quantity);
    FT_ASSERT_EQ(2, owner.count_item(73));
    FT_ASSERT_EQ(1, destination.count_item(73));
    return (1);
}

static int32_t check_insert_allocation(ft_size_t call, ft_size_t bytes)
{
    game_inventory owner;
    ft_sharedptr<game_item> incoming;
    uint64_t revision = 0U;
    uint64_t after = 0U;
    int32_t slot = -1;

    FT_ASSERT_EQ(1, seed_failure_inventory(owner, 73, slot, revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, incoming.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, incoming->initialize());
    incoming->set_item_id(91);
    incoming->set_instance_id(1234U);
    incoming->set_max_stack(1);
    incoming->set_stack_size(1);
    incoming->set_width(1);
    incoming->set_height(1);
    slot = 37;
    FT_ASSERT_EQ(1, check_game_allocation_failure(call, [&]()
    {
        return (owner.add_item_revisioned(incoming, revision, &slot));
    }, bytes));
    FT_ASSERT_EQ(37, slot);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(0, owner.count_item(91));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_item_revisioned(incoming, revision, &slot));
    FT_ASSERT_EQ(1, slot);
    FT_ASSERT_EQ(1, owner.count_item(91));
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_failure_insert_map)
{
    FT_ASSERT_EQ(1, check_insert_allocation(1U,
        10U * sizeof(Pair<int32_t, ft_sharedptr<game_item> >)));
    return (1);
}

FT_TEST(test_game_inventory_failure_insert_existing_item)
{
    FT_ASSERT_EQ(1, check_insert_allocation(2U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_insert_existing_control)
{
    FT_ASSERT_EQ(1, check_insert_allocation(3U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}

FT_TEST(test_game_inventory_failure_insert_incoming_item)
{
    FT_ASSERT_EQ(1, check_insert_allocation(4U,
        sizeof(game_item)));
    return (1);
}

FT_TEST(test_game_inventory_failure_insert_incoming_control)
{
    FT_ASSERT_EQ(1, check_insert_allocation(5U,
        sizeof(std::atomic<ft_size_t>)));
    return (1);
}
