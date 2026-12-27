#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/Analytics/analytics.hpp"
#include "test_cma_failure_injection.hpp"

struct analytics_temporary_allocations
{
    test_cma_failure_controller controller = {};

    ~analytics_temporary_allocations()
    {
        test_cma_failure_controller_destroy(controller);
    }
};

// AN-EX-01
FT_TEST(test_analytics_export_frame_json_null_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_json(session, frame, ft_nullptr));
    return (1);
}

// AN-EX-02
FT_TEST(test_analytics_export_frame_csv_null_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_csv(session, frame, ft_nullptr));
    return (1);
}

// AN-EX-03
FT_TEST(test_analytics_export_trace_json_null_output)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    analytics_trace_event event = {};
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_trace_json(session, &event, 1U, ft_nullptr));
    return (1);
}

// AN-EX-04
FT_TEST(test_analytics_export_json_oversize_breakdown)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = FT_ANALYTICS_MAX_FRAME_BREAKDOWN + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-05
FT_TEST(test_analytics_export_csv_oversize_breakdown)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = FT_ANALYTICS_MAX_FRAME_BREAKDOWN + 1U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-06
FT_TEST(test_analytics_export_null_events_nonempty)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_trace_json(session, ft_nullptr, 1U, &output));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-07
FT_TEST(test_analytics_export_null_events_empty)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_trace_json(session, ft_nullptr, 0U, &output));
    FT_ASSERT(output == "[]");
    return (1);
}

// AN-EX-08
FT_TEST(test_analytics_export_json_empty_frame)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT(output == "{\"frame\":0,\"duration_ns\":0,\"mean_duration_ns\":0,"
        "\"p95_duration_ns\":0,\"p99_duration_ns\":0,\"uninstrumented_ns\":0,"
        "\"dropped_scopes_total\":0,\"dropped_breakdown_count\":0,\"breakdown\":[]}");
    return (1);
}

// AN-EX-09
FT_TEST(test_analytics_export_csv_header_only)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT(output == "frame,region_id,invocations,inclusive_ns,exclusive_ns\n");
    return (1);
}

// AN-EX-11
FT_TEST(test_analytics_export_json_bad_second_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 2U;
    frame.breakdown[1].region_id = region_id + 1U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-13
FT_TEST(test_analytics_export_json_initial_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 8U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.reallocation_attempts);
    FT_ASSERT_EQ(257U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}

// AN-EX-14
FT_TEST(test_analytics_export_json_later_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 8U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(513U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_json(session, frame, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}

// AN-EX-10
FT_TEST(test_analytics_export_csv_bad_second_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 2U;
    frame.breakdown[1].region_id = region_id + 1U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-15
FT_TEST(test_analytics_export_csv_initial_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 8U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.reallocation_attempts);
    FT_ASSERT_EQ(65U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}

// AN-EX-16
FT_TEST(test_analytics_export_csv_later_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_frame_statistics frame = {};
    frame.breakdown_count = 8U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(129U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_frame_csv(session, frame, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}

// AN-EX-12
FT_TEST(test_analytics_export_trace_bad_second_region)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_trace_event events[2] = {};
    events[1].region_id = region_id + 1U;
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, analytics_export_trace_json(session, events, 2U, &output));
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    return (1);
}

// AN-EX-17
FT_TEST(test_analytics_export_trace_initial_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_trace_event events[2] = {};
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_trace_json(session, events, 2U, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.reallocation_attempts);
    FT_ASSERT_EQ(3U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_trace_json(session, events, 2U, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}

// AN-EX-18
FT_TEST(test_analytics_export_trace_later_growth)
{
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("preserve this"));
    analytics_trace_event events[2] = {};
    analytics_temporary_allocations scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, analytics_export_trace_json(session, events, 2U, &output));
    FT_ASSERT_EQ(1U, controller.allocation_attempts);
    FT_ASSERT_EQ(1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(129U, controller.denied_size);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(controller));
    FT_ASSERT(output == "preserve this");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_export_trace_json(session, events, 2U, &output));
    FT_ASSERT(output.size() > 0U);
    return (1);
}
