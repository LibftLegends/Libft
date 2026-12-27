#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Analytics/analytics.hpp"

static uint64_t analytics_guard_clock(void *user_data) noexcept
{
    uint32_t *calls = static_cast<uint32_t *>(user_data);
    *calls += 1U;
    return (77U);
}

static void analytics_guard_frame(const analytics_frame_statistics &, void *)
{
    return ;
}

static void analytics_guard_trace(const analytics_trace_event &, void *)
{
    return ;
}

// AN-SL-R01-U
FT_TEST(test_analytics_start_exporter_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.start_exporter();
        return ;
    }));
    return (1);
}

// AN-SL-R02-U
FT_TEST(test_analytics_set_world_active_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_world_active(FT_TRUE);
        return ;
    }));
    return (1);
}

// AN-SL-R03-U
FT_TEST(test_analytics_register_region_fresh)
{
    analytics_session session;
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.register_region("valid", "test", &region_id);
        return ;
    }));
    return (1);
}

// AN-SL-R04-U
FT_TEST(test_analytics_set_export_callback_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_export_callback(analytics_guard_frame, ft_nullptr);
        return ;
    }));
    return (1);
}

// AN-SL-R05-U
FT_TEST(test_analytics_set_trace_callback_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_trace_callback(analytics_guard_trace, ft_nullptr);
        return ;
    }));
    return (1);
}

// AN-SL-R06-U
FT_TEST(test_analytics_set_enabled_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_enabled(FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R07-U
FT_TEST(test_analytics_record_scope_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.record_scope(0U, 1U, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-R08-U
FT_TEST(test_analytics_record_scope_batch_fresh)
{
    analytics_session session;
    const uint32_t ids[] = {0U};
    const uint64_t inclusive[] = {1U};
    const uint64_t exclusive[] = {1U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.record_scope_batch(ids, inclusive, exclusive, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-R09-U
FT_TEST(test_analytics_note_dropped_scope_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.note_dropped_scope();
        return ;
    }));
    return (1);
}

// AN-SL-R10-U
FT_TEST(test_analytics_get_region_statistics_fresh)
{
    analytics_session session;
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_statistics(0U, &statistics);
        return ;
    }));
    return (1);
}

// AN-SL-R11-U
FT_TEST(test_analytics_get_region_name_fresh)
{
    analytics_session session;
    const char *name = ft_nullptr;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_name(0U, &name);
        return ;
    }));
    return (1);
}

// AN-SL-R12-U
FT_TEST(test_analytics_get_region_percentile_fresh)
{
    analytics_session session;
    uint64_t nanoseconds = 0U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_percentile(0U, 50U, &nanoseconds);
        return ;
    }));
    return (1);
}

// AN-SL-R13-U
FT_TEST(test_analytics_publish_frame_fresh)
{
    analytics_session session;
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_frame(frame);
        return ;
    }));
    return (1);
}

// AN-SL-R14-U
FT_TEST(test_analytics_publish_frame_explicit_fresh)
{
    analytics_session session;
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_frame(frame, FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R15-U
FT_TEST(test_analytics_get_latest_frame_fresh)
{
    analytics_session session;
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_latest_frame(&frame);
        return ;
    }));
    return (1);
}

// AN-SL-R16-U
FT_TEST(test_analytics_publish_trace_fresh)
{
    analytics_session session;
    analytics_trace_event event = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_trace(event);
        return ;
    }));
    return (1);
}

// AN-SL-R17-U
FT_TEST(test_analytics_publish_trace_explicit_fresh)
{
    analytics_session session;
    analytics_trace_event event = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_trace(event, FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R18-U
FT_TEST(test_analytics_flush_exports_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.flush_exports();
        return ;
    }));
    return (1);
}

// AN-SL-P01-U
FT_TEST(test_analytics_runtime_register_regions_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_runtime_register_regions(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P02-U
FT_TEST(test_analytics_begin_frame_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_frame(&session, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P03-U
FT_TEST(test_analytics_end_frame_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_frame(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P04-U
FT_TEST(test_analytics_end_thread_frame_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_thread_frame(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P05-U
FT_TEST(test_analytics_begin_scope_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_scope(&session, 0U);
        return ;
    }));
    return (1);
}

// AN-SL-P06-U
FT_TEST(test_analytics_begin_scope_at_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_scope_at(&session, 0U, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P07-U
FT_TEST(test_analytics_end_scope_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_scope(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P08-U
FT_TEST(test_analytics_end_scope_at_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_scope_at(&session, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P09-U
FT_TEST(test_analytics_begin_flow_fresh)
{
    analytics_session session;
    analytics_flow_token token = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_flow(&session, 1U, 0U, &token);
        return ;
    }));
    return (1);
}

// AN-LA-EFJ-U
FT_TEST(test_analytics_frame_json_fresh_session)
{
    analytics_session session;
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_json(session, frame, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O01-U
FT_TEST(test_analytics_frame_json_fresh_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_json(session, frame, &output);
        return ;
    }));
    return (1);
}

// AN-LA-ETJ-U
FT_TEST(test_analytics_trace_json_fresh_session)
{
    analytics_session session;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_trace_json(session, ft_nullptr, 0U, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O02-U
FT_TEST(test_analytics_trace_json_fresh_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_trace_json(session, ft_nullptr, 0U, &output);
        return ;
    }));
    return (1);
}

// AN-LA-EFC-U
FT_TEST(test_analytics_frame_csv_fresh_session)
{
    analytics_session session;
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_csv(session, frame, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O03-U
FT_TEST(test_analytics_frame_csv_fresh_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_csv(session, frame, &output);
        return ;
    }));
    return (1);
}

// AN-SL-C01-U
FT_TEST(test_analytics_clock_fresh)
{
    analytics_session session;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.now_nanoseconds();
        return ;
    }));
    return (1);
}

// AN-SL-R01-D
FT_TEST(test_analytics_start_exporter_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.start_exporter();
        return ;
    }));
    return (1);
}

// AN-SL-R02-D
FT_TEST(test_analytics_set_world_active_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_world_active(FT_TRUE);
        return ;
    }));
    return (1);
}

// AN-SL-R03-D
FT_TEST(test_analytics_register_region_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.register_region("valid", "test", &region_id);
        return ;
    }));
    return (1);
}

// AN-SL-R04-D
FT_TEST(test_analytics_set_export_callback_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_export_callback(analytics_guard_frame, ft_nullptr);
        return ;
    }));
    return (1);
}

// AN-SL-R05-D
FT_TEST(test_analytics_set_trace_callback_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_trace_callback(analytics_guard_trace, ft_nullptr);
        return ;
    }));
    return (1);
}

// AN-SL-R06-D
FT_TEST(test_analytics_set_enabled_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.set_enabled(FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R07-D
FT_TEST(test_analytics_record_scope_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.record_scope(0U, 1U, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-R08-D
FT_TEST(test_analytics_record_scope_batch_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    const uint32_t ids[] = {0U};
    const uint64_t inclusive[] = {1U};
    const uint64_t exclusive[] = {1U};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.record_scope_batch(ids, inclusive, exclusive, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-R09-D
FT_TEST(test_analytics_note_dropped_scope_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.note_dropped_scope();
        return ;
    }));
    return (1);
}

// AN-SL-R10-D
FT_TEST(test_analytics_get_region_statistics_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_statistics(0U, &statistics);
        return ;
    }));
    return (1);
}

// AN-SL-R11-D
FT_TEST(test_analytics_get_region_name_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    const char *name = ft_nullptr;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_name(0U, &name);
        return ;
    }));
    return (1);
}

// AN-SL-R12-D
FT_TEST(test_analytics_get_region_percentile_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    uint64_t nanoseconds = 0U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_region_percentile(0U, 50U, &nanoseconds);
        return ;
    }));
    return (1);
}

// AN-SL-R13-D
FT_TEST(test_analytics_publish_frame_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_frame(frame);
        return ;
    }));
    return (1);
}

// AN-SL-R14-D
FT_TEST(test_analytics_publish_frame_explicit_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_frame(frame, FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R15-D
FT_TEST(test_analytics_get_latest_frame_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.get_latest_frame(&frame);
        return ;
    }));
    return (1);
}

// AN-SL-R16-D
FT_TEST(test_analytics_publish_trace_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_trace_event event = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_trace(event);
        return ;
    }));
    return (1);
}

// AN-SL-R17-D
FT_TEST(test_analytics_publish_trace_explicit_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_trace_event event = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.publish_trace(event, FT_FALSE);
        return ;
    }));
    return (1);
}

// AN-SL-R18-D
FT_TEST(test_analytics_flush_exports_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.flush_exports();
        return ;
    }));
    return (1);
}

// AN-SL-P01-D
FT_TEST(test_analytics_runtime_register_regions_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_runtime_shutdown());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_runtime_register_regions(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P02-D
FT_TEST(test_analytics_begin_frame_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_frame(&session, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P03-D
FT_TEST(test_analytics_end_frame_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_frame(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P04-D
FT_TEST(test_analytics_end_thread_frame_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_thread_frame(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P05-D
FT_TEST(test_analytics_begin_scope_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_scope(&session, 0U);
        return ;
    }));
    return (1);
}

// AN-SL-P06-D
FT_TEST(test_analytics_begin_scope_at_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_scope_at(&session, 0U, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P07-D
FT_TEST(test_analytics_end_scope_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_scope(&session);
        return ;
    }));
    return (1);
}

// AN-SL-P08-D
FT_TEST(test_analytics_end_scope_at_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_end_scope_at(&session, 1U);
        return ;
    }));
    return (1);
}

// AN-SL-P09-D
FT_TEST(test_analytics_begin_flow_destroyed)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_flow_token token = {};
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_begin_flow(&session, 1U, 0U, &token);
        return ;
    }));
    return (1);
}

// AN-LA-EFJ-D
FT_TEST(test_analytics_frame_json_destroyed_session)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_json(session, frame, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O01-D
FT_TEST(test_analytics_frame_json_destroyed_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_json(session, frame, &output);
        return ;
    }));
    return (1);
}

// AN-LA-ETJ-D
FT_TEST(test_analytics_trace_json_destroyed_session)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_trace_json(session, ft_nullptr, 0U, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O02-D
FT_TEST(test_analytics_trace_json_destroyed_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_trace_json(session, ft_nullptr, 0U, &output);
        return ;
    }));
    return (1);
}

// AN-LA-EFC-D
FT_TEST(test_analytics_frame_csv_destroyed_session)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserved"));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_csv(session, frame, &output);
        return ;
    }));
    FT_ASSERT(output == "preserved");
    return (1);
}

// AN-SL-O03-D
FT_TEST(test_analytics_frame_csv_destroyed_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)analytics_export_frame_csv(session, frame, &output);
        return ;
    }));
    return (1);
}

// AN-SL-C01-D
FT_TEST(test_analytics_clock_destroyed)
{
    analytics_session session;
    analytics_session_config configuration;
    uint32_t calls = 0U;
    configuration.clock_callback = analytics_guard_clock;
    configuration.clock_user_data = &calls;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize(configuration));
    FT_ASSERT_EQ(77U, session.now_nanoseconds());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.destroy());
    calls = 0U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.now_nanoseconds();
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// AN-SL-I01
FT_TEST(test_analytics_double_initialize)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.initialize();
        return ;
    }));
    return (1);
}

// AN-SL-I02
FT_TEST(test_analytics_double_initialize_config)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_session_config configuration;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)session.initialize(configuration);
        return ;
    }));
    return (1);
}
