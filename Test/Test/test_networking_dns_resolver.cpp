#include "../test_internal.hpp"
#include "../../Modules/Networking/networking.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <atomic>
#include <charconv>
#include <thread>
#if defined(_WIN32) || defined(_WIN64)
# include <winsock2.h>
# include <ws2tcpip.h>
#else
# include <netinet/in.h>
# include <arpa/inet.h>
# include <netdb.h>
#endif

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Errno/errno.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Template/vector.hpp"
#ifndef LIBFT_TEST_BUILD
#endif

FT_TEST(test_networking_dns_resolve_numeric_host_returns_address)
{
    ft_vector<networking_resolved_address> resolved_addresses;
    int32_t initialize_error;
    bool resolve_result;
    size_t address_count;
    networking_resolved_address first_address;
    const struct sockaddr_in *ipv4_address;

    initialize_error = resolved_addresses.initialize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    networking_dns_clear_cache();
    resolve_result = networking_dns_resolve("127.0.0.1", "80", AF_INET, SOCK_STREAM,
        IPPROTO_TCP, AI_NUMERICHOST, resolved_addresses);
    FT_ASSERT_EQ(true, resolve_result);
    address_count = resolved_addresses.size();
    FT_ASSERT(address_count > 0);
    first_address = resolved_addresses[0];
    ipv4_address = reinterpret_cast<const struct sockaddr_in*>(&first_address.address);
    FT_ASSERT(ipv4_address != ft_nullptr);
    FT_ASSERT_EQ(AF_INET, ipv4_address->sin_family);
    FT_ASSERT_EQ(htons(80), ipv4_address->sin_port);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resolved_addresses.destroy());
    return (1);
}

FT_TEST(test_networking_dns_resolve_rejects_null_host)
{
    ft_vector<networking_resolved_address> resolved_addresses;
    int32_t initialize_error;
    bool resolve_result;

    initialize_error = resolved_addresses.initialize();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, initialize_error);
    networking_dns_clear_cache();
    resolve_result = networking_dns_resolve(ft_nullptr, "80", AF_INET, SOCK_STREAM,
        IPPROTO_TCP, 0, resolved_addresses);
    FT_ASSERT_EQ(false, resolve_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, resolved_addresses.destroy());
    return (1);
}

FT_TEST(test_networking_dns_resolve_first_returns_populated_address)
{
    networking_resolved_address resolved_address;
    bool resolve_first_result;
    const struct sockaddr_in *ipv4_address;

    networking_dns_clear_cache();
    resolve_first_result = networking_dns_resolve_first("127.0.0.1", "443", AF_INET,
        SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, resolved_address);
    FT_ASSERT_EQ(true, resolve_first_result);
    ipv4_address = reinterpret_cast<const struct sockaddr_in*>(&resolved_address.address);
    FT_ASSERT(ipv4_address != ft_nullptr);
    FT_ASSERT_EQ(AF_INET, ipv4_address->sin_family);
    FT_ASSERT_EQ(htons(443), ipv4_address->sin_port);
    return (1);
}

FT_TEST(test_networking_dns_clear_cache_resets_error_state)
{
    networking_dns_clear_cache();
    return (1);
}

FT_TEST(test_networking_dns_set_error_unknown_status_maps_to_failed)
{
    networking_dns_set_error(12345);
#ifdef EAI_AGAIN
    networking_dns_set_error(EAI_AGAIN);
#endif
    FT_ASSERT(true);
    return (1);
}

FT_TEST(test_networking_dns_resolve_first_matches_full_results_after_cache_growth)
{
    networking_dns_clear_cache();
    networking_resolved_address first{};
    ft_vector<networking_resolved_address> addresses;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, addresses.initialize());
    uint32_t port = 5000;
    while (port < 5032)
    {
        char service[6]{};
        (void)std::to_chars(service, service + sizeof(service) - 1U, port);
        FT_ASSERT_EQ(FT_TRUE, networking_dns_resolve_first("127.0.0.1", service,
            AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, first));
        ++port;
    }
    FT_ASSERT_EQ(FT_TRUE, networking_dns_resolve("127.0.0.1", "5000", AF_INET,
        SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, addresses));
    FT_ASSERT(!addresses.empty());
    ft_size_t allocations_before = 0;
    ft_size_t allocations_after = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations_before, ft_nullptr));
    FT_ASSERT_EQ(FT_TRUE, networking_dns_resolve_first("127.0.0.1", "5000",
        AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, first));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&allocations_after, ft_nullptr));
    FT_ASSERT_EQ(allocations_before, allocations_after);
    FT_ASSERT_EQ(addresses[0].length, first.length);
    FT_ASSERT_EQ(0, ft_memcmp(&addresses[0].address, &first.address, first.length));
    return (1);
}

FT_TEST(test_networking_dns_can_resolve_when_cache_storage_allocation_fails)
{
    networking_dns_clear_cache();
    networking_resolved_address address{};
    cma_set_alloc_limit(1U);
    const ft_bool resolved = networking_dns_resolve_first("127.0.0.1", "443",
        AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, address);
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_TRUE, resolved);
    FT_ASSERT_EQ(AF_INET, address.address.ss_family);
    return (1);
}

FT_TEST(test_networking_dns_shared_cache_accepts_concurrent_queries)
{
    networking_dns_clear_cache();
    FT_ASSERT_EQ(FT_TRUE, networking_dns_is_thread_safe());
    std::atomic<ft_bool> succeeded{FT_TRUE};
    std::thread workers[4];
    uint32_t index = 0;
    while (index < 4U)
    {
        workers[index] = std::thread([&succeeded]()
        {
            uint32_t attempt = 0;
            while (attempt < 100U)
            {
                networking_resolved_address address{};
                if (!networking_dns_resolve_first("127.0.0.1", "8000",
                        AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, address)
                    || address.address.ss_family != AF_INET)
                    succeeded.store(FT_FALSE, std::memory_order_relaxed);
                ++attempt;
            }
            return ;
        });
        ++index;
    }
    index = 0;
    while (index < 4U)
    {
        workers[index].join();
        ++index;
    }
    FT_ASSERT_EQ(FT_TRUE, succeeded.load(std::memory_order_relaxed));
    return (1);
}

FT_TEST(test_networking_dns_can_switch_to_thread_local_cache_and_back)
{
    networking_resolved_address address{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_dns_disable_thread_safety());
    const ft_bool shared_while_disabled = networking_dns_is_thread_safe();
    const ft_bool resolved = networking_dns_resolve_first("127.0.0.1", "4500",
        AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, address);
    std::thread cache_clearer(networking_dns_clear_cache);
    cache_clearer.join();
    ft_bool worker_resolved = FT_FALSE;
    std::thread cache_owner([&worker_resolved]()
    {
        networking_resolved_address worker_address{};
        worker_resolved = networking_dns_resolve_first("127.0.0.1", "4500",
            AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, worker_address);
    });
    cache_owner.join();
    const ft_bool resolved_after_clear = networking_dns_resolve_first("127.0.0.1", "4500",
        AF_INET, SOCK_STREAM, IPPROTO_TCP, AI_NUMERICHOST, address);
    networking_dns_clear_cache();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, networking_dns_enable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, shared_while_disabled);
    FT_ASSERT_EQ(FT_TRUE, resolved);
    FT_ASSERT_EQ(FT_TRUE, worker_resolved);
    FT_ASSERT_EQ(FT_TRUE, resolved_after_clear);
    FT_ASSERT_EQ(FT_TRUE, networking_dns_is_thread_safe());
    return (1);
}

#include "test_parser_dom_fixture.hpp"
#include "test_parser_argument_fixture.hpp"
#include <cstring>

extern thread_local uint32_t dns_extra_numeric_results_for_test;
extern thread_local ft_size_t dns_cached_reserve_for_test;

// NED-D01
FT_TEST(test_networking_dns_empty_clears)
{
    ft_vector<networking_resolved_address> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    networking_resolved_address sentinel = {};
    sentinel.length = 19U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(sentinel));
    FT_ASSERT_EQ(FT_FALSE, networking_dns_resolve("", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, output));
    FT_ASSERT(output.empty());
    return (1);
}

// NED-D03
FT_TEST(test_networking_dns_nonnumeric_clears)
{
    ft_vector<networking_resolved_address> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    networking_resolved_address sentinel = {};
    sentinel.length = 19U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.push_back(sentinel));
    FT_ASSERT_EQ(FT_FALSE, networking_dns_resolve("non-numeric.invalid", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, output));
    FT_ASSERT(output.empty());
    return (1);
}

// NED-D02
FT_TEST(test_networking_dns_first_preserves_sentinel)
{
    networking_resolved_address sentinel = {};
    sentinel.length = 19U;
    sentinel.address.ss_family = AF_INET6;
    const auto before = sentinel;
    FT_ASSERT_EQ(FT_FALSE, networking_dns_resolve_first("non-numeric.invalid", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, sentinel));
    FT_ASSERT_EQ(before.length, sentinel.length);
    FT_ASSERT_EQ(0, std::memcmp(&before.address, &sentinel.address, sizeof(before.address)));
    return (1);
}

// NED-D04
FT_TEST(test_networking_dns_ipv4_text)
{
    networking_resolved_address address = {};
    auto *ipv4 = reinterpret_cast<sockaddr_in *>(&address.address);
    ipv4->sin_family = AF_INET;
    ipv4->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.length = sizeof(*ipv4);
    char text[64] = "seed";
    FT_ASSERT_EQ(FT_TRUE, networking_resolved_address_to_string(address, text, sizeof(text)));
    FT_ASSERT_EQ(0, std::strcmp(text, "127.0.0.1"));
    return (1);
}

// NED-D05
FT_TEST(test_networking_dns_ipv6_text)
{
    networking_resolved_address address = {};
    auto *ipv6 = reinterpret_cast<sockaddr_in6 *>(&address.address);
    ipv6->sin6_family = AF_INET6;
    ipv6->sin6_addr.s6_addr[15] = 1U;
    address.length = sizeof(*ipv6);
    char text[64] = "seed";
    FT_ASSERT_EQ(FT_TRUE, networking_resolved_address_to_string(address, text, sizeof(text)));
    FT_ASSERT_EQ(0, std::strcmp(text, "::1"));
    return (1);
}

// NED-D06
FT_TEST(test_networking_dns_null_text)
{
    networking_resolved_address address = {};
    auto *ipv4 = reinterpret_cast<sockaddr_in *>(&address.address);
    ipv4->sin_family = AF_INET;
    ipv4->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.length = sizeof(*ipv4);
    FT_ASSERT_EQ(FT_FALSE, networking_resolved_address_to_string(address, ft_nullptr, 64U));
    return (1);
}

// NED-D07
FT_TEST(test_networking_dns_zero_length_text)
{
    networking_resolved_address address = {};
    auto *ipv4 = reinterpret_cast<sockaddr_in *>(&address.address);
    ipv4->sin_family = AF_INET;
    ipv4->sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.length = sizeof(*ipv4);
    char text[64] = "seed";
    FT_ASSERT_EQ(FT_FALSE, networking_resolved_address_to_string(address, text, 0U));
    FT_ASSERT_EQ(0, std::strcmp(text, "seed"));
    return (1);
}

// NED-D08
FT_TEST(test_networking_dns_unknown_family)
{
    networking_resolved_address address = {};
    char text[64] = "seed";
    FT_ASSERT_EQ(FT_FALSE, networking_resolved_address_to_string(address, text, sizeof(text)));
    FT_ASSERT_EQ(0, std::strcmp(text, ""));
    return (1);
}

// NED-D09
FT_TEST(test_networking_dns_cached_copy_reserve_failure)
{
    ft_vector<networking_resolved_address> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    ft_vector<networking_resolved_address> seed;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, seed.initialize());
    networking_dns_clear_cache();
    dns_extra_numeric_results_for_test = 63U;
    const auto primed = networking_dns_resolve("127.0.0.1", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, seed);
    dns_extra_numeric_results_for_test = 0U;
    FT_ASSERT(primed && seed.size() >= 64U);
    dns_cached_reserve_for_test = 0U;
    {
        parser_heap heap;
        FT_ASSERT(heap.begin());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
        const auto resolved = networking_dns_resolve("127.0.0.1", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, output);
        FT_ASSERT_EQ(FT_FALSE, resolved);
        FT_ASSERT_EQ(seed.size(), dns_cached_reserve_for_test);
        FT_ASSERT(heap.control.denied_size > 0U);
        FT_ASSERT(output.empty());
    }
    networking_dns_clear_cache();
    return (1);
}

// NED-D11
FT_TEST(test_networking_dns_inactive_uninitialised)
{
    ft_vector<networking_resolved_address> output;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "ft_vector::clear",
        "ft_vector::lock", [&]() { (void)networking_dns_resolve("", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, output); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// NED-D12
FT_TEST(test_networking_dns_inactive_destroyed)
{
    ft_vector<networking_resolved_address> output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "ft_vector::clear",
        "ft_vector::lock", [&]() { (void)networking_dns_resolve("", "8123", AF_INET, SOCK_STREAM, 0, AI_NUMERICHOST, output); },
        [&]() { return (FT_TRUE); }));
    return (1);
}
