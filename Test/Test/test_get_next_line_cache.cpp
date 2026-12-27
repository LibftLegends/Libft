#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/GetNextLine/get_next_line.hpp"
#include "../../Modules/GetNextLine/gnl_test_hooks.hpp"
#include "test_cma_failure_injection.hpp"
#include <cstring>
#include <unistd.h>
#include "test_gnl_file.hpp"

namespace
{
struct cache_counts
{
    int32_t leftovers;
    int32_t streams;
    int32_t lookups;
    int32_t reads;
    int32_t inserts;
    int32_t order;
};

thread_local cache_counts counts;
thread_local test_cma_failure_controller *deny_stream;

static void observe_cache(const char *stage, ft_size_t) noexcept
{
    if (std::strcmp(stage, "initialize leftovers") == 0)
    {
        ++counts.leftovers;
        counts.order = counts.order * 10 + 1;
    }
    else if (std::strcmp(stage, "initialize streams") == 0)
    {
        ++counts.streams;
        counts.order = counts.order * 10 + 2;
        if (deny_stream != ft_nullptr)
        {
            (void)test_cma_failure_controller_fail_next(*deny_stream, TEST_CMA_FAILURE_ALLOCATE);
            deny_stream = ft_nullptr;
        }
    }
    else if (std::strcmp(stage, "clear lookup") == 0)
        ++counts.lookups;
    else if (std::strcmp(stage, "read") == 0)
        ++counts.reads;
    else if (std::strcmp(stage, "insert stream") == 0)
        ++counts.inserts;
}

struct cache_scope
{
    gnl_observer saved = g_gnl_observer;

    cache_scope()
    {
        gnl_destroy_streams_for_tests();
        counts = {};
        g_gnl_observer = observe_cache;
    }

    ~cache_scope()
    {
        g_gnl_observer = saved;
        deny_stream = ft_nullptr;
        gnl_destroy_streams_for_tests();
    }
};
}

// GNL-CA-CLR-M03
FT_TEST(test_get_next_line_clear_cached_and_reacquire)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(first.fd));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_SET));
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(2, counts.inserts);
    return (1);
}

// GNL-CA-RST-M03
FT_TEST(test_get_next_line_reset_two_descriptors)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_file second;
    FT_ASSERT_EQ(1, second.prepare("c\nd\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, second.expect("c\n"));
    FT_ASSERT_EQ(4, lseek(second.fd, 0, SEEK_CUR));
    gnl_reset_all_streams();
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(4, lseek(second.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_SET));
    FT_ASSERT_EQ(0, lseek(second.fd, 0, SEEK_SET));
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, second.expect("c\n"));
    FT_ASSERT_EQ(4, lseek(second.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(4, counts.inserts);
    return (1);
}

// FND-10e1
FT_TEST(test_get_next_line_interleaved_leftovers)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_file second;
    FT_ASSERT_EQ(1, second.prepare("c\nd\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, second.expect("c\n"));
    FT_ASSERT_EQ(4, lseek(second.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, first.expect("b\n"));
    FT_ASSERT_EQ(1, second.expect("d\n"));
    FT_ASSERT_EQ(2, counts.reads);
    return (1);
}

// GNL-CA-GNL-M01
FT_TEST(test_get_next_line_negative_descriptor)
{
    cache_scope fixture;
    FT_ASSERT(get_next_line(-1, 8) == ft_nullptr);
    FT_ASSERT_EQ(0, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    return (1);
}

// GNL-CA-GNL-M02
FT_TEST(test_get_next_line_maximum_buffer)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    FT_ASSERT(get_next_line(first.fd, SIZE_MAX) == ft_nullptr);
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    return (1);
}

// GNL-CA-GNL-M03
FT_TEST(test_get_next_line_repeated_eof)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(1, first.expect("b\n"));
    FT_ASSERT(get_next_line(first.fd, 4) == ft_nullptr);
    FT_ASSERT(get_next_line(first.fd, 4) == ft_nullptr);
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    return (1);
}

// GNL-CA-CLR-P07
FT_TEST(test_get_next_line_clear_absent_cold)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(first.fd));
    FT_ASSERT_EQ(1, counts.lookups);
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(12, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    return (1);
}

// GNL-CA-CLR-P08
FT_TEST(test_get_next_line_clear_absent_warm)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_file second;
    FT_ASSERT_EQ(1, second.prepare("c\nd\n"));
    cache_scope fixture;
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    counts = {};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gnl_clear_stream(second.fd));
    FT_ASSERT_EQ(1, counts.lookups);
    FT_ASSERT_EQ(0, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    FT_ASSERT_EQ(1, first.expect("b\n"));
    FT_ASSERT_EQ(0, counts.reads);
    return (1);
}

// GNL-CA-RST-P01
FT_TEST(test_get_next_line_reset_cold)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    gnl_reset_all_streams();
    FT_ASSERT_EQ(12, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    FT_ASSERT_EQ(1, first.expect("a\n"));
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(12, counts.order);
    return (1);
}

// GNL-CA-RST-P02
FT_TEST(test_get_next_line_reset_warm)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    gnl_reset_all_streams();
    const auto baseline = control.allocation_slots;
    const auto attempts = control.allocation_attempts;
    counts = {};
    gnl_reset_all_streams();
    const auto observed = counts;
    const auto live = control.allocation_slots;
    const auto after = control.allocation_attempts;
    const auto usable = first.expect("a\n");
    gnl_reset_all_streams();
    gnl_destroy_streams_for_tests();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT(baseline > 0U);
    FT_ASSERT_EQ(baseline, live);
    FT_ASSERT_EQ(attempts, after);
    FT_ASSERT_EQ(0, observed.order);
    FT_ASSERT_EQ(0, observed.reads);
    FT_ASSERT_EQ(1, usable);
    return (1);
}

// GNL-CA-CLR-P01
FT_TEST(test_get_next_line_clear_init_failure_leftovers)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    (void)test_cma_failure_controller_fail_next(control, TEST_CMA_FAILURE_ALLOCATE);
    const auto failure = gnl_clear_stream(first.fd);
    const auto observed = counts;
    const auto live = control.allocation_slots;
    const auto attempts = control.allocation_attempts;
    counts = {};
    const auto retry = gnl_clear_stream(first.fd);
    gnl_destroy_streams_for_tests();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(0, observed.lookups);
    FT_ASSERT_EQ(0, observed.reads);
    FT_ASSERT_EQ(0, observed.inserts);
    FT_ASSERT_EQ(1, observed.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(12, counts.order);
    FT_ASSERT_EQ(1, counts.lookups);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(1U, attempts);
    return (1);
}

// GNL-CA-CLR-P02
FT_TEST(test_get_next_line_clear_init_failure_streams)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    deny_stream = &control;
    const auto failure = gnl_clear_stream(first.fd);
    const auto observed = counts;
    const auto live = control.allocation_slots;
    const auto attempts = control.allocation_attempts;
    counts = {};
    const auto retry = gnl_clear_stream(first.fd);
    gnl_destroy_streams_for_tests();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, failure);
    FT_ASSERT_EQ(0, observed.lookups);
    FT_ASSERT_EQ(0, observed.reads);
    FT_ASSERT_EQ(0, observed.inserts);
    FT_ASSERT_EQ(12, observed.order);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(2, counts.order);
    FT_ASSERT_EQ(1, counts.lookups);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, lseek(first.fd, 0, SEEK_CUR));
    FT_ASSERT(live > 0U);
    FT_ASSERT_EQ(live + 1U, attempts);
    return (1);
}

// GNL-SUP-01
FT_TEST(test_get_next_line_cleanup_populated)
{
    cache_file first;
    FT_ASSERT_EQ(1, first.prepare("a\nb\n"));
    cache_scope fixture;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    gnl_reset_all_streams();
    const auto baseline = control.allocation_slots;
    const auto populated = first.expect("a\n");
    const auto live = control.allocation_slots;
    gnl_destroy_streams_for_tests();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(1, populated);
    FT_ASSERT(baseline > 0U);
    FT_ASSERT(live >= baseline + 2U);
    FT_ASSERT_EQ(4, lseek(first.fd, 0, SEEK_CUR));
    return (1);
}

// GNL-SUP-02
FT_TEST(test_get_next_line_cleanup_cold)
{
    cache_scope fixture;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    gnl_destroy_streams_for_tests();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(0U, remaining);
    FT_ASSERT_EQ(0U, control.allocation_attempts);
    FT_ASSERT_EQ(0, counts.lookups);
    FT_ASSERT_EQ(0, counts.order);
    FT_ASSERT_EQ(0, counts.reads);
    FT_ASSERT_EQ(0, counts.inserts);
    return (1);
}
