#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"

// GI-D01
FT_TEST(test_game_inventory_guard_get_items_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GAME-L06
FT_TEST(test_game_inventory_guard_get_items_const_destroyed)
{
    game_inventory owner;
    const game_inventory &view = owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        view.get_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GAME-L05
FT_TEST(test_game_inventory_guard_get_capacity_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_capacity();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GAME-L08
FT_TEST(test_game_inventory_guard_resize_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.resize(12U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D02
FT_TEST(test_game_inventory_guard_get_used_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_used();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D03
FT_TEST(test_game_inventory_guard_set_used_slots_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_used_slots(1U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D04
FT_TEST(test_game_inventory_guard_is_full_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.is_full();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D05
FT_TEST(test_game_inventory_guard_get_weight_limit_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_weight_limit();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D06
FT_TEST(test_game_inventory_guard_set_weight_limit_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_weight_limit(18);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D07
FT_TEST(test_game_inventory_guard_get_current_weight_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_current_weight();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D08
FT_TEST(test_game_inventory_guard_set_current_weight_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.set_current_weight(6);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D09
FT_TEST(test_game_inventory_guard_snapshot_vector_destroyed)
{
    game_inventory owner;
    std::vector<game_inventory_item_snapshot> items;
    uint64_t revision = 72U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_snapshot(items, &revision);
        return ;
    }));
    FT_ASSERT_EQ(72U, revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D10
FT_TEST(test_game_inventory_guard_get_snapshot_destroyed)
{
    game_inventory owner;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    snapshot.capacity = 16U;
    snapshot.revision = 42U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(42U, snapshot.revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D11
FT_TEST(test_game_inventory_guard_copy_item_at_revision_destroyed)
{
    game_inventory owner;
    ft_sharedptr<game_item> *output = ft_nullptr;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_item_at_revision(0, 1U, &output);
        return ;
    }));
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D12
FT_TEST(test_game_inventory_guard_restore_snapshot_destroyed)
{
    game_inventory owner;
    game_inventory_snapshot snapshot = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    snapshot.capacity = 16U;
    snapshot.revision = 42U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.restore_snapshot(snapshot));
    FT_ASSERT_EQ(42U, snapshot.revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GAME-L07
FT_TEST(test_game_inventory_guard_add_item_destroyed)
{
    game_inventory owner;
    ft_sharedptr<game_item> item;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    item->set_item_id(73);
    item->set_max_stack(5);
    item->set_stack_size(1);
    item->set_width(1);
    item->set_height(1);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_item(item);
        return ;
    }));
    FT_ASSERT_EQ(73, item->get_item_id());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D13
FT_TEST(test_game_inventory_guard_add_item_revisioned_destroyed)
{
    game_inventory owner;
    ft_sharedptr<game_item> item;
    int32_t slot = -2;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item.initialize(new game_item()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, item->initialize());
    item->set_item_id(73);
    item->set_max_stack(5);
    item->set_stack_size(1);
    item->set_width(1);
    item->set_height(1);
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.add_item_revisioned(item, 1U, &slot);
        return ;
    }));
    FT_ASSERT_EQ(73, item->get_item_id());
    FT_ASSERT_EQ(-2, slot);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D14
FT_TEST(test_game_inventory_guard_clear_items_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D15
FT_TEST(test_game_inventory_guard_remove_item_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item(0);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D16
FT_TEST(test_game_inventory_guard_remove_item_instance_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item_instance(0, 1U, 17U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D17
FT_TEST(test_game_inventory_guard_get_revision_destroyed)
{
    game_inventory owner;
    uint64_t revision = 72U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision(&revision);
        return ;
    }));
    FT_ASSERT_EQ(72U, revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D18
FT_TEST(test_game_inventory_guard_restore_revision_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.restore_revision(7U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D19
FT_TEST(test_game_inventory_guard_transfer_legacy_source_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.transfer_to(peer, 0, 1, 1U, revision);
        return ;
    }));
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D20
FT_TEST(test_game_inventory_guard_transfer_legacy_destination_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        peer.transfer_to(owner, 0, 1, revision, 1U);
        return ;
    }));
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D21
FT_TEST(test_game_inventory_guard_transfer_transaction_source_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    result.transaction_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.transfer_to(peer, 0, 1, 1U, revision, 7U, &result);
        return ;
    }));
    FT_ASSERT_EQ(71U, result.transaction_id);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D22
FT_TEST(test_game_inventory_guard_transfer_transaction_destination_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    result.transaction_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        peer.transfer_to(owner, 0, 1, revision, 1U, 7U, &result);
        return ;
    }));
    FT_ASSERT_EQ(71U, result.transaction_id);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D23
FT_TEST(test_game_inventory_guard_transfer_scoped_source_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    result.transaction_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.transfer_to(peer, 0, 1, 1U, revision, 3U, 7U, &result);
        return ;
    }));
    FT_ASSERT_EQ(71U, result.transaction_id);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D24
FT_TEST(test_game_inventory_guard_transfer_scoped_destination_destroyed)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(16U, 100));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&revision));
    result.transaction_id = 71U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        peer.transfer_to(owner, 0, 1, revision, 1U, 3U, 7U, &result);
        return ;
    }));
    FT_ASSERT_EQ(71U, result.transaction_id);
    uint64_t after = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.get_revision(&after));
    FT_ASSERT_EQ(revision, after);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D25
FT_TEST(test_game_inventory_guard_remove_item_quantity_destroyed)
{
    game_inventory owner;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item_quantity(73, 1, 1U, 42U, 17U, &result);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D26
FT_TEST(test_game_inventory_guard_count_item_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.count_item(73);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D27
FT_TEST(test_game_inventory_guard_has_item_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.has_item(73);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D28
FT_TEST(test_game_inventory_guard_count_rarity_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.count_rarity(2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D29
FT_TEST(test_game_inventory_guard_has_rarity_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.has_rarity(2);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D30
FT_TEST(test_game_inventory_guard_get_error_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D31
FT_TEST(test_game_inventory_guard_get_error_str_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_STR_EQ(ft_strerror(FT_ERR_SUCCESS), owner.get_error_str());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D32
FT_TEST(test_game_inventory_guard_enable_thread_safety_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D33
FT_TEST(test_game_inventory_guard_disable_thread_safety_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D34
FT_TEST(test_game_inventory_guard_is_thread_safe_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D35
FT_TEST(test_game_inventory_guard_lock_destroyed)
{
    game_inventory owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}

// GI-D36
FT_TEST(test_game_inventory_guard_unlock_destroyed)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.get_lifecycle_state());
    return (1);
}
