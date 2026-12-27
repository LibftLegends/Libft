#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Game/game_inventory.hpp"

// GI-U01
FT_TEST(test_game_inventory_guard_snapshot_vector_fresh)
{
    game_inventory owner;
    std::vector<game_inventory_item_snapshot> items;
    uint64_t revision = 72U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_snapshot(items, &revision);
        return ;
    }));
    FT_ASSERT_EQ(72U, revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U02
FT_TEST(test_game_inventory_guard_get_snapshot_fresh)
{
    game_inventory owner;
    game_inventory_snapshot snapshot = {};

    snapshot.capacity = 16U;
    snapshot.revision = 42U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_snapshot(snapshot);
        return ;
    }));
    FT_ASSERT_EQ(42U, snapshot.revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U03
FT_TEST(test_game_inventory_guard_copy_item_at_revision_fresh)
{
    game_inventory owner;
    ft_sharedptr<game_item> *output = ft_nullptr;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.copy_item_at_revision(0, 1U, &output);
        return ;
    }));
    FT_ASSERT(output == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U04
FT_TEST(test_game_inventory_guard_restore_snapshot_fresh)
{
    game_inventory owner;
    game_inventory_snapshot snapshot = {};

    snapshot.capacity = 16U;
    snapshot.revision = 42U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.restore_snapshot(snapshot));
    FT_ASSERT_EQ(42U, snapshot.revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U05
FT_TEST(test_game_inventory_guard_add_item_revisioned_fresh)
{
    game_inventory owner;
    ft_sharedptr<game_item> item;
    int32_t slot = -2;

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U06
FT_TEST(test_game_inventory_guard_clear_items_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.clear_items();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U07
FT_TEST(test_game_inventory_guard_remove_item_instance_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item_instance(0, 1U, 17U);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U08
FT_TEST(test_game_inventory_guard_get_revision_fresh)
{
    game_inventory owner;
    uint64_t revision = 72U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.get_revision(&revision);
        return ;
    }));
    FT_ASSERT_EQ(72U, revision);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U09
FT_TEST(test_game_inventory_guard_restore_revision_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, owner.restore_revision(7U));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U10
FT_TEST(test_game_inventory_guard_transfer_legacy_source_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U11
FT_TEST(test_game_inventory_guard_transfer_legacy_destination_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U12
FT_TEST(test_game_inventory_guard_transfer_transaction_source_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U13
FT_TEST(test_game_inventory_guard_transfer_transaction_destination_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U14
FT_TEST(test_game_inventory_guard_transfer_scoped_source_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U15
FT_TEST(test_game_inventory_guard_transfer_scoped_destination_fresh)
{
    game_inventory owner;
    game_inventory peer;
    uint64_t revision = 0U;
    game_inventory_transfer_result result = {};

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
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U16
FT_TEST(test_game_inventory_guard_remove_item_quantity_fresh)
{
    game_inventory owner;
    game_inventory_quantity_result result = {};

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.remove_item_quantity(73, 1, 1U, 42U, 17U, &result);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U17
FT_TEST(test_game_inventory_guard_enable_thread_safety_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.enable_thread_safety();
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U18
FT_TEST(test_game_inventory_guard_disable_thread_safety_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U19
FT_TEST(test_game_inventory_guard_is_thread_safe_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(FT_FALSE, owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U20
FT_TEST(test_game_inventory_guard_lock_fresh)
{
    game_inventory owner;
    ft_bool acquired = FT_FALSE;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.lock(&acquired);
        return ;
    }));
    FT_ASSERT_EQ(FT_FALSE, acquired);
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}

// GI-U21
FT_TEST(test_game_inventory_guard_unlock_fresh)
{
    game_inventory owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        owner.unlock(FT_FALSE);
        return ;
    }));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner.get_lifecycle_state());
    return (1);
}
