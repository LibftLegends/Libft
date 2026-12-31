#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

static int32_t check_session_guards(ft_multiplayer_session &session)
{
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.size();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.playing();
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.join(1U, player);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.identify(player, id);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.leave(player);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_ready(player, FT_TRUE);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.start(1U);
        return ;
    }));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.finish();
        return ;
    }));
    return (1);
}

FT_TEST(test_multiplayer_session_fresh)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_failed_zero)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(0U));
    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_failed_max)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, session.initialize(SIZE_MAX));
    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_failed_alloc)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(1U));
    const int32_t result = session.initialize(1U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_alloc_limit(0U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_destroyed)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_moved)
{
    ft_multiplayer_session session;

    ft_multiplayer_session destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(session));
    FT_ASSERT_EQ(1, check_session_guards(session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    FT_ASSERT_EQ(0U, session.size());
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}

FT_TEST(test_multiplayer_session_double)
{
    ft_multiplayer_session session;

    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.move(session);
        return ;
    }));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(1U));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.initialize(2U);
        return ;
    }));
    FT_ASSERT_EQ(0U, session.size());
    return (1);
}
