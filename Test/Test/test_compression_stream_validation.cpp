#include "test_compression_stream_probe.hpp"

// CMP-OM06
FT_TEST(test_compression_reject_compression_level_low)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_compression_level(Z_DEFAULT_COMPRESSION - 1));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM07
FT_TEST(test_compression_reject_compression_level_high)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_compression_level(Z_BEST_COMPRESSION + 1));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM08
FT_TEST(test_compression_reject_window_bits_low)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_window_bits(7));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM10
FT_TEST(test_compression_reject_memory_level_low)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_memory_level(-1));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM11
FT_TEST(test_compression_reject_memory_level_high)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_memory_level(MAX_MEM_LEVEL + 1));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM12
FT_TEST(test_compression_reject_strategy_unknown)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_strategy(-1));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM13
FT_TEST(test_compression_reject_input_buffer_size_high)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(std::numeric_limits<std::size_t>::max()));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM14
FT_TEST(test_compression_reject_output_buffer_size_high)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_output_buffer_size(std::numeric_limits<std::size_t>::max()));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM15
FT_TEST(test_compression_reject_output_buffer_size_zero)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_output_buffer_size(0U));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM16
FT_TEST(test_compression_reject_input_buffer_size_zero)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(0U));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM23
FT_TEST(test_compression_deflate_input_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(32U));
    cma_leak_summary before{};
    cma_leak_summary after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(31U);
    const int32_t status = probe.run(FT_FALSE, FT_FALSE);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(32U, failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(before.live_bytes, after.live_bytes);
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.destination), 0, SEEK_CUR));
    return (1);
}

// CMP-OM24
FT_TEST(test_compression_deflate_output_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(32U));
    cma_leak_summary before{};
    cma_leak_summary after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(32U);
    const int32_t status = probe.run(FT_FALSE, FT_FALSE);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(64U, failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(before.live_bytes, after.live_bytes);
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.destination), 0, SEEK_CUR));
    return (1);
}

// CMP-OM25
FT_TEST(test_compression_inflate_input_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(32U));
    cma_leak_summary before{};
    cma_leak_summary after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(31U);
    const int32_t status = probe.run(FT_FALSE, FT_FALSE);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(32U, failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(before.live_bytes, after.live_bytes);
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.destination), 0, SEEK_CUR));
    return (1);
}

// CMP-OM26
FT_TEST(test_compression_inflate_output_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_input_buffer_size(32U));
    cma_leak_summary before{};
    cma_leak_summary after{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&before));
    g_cma_malloc_failure_for_test = {};
    cma_set_alloc_limit(32U);
    const int32_t status = probe.run(FT_FALSE, FT_FALSE);
    const cma_malloc_failure failure = g_cma_malloc_failure_for_test;
    cma_set_alloc_limit(0U);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_get_leak_summary(&after));
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(64U, failure.size);
    FT_ASSERT(failure.phase && ft_strcmp(failure.phase, "allocation limit") == 0);
    FT_ASSERT_EQ(before.live_bytes, after.live_bytes);
    FT_ASSERT_EQ(before.live_block_count, after.live_block_count);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.destination), 0, SEEK_CUR));
    return (1);
}
