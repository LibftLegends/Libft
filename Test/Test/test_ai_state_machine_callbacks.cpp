#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/StateMachine/state_machine.hpp"

struct transition_probe
{
    ft_bool permit[3] = {};
    uint32_t checks = 0U;
    uint32_t actions = 0U;
    uint32_t reject_at = UINT32_MAX;
    int32_t result = FT_ERR_SUCCESS;
};

static int32_t check_edge(void *context, const ft_ai_transition &edge, ft_bool &allowed) noexcept
{
    transition_probe &probe = *static_cast<transition_probe *>(context);

    if (edge.from != 7U || edge.event != 2U || edge.to >= 3U || allowed)
        return (FT_ERR_INVALID_STATE);
    probe.checks = probe.checks * 10U + edge.to + 1U;
    allowed = probe.permit[edge.to];
    if (probe.reject_at == edge.to)
        return (FT_ERR_SYS_MUTEX_LOCK_FAILED);
    return (FT_ERR_SUCCESS);
}

static int32_t take_edge(void *context, const ft_ai_transition &edge) noexcept
{
    transition_probe &probe = *static_cast<transition_probe *>(context);

    if (edge.from != 7U || edge.event != 2U)
        return (FT_ERR_INVALID_STATE);
    probe.actions = probe.actions * 10U + edge.to + 1U;
    return (probe.result);
}

FT_TEST(test_ai_state_machine_priority_0)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_FALSE;
    probe.permit[1] = FT_FALSE;
    probe.permit[2] = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(123U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    FT_ASSERT_EQ(7U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_1)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.permit[1] = FT_FALSE;
    probe.permit[2] = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(0U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_2)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_FALSE;
    probe.permit[1] = FT_TRUE;
    probe.permit[2] = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(2U, probe.actions);
    FT_ASSERT_EQ(1U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_3)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.permit[1] = FT_TRUE;
    probe.permit[2] = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(0U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_4)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_FALSE;
    probe.permit[1] = FT_FALSE;
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(123U, probe.checks);
    FT_ASSERT_EQ(3U, probe.actions);
    FT_ASSERT_EQ(2U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_5)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.permit[1] = FT_FALSE;
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(0U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_6)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_FALSE;
    probe.permit[1] = FT_TRUE;
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(2U, probe.actions);
    FT_ASSERT_EQ(1U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_priority_7)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.permit[1] = FT_TRUE;
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(0U, state);
    return (1);
}

FT_TEST(test_ai_state_machine_guard_0)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.reject_at = 0U;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[0] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(0U, state);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(1U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_action_0)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.result = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(1U, probe.actions);
    probe = {};
    probe.permit[0] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(0U, state);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(1U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_invalid_0)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[0] = FT_TRUE;
    probe.permit[0] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(1U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[0] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(0U, state);
    FT_ASSERT_EQ(1U, probe.actions);
    FT_ASSERT_EQ(1U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_guard_1)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[1] = FT_TRUE;
    probe.reject_at = 1U;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[1] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, state);
    FT_ASSERT_EQ(2U, probe.actions);
    FT_ASSERT_EQ(12U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_action_1)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[1] = FT_TRUE;
    probe.result = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(2U, probe.actions);
    probe = {};
    probe.permit[1] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, state);
    FT_ASSERT_EQ(2U, probe.actions);
    FT_ASSERT_EQ(12U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_invalid_1)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[1] = FT_TRUE;
    probe.permit[1] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[1] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, state);
    FT_ASSERT_EQ(2U, probe.actions);
    FT_ASSERT_EQ(12U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_guard_2)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[2] = FT_TRUE;
    probe.reject_at = 2U;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(123U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(2U, state);
    FT_ASSERT_EQ(3U, probe.actions);
    FT_ASSERT_EQ(123U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_action_2)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[2] = FT_TRUE;
    probe.result = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(123U, probe.checks);
    FT_ASSERT_EQ(3U, probe.actions);
    probe = {};
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(2U, state);
    FT_ASSERT_EQ(3U, probe.actions);
    FT_ASSERT_EQ(123U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_invalid_2)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[2] = FT_TRUE;
    probe.permit[2] = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(123U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    probe = {};
    probe.permit[2] = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(2U, state);
    FT_ASSERT_EQ(3U, probe.actions);
    FT_ASSERT_EQ(123U, probe.checks);
    return (1);
}

FT_TEST(test_ai_state_machine_self_action)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    rules[2] = {{7U, 2U, 7U}, nullptr, take_edge};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(7U, state);
    FT_ASSERT_EQ(0U, probe.checks);
    FT_ASSERT_EQ(8U, probe.actions);
    return (1);
}

FT_TEST(test_ai_state_machine_guard_only)
{
    transition_probe probe;
    uint32_t state = 7U;
    ft_ai_rule rules[] = {{{6U, 2U, 1U}, check_edge, take_edge},
        {{7U, 3U, 0U}, check_edge, take_edge}, {{7U, 2U, 0U}, check_edge, take_edge},
        {{7U, 2U, 1U}, check_edge, take_edge}, {{7U, 2U, 2U}, check_edge, take_edge}};

    probe.permit[1] = FT_TRUE;
    rules[3].action = nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(state, 2U, rules, 5U, &probe, state));
    FT_ASSERT_EQ(1U, state);
    FT_ASSERT_EQ(12U, probe.checks);
    FT_ASSERT_EQ(0U, probe.actions);
    return (1);
}
