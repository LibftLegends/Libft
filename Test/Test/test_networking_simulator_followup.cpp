#include "test_networking_transport_fixture.hpp"
#include "../../Modules/Networking/networking_test_hooks.hpp"

// NED-S01
FT_TEST(test_networking_simulator_invalid_loss_parts_per_million)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.loss_parts_per_million;
    config.loss_parts_per_million = 1000001U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.loss_parts_per_million = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S02
FT_TEST(test_networking_simulator_invalid_duplicate_parts_per_million)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.duplicate_parts_per_million;
    config.duplicate_parts_per_million = 1000001U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.duplicate_parts_per_million = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S03
FT_TEST(test_networking_simulator_invalid_corruption_parts_per_million)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.corruption_parts_per_million;
    config.corruption_parts_per_million = 1000001U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.corruption_parts_per_million = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S04
FT_TEST(test_networking_simulator_invalid_reorder_parts_per_million)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.reorder_parts_per_million;
    config.reorder_parts_per_million = 1000001U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.reorder_parts_per_million = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S05
FT_TEST(test_networking_simulator_invalid_maximum_datagram_size)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.maximum_datagram_size;
    config.maximum_datagram_size = 0U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.maximum_datagram_size = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S06
FT_TEST(test_networking_simulator_invalid_maximum_pending_datagrams)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    const auto valid = config.maximum_pending_datagrams;
    config.maximum_pending_datagrams = 0U;
    FT_ASSERT_EQ(FT_ERR_CONFIGURATION, owner.initialize(io, config));
    config.maximum_pending_datagrams = valid;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    return (1);
}

// NED-S15
FT_TEST(test_networking_simulator_self_move_with_queue)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 41U;
    ft_size_t count = 0U;
    io.connect(io);
    config.fixed_latency_milliseconds = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &test_octet, 1U));
    FT_ASSERT_EQ(1U, transport_state_probe::pending(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(1U, transport_state_probe::pending(owner));
    owner.advance(11U);
    test_octet = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(41U, test_octet);
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    return (1);
}

// NED-S16
FT_TEST(test_networking_simulator_replace_live_queue)
{
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 41U;
    ft_size_t count = 0U;
    io.connect(io);
    config.fixed_latency_milliseconds = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    networking_simulated_datagram_io source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.send_datagram(endpoint, &test_octet, 1U));
    test_octet = 73U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &test_octet, 1U));
    FT_ASSERT_EQ(1U, transport_state_probe::pending(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, transport_state_probe::state(source));
    FT_ASSERT_EQ(1U, transport_state_probe::pending(owner));
    owner.advance(11U);
    test_octet = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(41U, test_octet);
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    return (1);
}

// NED-S23
FT_TEST(test_networking_simulator_pending_packet_allocation_retry)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    networking_test_memory_datagram_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 41U;
    ft_size_t count = 0U;
    io.connect(io);
    config.fixed_latency_milliseconds = 10U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_fail_next(NETWORKING_TEST_SIMULATOR_QUEUE));
    const auto before = heap.control.allocation_slots;
    const auto result = owner.send_datagram(endpoint, &test_octet, 1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_test_failure_end());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, transport_state_probe::pending(owner));
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.send_datagram(endpoint, &test_octet, 1U));
    owner.advance(11U);
    test_octet = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    FT_ASSERT_EQ(1U, count);
    FT_ASSERT_EQ(41U, test_octet);
    FT_ASSERT_EQ(FT_ERR_EMPTY, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    return (1);
}

// NED-S24
FT_TEST(test_networking_simulator_underlying_receive_error)
{
    struct failing_io : networking_test_memory_datagram_io
    {
        int32_t receive_datagram(networking_message_endpoint &, uint8_t *,
            ft_size_t, ft_size_t *) noexcept override
        {
            return (FT_ERR_SOCKET_RECEIVE_FAILED);
        }
    };
    failing_io io;
    networking_simulator_config config;
    networking_simulated_datagram_io owner;
    networking_message_endpoint endpoint;
    networking_test_prepare_endpoint(endpoint);
    uint8_t test_octet = 5U;
    ft_size_t count = 8U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(io, config));
    FT_ASSERT_EQ(FT_ERR_SOCKET_RECEIVE_FAILED, owner.receive_datagram(endpoint, &test_octet, 1U, &count));
    FT_ASSERT_EQ(0U, count);
    return (1);
}
