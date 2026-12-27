#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/Networking/networking_nat_traversal.hpp"
#include "networking_test_support.hpp"
#include "test_parser_dom_fixture.hpp"

struct nat_state_probe
{
    static ft_bool retained(const networking_nat_traversal &owner,
        const networking_nat_candidate &local, const networking_nat_candidate &remote)
    {
        return (owner._selected_remote.type == remote.type
            && owner._selected_local.type == local.type
            && std::memcmp(&owner._selected_remote.endpoint.address,
                &remote.endpoint.address, remote.endpoint.length) == 0
            && std::memcmp(&owner._selected_local.endpoint.address,
                &local.endpoint.address, local.endpoint.length) == 0);
    }

    template <typename T>
    static uint8_t state(const T &object)
    {
        return (object._initialised_state);
    }
};

namespace
{
struct nat_recorder : networking_nat_probe_io, networking_nat_relay_io,
    networking_nat_candidate_provider, networking_nat_ticket_verifier
{
    networking_nat_candidate local;
    networking_nat_candidate remote;
    uint32_t calls = 0;
    uint32_t closes = 0;
    uint32_t probes = 0;
    uint32_t fail_on = 0;
    int32_t result = FT_ERR_SUCCESS;
    networking_message_endpoint last;

    static void endpoint(networking_message_endpoint &value, uint16_t port)
    {
        networking_test_prepare_endpoint(value);
        auto *address = reinterpret_cast<sockaddr_in *>(&value.address);
        address->sin_port = htons(port);
        address->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    }

    nat_recorder()
    {
        endpoint(local.endpoint, 3000U);
        endpoint(remote.endpoint, 4000U);
        local.type = networking_nat_candidate_type::HOST;
        remote.type = networking_nat_candidate_type::HOST;
        local.priority = 100U;
        remote.priority = 200U;
    }

    int32_t populate(networking_nat_peer_ticket &ticket)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ticket.initialize());
        ticket.peer_id = 2U;
        ticket.attempt_id = 21U;
        ticket.expires_at = 1000U;
        ticket.tie_breaker = 17U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ticket.signature.push_back(71U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ticket.candidates.push_back(remote));
        return (1);
    }

    int32_t select(networking_nat_traversal &owner)
    {
        networking_nat_peer_ticket ticket;
        FT_ASSERT(populate(ticket));
        networking_nat_candidate relay = remote;
        relay.type = networking_nat_candidate_type::RELAY;
        relay.priority = 1U;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, ticket.candidates.push_back(relay));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(1U, 50U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_local_candidate(local));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.set_peer_ticket(ticket, 0U, *this));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.begin(1U, *this));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.mark_probe_success(local.endpoint,
            remote.endpoint, 21U));
        return (1);
    }

    int32_t intact(networking_nat_traversal &owner)
    {
        networking_nat_candidate first;
        networking_nat_candidate second;
        FT_ASSERT(owner.has_direct_path());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_selected_pair(first, second));
        FT_ASSERT_EQ(0, std::memcmp(&first.endpoint.address, &local.endpoint.address, local.endpoint.length));
        FT_ASSERT_EQ(0, std::memcmp(&second.endpoint.address, &remote.endpoint.address, remote.endpoint.length));
        FT_ASSERT_EQ(local.priority, first.priority);
        FT_ASSERT_EQ(remote.priority, second.priority);
        return (1);
    }

    ft_bool verify(const networking_nat_peer_ticket &) noexcept override
    {
        ++calls;
        return (FT_TRUE);
    }

    int32_t gather(ft_vector<networking_nat_candidate> &staged) noexcept override
    {
        ++calls;
        if (staged.push_back(local) != FT_ERR_SUCCESS)
            return (FT_ERR_NO_MEMORY);
        return (result);
    }

    int32_t send_probe(const networking_message_endpoint &source,
        const networking_message_endpoint &, uint64_t) noexcept override
    {
        last = source;
        ++calls;
        if (++probes == fail_on)
            return (FT_ERR_SOCKET_SEND_FAILED);
        return (result);
    }

    int32_t send_keepalive(const networking_message_endpoint &,
        const networking_message_endpoint &, uint64_t) noexcept override
    {
        ++calls;
        return (result);
    }

    int32_t open_relay(uint64_t, uint64_t, uint64_t,
        networking_message_endpoint &out) noexcept override
    {
        ++calls;
        out = remote.endpoint;
        return (result);
    }

    int32_t close_relay(const networking_message_endpoint &) noexcept override
    {
        ++closes;
        return (result);
    }

    int32_t send_relay(const networking_message_endpoint &,
        const uint8_t *, ft_size_t) noexcept override
    {
        ++calls;
        return (result);
    }

    int32_t receive_relay(const networking_message_endpoint &, uint8_t *,
        ft_size_t, ft_size_t *count) noexcept override
    {
        ++calls;
        *count = 0;
        return (result);
    }
};
}
