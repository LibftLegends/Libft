#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/networking_replication_client.hpp"
#include "test_parser_dom_fixture.hpp"

namespace
{
struct replication_events
{
    uint32_t calls = 0;
    int32_t status = FT_ERR_SUCCESS;
};

int32_t count_application(const ft_byte_buffer &, void *context) noexcept
{
    auto &events = *static_cast<replication_events *>(context);
    ++events.calls;
    return (events.status);
}
}

// NRP-01
FT_TEST(test_networking_replication_decode_message_allocation_failure_preserves_outputs)
{
    networking_received_message message;
    networking_replication_envelope wire;
    networking_replication_envelope output;
    ft_byte_buffer frame;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    wire.message_type = 3U;
    wire.payload_size = 3U;
    wire.server_instance_id = 4U;
    wire.session_id = 5U;
    wire.message_sequence = 6U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_envelope_serialize(wire, frame));
    FT_ASSERT_EQ(32U, frame.size());
    const uint8_t input[] = {7U, 8U, 9U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.append(input, sizeof(input)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.append(frame.data(), frame.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(91U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(92U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.set_read_position(1U));
    output.message_sequence = 42U;
    output.message_type = 19U;
    output.server_instance_id = 11U;
    output.session_id = 12U;
    output.payload_size = 2U;
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, networking_replication_decode_message(message, output, payload));
        FT_ASSERT_EQ(3U, heap.control.denied_size);
        FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(42U, output.message_sequence);
    FT_ASSERT_EQ(19U, output.message_type);
    FT_ASSERT_EQ(11U, output.server_instance_id);
    FT_ASSERT_EQ(12U, output.session_id);
    FT_ASSERT_EQ(2U, output.payload_size);
    FT_ASSERT_EQ(1U, payload.read_position());
    FT_ASSERT_EQ(2U, payload.size());
    FT_ASSERT_EQ(91U, payload.data()[0]);
    FT_ASSERT_EQ(92U, payload.data()[1]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_decode_message(message, output, payload));
    FT_ASSERT_EQ(wire.message_sequence, output.message_sequence);
    FT_ASSERT_EQ(wire.session_id, output.session_id);
    FT_ASSERT_EQ(wire.server_instance_id, output.server_instance_id);
    FT_ASSERT_EQ(wire.payload_size, output.payload_size);
    FT_ASSERT_EQ(wire.protocol_version, output.protocol_version);
    FT_ASSERT_EQ(wire.message_type, output.message_type);
    FT_ASSERT_EQ(wire.payload_size, payload.size());
    FT_ASSERT_EQ(0U, payload.read_position());
    FT_ASSERT_EQ(0, std::memcmp(input, payload.data(), sizeof(input)));
    return (1);
}

// NRP-02
FT_TEST(test_networking_replication_decode_message_accepts_empty_payload)
{
    networking_received_message message;
    networking_replication_envelope wire;
    networking_replication_envelope output;
    ft_byte_buffer frame;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, frame.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.initialize());
    wire.message_type = 3U;
    wire.payload_size = 0U;
    wire.server_instance_id = 4U;
    wire.session_id = 5U;
    wire.message_sequence = 6U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_envelope_serialize(wire, frame));
    FT_ASSERT_EQ(32U, frame.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, message.payload.append(frame.data(), frame.size()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(91U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(92U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.set_read_position(1U));
    output.message_sequence = 42U;
    output.message_type = 19U;
    output.server_instance_id = 11U;
    output.session_id = 12U;
    output.payload_size = 2U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_decode_message(message, output, payload));
    FT_ASSERT_EQ(wire.message_sequence, output.message_sequence);
    FT_ASSERT_EQ(wire.session_id, output.session_id);
    FT_ASSERT_EQ(wire.server_instance_id, output.server_instance_id);
    FT_ASSERT_EQ(wire.payload_size, output.payload_size);
    FT_ASSERT_EQ(wire.protocol_version, output.protocol_version);
    FT_ASSERT_EQ(wire.message_type, output.message_type);
    FT_ASSERT_EQ(wire.payload_size, payload.size());
    FT_ASSERT_EQ(0U, payload.read_position());
    return (1);
}

// NRP-03
FT_TEST(test_networking_replication_peer_cursor_append_failure_preserves_buffer)
{
    ft_byte_buffer buffer;
    networking_replication_peer_cursor cursor;
    cursor.server_instance_id = 4U;
    cursor.session_id = 5U;
    cursor.subscription_id = 6U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(56U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_u8(19U));
    FT_ASSERT_EQ(FT_ERR_FULL, networking_replication_peer_cursor_serialize(cursor, buffer));
    FT_ASSERT_EQ(1U, buffer.size());
    FT_ASSERT_EQ(19U, buffer.data()[0]);
    return (1);
}

// NRP-04
FT_TEST(test_networking_replication_retention_window_rejects_zero_revision_without_mutation)
{
    networking_replication_retention_window window;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.append_revision(8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.acknowledge(8U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, window.append_revision(0U));
    FT_ASSERT_EQ(8U, window.get_oldest_revision());
    FT_ASSERT_EQ(8U, window.get_latest_revision());
    FT_ASSERT_EQ(8U, window.get_acknowledged_revision());
    FT_ASSERT_EQ(1U, window.get_retained_count());
    return (1);
}

// NRP-05
FT_TEST(test_networking_replication_retention_window_empty_window_replay_boundary)
{
    networking_replication_retention_window window;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.initialize(2U));
    FT_ASSERT(window.can_replay_from(0U));
    FT_ASSERT(!window.needs_snapshot(0U));
    FT_ASSERT(!window.can_replay_from(1U));
    FT_ASSERT(window.needs_snapshot(1U));
    return (1);
}

// NRP-06
FT_TEST(test_networking_replication_retention_window_acknowledgement_survives_eviction)
{
    networking_replication_retention_window window;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.append_revision(8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.append_revision(9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.acknowledge(9U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.append_revision(10U));
    FT_ASSERT_EQ(9U, window.get_oldest_revision());
    FT_ASSERT_EQ(10U, window.get_latest_revision());
    FT_ASSERT_EQ(9U, window.get_acknowledged_revision());
    FT_ASSERT_EQ(2U, window.get_retained_count());
    return (1);
}

// NRP-07
FT_TEST(test_networking_replication_retention_window_zero_capacity_failure_preserves_destroyed_state)
{
    networking_replication_retention_window window;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.destroy());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, window.initialize(0U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, window._initialised_state);
    FT_ASSERT_EQ(0U, window._maximum_revisions);
    FT_ASSERT_EQ(0U, window._retained_count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.initialize(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, window.append_revision(12U));
    FT_ASSERT_EQ(12U, window.get_latest_revision());
    return (1);
}

// NRP-08
FT_TEST(test_networking_replication_zero_block_snapshot)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT(!owner.can_accept_snapshot(0U, 21U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.accept_snapshot(0U, 21U, 2U));
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NRP-09
FT_TEST(test_networking_replication_revision_tracker_rejects_nonadvancing_block_delta)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT(!owner.can_accept_block_delta(10U, 10U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.accept_block_delta(10U, 10U));
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NRP-10
FT_TEST(test_networking_replication_revision_tracker_rejects_nonadvancing_light_delta)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT(!owner.can_accept_light_delta(20U, 20U, 10U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, owner.accept_light_delta(20U, 20U, 10U));
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NRP-24
FT_TEST(test_networking_replication_zero_light_snapshot)
{
    networking_replication_revision_tracker owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.accept_snapshot(10U, 20U, 1U));
    FT_ASSERT(!owner.can_accept_snapshot(11U, 0U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.accept_snapshot(11U, 0U, 2U));
    FT_ASSERT_EQ(10U, owner._block_revision);
    FT_ASSERT_EQ(20U, owner._light_revision);
    FT_ASSERT_EQ(1U, owner._snapshot_generation);
    FT_ASSERT_EQ(1U, owner._snapshot_ready);
    return (1);
}

// NRP-12
FT_TEST(test_networking_replication_apply_budget_rejects_operation_overage_without_partial_commit)
{
    networking_replication_apply_budget budget;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_initialize(budget, 3U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_consume(budget, 7U, 2U));
    FT_ASSERT_EQ(FT_ERR_FULL, networking_replication_apply_budget_consume(budget, 2U, 3U));
    FT_ASSERT_EQ(1U, budget.messages_used);
    FT_ASSERT_EQ(7U, budget.payload_bytes_used);
    FT_ASSERT_EQ(2U, budget.operations_used);
    FT_ASSERT_EQ(3U, budget.maximum_messages);
    FT_ASSERT_EQ(32U, budget.maximum_payload_bytes);
    FT_ASSERT_EQ(4U, budget.maximum_operations);
    return (1);
}

// NRP-14
FT_TEST(test_networking_replication_budget_rejects_zero_bytes)
{
    networking_replication_apply_budget budget;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_initialize(budget, 3U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_consume(budget, 7U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, networking_replication_apply_budget_initialize(budget, 2U, 0U, 5U));
    FT_ASSERT_EQ(1U, budget.messages_used);
    FT_ASSERT_EQ(7U, budget.payload_bytes_used);
    FT_ASSERT_EQ(2U, budget.operations_used);
    FT_ASSERT_EQ(3U, budget.maximum_messages);
    FT_ASSERT_EQ(32U, budget.maximum_payload_bytes);
    FT_ASSERT_EQ(4U, budget.maximum_operations);
    return (1);
}

// NRP-25
FT_TEST(test_networking_replication_budget_rejects_zero_operations)
{
    networking_replication_apply_budget budget;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_initialize(budget, 3U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_replication_apply_budget_consume(budget, 7U, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, networking_replication_apply_budget_initialize(budget, 2U, 5U, 0U));
    FT_ASSERT_EQ(1U, budget.messages_used);
    FT_ASSERT_EQ(7U, budget.payload_bytes_used);
    FT_ASSERT_EQ(2U, budget.operations_used);
    FT_ASSERT_EQ(3U, budget.maximum_messages);
    FT_ASSERT_EQ(32U, budget.maximum_payload_bytes);
    FT_ASSERT_EQ(4U, budget.maximum_operations);
    return (1);
}

// NRP-15
FT_TEST(test_networking_replication_client_requires_callbacks_before_apply)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(0U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(0U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(0U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(0U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(0U, events.calls);
    return (1);
}

// NRP-16
FT_TEST(test_networking_replication_client_null_snapshot)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    replication_events replacement;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, client.set_callbacks(
        ft_nullptr, count_application, count_application, &replacement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_light_delta(20U, 21U, 10U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_block_delta(10U, 11U, payload, 1U));
    FT_ASSERT_EQ(3U, events.calls);
    FT_ASSERT_EQ(0U, replacement.calls);
    return (1);
}

// NRP-17
FT_TEST(test_networking_replication_client_snapshot_callback_failure_preserves_revision_and_budget)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    events.status = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(0U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(0U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(0U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(0U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    events.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(2U, events.calls);
    FT_ASSERT_EQ(20U, client.get_light_revision());
    return (1);
}

// NRP-18
FT_TEST(test_networking_replication_client_light_callback_failure_preserves_revision_and_budget)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    events.status = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, client.apply_light_delta(20U, 21U, 10U, payload, 1U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(10U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(20U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(2U, events.calls);
    events.status = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_light_delta(20U, 21U, 10U, payload, 1U));
    FT_ASSERT_EQ(2U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(2U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(2U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(3U, events.calls);
    FT_ASSERT_EQ(21U, client.get_light_revision());
    return (1);
}

// NRP-19
FT_TEST(test_networking_replication_client_payload_budget_rejection_does_not_call_callback)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 2U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(9U));
    FT_ASSERT_EQ(FT_ERR_FULL, client.apply_block_delta(10U, 11U, payload, 1U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(10U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(20U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    return (1);
}

// NRP-20
FT_TEST(test_networking_replication_client_operation_budget_rejection_does_not_call_callback)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_FULL, client.apply_block_delta(10U, 11U, payload, 1U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(10U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(20U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    return (1);
}

// NRP-21
FT_TEST(test_networking_replication_client_zero_operations)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.apply_block_delta(10U, 11U, payload, 0U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(10U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(20U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    return (1);
}

// NRP-22
FT_TEST(test_networking_replication_client_failed_initialize_cleans_subobjects_and_allows_retry)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, client.initialize(4U, 5U, 4U, 0U, 4U));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._revision_tracker._initialised_state);
    FT_ASSERT(!client._revision_tracker._snapshot_ready);
    FT_ASSERT(!client._snapshot_callback && !client._block_delta_callback);
    FT_ASSERT(!client._light_delta_callback && !client._callback_user_data);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(1U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(1U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(1U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(10U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(20U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(1U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    return (1);
}

// NRP-23
FT_TEST(test_networking_replication_client_twice)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, client._revision_tracker._initialised_state);
    FT_ASSERT(!client._revision_tracker._snapshot_ready);
    FT_ASSERT(!client._snapshot_callback && !client._block_delta_callback);
    FT_ASSERT(!client._light_delta_callback && !client._callback_user_data);
    return (1);
}

// NRP-26
FT_TEST(test_networking_replication_client_null_block)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    replication_events replacement;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, client.set_callbacks(
        count_application, ft_nullptr, count_application, &replacement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_light_delta(20U, 21U, 10U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_block_delta(10U, 11U, payload, 1U));
    FT_ASSERT_EQ(3U, events.calls);
    FT_ASSERT_EQ(0U, replacement.calls);
    return (1);
}

// NRP-27
FT_TEST(test_networking_replication_client_null_light)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    replication_events replacement;
    FT_ASSERT_EQ(FT_ERR_INVALID_POINTER, client.set_callbacks(
        count_application, count_application, ft_nullptr, &replacement));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_light_delta(20U, 21U, 10U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_block_delta(10U, 11U, payload, 1U));
    FT_ASSERT_EQ(3U, events.calls);
    FT_ASSERT_EQ(0U, replacement.calls);
    return (1);
}

// NRP-28
FT_TEST(test_networking_replication_client_reuse)
{
    networking_replication_client client;
    replication_events events;
    ft_byte_buffer payload;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, payload.append_u8(7U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 4U, 32U, 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(10U, 20U, 1U, payload, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.initialize(4U, 5U, 8U, 64U, 16U));
    FT_ASSERT_EQ(0U, client._apply_budget.messages_used);
    FT_ASSERT_EQ(0U, client._apply_budget.payload_bytes_used);
    FT_ASSERT_EQ(0U, client._apply_budget.operations_used);
    FT_ASSERT_EQ(0U, client._revision_tracker._block_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._light_revision);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_generation);
    FT_ASSERT_EQ(0U, client._revision_tracker._snapshot_ready);
    FT_ASSERT_EQ(1U, events.calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.set_callbacks(count_application, count_application, count_application, &events));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, client.apply_snapshot(11U, 21U, 2U, payload, 1U));
    FT_ASSERT_EQ(2U, events.calls);
    FT_ASSERT_EQ(2U, client.get_snapshot_generation());
    return (1);
}
