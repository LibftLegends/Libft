#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Analytics/analytics.hpp"
#include "../../Modules/CMA/CMA.hpp"
#include <memory>
#include <filesystem>
#include <cstring>

struct analytics_test_directory
{
    const char *path = "analytics_session_cases/output.jsonl";
    ft_bool owned = FT_FALSE;

    analytics_test_directory()
    {
        std::error_code error;
        owned = std::filesystem::create_directory("analytics_session_cases", error);
    }

    ~analytics_test_directory()
    {
        if (owned)
        {
            std::error_code error;
            std::remove(path);
            std::filesystem::remove("analytics_session_cases", error);
        }
    }
};

struct analytics_runtime_cleanup
{
    ~analytics_runtime_cleanup()
    {
        analytics_runtime_shutdown();
        analytics_runtime_set_sample_rate(1U);
    }
};

static uint64_t analytics_cases_now(void *context) noexcept
{
    return (*static_cast<uint64_t *>(context));
}

static void analytics_count_frame(const analytics_frame_statistics &, void *context)
{
    *static_cast<uint32_t *>(context) += 1U;
    return ;
}

static void analytics_count_trace(const analytics_trace_event &, void *context)
{
    *static_cast<uint32_t *>(context) += 1U;
    return ;
}

// AN-L5u
FT_TEST(test_analytics_destroy_never_initialized)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, session._initialised_state);
    return (1);
}

// AN-L5a
FT_TEST(test_analytics_destroy_repeated)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    return (1);
}

// AN-L6
FT_TEST(test_analytics_reuse_after_destroy)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(0U, session.get_export_queue_depth());
    FT_ASSERT_EQ(0U, session.get_active_frame_count());
    FT_ASSERT_EQ(FT_ERR_EMPTY, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(0U, region_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(0U, session.get_active_frame_count());
    return (1);
}

// AN-L7b
FT_TEST(test_analytics_runtime_reinstall)
{
    std::unique_ptr<analytics_session> previous(new analytics_session());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, previous->initialize());
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(previous.get()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    analytics_runtime_scope_token token = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_begin(analytics_runtime_region::CMA_MALLOC, &token));
    FT_ASSERT_EQ(FT_TRUE, token.active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_end(&token));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    return (1);
}

// AN-O1a
FT_TEST(test_analytics_last_region_preserved)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    uint32_t index = 0U;
    while (index < FT_ANALYTICS_MAX_REGIONS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
        FT_ASSERT_EQ(index, region_id);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.register_region("extra", "test", &region_id));
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_REGIONS - 1U, region_id);
    const char *name = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_name(region_id, &name));
    FT_ASSERT_EQ(0, ft_strcmp(name, "valid"));
    return (1);
}

// AN-O1b
FT_TEST(test_analytics_reject_excess_buffer_count)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    return (1);
}

// AN-O1c
FT_TEST(test_analytics_reject_excess_reserved_frame_exports)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.reserved_frame_exports = FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    return (1);
}

// AN-O1d
FT_TEST(test_analytics_reject_excess_reserved_trace_events)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.reserved_trace_events = FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    return (1);
}

// AN-O1e
FT_TEST(test_analytics_reject_excess_overflow_policy)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.overflow_policy = static_cast<analytics_overflow_policy>(3U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    return (1);
}

// AN-I1
FT_TEST(test_analytics_primary_open_rollback)
{
    analytics_test_directory directory;
    FT_ASSERT(directory.owned);
    analytics_session session;
    analytics_session_config configuration;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.output_path = directory.path;
    configuration.output_path = "analytics_session_cases/absent/output";
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-I2
FT_TEST(test_analytics_world_open_rollback)
{
    analytics_test_directory directory;
    FT_ASSERT(directory.owned);
    analytics_session session;
    analytics_session_config configuration;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.output_path = directory.path;
    configuration.world_output_path = "analytics_session_cases/absent/output";
    FT_ASSERT_EQ(FT_ERR_FILE_OPEN_FAILED, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(session._output_file == ft_nullptr);
    FT_ASSERT(session._world_output_file == ft_nullptr);
    FT_ASSERT(session._export_buffers == ft_nullptr);
    FT_ASSERT_EQ(0, std::remove(directory.path));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-SO-01
FT_TEST(test_analytics_null_default_config)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_default_session_config(ft_nullptr));
    return (1);
}

// AN-SO-02
FT_TEST(test_analytics_restore_all_default_fields)
{
    analytics_session_config configuration;
    uint64_t now = 100U;
    configuration.clock_callback = analytics_cases_now;
    configuration.clock_user_data = &now;
    configuration.output_path = "primary";
    configuration.world_output_path = "world";
    configuration.output_format = analytics_output_format::CSV;
    configuration.reserved_frame_exports = 1U;
    configuration.reserved_trace_events = 1U;
    configuration.trace_frame_interval = 2U;
    configuration.frame_export_interval = 2U;
    configuration.slow_frame_export_threshold_nanoseconds = 3U;
    configuration.buffer_count = 1U;
    configuration.overflow_policy = analytics_overflow_policy::FAIL_SESSION;
    configuration.start_exporter = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_default_session_config(&configuration));
    FT_ASSERT(configuration.output_path == ft_nullptr);
    FT_ASSERT(configuration.world_output_path == ft_nullptr);
    FT_ASSERT(configuration.output_format == analytics_output_format::NONE);
    FT_ASSERT(configuration.reserved_frame_exports == FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS);
    FT_ASSERT(configuration.reserved_trace_events == FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS);
    FT_ASSERT(configuration.trace_frame_interval == 1U);
    FT_ASSERT(configuration.frame_export_interval == 1U);
    FT_ASSERT(configuration.slow_frame_export_threshold_nanoseconds == 0U);
    FT_ASSERT(configuration.buffer_count == FT_ANALYTICS_EXPORT_BUFFER_COUNT);
    FT_ASSERT(configuration.overflow_policy == analytics_overflow_policy::DROP_NEW_WITH_COUNTER);
    FT_ASSERT(configuration.clock_callback == ft_nullptr);
    FT_ASSERT(configuration.clock_user_data == ft_nullptr);
    FT_ASSERT(configuration.start_exporter == FT_FALSE);
    return (1);
}

// AN-SO-03
FT_TEST(test_analytics_exact_max_buffers)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT, session._buffer_count);
    FT_ASSERT(cma_alloc_size(session._export_buffers) >= FT_ANALYTICS_MAX_EXPORT_BUFFER_COUNT * sizeof(*session._export_buffers));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-SO-04
FT_TEST(test_analytics_default_buffers)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(FT_ANALYTICS_EXPORT_BUFFER_COUNT, session._buffer_count);
    FT_ASSERT(cma_alloc_size(session._export_buffers) >= FT_ANALYTICS_EXPORT_BUFFER_COUNT * sizeof(*session._export_buffers));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}

// AN-SO-05
FT_TEST(test_analytics_default_frame_reserve)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = 2U;
    configuration.reserved_frame_exports = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t deliveries = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_export_callback(analytics_count_frame, &deliveries));
    analytics_frame_statistics frame = {};
    uint32_t index = 0U;
    while (index < FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
        index++;
    }
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS, session.get_active_frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(1U, session.get_active_frame_count());
    FT_ASSERT_EQ(1U, session.get_export_queue_depth());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_QUEUED_FRAME_EXPORTS + 1U, deliveries);
    return (1);
}

// AN-SO-06
FT_TEST(test_analytics_default_trace_reserve)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = 2U;
    configuration.reserved_frame_exports = 1U;
    configuration.reserved_trace_events = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t deliveries = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_trace_callback(analytics_count_trace, &deliveries));
    analytics_trace_event event = {};
    uint32_t index = 0U;
    while (index < FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_trace(event));
        index++;
    }
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS, session.get_active_trace_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_trace(event));
    FT_ASSERT_EQ(1U, session.get_active_trace_count());
    FT_ASSERT_EQ(1U, session.get_export_queue_depth());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_QUEUED_TRACE_EVENTS + 1U, deliveries);
    return (1);
}

// AN-SO-07
FT_TEST(test_analytics_default_trace_cadence)
{
    analytics_session session;
    analytics_session_config configuration;
    uint64_t now = 100U;
    configuration.clock_callback = analytics_cases_now;
    configuration.clock_user_data = &now;
    configuration.trace_frame_interval = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_scope(&session, region_id));
    now += 7U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_scope(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    FT_ASSERT_EQ(1U, session.get_active_trace_count());
    return (1);
}

// AN-SO-08
FT_TEST(test_analytics_default_frame_cadence)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.frame_export_interval = 0U;
    configuration.slow_frame_export_threshold_nanoseconds = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 3U;
    uint32_t deliveries = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_export_callback(analytics_count_frame, &deliveries));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(1U, deliveries);
    return (1);
}

// AN-SO-09
FT_TEST(test_analytics_unknown_format_rejected_before_open)
{
    analytics_test_directory directory;
    FT_ASSERT(directory.owned);
    analytics_session session;
    analytics_session_config configuration;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.output_path = directory.path;
    configuration.output_format = static_cast<analytics_output_format>(3U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.initialize(configuration));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, session._initialised_state);
    FT_ASSERT(!std::filesystem::exists(directory.path));
    return (1);
}

// AN-SO-10
FT_TEST(test_analytics_register_null_name)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.register_region(ft_nullptr, "test", &region_id));
    FT_ASSERT_EQ(UINT32_MAX, region_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(0U, region_id);
    return (1);
}

// AN-SO-11
FT_TEST(test_analytics_register_null_id)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.register_region("valid", "test", ft_nullptr));
    FT_ASSERT_EQ(UINT32_MAX, region_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(0U, region_id);
    return (1);
}

// AN-SO-12
FT_TEST(test_analytics_register_long_name)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    char text[FT_ANALYTICS_REGION_NAME_CAPACITY + 1U] = {};
    ft_memset(text, 65, sizeof(text) - 1U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.register_region(text, "test", &region_id));
    FT_ASSERT_EQ(UINT32_MAX, region_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(0U, region_id);
    return (1);
}

// AN-SO-13
FT_TEST(test_analytics_register_long_category)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    char text[FT_ANALYTICS_REGION_CATEGORY_CAPACITY + 1U] = {};
    ft_memset(text, 65, sizeof(text) - 1U);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.register_region("valid", text, &region_id));
    FT_ASSERT_EQ(UINT32_MAX, region_id);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(0U, region_id);
    return (1);
}

// AN-SO-14
FT_TEST(test_analytics_register_null_category)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    char label[] = "valid";
    const char *name = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region(label, ft_nullptr, &region_id));
    label[0] = 'x';
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_name(region_id, &name));
    FT_ASSERT_EQ(0, ft_strcmp("valid", name));
    return (1);
}

// AN-SO-15
FT_TEST(test_analytics_invalid_scope_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.record_scope(1U, 3U, 2U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-16
FT_TEST(test_analytics_batch_null_ids)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    const uint64_t inclusive[1] = {};
    const uint64_t exclusive[1] = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.record_scope_batch(ft_nullptr, inclusive, exclusive, 1U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-17
FT_TEST(test_analytics_batch_null_inclusive)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    const uint32_t ids[1] = {};
    const uint64_t exclusive[1] = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.record_scope_batch(ids, ft_nullptr, exclusive, 1U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-18
FT_TEST(test_analytics_batch_null_exclusive)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    const uint32_t ids[1] = {};
    const uint64_t inclusive[1] = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.record_scope_batch(ids, inclusive, ft_nullptr, 1U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-19
FT_TEST(test_analytics_batch_empty)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.record_scope_batch(ft_nullptr, ft_nullptr, ft_nullptr, 0U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-20
FT_TEST(test_analytics_batch_overflow)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    const uint32_t ids[FT_ANALYTICS_MAX_THREAD_EVENTS + 1U] = {};
    const uint64_t inclusive[FT_ANALYTICS_MAX_THREAD_EVENTS + 1U] = {};
    const uint64_t exclusive[FT_ANALYTICS_MAX_THREAD_EVENTS + 1U] = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.record_scope_batch(ids, inclusive, exclusive, FT_ANALYTICS_MAX_THREAD_EVENTS + 1U));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(0U, statistics.invocation_count);
    FT_ASSERT_EQ(0U, statistics.inclusive_nanoseconds);
    FT_ASSERT_EQ(0U, statistics.exclusive_nanoseconds);
    return (1);
}

// AN-SO-21
FT_TEST(test_analytics_unregistered_statistics)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_region_statistics statistics = {};
    statistics.invocation_count = 17U;
    statistics.maximum_nanoseconds = 101U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_statistics(1U, &statistics));
    FT_ASSERT_EQ(17U, statistics.invocation_count);
    FT_ASSERT_EQ(101U, statistics.maximum_nanoseconds);
    return (1);
}

// AN-SO-22
FT_TEST(test_analytics_unregistered_name)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    const char sentinel[] = "unchanged";
    const char *name = sentinel;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_name(1U, &name));
    FT_ASSERT(name == sentinel);
    return (1);
}

// AN-SO-23
FT_TEST(test_analytics_unregistered_percentile)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    uint64_t duration = 17U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_percentile(1U, 50U, &duration));
    FT_ASSERT_EQ(17U, duration);
    return (1);
}

// AN-SO-24
FT_TEST(test_analytics_empty_frame_preserves_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    frame.frame_number = 13U;
    FT_ASSERT_EQ(FT_ERR_EMPTY, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(13U, frame.frame_number);
    return (1);
}

// AN-SO-25
FT_TEST(test_analytics_clock_moves_backwards)
{
    analytics_session session;
    analytics_session_config configuration;
    uint64_t now = 100U;
    configuration.clock_callback = analytics_cases_now;
    configuration.clock_user_data = &now;
    configuration.reserved_frame_exports = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t deliveries = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_export_callback(analytics_count_frame, &deliveries));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(1U, session.get_export_queue_depth());
    now = 99U;
    FT_ASSERT_EQ(0U, session.get_oldest_export_queue_age_nanoseconds());
    FT_ASSERT_EQ(1U, session.get_export_queue_depth());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(2U, deliveries);
    return (1);
}

// AN-SO-26
FT_TEST(test_analytics_runtime_zero_rate)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_set_sample_rate(0U));
    analytics_runtime_scope_token token = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_begin(analytics_runtime_region::CMA_MALLOC, &token));
    FT_ASSERT_EQ(FT_TRUE, token.active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_end(&token));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_begin(analytics_runtime_region::CMA_MALLOC, &token));
    FT_ASSERT_EQ(FT_TRUE, token.active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_end(&token));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    return (1);
}

// AN-SO-27
FT_TEST(test_analytics_runtime_invalid_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    analytics_runtime_scope_token token = {};
    token.session = &session;
    token.active = FT_TRUE;
    token.runtime_scope_registered = FT_TRUE;
    token.start_nanoseconds = 1U;
    token.region_id = 5U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_scope_begin(analytics_runtime_region::COUNT, &token));
    FT_ASSERT(token.session == ft_nullptr);
    FT_ASSERT_EQ(FT_FALSE, token.active);
    FT_ASSERT_EQ(FT_FALSE, token.runtime_scope_registered);
    FT_ASSERT_EQ(0U, token.region_id);
    FT_ASSERT_EQ(0U, token.start_nanoseconds);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    return (1);
}

// AN-SO-28
FT_TEST(test_analytics_null_runtime_end)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_scope_end(ft_nullptr));
    return (1);
}

// AN-SO-29
FT_TEST(test_analytics_null_time_output)
{
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_now_nanoseconds(ft_nullptr));
    return (1);
}

// AN-SO-30
FT_TEST(test_analytics_end_frame_with_open_scope)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_scope(&session, region_id));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, analytics_end_frame(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_scope(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    return (1);
}

// AN-SO-31
FT_TEST(test_analytics_end_thread_frame_with_open_scope)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_scope(&session, region_id));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, analytics_end_thread_frame(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_scope(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_thread_frame(&session));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    return (1);
}

// AN-SO-32
FT_TEST(test_analytics_zero_flow)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_flow_token token = {ft_nullptr, 61U, 19U, 128U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_begin_flow(&session, 0U, 0U, &token));
    FT_ASSERT(token.session == ft_nullptr);
    FT_ASSERT_EQ(61U, token.flow_id);
    FT_ASSERT_EQ(19U, token.region_id);
    FT_ASSERT_EQ(128U, token.start_nanoseconds);
    FT_ASSERT_EQ(FT_TRUE, token.world_active);
    return (1);
}

// AN-SO-33
FT_TEST(test_analytics_unknown_flow_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_flow_token token = {ft_nullptr, 61U, 19U, 128U, FT_TRUE};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_begin_flow(&session, 7U, 1U, &token));
    FT_ASSERT(token.session == ft_nullptr);
    FT_ASSERT_EQ(61U, token.flow_id);
    FT_ASSERT_EQ(19U, token.region_id);
    FT_ASSERT_EQ(128U, token.start_nanoseconds);
    FT_ASSERT_EQ(FT_TRUE, token.world_active);
    return (1);
}

// AN-SO-34
FT_TEST(test_analytics_single_buffer_flush)
{
    analytics_session session;
    analytics_session_config configuration;
    configuration.buffer_count = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    uint32_t deliveries = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_export_callback(analytics_count_frame, &deliveries));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(1U, deliveries);
    FT_ASSERT_EQ(0U, session.get_active_frame_count());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(2U, deliveries);
    return (1);
}

// AN-SO-35
FT_TEST(test_analytics_single_buffer_worker_shutdown)
{
    analytics_test_directory directory;
    FT_ASSERT(directory.owned);
    analytics_session session;
    analytics_session_config configuration;
    configuration.output_format = analytics_output_format::JSONL;
    configuration.output_path = directory.path;
    configuration.buffer_count = 1U;
    configuration.start_exporter = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    analytics_frame_statistics frame = {};
    frame.frame_number = 712U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    std::FILE *input = std::fopen(directory.path, "rb");
    FT_ASSERT(input != ft_nullptr);
    char record[512] = {};
    const ft_size_t length = std::fread(record, 1U, sizeof(record) - 1U, input);
    FT_ASSERT_EQ(0, std::fclose(input));
    FT_ASSERT(length > 0U);
    FT_ASSERT(ft_strstr(record, "\"frame\":712,") != ft_nullptr);
    FT_ASSERT_EQ('\n', record[length - 1U]);
    return (1);
}

// AN-SO-36
FT_TEST(test_analytics_runtime_no_partial_registration)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    uint32_t region_id = UINT32_MAX;
    uint32_t index = 0U;
    while (index < FT_ANALYTICS_MAX_REGIONS - 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
        FT_ASSERT_EQ(index, region_id);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_REGIONS - 2U, region_id);
    return (1);
}

// AN-SO-37
FT_TEST(test_analytics_runtime_retry_another_session)
{
    std::unique_ptr<analytics_session> previous(new analytics_session());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, previous->initialize());
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    uint32_t region_id = UINT32_MAX;
    uint32_t index = 0U;
    while (index < FT_ANALYTICS_MAX_REGIONS - 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
        FT_ASSERT_EQ(index, region_id);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(previous.get()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(previous.get(), 1U));
    analytics_runtime_scope_token token = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_begin(analytics_runtime_region::CMA_MALLOC, &token));
    FT_ASSERT_EQ(FT_TRUE, token.active);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_end(&token));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(previous.get()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, previous->get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    return (1);
}

// AN-SO-38
FT_TEST(test_analytics_null_statistics_result)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_statistics(0U, ft_nullptr));
    return (1);
}

// AN-SO-39
FT_TEST(test_analytics_null_name_result)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_name(0U, ft_nullptr));
    return (1);
}

// AN-SO-40
FT_TEST(test_analytics_null_percentile_result)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.record_scope(0U, 3U, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_region_percentile(0U, 50U, ft_nullptr));
    return (1);
}

// AN-SO-41
FT_TEST(test_analytics_null_frame_result)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, session.get_latest_frame(ft_nullptr));
    return (1);
}

// AN-SO-42
FT_TEST(test_analytics_runtime_null_registration)
{
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_register_regions(ft_nullptr));
    return (1);
}

// AN-SO-43
FT_TEST(test_analytics_runtime_null_token)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_runtime_scope_begin(analytics_runtime_region::CMA_MALLOC, ft_nullptr));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    return (1);
}

// AN-SO-44
FT_TEST(test_analytics_runtime_sample_pair)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_runtime_cleanup cleanup;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_register_regions(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_set_sample_rate(2U));
    analytics_runtime_scope_token token = {};
    uint32_t attempts = 0U;
    uint32_t admitted = 0U;
    while (attempts < 2U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_begin(
            analytics_runtime_region::CMA_MALLOC, &token));
        if (token.active)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_scope_end(&token));
            admitted++;
        }
        attempts++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    FT_ASSERT_EQ(1U, admitted);
    return (1);
}

// AN-SO-45
FT_TEST(test_analytics_duplicate_begin_preserves_frame)
{
    analytics_session session;
    analytics_session_config configuration;
    uint64_t now = 100U;
    configuration.clock_callback = analytics_cases_now;
    configuration.clock_user_data = &now;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    now = 120U;
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, analytics_begin_frame(&session, 52U));
    now = 149U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(1U, frame.frame_number);
    FT_ASSERT_EQ(49U, frame.duration_nanoseconds);
    return (1);
}

// AN-SO-46
FT_TEST(test_analytics_scope_exact_depth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    uint32_t depth = 0U;
    while (depth < FT_ANALYTICS_MAX_SCOPE_DEPTH)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_scope(&session, region_id));
        depth++;
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, analytics_begin_scope(&session, region_id));
    while (depth > 0U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_scope(&session));
        depth--;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(0U, &statistics));
    FT_ASSERT_EQ(FT_ANALYTICS_MAX_SCOPE_DEPTH, statistics.invocation_count);
    return (1);
}

// AN-SO-47
FT_TEST(test_analytics_end_at_empty_scope_stack)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 1U));
    FT_ASSERT_EQ(FT_ERR_INVALID_STATE, analytics_end_scope_at(&session, session.now_nanoseconds()));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(0U, frame.completed_scope_count);
    return (1);
}

// AN-SO-48
FT_TEST(test_analytics_thread_session_capacity_retry)
{
    std::unique_ptr<analytics_session[]> sessions(new analytics_session[5]);
    uint32_t index = 0U;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, sessions[index].initialize());
        index++;
    }
    int32_t started[4] = {};
    int32_t finished[5] = {};
    int32_t overflow = FT_ERR_SUCCESS;
    int32_t retry = FT_ERR_INVALID_STATE;
    std::thread worker([&]()
    {
        uint32_t slot = 0U;
        while (slot < 4U)
        {
            started[slot] = analytics_begin_frame(&sessions[slot], 1U);
            slot++;
        }
        overflow = analytics_begin_frame(&sessions[4], 1U);
        finished[0] = analytics_end_thread_frame(&sessions[0]);
        retry = analytics_begin_frame(&sessions[4], 2U);
        slot = 1U;
        while (slot < 5U)
        {
            finished[slot] = analytics_end_thread_frame(&sessions[slot]);
            slot++;
        }
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_FULL, overflow);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    index = 0U;
    while (index < 4U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, started[index]);
        FT_ASSERT_EQ(FT_ERR_SUCCESS, finished[index]);
        index++;
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, finished[4]);
    return (1);
}

struct analytics_single_buffer_probe
{
    analytics_session *session;
    int32_t frame_result;
    int32_t trace_result;
    int32_t nested_flush;
    uint32_t calls;
};

static void analytics_reentrant_writer(const analytics_frame_statistics &frame,
    void *context)
{
    auto *probe = static_cast<analytics_single_buffer_probe *>(context);
    analytics_trace_event event = {};

    probe->calls++;
    if (probe->calls == 1U)
    {
        probe->frame_result = probe->session->publish_frame(frame);
        probe->trace_result = probe->session->publish_trace(event);
        probe->nested_flush = probe->session->flush_exports();
    }
    return ;
}

FT_TEST(test_analytics_one_buffer_callback_cannot_overwrite_drain)
{
    analytics_session session;
    analytics_session_config configuration;
    analytics_single_buffer_probe probe = {};
    analytics_frame_statistics frame = {};
    analytics_trace_event event = {};
    uint32_t traces = 0U;

    configuration.buffer_count = 1U;
    probe.session = &session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_export_callback(analytics_reentrant_writer, &probe));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.set_trace_callback(analytics_count_trace, &traces));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_frame(frame));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(1U, probe.calls);
    FT_ASSERT_EQ(FT_ERR_FULL, probe.frame_result);
    FT_ASSERT_EQ(FT_ERR_FULL, probe.trace_result);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, probe.nested_flush);
    FT_ASSERT_EQ(1U, session.get_dropped_frame_export_count());
    FT_ASSERT_EQ(1U, session.get_dropped_trace_count());
    FT_ASSERT_EQ(0U, traces);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.publish_trace(event));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.flush_exports());
    FT_ASSERT_EQ(1U, traces);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    return (1);
}
