#include "test_networking_nat_fixture.hpp"

// NET-NL01
FT_TEST(test_networking_nat_ticket_duplicate_init)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_nat_peer_ticket::initialize",
        "networking_nat_peer_ticket::initialize", [&]() { (void)owner.initialize(); },
        [&]() { return (owner.peer_id == 2U && owner.signature.size() == 1U && owner.candidates.size() == 1U); }));
    return (1);
}

// NET-NL02
FT_TEST(test_networking_nat_ticket_fresh_destroy)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(FT_FALSE, owner.is_initialised());
    return (1);
}

// NET-NL03
FT_TEST(test_networking_nat_ticket_repeat_destroy)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.signature.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.candidates.is_initialised());
    return (1);
}

// NET-NL04
FT_TEST(test_networking_nat_ticket_reuse)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(0U, owner.peer_id);
    FT_ASSERT_EQ(0U, owner.attempt_id);
    FT_ASSERT(owner.signature.empty() && owner.candidates.empty());
    return (1);
}

// NET-NL05
FT_TEST(test_networking_nat_ticket_fresh_source)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    networking_nat_peer_ticket source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_peer_ticket::move",
        "networking_nat_peer_ticket::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.peer_id == 2U && owner.signature.size() == 1U && owner.candidates.size() == 1U); }));
    return (1);
}

// NET-NL06
FT_TEST(test_networking_nat_ticket_destroyed_source)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    networking_nat_peer_ticket source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.signature.is_initialised());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner.candidates.is_initialised());
    return (1);
}

// NET-NL07
FT_TEST(test_networking_nat_ticket_live_source)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    networking_nat_peer_ticket source;
    FT_ASSERT(mock.populate(source));
    owner.peer_id = 9U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(2U, owner.peer_id);
    FT_ASSERT_EQ(21U, owner.attempt_id);
    FT_ASSERT_EQ(1000U, owner.expires_at);
    FT_ASSERT_EQ(17U, owner.tie_breaker);
    FT_ASSERT_EQ(1U, owner.signature.size());
    FT_ASSERT_EQ(71U, owner.signature[0]);
    FT_ASSERT_EQ(1U, owner.candidates.size());
    FT_ASSERT_EQ(200U, owner.candidates[0].priority);
    return (1);
}

// NET-NL08
FT_TEST(test_networking_nat_ticket_self_move)
{
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    FT_ASSERT(mock.populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(2U, owner.peer_id);
    FT_ASSERT_EQ(21U, owner.attempt_id);
    FT_ASSERT_EQ(1000U, owner.expires_at);
    FT_ASSERT_EQ(17U, owner.tie_breaker);
    FT_ASSERT_EQ(1U, owner.signature.size());
    FT_ASSERT_EQ(71U, owner.signature[0]);
    FT_ASSERT_EQ(1U, owner.candidates.size());
    FT_ASSERT_EQ(200U, owner.candidates[0].priority);
    return (1);
}

// NET-NL10
FT_TEST(test_networking_nat_traversal_duplicate_init)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_nat_traversal::initialize",
        "networking_nat_traversal::initialize", [&]() { (void)owner.initialize(1U, 50U); },
        [&]() { return (owner.has_direct_path() && mock.calls == 2U); }));
    return (1);
}

// NET-NL11
FT_TEST(test_networking_nat_traversal_fresh_destroy)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NL12
FT_TEST(test_networking_nat_traversal_repeat_destroy)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NL13
FT_TEST(test_networking_nat_traversal_reuse)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT(!owner.has_direct_path() && !owner.using_relay());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(mock.select(owner));
    FT_ASSERT(mock.intact(owner));
    return (1);
}

// NET-NL14
FT_TEST(test_networking_nat_traversal_fresh_source)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    networking_nat_traversal source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::move",
        "networking_nat_traversal::move", [&]() { (void)owner.move(source); },
        [&]() { return (owner.has_direct_path() && mock.calls == 2U); }));
    return (1);
}

// NET-NL15
FT_TEST(test_networking_nat_traversal_destroyed_source)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    networking_nat_traversal source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NL16
FT_TEST(test_networking_nat_traversal_live_source)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    networking_nat_traversal source;
    FT_ASSERT(mock.select(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.mark_direct_path_lost(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, 50U));
    FT_ASSERT(mock.intact(owner));
    return (1);
}

// NET-NL17
FT_TEST(test_networking_nat_traversal_self_move)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    FT_ASSERT(mock.select(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT(mock.intact(owner));
    return (1);
}

// NET-NL18
FT_TEST(test_networking_nat_adapter_duplicate_init)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_INITIALISED, "networking_nat_relay_datagram_io::initialize",
        "networking_nat_relay_datagram_io::initialize", [&]() { (void)owner.initialize(mock, mock.local.endpoint); },
        [&]() { return (mock.closes == 0U); }));
    return (1);
}

// NET-NL19
FT_TEST(test_networking_nat_adapter_fresh_destroy)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(0U, mock.closes);
    return (1);
}

// NET-NL20
FT_TEST(test_networking_nat_adapter_repeat_destroy)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(1U, mock.closes);
    return (1);
}

// NET-NL21
FT_TEST(test_networking_nat_adapter_fresh_source)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    networking_nat_relay_datagram_io source;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_relay_datagram_io::move",
        "networking_nat_relay_datagram_io::move", [&]() { (void)owner.move(source); },
        [&]() { return (mock.closes == 0U); }));
    return (1);
}

// NET-NL22
FT_TEST(test_networking_nat_adapter_destroyed_source)
{
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(mock, mock.local.endpoint));
    networking_nat_relay_datagram_io source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(2U, mock.closes);
    return (1);
}

// NET-NL23
FT_TEST(test_networking_nat_adapter_transfer)
{
    nat_recorder previous;
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(previous, previous.local.endpoint));
    networking_nat_relay_datagram_io source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mock, mock.local.endpoint));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1U, previous.closes);
    FT_ASSERT_EQ(0U, mock.closes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(1U, mock.closes);
    FT_ASSERT_EQ(1U, previous.closes);
    return (1);
}

// NET-NL24
FT_TEST(test_networking_nat_adapter_close_failure_on_transfer)
{
    nat_recorder previous;
    nat_recorder mock;
    networking_nat_relay_datagram_io owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(previous, previous.local.endpoint));
    networking_nat_relay_datagram_io source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(mock, mock.local.endpoint));
    previous.result = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.move(source));
    FT_ASSERT_EQ(1U, previous.closes);
    FT_ASSERT_EQ(0U, mock.closes);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, nat_state_probe::state(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(1U, mock.closes);
    return (1);
}

// NET-NL09
FT_TEST(test_networking_nat_ticket_move_signature_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    nat_recorder mock;
    networking_nat_peer_ticket owner;
    networking_nat_peer_ticket source;
    FT_ASSERT(mock.populate(source));
    source.signature.resize(32U, 71U);
    source.candidates.resize(16U, mock.remote);
    FT_ASSERT_EQ(32U, source.signature.size());
    FT_ASSERT_EQ(16U, source.candidates.size());
    const auto baseline = heap.control.allocation_slots;
    FT_ASSERT(mock.populate(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, nat_state_probe::state(owner));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, nat_state_probe::state(source));
    FT_ASSERT_EQ(71U, source.signature[31]);
    FT_ASSERT_EQ(200U, source.candidates[15].priority);
    FT_ASSERT_EQ(21U, source.attempt_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.signature.push_back(72U));
    return (1);
}

// NET-NL25
FT_TEST(test_networking_nat_ticket_argument_25)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(input, 0U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NL26
FT_TEST(test_networking_nat_ticket_argument_26)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(input, 0U, mock); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NL27
FT_TEST(test_networking_nat_ticket_argument_27)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(input, 0U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}

// NET-NL28
FT_TEST(test_networking_nat_ticket_argument_28)
{
    nat_recorder mock;
    networking_nat_traversal owner;
    networking_nat_peer_ticket input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "networking_nat_traversal::set_peer_ticket",
        "networking_nat_traversal::set_peer_ticket", [&]() { (void)owner.set_peer_ticket(input, 0U); },
        [&]() { return (mock.calls == 0U); }));
    return (1);
}
