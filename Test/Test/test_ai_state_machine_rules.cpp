#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/StateMachine/state_machine.hpp"

FT_TEST(test_ai_state_machine_first_match)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(2U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_return)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(2U, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(0U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_other_event)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_self)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(3U, 0U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_maximum)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(UINT32_MAX, UINT32_MAX, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(UINT32_MAX, next);
    return (1);
}

FT_TEST(test_ai_state_machine_wrong_state)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(1U, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_wrong_event)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(0U, 0U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_unknown)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(17U, 12U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_no_wildcards)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(0U, UINT32_MAX, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_empty)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(0U, 2U, nullptr, 0U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_zero)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(0U, 2U, rules, 0U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_null)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_transition(0U, 2U, nullptr, 1U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_oversize)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_transition(0U, 2U, rules, PTRDIFF_MAX / sizeof(ft_ai_rule) + 1U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_maximum_size)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_transition(0U, 2U, rules, SIZE_MAX, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_prefix)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(0U, 2U, rules, 2U, nullptr, next));
    FT_ASSERT_EQ(99U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(0U, 2U, rules, 3U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    return (1);
}

FT_TEST(test_ai_state_machine_restart)
{
    uint32_t next = 99U;
    const ft_ai_rule rules[] = {{{0U, 1U, 2U}}, {{2U, 1U, 0U}}, {{0U, 2U, 3U}},
        {{0U, 1U, 4U}}, {{UINT32_MAX, UINT32_MAX, UINT32_MAX}}, {{3U, 0U, 3U}}};

    next = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(next, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(2U, next);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_transition(next, 2U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(2U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(next, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(0U, next);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(next, 2U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(3U, next);
    next = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_transition(next, 1U, rules, 6U, nullptr, next));
    FT_ASSERT_EQ(2U, next);
    return (1);
}
