#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/Template/unordered_map.hpp"

FT_TEST(test_template_unordered_map_const_iterator_uci_l04_destroyed_source)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator source;
    ft_unordered_map<int32_t, int32_t>::const_iterator destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l06_destroyed_source)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator source;
    ft_unordered_map<int32_t, int32_t>::const_iterator destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.get_error());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)destination.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l01_initialize)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_nullptr, ft_nullptr, 0, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l02_initialize)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l03_initialize)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l05_initialize)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(peer));
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l07_move)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.move(peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l13_error)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_error();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l15_dereference)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)*owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l16_dereference)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)*owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l17_arrow)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l18_arrow)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.operator->();
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l19_increment)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)++owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l20_increment)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)++owner;
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l21_equal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner == peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l22_equal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner == peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l23_equal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer == owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l24_equal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer == owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l25_unequal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner != peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l26_unequal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(owner != peer);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l27_unequal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer != owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_template_unordered_map_const_iterator_uci_l28_unequal)
{
    ft_unordered_map<int32_t, int32_t>::const_iterator owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(ft_nullptr, ft_nullptr, 0, 0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_unordered_map<int32_t, int32_t>::const_iterator peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize(ft_nullptr, ft_nullptr, 0, 0));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)(peer != owner);
        return ;
    }));
    return (1);
}
