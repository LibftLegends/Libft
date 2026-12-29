#include "test_engine_resource_helpers.hpp"

static int32_t prepare_cache(ft_resource_cache &cache, resource_probe &probe,
    uint32_t state, ft_resource_handle &handle)
{
    if (state == FT_CLASS_STATE_UNINITIALISED)
        return (FT_ERR_SUCCESS);
    int32_t status = cache.initialize(2U, provider_for(probe));

    if (status == FT_ERR_SUCCESS)
        status = cache.load(1U, handle);
    if (status == FT_ERR_SUCCESS && state == FT_CLASS_STATE_DESTROYED)
        status = cache.destroy();
    return (status);
}

FT_TEST(test_engine_resource_move_initialised_into_uninitialised)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_INITIALISED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_UNINITIALISED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(0U, second.releases);
    FT_ASSERT_EQ(0U, first.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

FT_TEST(test_engine_resource_move_destroyed_into_uninitialised)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_DESTROYED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_UNINITIALISED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(0U, second.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

static void fresh_to_uninitialised(ft_resource_cache &source)
{
    resource_probe probe = {};
    ft_resource_cache destination;
    ft_resource_handle handle = {};

    if (prepare_cache(destination, probe, FT_CLASS_STATE_UNINITIALISED, handle) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_resource_move_fresh_into_uninitialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        fresh_to_uninitialised));
    return (1);
}

FT_TEST(test_engine_resource_move_initialised_into_destroyed)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_INITIALISED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_DESTROYED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(0U, first.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

FT_TEST(test_engine_resource_move_destroyed_into_destroyed)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_DESTROYED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_DESTROYED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

static void fresh_to_destroyed(ft_resource_cache &source)
{
    resource_probe probe = {};
    ft_resource_cache destination;
    ft_resource_handle handle = {};

    if (prepare_cache(destination, probe, FT_CLASS_STATE_DESTROYED, handle) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_resource_move_fresh_into_destroyed_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        fresh_to_destroyed));
    return (1);
}

FT_TEST(test_engine_resource_move_initialised_into_initialised)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_INITIALISED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_INITIALISED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, destination._initialised_state);
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(0U, first.releases);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

FT_TEST(test_engine_resource_move_destroyed_into_initialised)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle original = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(source, first,
        FT_CLASS_STATE_DESTROYED, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, prepare_cache(destination, second,
        FT_CLASS_STATE_INITIALISED, original));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(1U, second.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(incoming));
    FT_ASSERT_EQ(1U, first.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(first)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    return (1);
}

static void fresh_to_initialised(ft_resource_cache &source)
{
    resource_probe probe = {};
    ft_resource_cache destination;
    ft_resource_handle handle = {};

    if (prepare_cache(destination, probe, FT_CLASS_STATE_INITIALISED, handle) == FT_ERR_SUCCESS)
        (void)destination.move(source);
    return ;
}

FT_TEST(test_engine_resource_move_fresh_into_initialised_aborts)
{
    FT_ASSERT_EQ(1, test_expect_sigabrt_signal_uninitialised<ft_resource_cache>(
        fresh_to_initialised));
    return (1);
}

FT_TEST(test_engine_resource_self_move_and_reentrant_destination_cleanup)
{
    resource_probe probe = {};
    ft_resource_cache cache;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(3U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    ft_resource_cache destination;
    ft_resource_handle other = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.move(cache));
    FT_ASSERT_EQ(0U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.load(2U, other));
    probe.target = &cache;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(cache));
    FT_ASSERT_EQ(FT_FALSE, probe.nested_failure);
    FT_ASSERT(probe.target == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.unload(handle));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.move(cache));
    FT_ASSERT_EQ(2U, probe.releases);
    return (1);
}

static void initialize_in_release(void *context, void *asset) noexcept
{
    resource_probe &probe = *static_cast<resource_probe *>(context);
    ft_resource_cache *source = probe.target;

    probe.target = ft_nullptr;
    probe.result = source->initialize(1U, provider_for(probe));
    release_asset(context, asset);
    return ;
}

FT_TEST(test_engine_resource_destroyed_source_rejects_reinitialization_during_move)
{
    resource_probe probe = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle handle = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(probe)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U,
        {load_asset, initialize_in_release, &probe}));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.load(4U, handle));
    probe.target = &source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.result);
    FT_ASSERT_EQ(1U, probe.releases);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(probe)));
    return (1);
}
