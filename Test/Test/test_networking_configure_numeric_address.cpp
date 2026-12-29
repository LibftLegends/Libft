#include "../test_internal.hpp"
#include "../../Modules/Network/Networking/networking_numeric_address_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"

FT_TEST(test_networking_configure_numeric_address_localhost_both_families)
{
    const char *names[] = {"localhost", "LOCALHOST", "LocalHost.", "localhost."};
    ft_size_t index = 0U;

    while (index < sizeof(names) / sizeof(names[0]))
    {
        sockaddr_storage storage = {};
        sockaddr_in address = {};
        sockaddr_in6 address_ipv6 = {};

        FT_ASSERT_EQ(FT_TRUE, networking_configure_numeric_address(storage,
            AF_INET, names[index], 1234U));
        ft_memcpy_fixed<sizeof(address)>(&address, &storage);
        FT_ASSERT_EQ(AF_INET, address.sin_family);
        FT_ASSERT_EQ(htons(1234U), address.sin_port);
        FT_ASSERT_EQ(htonl(INADDR_LOOPBACK), address.sin_addr.s_addr);
        FT_ASSERT_EQ(FT_TRUE, networking_configure_numeric_address(storage,
            AF_INET6, names[index], 65535U));
        ft_memcpy_fixed<sizeof(address_ipv6)>(&address_ipv6, &storage);
        FT_ASSERT_EQ(AF_INET6, address_ipv6.sin6_family);
        FT_ASSERT_EQ(htons(65535U), address_ipv6.sin6_port);
        FT_ASSERT_EQ(0, ft_memcmp(&address_ipv6.sin6_addr, &in6addr_loopback,
            sizeof(in6addr_loopback)));
        ++index;
    }
    return (1);
}

FT_TEST(test_networking_configure_numeric_address_preserves_other_names_and_wildcards)
{
    sockaddr_storage storage = {};
    sockaddr_in address = {};

    FT_ASSERT_EQ(FT_FALSE, networking_configure_numeric_address(storage,
        AF_INET, "localhost.example", 0U));
    FT_ASSERT_EQ(FT_FALSE, networking_configure_numeric_address(storage,
        AF_INET6, "notlocalhost", 0U));
    FT_ASSERT_EQ(FT_FALSE, networking_configure_numeric_address(storage,
        AF_UNSPEC, "localhost", 0U));
    FT_ASSERT_EQ(FT_TRUE, networking_configure_numeric_address(storage, AF_INET, "", 0U));
    ft_memcpy_fixed<sizeof(address)>(&address, &storage);
    FT_ASSERT_EQ(htonl(INADDR_ANY), address.sin_addr.s_addr);
    return (1);
}
