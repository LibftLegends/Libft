#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Decision/decision.hpp"
#include "test_ai_decision_fixture.hpp"

FT_TEST(test_ai_decision_empty)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_decide(0U, nullptr, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_empty_current)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_decide(0U, nullptr, &probe, 0U, 0U, choice));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_no_callback)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_decide(1U, nullptr, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_end)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_decide(3U, evaluate_choice, &probe, 3U, 0U, choice));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_past)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, ai_decide(1U, evaluate_choice, &probe, SIZE_MAX - 1U, 0U, choice));
    FT_ASSERT_EQ(0U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_none)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {};
    probe.options[1] = {};
    probe.options[2] = {};
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, ai_decide(3U, evaluate_choice, &probe, 1U, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_bad_flag_0)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0].available = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_decide(3U, evaluate_choice, &probe, 0U, 0U, choice));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_bad_flag_1)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[1].available = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_decide(3U, evaluate_choice, &probe, 0U, 0U, choice));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_bad_flag_2)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[2].available = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, ai_decide(3U, evaluate_choice, &probe, 0U, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_callback_0)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.fail = 0U;
    probe.error = FT_ERR_NO_MEMORY;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, ai_decide(3U, evaluate_choice, &probe, 1U, 0U, choice));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_callback_1)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.fail = 1U;
    probe.error = FT_ERR_SYS_MUTEX_LOCK_FAILED;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, ai_decide(3U, evaluate_choice, &probe, 1U, 0U, choice));
    FT_ASSERT_EQ(2U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_callback_2)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.fail = 2U;
    probe.error = FT_ERR_INVALID_STATE;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, ai_decide(3U, evaluate_choice, &probe, 1U, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(42U, choice.index);
    FT_ASSERT_EQ(-999, choice.score);
    probe = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    FT_ASSERT_EQ(3U, probe.calls);
    return (1);
}

FT_TEST(test_ai_decision_reuse)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    probe.calls = 0U;
    probe.options[1].score = 31;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, choice.index, 1U, choice));
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(30, choice.score);
    probe.calls = 0U;
    probe.options[1].score = 32;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, choice.index, 1U, choice));
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(32, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_single)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(1U, evaluate_choice, &probe, 0U, 0U, choice));
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(10, choice.score);
    return (1);
}
