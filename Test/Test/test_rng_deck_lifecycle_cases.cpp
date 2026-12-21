#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/RNG/deck.hpp"

FT_TEST(test_rng_deck_rlo_dkg01_u_pop_random_element)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_random_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg01_d_pop_random_element)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.pop_random_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg02_u_get_random_element)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_random_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg02_d_get_random_element)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.get_random_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg03_u_draw_top_element)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.draw_top_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg03_d_draw_top_element)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.draw_top_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg04_u_peek_top_element)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg04_d_peek_top_element)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.peek_top_element();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg05_u_shuffle)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg05_d_shuffle)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.shuffle();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg06_u_enable_thread_safety)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkg06_d_enable_thread_safety)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksc_u_uninitialised_source)
{
    ft_deck<int32_t> owner;
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksm_u_uninitialised_source)
{
    ft_deck<int32_t> owner;
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksc_i_uninitialised_source)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksm_i_uninitialised_source)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksc_d_uninitialised_source)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dksm_d_uninitialised_source)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    ft_deck<int32_t> source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkl04_duplicate_initialize)
{
    ft_deck<int32_t> owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkl17_uninitialised_self)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_deck_rlo_dkl18_uninitialised_self)
{
    ft_deck<int32_t> owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}
