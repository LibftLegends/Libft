#ifdef LIBFT_ENABLE_ANALYTICS
# undef LIBFT_ENABLE_ANALYTICS
#endif
#include "../../Modules/Analytics/analytics_instrumentation.hpp"
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"

// AN-MA-06
FT_TEST(test_analytics_macro_disabled_begin_frame)
{
    uint32_t session_calls = 0U;
    uint32_t value_calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_BEGIN_FRAME((++session_calls, static_cast<analytics_session *>(ft_nullptr)), (++value_calls, 41U)));
    FT_ASSERT_EQ(0U, session_calls);
    FT_ASSERT_EQ(0U, value_calls);
    return (1);
}

// AN-MA-07
FT_TEST(test_analytics_macro_disabled_end_frame)
{
    uint32_t session_calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_END_FRAME((++session_calls, static_cast<analytics_session *>(ft_nullptr))));
    FT_ASSERT_EQ(0U, session_calls);
    return (1);
}

// AN-MA-08
FT_TEST(test_analytics_macro_disabled_end_thread_frame)
{
    uint32_t session_calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_END_THREAD_FRAME((++session_calls, static_cast<analytics_session *>(ft_nullptr))));
    FT_ASSERT_EQ(0U, session_calls);
    return (1);
}

// AN-MA-09
FT_TEST(test_analytics_macro_disabled_begin_scope)
{
    uint32_t session_calls = 0U;
    uint32_t value_calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_BEGIN_SCOPE((++session_calls, static_cast<analytics_session *>(ft_nullptr)), (++value_calls, 1U)));
    FT_ASSERT_EQ(0U, session_calls);
    FT_ASSERT_EQ(0U, value_calls);
    return (1);
}

// AN-MA-10
FT_TEST(test_analytics_macro_disabled_end_scope)
{
    uint32_t session_calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, FT_ANALYTICS_END_SCOPE((++session_calls, static_cast<analytics_session *>(ft_nullptr))));
    FT_ASSERT_EQ(0U, session_calls);
    return (1);
}
