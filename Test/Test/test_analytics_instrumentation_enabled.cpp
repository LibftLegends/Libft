#ifdef LIBFT_ENABLE_ANALYTICS
# undef LIBFT_ENABLE_ANALYTICS
#endif
#define LIBFT_ENABLE_ANALYTICS 1
#include "../../Modules/Analytics/analytics_instrumentation.hpp"
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// AN-MA-01
FT_TEST(test_analytics_macro_enabled_begin_frame)
{
    uint32_t session_calls = 0U;
    uint32_t value_calls = 0U;
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_BEGIN_FRAME((++session_calls, &session), (++value_calls, 41U)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(41U, frame.frame_number);
    FT_ASSERT_EQ(1U, session_calls);
    FT_ASSERT_EQ(1U, value_calls);
    return (1);
}

// AN-MA-02
FT_TEST(test_analytics_macro_enabled_end_frame)
{
    uint32_t session_calls = 0U;
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 41U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_END_FRAME((++session_calls, &session)));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(41U, frame.frame_number);
    FT_ASSERT_EQ(1U, session_calls);
    return (1);
}

// AN-MA-03
FT_TEST(test_analytics_macro_enabled_end_thread_frame)
{
    uint32_t session_calls = 0U;
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    int32_t started = FT_ERR_INVALID_STATE;
    int32_t result = FT_ERR_INVALID_STATE;
    std::thread worker([&]()
    {
        started = analytics_begin_frame(&session, 41U);
        result = FT_ANALYTICS_END_THREAD_FRAME((++session_calls, &session));
        return ;
    });
    worker.join();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, started);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result);
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(41U, frame.frame_number);
    FT_ASSERT_EQ(1U, session_calls);
    return (1);
}

// AN-MA-04
FT_TEST(test_analytics_macro_enabled_begin_scope)
{
    uint32_t session_calls = 0U;
    uint32_t value_calls = 0U;
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("selected", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 41U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_BEGIN_SCOPE((++session_calls, &session), (++value_calls, 1U)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_scope(&session));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(41U, frame.frame_number);
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(1U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    FT_ASSERT_EQ(1U, session_calls);
    FT_ASSERT_EQ(1U, value_calls);
    return (1);
}

// AN-MA-05
FT_TEST(test_analytics_macro_enabled_end_scope)
{
    uint32_t session_calls = 0U;
    analytics_session session;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.initialize());
    uint32_t region_id = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("valid", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.register_region("selected", "test", &region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_frame(&session, 41U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_begin_scope(&session, region_id));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_END_SCOPE((++session_calls, &session)));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, analytics_end_frame(&session));
    analytics_frame_statistics frame = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_latest_frame(&frame));
    FT_ASSERT_EQ(41U, frame.frame_number);
    analytics_region_statistics statistics = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, session.get_region_statistics(1U, &statistics));
    FT_ASSERT_EQ(1U, statistics.invocation_count);
    FT_ASSERT_EQ(1U, session_calls);
    return (1);
}
