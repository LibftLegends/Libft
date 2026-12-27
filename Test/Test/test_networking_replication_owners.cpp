#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/networking_replication_client.hpp"
#include "../../Modules/Networking/networking_replication_retention_window.hpp"

static int32_t replication_count_calls(const ft_byte_buffer &, void *context) noexcept
{
    ++(*static_cast<uint32_t *>(context));
    return (FT_ERR_SUCCESS);
}

// NET-RL01
FT_TEST(test_networking_replication_c_owner_duplicate)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    uint32_t calls = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_replication_client::initialize",
        "networking_replication_client::initialize", [&]() { (void)owner.initialize(6U, 7U, 4U, 16U, 4U); },
        [&]() { return (owner._revision_tracker._block_revision == 10U && owner._session_id == 5U); }));
    return (1);
}

// NET-RL02
FT_TEST(test_networking_replication_c_owner_fresh)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-RL03
FT_TEST(test_networking_replication_w_owner_duplicate)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_replication_retention_window::initialize",
        "networking_replication_retention_window::initialize", [&]() { (void)owner.initialize(8U); },
        [&]() { return (owner._latest_revision == 6U && owner._retained_count == 2U && owner._maximum_revisions == 4U); }));
    return (1);
}

// NET-RL04
FT_TEST(test_networking_replication_w_owner_fresh)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-RL05
FT_TEST(test_networking_replication_w_owner_twice)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._oldest_revision);
    FT_ASSERT_EQ(0U, owner._latest_revision);
    FT_ASSERT_EQ(0U, owner._acknowledged_revision);
    FT_ASSERT_EQ(0U, owner._retained_count);
    return (1);
}

// NET-RL06
FT_TEST(test_networking_replication_w_owner_reuse)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(9U));
    FT_ASSERT_EQ(0U, owner._oldest_revision);
    FT_ASSERT_EQ(0U, owner._latest_revision);
    FT_ASSERT_EQ(0U, owner._acknowledged_revision);
    FT_ASSERT_EQ(0U, owner._retained_count);
    FT_ASSERT_EQ(9U, owner._maximum_revisions);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    FT_ASSERT_EQ(5U, owner._oldest_revision);
    FT_ASSERT_EQ(6U, owner._latest_revision);
    FT_ASSERT_EQ(5U, owner._acknowledged_revision);
    FT_ASSERT_EQ(2U, owner._retained_count);
    return (1);
}

// NET-RL07
FT_TEST(test_networking_replication_w_owner_fresh_move)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    networking_replication_retention_window source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::move",
        "networking_replication_retention_window::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._latest_revision == 6U && owner._retained_count == 2U && owner._maximum_revisions == 4U); }));
    return (1);
}

// NET-RL08
FT_TEST(test_networking_replication_w_owner_destroyed_move)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    networking_replication_retention_window source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._oldest_revision);
    FT_ASSERT_EQ(0U, source._latest_revision);
    FT_ASSERT_EQ(0U, source._acknowledged_revision);
    FT_ASSERT_EQ(0U, source._retained_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._oldest_revision);
    FT_ASSERT_EQ(0U, owner._latest_revision);
    FT_ASSERT_EQ(0U, owner._acknowledged_revision);
    FT_ASSERT_EQ(0U, owner._retained_count);
    FT_ASSERT_EQ(0U, owner._maximum_revisions);
    return (1);
}

// NET-RL09
FT_TEST(test_networking_replication_w_owner_transfer)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(1U));
    networking_replication_retention_window source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.acknowledge(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._oldest_revision);
    FT_ASSERT_EQ(0U, source._latest_revision);
    FT_ASSERT_EQ(0U, source._acknowledged_revision);
    FT_ASSERT_EQ(0U, source._retained_count);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(5U, owner._oldest_revision);
    FT_ASSERT_EQ(6U, owner._latest_revision);
    FT_ASSERT_EQ(5U, owner._acknowledged_revision);
    FT_ASSERT_EQ(2U, owner._retained_count);
    FT_ASSERT_EQ(4U, owner._maximum_revisions);
    return (1);
}

// NET-RL10
FT_TEST(test_networking_replication_w_owner_self)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.append_revision(6U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.acknowledge(5U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(5U, owner._oldest_revision);
    FT_ASSERT_EQ(6U, owner._latest_revision);
    FT_ASSERT_EQ(5U, owner._acknowledged_revision);
    FT_ASSERT_EQ(2U, owner._retained_count);
    return (1);
}

// NET-RL11
FT_TEST(test_networking_replication_r_owner_duplicate)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_replication_revision_tracker::initialize",
        "networking_replication_revision_tracker::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner._snapshot_ready && owner._block_revision == 10U && owner._light_revision == 20U); }));
    return (1);
}

// NET-RL12
FT_TEST(test_networking_replication_r_owner_fresh)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    return (1);
}

// NET-RL13
FT_TEST(test_networking_replication_r_owner_twice)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._block_revision);
    FT_ASSERT_EQ(0U, owner._light_revision);
    FT_ASSERT_EQ(0U, owner._snapshot_generation);
    FT_ASSERT_EQ(0U, owner._snapshot_ready);
    return (1);
}

// NET-RL14
FT_TEST(test_networking_replication_r_owner_reuse)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner._block_revision);
    FT_ASSERT_EQ(0U, owner._light_revision);
    FT_ASSERT_EQ(0U, owner._snapshot_generation);
    FT_ASSERT_EQ(0U, owner._snapshot_ready);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NET-RL15
FT_TEST(test_networking_replication_r_owner_fresh_move)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    networking_replication_revision_tracker source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::move",
        "networking_replication_revision_tracker::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner._snapshot_ready && owner._block_revision == 10U && owner._light_revision == 20U); }));
    return (1);
}

// NET-RL16
FT_TEST(test_networking_replication_r_owner_destroyed_move)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    networking_replication_revision_tracker source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._block_revision);
    FT_ASSERT_EQ(0U, source._light_revision);
    FT_ASSERT_EQ(0U, source._snapshot_generation);
    FT_ASSERT_EQ(0U, source._snapshot_ready);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(0U, owner._block_revision);
    FT_ASSERT_EQ(0U, owner._light_revision);
    FT_ASSERT_EQ(0U, owner._snapshot_generation);
    FT_ASSERT_EQ(0U, owner._snapshot_ready);
    return (1);
}

// NET-RL17
FT_TEST(test_networking_replication_r_owner_transfer)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(1U, 2U, 3U));
    networking_replication_revision_tracker source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(0U, source._block_revision);
    FT_ASSERT_EQ(0U, source._light_revision);
    FT_ASSERT_EQ(0U, source._snapshot_generation);
    FT_ASSERT_EQ(0U, source._snapshot_ready);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NET-RL18
FT_TEST(test_networking_replication_r_owner_self)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}
