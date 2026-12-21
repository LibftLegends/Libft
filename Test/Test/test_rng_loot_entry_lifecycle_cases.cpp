#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/RNG/loot_table.hpp"

FT_TEST(test_rng_loot_entry_rlo_lesc_u_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lesm_u_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lesc_i_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lesm_i_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lesc_d_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lesm_d_uninitialised_source)
{
    ft_loot_entry<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_loot_entry<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lel05_duplicate_initialize)
{
    ft_loot_entry<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lel23_uninitialised_self)
{
    ft_loot_entry<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_loot_entry_rlo_lel24_uninitialised_self)
{
    ft_loot_entry<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}
