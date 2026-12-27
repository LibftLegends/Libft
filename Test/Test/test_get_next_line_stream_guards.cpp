#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/GetNextLine/gnl_stream.hpp"
#include "../../Modules/Errno/errno_internal.hpp"
#include <cstring>

namespace
{
thread_local int32_t report_fd = -1;
thread_local uint8_t expected_state;
thread_local const char *expected_method;
thread_local gnl_stream *subject;
thread_local gnl_stream *destination;

static void observe_guard(uint8_t state, const char *method, const char *reason) noexcept
{
    const char *expected_reason = "called while object is uninitialised or destroyed";
    if (std::strcmp(expected_method, "gnl_stream::move") == 0)
        expected_reason = "called with uninitialised source object";
    const char matched = state == expected_state && method != ft_nullptr
        && reason != ft_nullptr && std::strcmp(method, expected_method) == 0
        && std::strcmp(reason, expected_reason) == 0;
    (void)write(report_fd, &matched, 1);
}

static int32_t check_guard(gnl_stream &stream, const char *method, void (*operation)())
{
    int32_t descriptors[2];
    FT_ASSERT_EQ(0, pipe(descriptors));
    subject = &stream;
    report_fd = descriptors[1];
    expected_state = stream._initialised_state;
    expected_method = method;
    const auto saved = g_errno_lifecycle_observer;
    g_errno_lifecycle_observer = observe_guard;
    const int32_t aborted = test_expect_sigabrt_signal(operation);
    g_errno_lifecycle_observer = saved;
    report_fd = -1;
    subject = ft_nullptr;
    expected_method = ft_nullptr;
    // The POSIX signal fixture executes the operation in a child.
    (void)close(descriptors[1]);
    char report[2]{};
    const auto count = read(descriptors[0], report, sizeof(report));
    (void)close(descriptors[0]);
    FT_ASSERT_EQ(1, aborted);
    FT_ASSERT_EQ(1, count);
    FT_ASSERT_EQ(1, report[0]);
    return (1);
}
}

// GNR-L01
FT_TEST(test_gnl_stream_fresh_enable_thread_safety_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::enable_thread_safety", []() {
        (void)subject->enable_thread_safety();
    }));
}

// GNR-L02
FT_TEST(test_gnl_stream_fresh_disable_thread_safety_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::disable_thread_safety", []() {
        (void)subject->disable_thread_safety();
    }));
}

// GNR-L03
FT_TEST(test_gnl_stream_fresh_is_thread_safe_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::is_thread_safe", []() {
        (void)subject->is_thread_safe();
    }));
}

// FND-09n3
FT_TEST(test_gnl_stream_destroyed_reset_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::reset", []() {
        subject->reset();
    }));
}

// FND-09p3
FT_TEST(test_gnl_stream_destroyed_is_thread_safe_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::is_thread_safe", []() {
        (void)subject->is_thread_safe();
    }));
}

// FND-09s1
FT_TEST(test_gnl_stream_destroyed_enable_thread_safety_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::enable_thread_safety", []() {
        (void)subject->enable_thread_safety();
    }));
}

// FND-09s2
FT_TEST(test_gnl_stream_destroyed_disable_thread_safety_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::disable_thread_safety", []() {
        (void)subject->disable_thread_safety();
    }));
}

// FND-09s3
FT_TEST(test_gnl_stream_destroyed_init_from_fd_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::init_from_fd", []() {
        (void)subject->init_from_fd(0);
    }));
}

// FND-09s4
FT_TEST(test_gnl_stream_destroyed_init_from_file_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::init_from_file", []() {
        (void)subject->init_from_file(ft_nullptr, FT_FALSE);
    }));
}

// FND-09s5
FT_TEST(test_gnl_stream_destroyed_init_from_callback_guard)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    return (check_guard(stream, "gnl_stream::init_from_callback", []() {
        (void)subject->init_from_callback(ft_nullptr, ft_nullptr);
    }));
}

// FND-09l3
FT_TEST(test_gnl_stream_move_fresh_source_guard)
{
    gnl_stream source;
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.init_from_fd(0));
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, source._initialised_state);
    destination = &target;
    const auto result = check_guard(source, "gnl_stream::move", []() {
        (void)destination->move(*subject);
    });
    destination = ft_nullptr;
    FT_ASSERT_EQ(1, result);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(0, target._file_descriptor);
    return (1);
}
