#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Analytics/analytics.hpp"
#include "../../Modules/Analytics/analytics_test_io.hpp"
#include "test_cma_failure_injection.hpp"
#include <filesystem>
#include <cstring>

struct analytics_stream_case
{
    const char *path = "analytics_io_cases/main";
    const char *world_path = "analytics_io_cases/world";
    analytics_session *session = ft_nullptr;
    std::FILE *selected = ft_nullptr;
    std::FILE *fail_flush = ft_nullptr;
    std::FILE *fail_close = ft_nullptr;
    uint32_t primary_closes = 0U;
    uint32_t world_closes = 0U;
    uint32_t primary_flushes = 0U;
    uint32_t world_flushes = 0U;
    uint32_t failures = 0U;
    uint32_t writes = 0U;
    uint32_t stop_at = 0U;
    const char *start = ft_nullptr;
    ft_size_t expected = 0U;
    ft_size_t progress = 0U;
    ft_bool valid = FT_TRUE;
    ft_bool owned = FT_FALSE;
    static thread_local analytics_stream_case *active;

    static ft_size_t write(const char *data, ft_size_t count, std::FILE *stream)
    {
        analytics_stream_case &probe = *active;
        if (probe.writes == 0U)
            probe.start = data;
        probe.writes++;
        if (probe.selected != stream || data != probe.start + probe.progress
            || count == 0U || count != probe.expected - probe.progress)
        {
            probe.valid = FT_FALSE;
            return (0U);
        }
        if (probe.writes == probe.stop_at)
        {
            probe.failures++;
            return (0U);
        }
        ft_size_t length = count;
        if (length > 7U)
            length = 7U;
        const ft_size_t written = std::fwrite(data, 1U, length, stream);
        probe.progress += written;
        return (written);
    }

    static int32_t flush(std::FILE *stream)
    {
        analytics_stream_case &probe = *active;
        if (stream == probe.session->_output_file)
            probe.primary_flushes++;
        else if (stream == probe.session->_world_output_file)
            probe.world_flushes++;
        else
            probe.valid = FT_FALSE;
        const int32_t result = std::fflush(stream);
        if (result != 0)
            probe.valid = FT_FALSE;
        if (stream == probe.fail_flush)
        {
            probe.failures++;
            return (EOF);
        }
        return (result);
    }

    static int32_t close(std::FILE *stream)
    {
        analytics_stream_case &probe = *active;
        const ft_bool selected_close = stream == probe.fail_close;
        if (stream == probe.session->_output_file)
            probe.primary_closes++;
        else if (stream == probe.session->_world_output_file)
            probe.world_closes++;
        else
            probe.valid = FT_FALSE;
        const int32_t result = std::fclose(stream);
        if (result != 0)
            probe.valid = FT_FALSE;
        if (selected_close)
        {
            probe.failures++;
            return (EOF);
        }
        return (result);
    }

    analytics_stream_case()
    {
        std::error_code error;
        owned = std::filesystem::create_directory("analytics_io_cases", error);
        active = this;
        analytics_io = {};
        analytics_io.flush = flush;
        analytics_io.close = close;
    }

    ~analytics_stream_case()
    {
        analytics_io = {};
        active = ft_nullptr;
        if (owned)
        {
            std::error_code error;
            std::remove(path);
            std::remove(world_path);
            std::filesystem::remove("analytics_io_cases", error);
        }
    }
};

thread_local analytics_stream_case *analytics_stream_case::active = ft_nullptr;

struct analytics_serialization_fault : test_cma_failure_controller
{
    std::thread::id producer = std::this_thread::get_id();
    cma_backend_allocate_function original = ft_nullptr;
    ft_bool worker_only = FT_FALSE;
    ft_bool worker_hit = FT_FALSE;

    static void *allocate(ft_size_t size, void *context)
    {
        auto *controller = static_cast<test_cma_failure_controller *>(context);
        auto *probe = static_cast<analytics_serialization_fault *>(controller);
        const ft_bool worker = std::this_thread::get_id() != probe->producer;
        if (worker == probe->worker_only && size == 257U && probe->denied_size == 0U)
        {
            probe->worker_hit = worker;
            probe->denied_size = size;
            return (ft_nullptr);
        }
        return (probe->original(size, context));
    }

    ~analytics_serialization_fault()
    {
        test_cma_failure_controller_destroy(*this);
    }
};

// AN-IO-01
FT_TEST(test_analytics_io_primary_zero)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    probe.expected = output.size() + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame, FT_FALSE));
    probe.selected = session._output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 1U;
    FT_ASSERT_EQ(FT_ERR_IO, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_IO, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(probe.stop_at, probe.writes);
    FT_ASSERT_EQ(0U, probe.progress);
    return (1);
}

// AN-IO-02
FT_TEST(test_analytics_io_csv_short_progress)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.output_format = analytics_output_format::CSV;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    frame.breakdown_count = 1U;
    frame.breakdown[0].invocation_count = 3U;
    const char expected[] = "frame,region_id,invocations,inclusive_ns,exclusive_ns\n45,0,3,0,0\n";
    probe.expected = sizeof(expected) - 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame, FT_FALSE));
    probe.selected = session._output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT(probe.writes > 1U);
    FT_ASSERT_EQ(probe.expected, probe.progress);
    std::FILE *input = std::fopen(probe.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[512] = {};
    const ft_size_t length = std::fread(bytes, 1U, sizeof(bytes) - 1U, input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT_EQ(sizeof(expected) - 1U, length);
    FT_ASSERT_EQ(0, std::memcmp(expected, bytes, length));
    return (1);
}

// AN-IO-03
FT_TEST(test_analytics_io_zero_after_progress)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    probe.expected = output.size() + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame, FT_FALSE));
    probe.selected = session._output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 2U;
    FT_ASSERT_EQ(FT_ERR_IO, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_IO, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(probe.stop_at, probe.writes);
    FT_ASSERT_EQ(7U, probe.progress);
    std::FILE *input = std::fopen(probe.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[512] = {};
    const ft_size_t length = std::fread(bytes, 1U, sizeof(bytes) - 1U, input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT_EQ(7U, length);
    FT_ASSERT_EQ(0, std::memcmp(output.c_str(), bytes, length));
    return (1);
}

// AN-IO-04
FT_TEST(test_analytics_io_world_frame_zero)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    probe.expected = output.size() + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame, FT_TRUE));
    probe.selected = session._world_output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 1U;
    FT_ASSERT_EQ(FT_ERR_IO, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_IO, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(probe.stop_at, probe.writes);
    FT_ASSERT_EQ(0U, probe.progress);
    return (1);
}

// AN-IO-05
FT_TEST(test_analytics_io_primary_trace_zero)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_trace_event event = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_trace_json(session, &event, 1U, &output));
    probe.expected = output.size() + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_trace(event, FT_FALSE));
    probe.selected = session._output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 1U;
    FT_ASSERT_EQ(FT_ERR_IO, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_IO, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(probe.stop_at, probe.writes);
    FT_ASSERT_EQ(0U, probe.progress);
    return (1);
}

// AN-IO-06
FT_TEST(test_analytics_io_world_trace_zero)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_trace_event event = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_trace_json(session, &event, 1U, &output));
    probe.expected = output.size() + 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_trace(event, FT_TRUE));
    probe.selected = session._world_output_file;
    analytics_io.write = analytics_stream_case::write;
    probe.stop_at = 1U;
    FT_ASSERT_EQ(FT_ERR_IO, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_IO, session.get_export_error());
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(probe.stop_at, probe.writes);
    FT_ASSERT_EQ(0U, probe.progress);
    return (1);
}

// AN-IO-07
FT_TEST(test_analytics_io_worker_reports_memory)
{
    analytics_serialization_fault fault = {};
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    fault.worker_only = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(fault));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(fault));
    fault.original = fault.hooks.allocate;
    fault.hooks.allocate = analytics_serialization_fault::allocate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&fault.hooks));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start_exporter());
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    const int32_t result = session.destroy();
    FT_ASSERT_EQ(FT_TRUE, fault.worker_hit);
    FT_ASSERT_EQ(257U, fault.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, session.get_export_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(0U, fault.allocation_slots);
    return (1);
}

// AN-IO-08
FT_TEST(test_analytics_io_primary_flush)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    probe.fail_flush = session._output_file;
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(1U, probe.primary_flushes);
    FT_ASSERT_EQ(1U, probe.world_flushes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-IO-09
FT_TEST(test_analytics_io_primary_close)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    probe.fail_close = session._output_file;
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(1U, probe.primary_flushes);
    FT_ASSERT_EQ(1U, probe.world_flushes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-IO-10
FT_TEST(test_analytics_io_world_flush)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    probe.fail_flush = session._world_output_file;
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(1U, probe.primary_flushes);
    FT_ASSERT_EQ(1U, probe.world_flushes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-IO-11
FT_TEST(test_analytics_io_world_close)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    probe.fail_close = session._world_output_file;
    FT_ASSERT_EQ(FT_ERR_IO, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(1U, probe.primary_flushes);
    FT_ASSERT_EQ(1U, probe.world_flushes);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-IO-12
FT_TEST(test_analytics_io_auto_start_failure)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    configuration.start_exporter = FT_TRUE;
    analytics_io.fail_worker_start = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, session.initialize(configuration));
    FT_ASSERT_EQ(1U, analytics_io.worker_attempts);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    return (1);
}

// AN-IO-13
FT_TEST(test_analytics_io_explicit_start_retry)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_io.fail_worker_start = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, session.start_exporter());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, session._initialised_state);
    FT_ASSERT(session._output_file != ft_nullptr);
    FT_ASSERT(session._world_output_file != ft_nullptr);
    FT_ASSERT_EQ(0U, probe.primary_closes);
    FT_ASSERT_EQ(0U, probe.world_closes);
    analytics_io.fail_worker_start = FT_FALSE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start_exporter());
    FT_ASSERT_EQ(2U, analytics_io.worker_attempts);
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    std::FILE *input = std::fopen(probe.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[512] = {};
    const ft_size_t length = std::fread(bytes, 1U, sizeof(bytes) - 1U, input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT(length > 0U);
    FT_ASSERT(ft_strstr(bytes, "\"frame\":45,") != ft_nullptr);
    return (1);
}

// AN-IO-14
FT_TEST(test_analytics_io_no_file)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, session.start_exporter());
    FT_ASSERT(!session._export_thread.joinable());
    return (1);
}

// AN-IO-15
FT_TEST(test_analytics_io_duplicate_worker)
{
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.start_exporter());
    FT_ASSERT_EQ(FT_ERR_ALREADY_INITIALISED, session.start_exporter());
    FT_ASSERT_EQ(1U, analytics_io.worker_attempts);
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    std::FILE *input = std::fopen(probe.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char bytes[512] = {};
    const ft_size_t length = std::fread(bytes, 1U, sizeof(bytes) - 1U, input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT(length > 0U);
    FT_ASSERT(ft_strstr(bytes, "\"frame\":45,") != ft_nullptr);
    return (1);
}

// AN-IO-16
FT_TEST(test_analytics_io_first_error_before_flush)
{
    analytics_serialization_fault fault = {};
    analytics_stream_case probe;
    FT_ASSERT(probe.owned);
    analytics_session session;
    probe.session = &session;
    analytics_session_config configuration;
    configuration.output_path = probe.path;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.world_output_path = probe.world_path;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 45U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(fault));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(fault));
    fault.original = fault.hooks.allocate;
    fault.hooks.allocate = analytics_serialization_fault::allocate;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, cma_set_backend(&fault.hooks));
    probe.fail_flush = session._output_file;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, session.destroy());
    FT_ASSERT_EQ(257U, fault.denied_size);
    FT_ASSERT_EQ(1U, probe.failures);
    FT_ASSERT_EQ(0U, fault.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(1U, probe.primary_closes);
    FT_ASSERT_EQ(1U, probe.world_closes);
    FT_ASSERT(probe.valid);
    return (1);
}
