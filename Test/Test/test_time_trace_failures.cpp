#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

namespace
{
struct trace_files
{
    std::string folder;
    std::string primary;
    std::string alternate;
    ft_bool owned = FT_FALSE;

    int32_t prepare()
    {
        folder = "trace_fixture_" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
        primary = folder + "/primary.json";
        alternate = folder + "/alternate.json";
        std::error_code error;
        owned = std::filesystem::create_directory(folder, error);
        FT_ASSERT(owned && !error);
        return (1);
    }

    ~trace_files()
    {
        if (!owned)
            return ;
        // Recover even when an unexpected successful begin leaves one frame.
        (void)time_trace_end_event();
        (void)time_trace_end_session();
        std::error_code error;
        std::filesystem::remove(primary, error);
        std::filesystem::remove(alternate, error);
        std::filesystem::remove(folder, error);
    }

    std::string read() const
    {
        std::ifstream input(primary);
        return (std::string(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()));
    }

    ft_bool empty() const
    {
        return (read() == "{\"traceEvents\":[\n\n]}\n");
    }

    ft_bool one_instant(const char *name) const
    {
        const std::string document = read();
        const std::string prefix = std::string("{\"traceEvents\":[\n{\"name\":\"")
            + name + "\",\"cat\":\"y\",\"ph\":\"i\",\"ts\":";
        const std::string suffix = ",\"pid\":0,\"tid\":0,\"s\":\"t\"}\n\n]}\n";
        if (document.compare(0, prefix.size(), prefix) != 0)
            return (FT_FALSE);
        const auto end = document.find_first_not_of("0123456789", prefix.size());
        return (end != std::string::npos && end > prefix.size()
            && document.compare(end, std::string::npos, suffix) == 0);
    }
};

template <typename Operation>
int32_t reject_trace_allocation(Operation operation, ft_size_t minimum)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const int32_t armed = test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const ft_bool accepted = operation();
    const int32_t ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_FALSE, accepted);
    FT_ASSERT_EQ(1U, control.allocation_attempts);
    FT_ASSERT(control.denied_size >= minimum);
    return (1);
}
}

// TTR-01
FT_TEST(test_time_trace_null_path)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_begin_session(ft_nullptr));
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-02
FT_TEST(test_time_trace_missing_parent)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_begin_session((files.folder + "/absent/out.json").c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-04
FT_TEST(test_time_trace_inactive_close)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_end_session());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-05
FT_TEST(test_time_trace_inactive_begin_event)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_begin_event("x", "y"));
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-06
FT_TEST(test_time_trace_inactive_end_event)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_end_event());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-07
FT_TEST(test_time_trace_inactive_instant)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_FALSE, time_trace_instant_event("x", "y"));
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-03
FT_TEST(test_time_trace_duplicate_session)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_FALSE, time_trace_begin_session(files.alternate.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_instant_event("only", "y"));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.one_instant("only"));
    FT_ASSERT(!std::filesystem::exists(files.alternate));
    return (1);
}

// TTR-08
FT_TEST(test_time_trace_empty_stack)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_FALSE, time_trace_end_event());
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-09
FT_TEST(test_time_trace_name_allocation)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    const std::string label(191, 'q');
    FT_ASSERT_EQ(1, reject_trace_allocation([&]() {
        return (time_trace_begin_event(label.c_str(), "y"));
    }, label.size() + 1U));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-10
FT_TEST(test_time_trace_category_allocation)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    const std::string label(191, 'q');
    FT_ASSERT_EQ(1, reject_trace_allocation([&]() {
        return (time_trace_begin_event("x", label.c_str()));
    }, label.size() + 1U));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-11
FT_TEST(test_time_trace_frame_allocation)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(1, reject_trace_allocation([&]() {
        return (time_trace_begin_event("x", "y"));
    }, 2U * sizeof(std::string)));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}

// TTR-12
FT_TEST(test_time_trace_instant_allocation)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    const std::string label(191, 'q');
    FT_ASSERT_EQ(1, reject_trace_allocation([&]() {
        return (time_trace_instant_event(label.c_str(), "y"));
    }, 1U));
    FT_ASSERT_EQ(FT_TRUE, time_trace_instant_event(label.c_str(), "y"));
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.one_instant(label.c_str()));
    return (1);
}

// TTR-13
FT_TEST(test_time_trace_duration_allocation)
{
    trace_files files;
    FT_ASSERT_EQ(1, files.prepare());
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_session(files.primary.c_str()));
    FT_ASSERT_EQ(FT_TRUE, time_trace_begin_event("x", "y"));
    FT_ASSERT_EQ(1, reject_trace_allocation([&]() {
        return (time_trace_end_event());
    }, 1U));
    FT_ASSERT_EQ(FT_FALSE, time_trace_end_event());
    FT_ASSERT_EQ(FT_TRUE, time_trace_end_session());
    FT_ASSERT(files.empty());
    return (1);
}
