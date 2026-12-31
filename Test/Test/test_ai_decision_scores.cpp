#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/AI/Decision/decision.hpp"
#include "test_ai_decision_fixture.hpp"

FT_TEST(test_ai_decision_first)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {7, FT_TRUE};
    probe.options[1] = {2, FT_TRUE};
    probe.options[2] = {1, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(7, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_middle)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {2, FT_TRUE};
    probe.options[1] = {7, FT_TRUE};
    probe.options[2] = {1, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(7, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_last)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {1, FT_TRUE};
    probe.options[1] = {2, FT_TRUE};
    probe.options[2] = {7, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(7, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_ties)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {9, FT_TRUE};
    probe.options[1] = {9, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(9, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_keep_tied)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {9, FT_TRUE};
    probe.options[1] = {9, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 2U, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(9, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_skip_unavailable)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {100, FT_FALSE};
    probe.options[1] = {9, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, 500U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(9, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_negative)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {-9, FT_TRUE};
    probe.options[1] = {-5, FT_TRUE};
    probe.options[2] = {-6, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 1U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(-5, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_threshold)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {10, FT_TRUE};
    probe.options[1] = {13, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, 3U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(10, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_exceeds)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {10, FT_TRUE};
    probe.options[1] = {14, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, 3U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(14, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_below)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {10, FT_TRUE};
    probe.options[1] = {12, FT_TRUE};
    probe.options[2] = {9, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, 3U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(10, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_zero)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {0, FT_TRUE};
    probe.options[1] = {-1, FT_TRUE};
    probe.options[2] = {-1, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(0, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_minimum)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {INT32_MIN, FT_TRUE};
    probe.options[1] = {0, FT_FALSE};
    probe.options[2] = {1, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(INT32_MIN, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_full_gap)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {INT32_MIN, FT_TRUE};
    probe.options[1] = {INT32_MAX, FT_TRUE};
    probe.options[2] = {0, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, UINT32_MAX, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(INT32_MIN, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_full_switch)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {INT32_MIN, FT_TRUE};
    probe.options[1] = {INT32_MAX, FT_TRUE};
    probe.options[2] = {0, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 0U, UINT32_MAX - 1U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(INT32_MAX, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_max_first)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {INT32_MAX, FT_TRUE};
    probe.options[1] = {INT32_MAX, FT_TRUE};
    probe.options[2] = {0, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, SIZE_MAX, 0U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(0U, choice.index);
    FT_ASSERT_EQ(INT32_MAX, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_incumbent_last)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {4, FT_TRUE};
    probe.options[1] = {3, FT_TRUE};
    probe.options[2] = {2, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 2U, 2U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(2U, choice.index);
    FT_ASSERT_EQ(2, choice.score);
    return (1);
}

FT_TEST(test_ai_decision_only_available)
{
    decision_probe probe;
    ft_ai_choice choice = {42U, -999};

    probe.options[0] = {4, FT_FALSE};
    probe.options[1] = {-3, FT_TRUE};
    probe.options[2] = {8, FT_FALSE};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ai_decide(3U, evaluate_choice, &probe, 2U, 200U, choice));
    FT_ASSERT_EQ(3U, probe.calls);
    FT_ASSERT_EQ(1U, choice.index);
    FT_ASSERT_EQ(-3, choice.score);
    return (1);
}
