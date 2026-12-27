#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "networking_test_support.hpp"
#include "../../Modules/Networking/networking_simulator.hpp"
#include "../../Modules/Networking/networking_handshake.hpp"
#include "../../Modules/Networking/networking_secure_channel.hpp"
#include <cstring>

struct transport_state_probe
{
    template <typename T>
    static uint8_t state(const T &object)
    {
        return (object._initialised_state);
    }

    static uint64_t id(const networking_message_connection &connection)
    {
        return (connection._connection_id);
    }

    static uint64_t generation(const networking_message_connection &connection)
    {
        return (connection._generation);
    }

    static const networking_message_transport *binding(
        const networking_message_connection &connection)
    {
        return (connection._transport);
    }

    static int32_t descriptor(const networking_udp_datagram_io &adapter)
    {
        return (adapter._socket._socket_fd);
    }

    static ft_bool only_drop(networking_simulated_datagram_io &simulator)
    {
        return (simulator._script.size() == 1U
            && simulator._script[0].packet_ordinal == 1U
            && simulator._script[0].action == networking_simulator_script_action::SCRIPT_DROP);
    }

    static ft_size_t pending(networking_simulated_datagram_io &simulator)
    {
        return (simulator._pending.size());
    }

    static const networking_datagram_io *underlying(
        const networking_simulated_datagram_io &simulator)
    {
        return (simulator._underlying);
    }
};
