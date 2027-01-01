#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Streaming/streaming.hpp"

FT_TEST(test_engine_streaming_region_signed_boundaries)
{
    ft_region_key key{};
    int32_t position = -1050;

    while (position <= 1050)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_region_at({position, -position, position},
            {320, 180, 1}, key));
        FT_ASSERT_EQ(1, key.x * 320 <= position && position < (key.x + 1) * 320);
        FT_ASSERT_EQ(1, key.y * 180 <= -position && -position < (key.y + 1) * 180);
        FT_ASSERT_EQ(position, key.z);
        position++;
    }
    return (1);
}

FT_TEST(test_engine_streaming_region_extremes_and_aliasing)
{
    ft_region_key key{INT32_MIN, INT32_MAX, -1};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_region_at(key, {1, 1, INT32_MAX}, key));
    FT_ASSERT_EQ(INT32_MIN, key.x);
    FT_ASSERT_EQ(INT32_MAX, key.y);
    FT_ASSERT_EQ(-1, key.z);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_region_at({}, {0, 1, 1}, key));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_region_at({}, {1, -1, 1}, key));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_region_at({}, {1, 1, 0}, key));
    FT_ASSERT_EQ(INT32_MIN, key.x);
    return (1);
}

FT_TEST(test_engine_streaming_predict_reversal_and_limits)
{
    ft_region_key lead{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_predict({4, -1, 0}, 81, {320, 180, 1}, 4, lead));
    FT_ASSERT_EQ(2, lead.x);
    FT_ASSERT_EQ(-1, lead.y);
    FT_ASSERT_EQ(0, lead.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_predict({-4, 1, 5}, 80, {320, 1, 100}, 4, lead));
    FT_ASSERT_EQ(-1, lead.x);
    FT_ASSERT_EQ(4, lead.y);
    FT_ASSERT_EQ(4, lead.z);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_predict({INT32_MIN, INT32_MAX, 0}, UINT32_MAX,
        {1, 1, 1}, 7, lead));
    FT_ASSERT_EQ(-7, lead.x);
    FT_ASSERT_EQ(7, lead.y);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_predict({}, 0, {1, 1, 1}, UINT32_MAX, lead));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_predict({}, 3, {1, 0, 1}, 2, lead));
    FT_ASSERT_EQ(-7, lead.x);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_predict(lead, 0, {1, 1, 1}, 2, lead));
    FT_ASSERT_EQ(0, lead.x);
    FT_ASSERT_EQ(0, lead.y);
    return (1);
}

FT_TEST(test_engine_streaming_simulation_distance_and_catch_up)
{
    ft_region_policy policy{1, 3, 3, 10, 30};
    ft_region_update update{};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {-1,1,1}, FT_TRUE, 7, 8, update));
    FT_ASSERT_EQ(FT_REGION_FULL, update.detail);
    FT_ASSERT_EQ(1U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {0,-3,2}, FT_TRUE, 3, 5, update));
    FT_ASSERT_EQ(FT_REGION_NEAR, update.detail);
    FT_ASSERT_EQ(0U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {0,-3,2}, FT_TRUE, 3, 6, update));
    FT_ASSERT_EQ(3U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {INT32_MIN,0,0},
        {INT32_MAX,0,0}, FT_TRUE, 0, 10, update));
    FT_ASSERT_EQ(FT_REGION_FAR, update.detail);
    FT_ASSERT_EQ(10U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {}, FT_FALSE, 20, 49, update));
    FT_ASSERT_EQ(FT_REGION_DORMANT, update.detail);
    FT_ASSERT_EQ(0U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {}, FT_FALSE, 20, 50, update));
    FT_ASSERT_EQ(30U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {}, FT_TRUE, 20, 49, update));
    FT_ASSERT_EQ(29U, update.ticks);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream_simulation_due(policy, {}, {}, FT_TRUE, 49, 49, update));
    FT_ASSERT_EQ(0U, update.ticks);
    return (1);
}

FT_TEST(test_engine_streaming_simulation_reject_invalid_clock_and_policy)
{
    ft_region_update update{FT_REGION_FAR, 77U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_simulation_due({1,1,1,1,1}, {}, {}, FT_TRUE, 2, 1, update));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_simulation_due({2,1,1,1,1}, {}, {}, FT_TRUE, 0, 1, update));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_simulation_due({1,1,0,1,1}, {}, {}, FT_TRUE, 0, 1, update));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_simulation_due({1,1,2,1,1}, {}, {}, FT_TRUE, 0, 1, update));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, stream_simulation_due({1,1,1,2,1}, {}, {}, FT_TRUE, 0, 1, update));
    FT_ASSERT_EQ(77U, update.ticks);
    FT_ASSERT_EQ(FT_REGION_FAR, update.detail);
    return (1);
}
