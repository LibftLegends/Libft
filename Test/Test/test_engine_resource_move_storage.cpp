#include "test_engine_resource_helpers.hpp"
#include "test_lifecycle_guard_fixture.hpp"

enum cache_state
{
    CACHE_FRESH,
    CACHE_DESTROYED,
    CACHE_LIVE,
    CACHE_EMPTY,
    CACHE_DENIED,
    CACHE_INVALID
};

static int32_t prepare_storage(ft_resource_cache &cache, resource_probe &probe,
    cache_state state, ft_resource_handle &handle)
{
    if (state == CACHE_FRESH)
        return (1);
    if (state == CACHE_INVALID)
    {
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, cache.initialize(0U, provider_for(probe)));
        return (1);
    }
    if (state == CACHE_DENIED)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
        const int32_t status = cache.initialize(2U, provider_for(probe));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
        FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.initialize(1U, provider_for(probe)));
    if (state == CACHE_LIVE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.load(1U, handle));
    if (state == CACHE_DESTROYED)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, cache.destroy());
    return (1);
}

static int32_t check_storage_transfer(cache_state from, cache_state to)
{
    resource_probe first = {};
    resource_probe second = {};
    ft_resource_cache source;
    ft_resource_cache destination;
    ft_resource_handle incoming = {};
    ft_resource_handle replaced = {};

    FT_ASSERT_EQ(1, prepare_storage(source, first, from, incoming));
    FT_ASSERT_EQ(1, prepare_storage(destination, second, to, replaced));
    if (from == CACHE_FRESH)
    {
        FT_ASSERT_EQ(1, test_guard_abort([&]()
        {
            (void)destination.move(source);
            return ;
        }));
        FT_ASSERT_EQ(0U, second.releases);
        return (1);
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.move(source));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(source._slots == nullptr);
    FT_ASSERT_EQ(second.loads, second.releases);
    FT_ASSERT_EQ(0U, first.releases);
    if (from != CACHE_LIVE && from != CACHE_EMPTY)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
        FT_ASSERT(destination._slots == nullptr);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(1U, provider_for(first)));
    }
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, destination.unload(replaced));
    if (from == CACHE_LIVE)
        FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.unload(incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.load(2U, incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(1U, provider_for(second)));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, source.unload(incoming));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.destroy());
    FT_ASSERT_EQ(first.loads, first.releases);
    FT_ASSERT(first.releases >= 1U && first.releases <= 2U);
    FT_ASSERT_EQ(2U, first.released[first.releases - 1U]);
    return (1);
}

FT_TEST(test_engine_resource_move_fresh_into_empty)
{
    return (check_storage_transfer(CACHE_FRESH, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_fresh_into_denied)
{
    return (check_storage_transfer(CACHE_FRESH, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_fresh_into_invalid)
{
    return (check_storage_transfer(CACHE_FRESH, CACHE_INVALID));
}

FT_TEST(test_engine_resource_move_destroyed_into_empty)
{
    return (check_storage_transfer(CACHE_DESTROYED, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_destroyed_into_denied)
{
    return (check_storage_transfer(CACHE_DESTROYED, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_destroyed_into_invalid)
{
    return (check_storage_transfer(CACHE_DESTROYED, CACHE_INVALID));
}

FT_TEST(test_engine_resource_move_live_into_empty)
{
    return (check_storage_transfer(CACHE_LIVE, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_live_into_denied)
{
    return (check_storage_transfer(CACHE_LIVE, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_live_into_invalid)
{
    return (check_storage_transfer(CACHE_LIVE, CACHE_INVALID));
}

FT_TEST(test_engine_resource_move_empty_into_fresh)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_FRESH));
}

FT_TEST(test_engine_resource_move_empty_into_destroyed)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_DESTROYED));
}

FT_TEST(test_engine_resource_move_empty_into_live)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_LIVE));
}

FT_TEST(test_engine_resource_move_empty_into_empty)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_empty_into_denied)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_empty_into_invalid)
{
    return (check_storage_transfer(CACHE_EMPTY, CACHE_INVALID));
}

FT_TEST(test_engine_resource_move_denied_into_fresh)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_FRESH));
}

FT_TEST(test_engine_resource_move_denied_into_destroyed)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_DESTROYED));
}

FT_TEST(test_engine_resource_move_denied_into_live)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_LIVE));
}

FT_TEST(test_engine_resource_move_denied_into_empty)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_denied_into_denied)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_denied_into_invalid)
{
    return (check_storage_transfer(CACHE_DENIED, CACHE_INVALID));
}

FT_TEST(test_engine_resource_move_invalid_into_fresh)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_FRESH));
}

FT_TEST(test_engine_resource_move_invalid_into_destroyed)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_DESTROYED));
}

FT_TEST(test_engine_resource_move_invalid_into_live)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_LIVE));
}

FT_TEST(test_engine_resource_move_invalid_into_empty)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_EMPTY));
}

FT_TEST(test_engine_resource_move_invalid_into_denied)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_DENIED));
}

FT_TEST(test_engine_resource_move_invalid_into_invalid)
{
    return (check_storage_transfer(CACHE_INVALID, CACHE_INVALID));
}
