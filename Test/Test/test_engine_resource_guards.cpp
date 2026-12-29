#include "test_engine_resource_helpers.hpp"

static void load_fresh(ft_resource_cache &cache)
{
    ft_resource_handle handle = {};
    (void)cache.load(1U, handle);
    return ;
}

FT_TEST(test_engine_resource_load_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        load_fresh));
    return (1);
}

static void load_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};
    ft_resource_handle handle = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.load(1U, handle);
    return ;
}

FT_TEST(test_engine_resource_load_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        load_destroyed));
    return (1);
}

static void find_fresh(ft_resource_cache &cache)
{
    ft_resource_handle handle = {};
    (void)cache.find(1U, handle);
    return ;
}

FT_TEST(test_engine_resource_find_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        find_fresh));
    return (1);
}

static void find_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};
    ft_resource_handle handle = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.find(1U, handle);
    return ;
}

FT_TEST(test_engine_resource_find_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        find_destroyed));
    return (1);
}

static void borrow_fresh(ft_resource_cache &cache)
{
    const void *asset = ft_nullptr;
    (void)cache.borrow({}, asset);
    return ;
}

FT_TEST(test_engine_resource_borrow_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        borrow_fresh));
    return (1);
}

static void borrow_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};
    const void *asset = ft_nullptr;

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.borrow({}, asset);
    return ;
}

FT_TEST(test_engine_resource_borrow_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        borrow_destroyed));
    return (1);
}

static void reload_fresh(ft_resource_cache &cache)
{
    ft_resource_handle handle = {};
    (void)cache.reload(handle);
    return ;
}

FT_TEST(test_engine_resource_reload_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        reload_fresh));
    return (1);
}

static void reload_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};
    ft_resource_handle handle = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.reload(handle);
    return ;
}

FT_TEST(test_engine_resource_reload_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        reload_destroyed));
    return (1);
}

static void unload_fresh(ft_resource_cache &cache)
{
    (void)cache.unload({});
    return ;
}

FT_TEST(test_engine_resource_unload_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        unload_fresh));
    return (1);
}

static void unload_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.unload({});
    return ;
}

FT_TEST(test_engine_resource_unload_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        unload_destroyed));
    return (1);
}

static void clear_fresh(ft_resource_cache &cache)
{
    (void)cache.clear();
    return ;
}

FT_TEST(test_engine_resource_clear_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        clear_fresh));
    return (1);
}

static void clear_destroyed(ft_resource_cache &cache)
{
    resource_probe probe = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.destroy();
    (void)cache.clear();
    return ;
}

FT_TEST(test_engine_resource_clear_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        clear_destroyed));
    return (1);
}

static void initialize_live(ft_resource_cache &cache)
{
    resource_probe probe = {};

    if (cache.initialize(1U, provider_for(probe)) != FT_ERR_SUCCESS)
        return ;
    (void)cache.initialize(1U, provider_for(probe));
    return ;
}

FT_TEST(test_engine_resource_initialize_live_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        initialize_live));
    return (1);
}

static void move_fresh(ft_resource_cache &cache)
{
    (void)cache.move(cache);
    return ;
}

FT_TEST(test_engine_resource_move_fresh_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        move_fresh));
    return (1);
}

static void after_failed_setup(ft_resource_cache &cache)
{
    resource_probe probe = {};

    if (cache.initialize(0U, provider_for(probe)) == FT_ERR_INVALID_ARGUMENT)
        (void)cache.clear();
    return ;
}

static void after_transfer(ft_resource_cache &cache)
{
    resource_probe probe = {};
    ft_resource_cache destination;
    ft_resource_handle handle = {};

    if (cache.initialize(1U, provider_for(probe)) == FT_ERR_SUCCESS
        && destination.move(cache) == FT_ERR_SUCCESS)
        (void)cache.load(1U, handle);
    return ;
}

FT_TEST(test_engine_resource_after_failed_setup_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        after_failed_setup));
    return (1);
}

FT_TEST(test_engine_resource_after_transfer_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        after_transfer));
    return (1);
}
