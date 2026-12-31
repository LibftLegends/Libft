#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"

FT_TEST(test_multiplayer_session_full)
{
    ft_multiplayer_session session;
    ft_entity_handle player = {};
    ft_entity_handle second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(1U, player));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.join(0U, second));
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, session.join(1U, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(UINT64_MAX, second));
    ft_entity_handle sentinel = {99U, 88U};
    FT_ASSERT_EQ(FT_ERR_ALREADY_EXISTS, session.join(UINT64_MAX, sentinel));
    FT_ASSERT_EQ(FT_ERR_FULL, session.join(3U, sentinel));
    FT_ASSERT_EQ(99U, sentinel.index);
    FT_ASSERT_EQ(88U, sentinel.generation);
    FT_ASSERT_EQ(2U, session.size());
    return (1);
}

FT_TEST(test_multiplayer_session_stale)
{
    ft_multiplayer_session session;
    ft_entity_handle player = {};
    ft_entity_handle second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(1U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.leave(player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(1U, second));
    FT_ASSERT_EQ(player.index, second.index);
    FT_ASSERT(player.generation != second.generation);
    uint64_t id = 99U;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, session.identify(player, id));
    FT_ASSERT_EQ(99U, id);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, session.leave(player));
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(second, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(1U));
    return (1);
}

FT_TEST(test_multiplayer_session_phase)
{
    ft_multiplayer_session session;
    ft_entity_handle player = {};
    ft_entity_handle second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(1U, player));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.start(0U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.start(3U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.set_ready(player, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.join(2U, second));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.set_ready(player, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.leave(player));
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    FT_ASSERT_EQ(0U, session.size());
    return (1);
}

FT_TEST(test_multiplayer_session_leave)
{
    ft_multiplayer_session session;
    ft_entity_handle player = {};
    ft_entity_handle second = {};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(1U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(2U, second));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(second, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(second, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(second, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.leave(player));
    FT_ASSERT_EQ(1U, session.size());
    FT_ASSERT_EQ(FT_TRUE, session.playing());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.leave(second));
    FT_ASSERT_EQ(FT_FALSE, session.playing());
    return (1);
}
