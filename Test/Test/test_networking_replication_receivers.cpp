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

// NET-RC-01-U
FT_TEST(test_networking_replication_c_set_callbacks_uninitialised)
{
    networking_replication_client owner;
    uint32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::set_callbacks",
        "networking_replication_client::set_callbacks", [&]() { (void)owner.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED && calls == 0U); }));
    return (1);
}

// NET-RC-01-D
FT_TEST(test_networking_replication_c_set_callbacks_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    uint32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::set_callbacks",
        "networking_replication_client::set_callbacks", [&]() { (void)owner.set_callbacks(replication_count_calls, replication_count_calls, replication_count_calls, &calls); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED && calls == 0U); }));
    return (1);
}

// NET-RC-02-U
FT_TEST(test_networking_replication_c_reset_budget_uninitialised)
{
    networking_replication_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::reset_budget",
        "networking_replication_client::reset_budget", [&]() { (void)owner.reset_budget(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-02-D
FT_TEST(test_networking_replication_c_reset_budget_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::reset_budget",
        "networking_replication_client::reset_budget", [&]() { (void)owner.reset_budget(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-03-U
FT_TEST(test_networking_replication_c_apply_snapshot_uninitialised)
{
    networking_replication_client owner;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_snapshot",
        "networking_replication_client::apply_snapshot", [&]() { (void)owner.apply_snapshot(10U, 20U, 1U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-03-D
FT_TEST(test_networking_replication_c_apply_snapshot_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_snapshot",
        "networking_replication_client::apply_snapshot", [&]() { (void)owner.apply_snapshot(10U, 20U, 1U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-04-U
FT_TEST(test_networking_replication_c_apply_block_delta_uninitialised)
{
    networking_replication_client owner;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_block_delta",
        "networking_replication_client::apply_block_delta", [&]() { (void)owner.apply_block_delta(10U, 11U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-04-D
FT_TEST(test_networking_replication_c_apply_block_delta_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_block_delta",
        "networking_replication_client::apply_block_delta", [&]() { (void)owner.apply_block_delta(10U, 11U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-05-U
FT_TEST(test_networking_replication_c_apply_light_delta_uninitialised)
{
    networking_replication_client owner;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::apply_light_delta",
        "networking_replication_client::apply_light_delta", [&]() { (void)owner.apply_light_delta(20U, 21U, 10U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-05-D
FT_TEST(test_networking_replication_c_apply_light_delta_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::apply_light_delta",
        "networking_replication_client::apply_light_delta", [&]() { (void)owner.apply_light_delta(20U, 21U, 10U, payload, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-06-U
FT_TEST(test_networking_replication_c_get_block_revision_uninitialised)
{
    networking_replication_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::get_block_revision",
        "networking_replication_client::get_block_revision", [&]() { (void)owner.get_block_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-06-D
FT_TEST(test_networking_replication_c_get_block_revision_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::get_block_revision",
        "networking_replication_client::get_block_revision", [&]() { (void)owner.get_block_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-07-U
FT_TEST(test_networking_replication_c_get_light_revision_uninitialised)
{
    networking_replication_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::get_light_revision",
        "networking_replication_client::get_light_revision", [&]() { (void)owner.get_light_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-07-D
FT_TEST(test_networking_replication_c_get_light_revision_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::get_light_revision",
        "networking_replication_client::get_light_revision", [&]() { (void)owner.get_light_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-08-U
FT_TEST(test_networking_replication_c_get_snapshot_generation_uninitialised)
{
    networking_replication_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::get_snapshot_generation",
        "networking_replication_client::get_snapshot_generation", [&]() { (void)owner.get_snapshot_generation(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-08-D
FT_TEST(test_networking_replication_c_get_snapshot_generation_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::get_snapshot_generation",
        "networking_replication_client::get_snapshot_generation", [&]() { (void)owner.get_snapshot_generation(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RC-09-U
FT_TEST(test_networking_replication_c_is_snapshot_ready_uninitialised)
{
    networking_replication_client owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_client::is_snapshot_ready",
        "networking_replication_client::is_snapshot_ready", [&]() { (void)owner.is_snapshot_ready(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RC-09-D
FT_TEST(test_networking_replication_c_is_snapshot_ready_destroyed)
{
    networking_replication_client owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_client::is_snapshot_ready",
        "networking_replication_client::is_snapshot_ready", [&]() { (void)owner.is_snapshot_ready(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-01-U
FT_TEST(test_networking_replication_r_accept_snapshot_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::accept_snapshot",
        "networking_replication_revision_tracker::accept_snapshot", [&]() { (void)owner.accept_snapshot(10U, 20U, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-01-D
FT_TEST(test_networking_replication_r_accept_snapshot_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::accept_snapshot",
        "networking_replication_revision_tracker::accept_snapshot", [&]() { (void)owner.accept_snapshot(10U, 20U, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-02-U
FT_TEST(test_networking_replication_r_can_accept_snapshot_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::can_accept_snapshot",
        "networking_replication_revision_tracker::can_accept_snapshot", [&]() { (void)owner.can_accept_snapshot(10U, 20U, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-02-D
FT_TEST(test_networking_replication_r_can_accept_snapshot_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::can_accept_snapshot",
        "networking_replication_revision_tracker::can_accept_snapshot", [&]() { (void)owner.can_accept_snapshot(10U, 20U, 1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-03-U
FT_TEST(test_networking_replication_r_accept_block_delta_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::accept_block_delta",
        "networking_replication_revision_tracker::accept_block_delta", [&]() { (void)owner.accept_block_delta(10U, 11U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-03-D
FT_TEST(test_networking_replication_r_accept_block_delta_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::accept_block_delta",
        "networking_replication_revision_tracker::accept_block_delta", [&]() { (void)owner.accept_block_delta(10U, 11U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-04-U
FT_TEST(test_networking_replication_r_can_accept_block_delta_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::can_accept_block_delta",
        "networking_replication_revision_tracker::can_accept_block_delta", [&]() { (void)owner.can_accept_block_delta(10U, 11U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-04-D
FT_TEST(test_networking_replication_r_can_accept_block_delta_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::can_accept_block_delta",
        "networking_replication_revision_tracker::can_accept_block_delta", [&]() { (void)owner.can_accept_block_delta(10U, 11U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-05-U
FT_TEST(test_networking_replication_r_accept_light_delta_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::accept_light_delta",
        "networking_replication_revision_tracker::accept_light_delta", [&]() { (void)owner.accept_light_delta(20U, 21U, 10U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-05-D
FT_TEST(test_networking_replication_r_accept_light_delta_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::accept_light_delta",
        "networking_replication_revision_tracker::accept_light_delta", [&]() { (void)owner.accept_light_delta(20U, 21U, 10U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-06-U
FT_TEST(test_networking_replication_r_can_accept_light_delta_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::can_accept_light_delta",
        "networking_replication_revision_tracker::can_accept_light_delta", [&]() { (void)owner.can_accept_light_delta(20U, 21U, 10U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-06-D
FT_TEST(test_networking_replication_r_can_accept_light_delta_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::can_accept_light_delta",
        "networking_replication_revision_tracker::can_accept_light_delta", [&]() { (void)owner.can_accept_light_delta(20U, 21U, 10U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-07-U
FT_TEST(test_networking_replication_r_get_block_revision_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::get_block_revision",
        "networking_replication_revision_tracker::get_block_revision", [&]() { (void)owner.get_block_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-07-D
FT_TEST(test_networking_replication_r_get_block_revision_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::get_block_revision",
        "networking_replication_revision_tracker::get_block_revision", [&]() { (void)owner.get_block_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-08-U
FT_TEST(test_networking_replication_r_get_light_revision_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::get_light_revision",
        "networking_replication_revision_tracker::get_light_revision", [&]() { (void)owner.get_light_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-08-D
FT_TEST(test_networking_replication_r_get_light_revision_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::get_light_revision",
        "networking_replication_revision_tracker::get_light_revision", [&]() { (void)owner.get_light_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-09-U
FT_TEST(test_networking_replication_r_get_snapshot_generation_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::get_snapshot_generation",
        "networking_replication_revision_tracker::get_snapshot_generation", [&]() { (void)owner.get_snapshot_generation(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-09-D
FT_TEST(test_networking_replication_r_get_snapshot_generation_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::get_snapshot_generation",
        "networking_replication_revision_tracker::get_snapshot_generation", [&]() { (void)owner.get_snapshot_generation(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RR-10-U
FT_TEST(test_networking_replication_r_is_snapshot_ready_uninitialised)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_revision_tracker::is_snapshot_ready",
        "networking_replication_revision_tracker::is_snapshot_ready", [&]() { (void)owner.is_snapshot_ready(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RR-10-D
FT_TEST(test_networking_replication_r_is_snapshot_ready_destroyed)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_revision_tracker::is_snapshot_ready",
        "networking_replication_revision_tracker::is_snapshot_ready", [&]() { (void)owner.is_snapshot_ready(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-01-U
FT_TEST(test_networking_replication_w_append_revision_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::append_revision",
        "networking_replication_retention_window::append_revision", [&]() { (void)owner.append_revision(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-01-D
FT_TEST(test_networking_replication_w_append_revision_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::append_revision",
        "networking_replication_retention_window::append_revision", [&]() { (void)owner.append_revision(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-02-U
FT_TEST(test_networking_replication_w_acknowledge_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::acknowledge",
        "networking_replication_retention_window::acknowledge", [&]() { (void)owner.acknowledge(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-02-D
FT_TEST(test_networking_replication_w_acknowledge_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::acknowledge",
        "networking_replication_retention_window::acknowledge", [&]() { (void)owner.acknowledge(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-03-U
FT_TEST(test_networking_replication_w_can_replay_from_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::can_replay_from",
        "networking_replication_retention_window::can_replay_from", [&]() { (void)owner.can_replay_from(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-03-D
FT_TEST(test_networking_replication_w_can_replay_from_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::can_replay_from",
        "networking_replication_retention_window::can_replay_from", [&]() { (void)owner.can_replay_from(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-04-U
FT_TEST(test_networking_replication_w_needs_snapshot_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::needs_snapshot",
        "networking_replication_retention_window::needs_snapshot", [&]() { (void)owner.needs_snapshot(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-04-D
FT_TEST(test_networking_replication_w_needs_snapshot_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::needs_snapshot",
        "networking_replication_retention_window::needs_snapshot", [&]() { (void)owner.needs_snapshot(1U); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-05-U
FT_TEST(test_networking_replication_w_get_oldest_revision_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::get_oldest_revision",
        "networking_replication_retention_window::get_oldest_revision", [&]() { (void)owner.get_oldest_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-05-D
FT_TEST(test_networking_replication_w_get_oldest_revision_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::get_oldest_revision",
        "networking_replication_retention_window::get_oldest_revision", [&]() { (void)owner.get_oldest_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-06-U
FT_TEST(test_networking_replication_w_get_latest_revision_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::get_latest_revision",
        "networking_replication_retention_window::get_latest_revision", [&]() { (void)owner.get_latest_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-06-D
FT_TEST(test_networking_replication_w_get_latest_revision_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::get_latest_revision",
        "networking_replication_retention_window::get_latest_revision", [&]() { (void)owner.get_latest_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-07-U
FT_TEST(test_networking_replication_w_get_acknowledged_revision_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::get_acknowledged_revision",
        "networking_replication_retention_window::get_acknowledged_revision", [&]() { (void)owner.get_acknowledged_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-07-D
FT_TEST(test_networking_replication_w_get_acknowledged_revision_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::get_acknowledged_revision",
        "networking_replication_retention_window::get_acknowledged_revision", [&]() { (void)owner.get_acknowledged_revision(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}

// NET-RW-08-U
FT_TEST(test_networking_replication_w_get_retained_count_uninitialised)
{
    networking_replication_retention_window owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_replication_retention_window::get_retained_count",
        "networking_replication_retention_window::get_retained_count", [&]() { (void)owner.get_retained_count(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_UNINITIALISED); }));
    return (1);
}

// NET-RW-08-D
FT_TEST(test_networking_replication_w_get_retained_count_destroyed)
{
    networking_replication_retention_window owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_replication_retention_window::get_retained_count",
        "networking_replication_retention_window::get_retained_count", [&]() { (void)owner.get_retained_count(); },
        [&]() { return (owner._initialised_state == FT_CLASS_STATE_DESTROYED); }));
    return (1);
}
