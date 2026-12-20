#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Template/move.hpp"
#include "../../Modules/RNG/rng_stream.hpp"

FT_TEST(test_rng_stream_rgs_g01_u_enable_thread_safety)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g01_d_enable_thread_safety)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.enable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g02_u_disable_thread_safety)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g02_d_disable_thread_safety)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.disable_thread_safety();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g03_u_reseed)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reseed(17U);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g03_d_reseed)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reseed(17U);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g04_u_reseed_from_string)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reseed_from_string("stream");
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g04_d_reseed_from_string)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.reseed_from_string("stream");
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g05_u_random_int)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_int();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g05_d_random_int)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_int();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g06_u_dice_roll)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dice_roll(2, 6);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g06_d_dice_roll)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.dice_roll(2, 6);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g07_u_random_float)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_float();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g07_d_random_float)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_float();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g08_u_random_normal)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_normal();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g08_d_random_normal)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_normal();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g09_u_random_exponential)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_exponential(2.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g09_d_random_exponential)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_exponential(2.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g10_u_random_poisson)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_poisson(3.0);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g10_d_random_poisson)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_poisson(3.0);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g11_u_random_binomial)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_binomial(5, 0.4);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g11_d_random_binomial)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_binomial(5, 0.4);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g12_u_random_geometric)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_geometric(0.1);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g12_d_random_geometric)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_geometric(0.1);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g13_u_random_gamma)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_gamma(2.0f, 3.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g13_d_random_gamma)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_gamma(2.0f, 3.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g14_u_random_beta)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_beta(2.0f, 3.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g14_d_random_beta)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_beta(2.0f, 3.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g15_u_random_chi_squared)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_chi_squared(4.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_g15_d_random_chi_squared)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.random_chi_squared(4.0f);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l05_duplicate_initialize)
{
    rng_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize();
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l06_uninitialised_source)
{
    rng_stream owner;
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l07_uninitialised_source)
{
    rng_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l08_uninitialised_source)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(source);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l09_uninitialised_source)
{
    rng_stream owner;
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l10_uninitialised_source)
{
    rng_stream owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l11_uninitialised_source)
{
    rng_stream owner;
    FT_ASSERT_EQ(1, test_guard_destroy(owner));
    rng_stream source;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(source));
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l26_uninitialised_self)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(owner);
        return ;
    }));
    return (1);
}

FT_TEST(test_rng_stream_rgs_l27_uninitialised_self)
{
    rng_stream owner;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)owner.initialize(ft_move(owner));
        return ;
    }));
    return (1);
}
