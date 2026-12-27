#include "test_compression_stream_probe.hpp"

// CSF-01
FT_TEST(test_compression_deflate_bad_output)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(1, probe.run(FT_TRUE));
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CSF-02
FT_TEST(test_compression_inflate_bad_output)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    FT_ASSERT_EQ(1, probe.run(FT_TRUE));
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CSF-03
FT_TEST(test_compression_deflate_read_rejected)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    ft_compress_stream_set_read_hook(stream_fixture::reject_read);
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(1U, probe.reads);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(2U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.live);
    return (1);
}

// CSF-04
FT_TEST(test_compression_inflate_process_z_need_dict)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.inject = Z_NEED_DICT;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(1U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(2U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.live);
    return (1);
}

// CSF-05
FT_TEST(test_compression_inflate_process_z_mem_error)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.inject = Z_MEM_ERROR;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(1U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(2U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.live);
    return (1);
}

// CSF-06
FT_TEST(test_compression_inflate_process_z_version_error)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.inject = Z_VERSION_ERROR;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(1U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(2U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.live);
    return (1);
}

// CSF-07
FT_TEST(test_compression_deflate_write_partial)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stage = write_stage::partial;
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT(probe.exact());
    return (1);
}

// CSF-08
FT_TEST(test_compression_inflate_write_partial)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stage = write_stage::partial;
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT(probe.exact());
    return (1);
}

// CSF-09
FT_TEST(test_compression_deflate_write_interrupt)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stage = write_stage::interrupt;
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT(probe.exact());
    return (1);
}

// CSF-10
FT_TEST(test_compression_inflate_write_interrupt)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stage = write_stage::interrupt;
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT(probe.exact());
    return (1);
}

// CSF-11
FT_TEST(test_compression_deflate_write_zero)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stage = write_stage::zero;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT_EQ(1U, probe.writes);
    FT_ASSERT_EQ(0U, probe.committed);
    return (1);
}

// CSF-12
FT_TEST(test_compression_inflate_write_zero)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stage = write_stage::zero;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT_EQ(1U, probe.writes);
    FT_ASSERT_EQ(0U, probe.committed);
    return (1);
}

// CSF-13
FT_TEST(test_compression_deflate_write_hard)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stage = write_stage::hard;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT_EQ(2U, probe.writes);
    FT_ASSERT_EQ(1U, probe.committed);
    FT_ASSERT_EQ(probe.encoded[0], probe.output[0]);
    return (1);
}

// CSF-14
FT_TEST(test_compression_inflate_write_hard)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stage = write_stage::hard;
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT(probe.requested > 1U);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.retry_correct);
    FT_ASSERT_EQ(2U, probe.writes);
    FT_ASSERT_EQ(1U, probe.committed);
    FT_ASSERT_EQ(stream_fixture::sample[0], probe.output[0]);
    return (1);
}

// CSF-15
FT_TEST(test_compression_deflate_snapshot_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.enable_thread_safety());
    FT_ASSERT(probe.options._mutex != ft_nullptr);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = probe.options._mutex;
    const int32_t status = probe.run();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CSF-16
FT_TEST(test_compression_inflate_snapshot_denied)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.enable_thread_safety());
    FT_ASSERT(probe.options._mutex != ft_nullptr);
    const pt_recursive_mutex *previous = pt_recursive_mutex_fail_lock_for_test;
    pt_recursive_mutex_fail_lock_for_test = probe.options._mutex;
    const int32_t status = probe.run();
    pt_recursive_mutex_fail_lock_for_test = previous;
    FT_ASSERT_EQ(1, status);
    FT_ASSERT_EQ(0U, probe.attempts);
    FT_ASSERT_EQ(0U, probe.starts);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}
