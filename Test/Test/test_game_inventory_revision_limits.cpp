#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Game/game_inventory.hpp"
#include <limits>

static constexpr uint64_t last_revision = std::numeric_limits<uint64_t>::max();

static int32_t prepare_revision_limit(game_inventory &owner, uint64_t revision)
{
    ft_sharedptr<game_item> stack;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stack->initialize());
    stack->set_item_id(73);
    stack->set_max_stack(5);
    stack->set_stack_size(3);
    stack->set_width(1);
    stack->set_height(1);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_item(stack));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.restore_revision(revision));
    return (1);
}

FT_TEST(test_game_inventory_revision_resize_exhausted)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_capacity();
    FT_ASSERT(original != 15U);
    owner.resize(15U);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_resize_unchanged)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_capacity();
    FT_ASSERT(original != 15U);
    owner.resize(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_resize_final_increment)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_capacity();
    FT_ASSERT(original != 15U);
    owner.resize(15U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(15U, owner.get_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_resize_lock_retry)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_capacity();
    FT_ASSERT(original != 15U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.resize(15U);
    const int32_t error = owner.get_error();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(original, owner.get_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision - 1U, revision);
    owner.resize(15U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(15U, owner.get_capacity());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_used_slots_exhausted)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_used();
    FT_ASSERT(original != 7U);
    owner.set_used_slots(7U);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_used());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_used_slots_unchanged)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_used();
    FT_ASSERT(original != 7U);
    owner.set_used_slots(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_used());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_used_slots_final_increment)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_used();
    FT_ASSERT(original != 7U);
    owner.set_used_slots(7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(7U, owner.get_used());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_used_slots_lock_retry)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_used();
    FT_ASSERT(original != 7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_used_slots(7U);
    const int32_t error = owner.get_error();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(original, owner.get_used());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision - 1U, revision);
    owner.set_used_slots(7U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(7U, owner.get_used());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_weight_limit_exhausted)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_weight_limit();
    FT_ASSERT(original != 90);
    owner.set_weight_limit(90);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_weight_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_weight_limit_unchanged)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_weight_limit();
    FT_ASSERT(original != 90);
    owner.set_weight_limit(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_weight_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_weight_limit_final_increment)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_weight_limit();
    FT_ASSERT(original != 90);
    owner.set_weight_limit(90);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(90, owner.get_weight_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_weight_limit_lock_retry)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_weight_limit();
    FT_ASSERT(original != 90);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_weight_limit(90);
    const int32_t error = owner.get_error();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(original, owner.get_weight_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision - 1U, revision);
    owner.set_weight_limit(90);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(90, owner.get_weight_limit());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_current_weight_exhausted)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_current_weight();
    FT_ASSERT(original != 12);
    owner.set_current_weight(12);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_current_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_current_weight_unchanged)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    const auto original = owner.get_current_weight();
    FT_ASSERT(original != 12);
    owner.set_current_weight(original);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(original, owner.get_current_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_current_weight_final_increment)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_current_weight();
    FT_ASSERT(original != 12);
    owner.set_current_weight(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, owner.get_current_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_set_current_weight_lock_retry)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision - 1U));
    const auto original = owner.get_current_weight();
    FT_ASSERT(original != 12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int previous = pt_recursive_mutex_lock_override_error_code.exchange(
        FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.set_current_weight(12);
    const int32_t error = owner.get_error();
    pt_recursive_mutex_lock_override_error_code.store(previous);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, error);
    FT_ASSERT_EQ(original, owner.get_current_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision - 1U, revision);
    owner.set_current_weight(12);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(12, owner.get_current_weight());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_clear)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.clear_items());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_erase)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    owner.remove_item(0);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_move)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    game_inventory destination;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, destination.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination.get_lifecycle_state());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_insert)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    ft_sharedptr<game_item> incoming;
    int32_t slot = 71;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, incoming.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, incoming->initialize());
    incoming->set_item_id(98);
    incoming->set_instance_id(5U);
    incoming->set_stack_size(1);
    incoming->set_max_stack(1);
    incoming->set_width(1);
    incoming->set_height(1);
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.add_item_revisioned(incoming, last_revision, &slot));
    FT_ASSERT_EQ(71, slot);
    FT_ASSERT_EQ(0, owner.count_item(98));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_snapshot)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_snapshot(snapshot));
    FT_ASSERT_EQ(last_revision, snapshot.revision);
    FT_ASSERT_EQ(1U, snapshot.items.size());
    FT_ASSERT_EQ(73, snapshot.items[0].item_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_copy_slot)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    ft_sharedptr<game_item> *item = ft_nullptr;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.copy_item_at_revision(0, last_revision, &item));
    FT_ASSERT(item != ft_nullptr);
    const int32_t item_id = (*item)->get_item_id();
    delete item;
    FT_ASSERT_EQ(73, item_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_remove_1)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.remove_item_quantity(73, 1, last_revision,
        45U, 9U, &result));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.result_code);
    FT_ASSERT_EQ(0, result.removed_quantity);
    FT_ASSERT_EQ(last_revision, result.inventory_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_remove_3)
{
    game_inventory owner;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.remove_item_quantity(73, 3, last_revision,
        45U, 9U, &result));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.result_code);
    FT_ASSERT_EQ(0, result.removed_quantity);
    FT_ASSERT_EQ(last_revision, result.inventory_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_transfer_source)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(source, last_revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(31U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.transfer_to(destination, 0, 1,
        last_revision, 31U, 45U, 9U, &result));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.result_code);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(last_revision, result.source_revision);
    FT_ASSERT_EQ(31U, result.destination_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&revision));
    FT_ASSERT_EQ(31U, revision);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_transfer_destination)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(source, 31U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(last_revision));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.transfer_to(destination, 0, 1,
        31U, last_revision, 45U, 9U, &result));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.result_code);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(31U, result.source_revision);
    FT_ASSERT_EQ(last_revision, result.destination_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(31U, revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_transfer_both)
{
    game_inventory source;
    game_inventory destination;
    game_inventory_transfer_result result = {};
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(source, last_revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(12U, 80));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.restore_revision(last_revision));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, source.transfer_to(destination, 0, 1,
        last_revision, last_revision, 45U, 9U, &result));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result.result_code);
    FT_ASSERT_EQ(0, result.transferred_quantity);
    FT_ASSERT_EQ(last_revision, result.source_revision);
    FT_ASSERT_EQ(last_revision, result.destination_revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, source.count_item(73));
    FT_ASSERT_EQ(0, destination.count_item(73));
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_cleanup)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const int32_t result = owner.destroy();
    const ft_bool released = !owner.is_thread_safe();
    const uint8_t state = owner.get_lifecycle_state();
    if (state == FT_CLASS_STATE_INITIALISED)
    {
        (void)owner.restore_revision(1U);
        (void)owner.destroy();
    }
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, result);
    FT_ASSERT_EQ(FT_TRUE, released);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.initialize());
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_busy_disable_thread_safety)
{
    game_inventory owner;
    ft_bool acquired = FT_FALSE;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT_EQ(FT_TRUE, acquired);
    const int32_t result = owner.disable_thread_safety();
    const ft_bool retained = owner.is_thread_safe();
    if (retained && owner.get_lifecycle_state() == FT_CLASS_STATE_INITIALISED)
        owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

FT_TEST(test_game_inventory_revision_limit_busy_destroy)
{
    game_inventory owner;
    ft_bool acquired = FT_FALSE;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, prepare_revision_limit(owner, last_revision));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.lock(&acquired));
    FT_ASSERT_EQ(FT_TRUE, acquired);
    const int32_t result = owner.destroy();
    const ft_bool retained = owner.is_thread_safe();
    if (retained && owner.get_lifecycle_state() == FT_CLASS_STATE_INITIALISED)
        owner.unlock(acquired);
    FT_ASSERT_EQ(FT_ERR_THREAD_BUSY, result);
    FT_ASSERT_EQ(FT_TRUE, retained);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_revision(&revision));
    FT_ASSERT_EQ(last_revision, revision);
    FT_ASSERT_EQ(3, owner.count_item(73));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.destroy());
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}
