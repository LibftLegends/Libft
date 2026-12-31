#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Multiplayer/Session/session.hpp"
#include "../../Modules/Memory/CMA/CMA.hpp"

struct busy_session
{
    ft_multiplayer_session session;
    ft_multiplayer_session replacement;
    int32_t (*attempt)(busy_session &probe, ft_entity_handle player) noexcept;
};

static int32_t visit_player(void *context, uint64_t, ft_entity_handle player) noexcept
{
    busy_session &probe = *static_cast<busy_session *>(context);

    return (probe.attempt(probe, player));
}

FT_TEST(test_multiplayer_session_busy_destroy)
{
    busy_session probe;
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.join(5U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.initialize(2U));
    probe.attempt = [](busy_session &active, ft_entity_handle ) noexcept
    {
        return (active.session.destroy());
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.session._players.visit(visit_player, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.identify(player, id));
    FT_ASSERT_EQ(5U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.leave(player));
    FT_ASSERT_EQ(0U, probe.session.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.destroy());
    return (1);
}

FT_TEST(test_multiplayer_session_busy_leave)
{
    busy_session probe;
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.join(5U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.initialize(2U));
    probe.attempt = [](busy_session &active, ft_entity_handle handle) noexcept
    {
        return (active.session.leave(handle));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.session._players.visit(visit_player, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.identify(player, id));
    FT_ASSERT_EQ(5U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.leave(player));
    FT_ASSERT_EQ(0U, probe.session.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.destroy());
    return (1);
}

FT_TEST(test_multiplayer_session_busy_active)
{
    busy_session probe;
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.join(5U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.initialize(2U));
    probe.attempt = [](busy_session &active, ft_entity_handle ) noexcept
    {
        return (active.session.move(active.replacement));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.session._players.visit(visit_player, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.identify(player, id));
    FT_ASSERT_EQ(5U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.leave(player));
    FT_ASSERT_EQ(0U, probe.session.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.destroy());
    return (1);
}

FT_TEST(test_multiplayer_session_busy_destroyed)
{
    busy_session probe;
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.join(5U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.destroy());
    probe.attempt = [](busy_session &active, ft_entity_handle ) noexcept
    {
        return (active.session.move(active.replacement));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.session._players.visit(visit_player, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.identify(player, id));
    FT_ASSERT_EQ(5U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.leave(player));
    FT_ASSERT_EQ(0U, probe.session.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.destroy());
    return (1);
}

FT_TEST(test_multiplayer_session_busy_source)
{
    busy_session probe;
    ft_entity_handle player = {};
    uint64_t id = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.initialize(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.join(5U, player));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.set_ready(player, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.replacement.initialize(2U));
    probe.attempt = [](busy_session &active, ft_entity_handle ) noexcept
    {
        return (active.replacement.move(active.session));
    };
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, probe.session._players.visit(visit_player, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.identify(player, id));
    FT_ASSERT_EQ(5U, id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.start(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.leave(player));
    FT_ASSERT_EQ(0U, probe.session.size());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.session.destroy());
    return (1);
}

FT_TEST(test_multiplayer_session_destructor)
{
    ft_size_t before = 0U;
    ft_size_t released = 0U;
    ft_size_t after = 0U;
    ft_size_t freed = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&before, &released));
    {
        ft_multiplayer_session session;
        ft_multiplayer_session replacement;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.initialize(32U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, replacement.move(session));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(1U));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_stats(&after, &freed));
    FT_ASSERT(after > before);
    FT_ASSERT_EQ(after - before, freed - released);
    return (1);
}

FT_TEST(test_multiplayer_session_boundary)
{
    ft_multiplayer_session session;
    ft_entity_handle players[64] = {};
    uint32_t index = 0U;

    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(64U));
    while (index < 64U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.join(index + 1U, players[index]));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(players[index], FT_TRUE));
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(players[63], FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_ready(players[63], FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start(64U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.finish());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start(64U));
    return (1);
}
