#include "test_compression_stream_probe.hpp"

// CSF-17
FT_TEST(test_compression_deflate_progress_written)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::written;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    return (1);
}

// CSF-18
FT_TEST(test_compression_inflate_progress_written)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::written;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    return (1);
}

// CSF-19
FT_TEST(test_compression_deflate_cancel_read)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::read;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    return (1);
}

// CSF-20
FT_TEST(test_compression_inflate_cancel_read)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::read;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    return (1);
}

// CSF-21
FT_TEST(test_compression_deflate_cancel_written)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::written;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    return (1);
}

// CSF-22
FT_TEST(test_compression_inflate_cancel_written)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::written;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    return (1);
}

// CMP-OM18
FT_TEST(test_compression_deflate_progress_read)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::read;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    return (1);
}

// CMP-OM19
FT_TEST(test_compression_deflate_cancel_start)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::start;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(0U, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM20
FT_TEST(test_compression_inflate_progress_read)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::read;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    return (1);
}

// CMP-OM21
FT_TEST(test_compression_inflate_cancel_start)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::start;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(1, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(0U, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.stopped);
    FT_ASSERT_EQ(0U, probe.processes);
    FT_ASSERT_EQ(0U, probe.writes);
    FT_ASSERT_EQ(0, su_lseek(fileno(probe.source), 0, SEEK_CUR));
    return (1);
}

// CMP-OM29
FT_TEST(test_compression_deflate_progress_none)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::none;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    FT_ASSERT(probe.exact());
    return (1);
}

// CMP-OM30
FT_TEST(test_compression_deflate_cancel_none)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_FALSE));
    probe.stop = callback_stage::none;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    FT_ASSERT(probe.exact());
    return (1);
}

// CMP-OM31
FT_TEST(test_compression_inflate_progress_none)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::none;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_progress_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    FT_ASSERT(probe.exact());
    return (1);
}

// CMP-OM32
FT_TEST(test_compression_inflate_cancel_none)
{
    stream_fixture probe;
    FT_ASSERT(probe.prepare(FT_TRUE));
    probe.stop = callback_stage::none;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.options.set_cancel_callback(
        stream_fixture::observe, &probe));
    FT_ASSERT_EQ(0, probe.run());
    FT_ASSERT_EQ(1U, probe.starts);
    FT_ASSERT_EQ(0U, probe.live);
    FT_ASSERT(probe.callbacks > 0U);
    FT_ASSERT_EQ(probe.committed, probe.last.total_bytes_written);
    FT_ASSERT_EQ(probe.source_size, probe.last.total_bytes_read);
    FT_ASSERT(probe.at_start);
    FT_ASSERT(probe.after_read);
    FT_ASSERT(probe.after_write && probe.committed > 0U);
    FT_ASSERT(probe.exact());
    return (1);
}
