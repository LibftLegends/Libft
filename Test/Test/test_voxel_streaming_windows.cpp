#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Voxel/Streaming/streaming.hpp"

struct stream_probe
{
    ft_size_t count = 0U;
    ft_size_t fail = SIZE_MAX;
    int64_t x[18] = {};
    int64_t z[18] = {};
    ft_bool load[18] = {};
};

static int32_t transfer_chunk(void *context, int64_t x, int64_t z, ft_bool load) noexcept
{
    stream_probe &probe = *static_cast<stream_probe *>(context);

    if (probe.count == probe.fail)
        return (FT_ERR_NO_MEMORY);
    if (probe.count >= 18U)
        return (FT_ERR_OUT_OF_RANGE);
    probe.x[probe.count] = x;
    probe.z[probe.count] = z;
    probe.load[probe.count++] = load;
    return (FT_ERR_SUCCESS);
}

FT_TEST(test_voxel_streaming_retry_0)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 0U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_retry_1)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 1U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(3U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(1U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_retry_2)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 2U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(2U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_retry_3)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 3U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(11U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(3U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_retry_4)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 4U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(14U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(4U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_retry_5)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    probe.fail = 5U;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(17U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(5U, probe.count);
    probe.fail = SIZE_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(6U, probe.count);
    ft_size_t index = 0U;
    while (index < 3U)
    {
        FT_ASSERT_EQ(-1, probe.x[index]);
        FT_ASSERT_EQ(2, probe.x[index + 3U]);
        FT_ASSERT_EQ(static_cast<int64_t>(index) - 1, probe.z[index]);
        FT_ASSERT_EQ(probe.z[index], probe.z[index + 3U]);
        FT_ASSERT_EQ(FT_FALSE, probe.load[index]);
        FT_ASSERT_EQ(FT_TRUE, probe.load[index + 3U]);
        ++index;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_left)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    source.x = INT64_MIN;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_right)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    target.x = INT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_top)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    target.z = INT64_MIN;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_bottom)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    source.z = INT64_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_area)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    target.radius = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_sum)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    source.radius = INT32_MAX;
    target.radius = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_past)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    cursor = 19U;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(19U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_missing)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, voxel_stream_step(&source, &target, 18U, nullptr, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_0)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 0U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(0U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(0U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_1)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 1U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(1U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(1U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_2)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 2U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(2U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(1U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_3)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 3U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(3U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(1U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_8)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 8U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(8U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(3U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_9)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 9U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(9U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(3U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_10)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 10U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(10U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(3U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_12)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 12U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(12U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(4U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_17)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 17U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(17U, cursor);
    FT_ASSERT_EQ(FT_FALSE, complete);
    FT_ASSERT_EQ(5U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_18)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_budget_19)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 19U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(18U, cursor);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(6U, probe.count);
    return (1);
}

FT_TEST(test_voxel_streaming_extremes)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    source = {INT64_MIN, INT64_MAX, 0U};
    target = {INT64_MAX, INT64_MIN, 0U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(2U, probe.count);
    FT_ASSERT_EQ(INT64_MIN, probe.x[0]);
    FT_ASSERT_EQ(INT64_MAX, probe.z[0]);
    FT_ASSERT_EQ(INT64_MAX, probe.x[1]);
    FT_ASSERT_EQ(INT64_MIN, probe.z[1]);
    return (1);
}

FT_TEST(test_voxel_streaming_empty)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(nullptr, nullptr, 0U, nullptr, nullptr, cursor, complete));
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(nullptr, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(9U, probe.count);
    FT_ASSERT_EQ(FT_TRUE, probe.load[0]);
    cursor = 0U;
    source = target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, nullptr, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(18U, probe.count);
    FT_ASSERT_EQ(FT_FALSE, probe.load[17]);
    return (1);
}

FT_TEST(test_voxel_streaming_diagonal)
{
    stream_probe probe;
    ft_size_t cursor = 0U;
    ft_bool complete = FT_TRUE;
    ft_chunk_window source = {0, 0, 1U};
    ft_chunk_window target = {1, 0, 1U};

    target = {-1, -1, 1U};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, voxel_stream_step(&source, &target, 18U, transfer_chunk, &probe, cursor, complete));
    FT_ASSERT_EQ(10U, probe.count);
    FT_ASSERT_EQ(FT_TRUE, complete);
    FT_ASSERT_EQ(18U, cursor);
    return (1);
}
