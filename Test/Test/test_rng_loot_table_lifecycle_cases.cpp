#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/RNG/loot_table.hpp"

FT_TEST(test_rng_loot_table_rlo_ltg01_u_add_element)
{
    ft_loot_table<int32_t> owner;
    int32_t item = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_element(&item, 3, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg01_d_add_element)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    int32_t item = 7;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.add_element(&item, 3, 0);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg02_u_get_random_loot)
{
    ft_loot_table<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_random_loot();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg02_d_get_random_loot)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_random_loot();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg03_u_pop_random_loot)
{
    ft_loot_table<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_random_loot();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg03_d_pop_random_loot)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_random_loot();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg04_u_size)
{
    ft_loot_table<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltg04_d_size)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.size();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsc_u_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsm_u_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsc_i_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsm_i_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsc_d_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltsm_d_uninitialised_source)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_loot_table<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltl04_duplicate_initialize)
{
    ft_loot_table<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltl20_uninitialised_self)
{
    ft_loot_table<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_table_rlo_ltl21_uninitialised_self)
{
    ft_loot_table<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}
