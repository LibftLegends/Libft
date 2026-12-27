#include "test_logger_file_fixture.hpp"
#include <cstring>
#include <cerrno>

namespace
{
struct write_trace
{
    int32_t descriptor = -1;
    int32_t calls{};
    ft_bool partial{};
    ft_size_t first{};
    ft_size_t second{};
    char prefix[4]{};
    char rest[32]{};
};

thread_local write_trace writes;

int64_t observe_write(int32_t fd, const void *data, ft_size_t length)
{
    int64_t written = 0;
    if (fd != writes.descriptor)
    {
        if (cmp_write(fd, data, length, &written) != FT_ERR_SUCCESS)
            return (-1);
        return (written);
    }
    ++writes.calls;
    if (writes.calls == 1)
    {
        writes.first = length;
        if (length >= 3U)
            std::memcpy(writes.prefix, data, 3U);
        if (!writes.partial)
            return (0);
        if (length >= 3U && cmp_write(fd, data, 3U, &written) == FT_ERR_SUCCESS)
            return (written);
    }
    writes.second = length;
    if (length < sizeof(writes.rest))
        std::memcpy(writes.rest, data, length);
    errno = EIO;
    return (-1);
}

int32_t previous_sink(const char *, void *data)
{
    ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}

thread_local logger_allocations *allocation_probe;
thread_local ft_size_t fail_ordinal;
thread_local int32_t armed;

void arm_after_open()
{
    if (fail_ordinal == 0U)
    {
        pt_mutex_fail_native_allocation_for_test = FT_TRUE;
        armed = FT_ERR_SUCCESS;
        return ;
    }
    armed = allocation_probe->deny(fail_ordinal);
}
}

// LOG-FILE-01
FT_TEST(test_logger_file_case_null_data)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink("payload", ft_nullptr);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0, writes.calls);
    FT_ASSERT(f.contents(f.path) == "seed");
    return (1);
}

// LOG-FILE-02
FT_TEST(test_logger_file_case_null_text)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink(ft_nullptr, f.sink);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, status);
    FT_ASSERT_EQ(0, writes.calls);
    FT_ASSERT(f.contents(f.path) == "seed");
    return (1);
}

// LOG-FILE-03
FT_TEST(test_logger_file_case_empty)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink("", f.sink);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0, writes.calls);
    FT_ASSERT(f.contents(f.path) == "seed");
    return (1);
}

// LOG-FILE-04
FT_TEST(test_logger_file_case_lock_error)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.sink->mutex;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink("payload", f.sink);
    su_reset_write_syscall_hook();
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0, writes.calls);
    FT_ASSERT(f.contents(f.path) == "seed");
    return (1);
}

// LOG-FILE-05
FT_TEST(test_logger_file_case_stopped)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink("payload", f.sink);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(1, writes.calls);
    FT_ASSERT_EQ(7U, writes.first);
    FT_ASSERT_EQ(0, std::strcmp(writes.prefix, "pay"));
    FT_ASSERT(f.contents(f.path) == "seed");
    return (1);
}

// LOG-FILE-06
FT_TEST(test_logger_file_case_partial_error)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    writes = {};
    writes.descriptor = f.sink->file_descriptor;
    writes.partial = FT_TRUE;
    su_set_write_syscall_hook(observe_write);
    const auto status = ft_file_sink("payload", f.sink);
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_IO, status);
    FT_ASSERT_EQ(2, writes.calls);
    FT_ASSERT_EQ(7U, writes.first);
    FT_ASSERT_EQ(0, std::strcmp(writes.prefix, "pay"));
    FT_ASSERT_EQ(4U, writes.second);
    FT_ASSERT_EQ(0, std::strcmp(writes.rest, "load"));
    FT_ASSERT(f.contents(f.path) == "seedpay");
    return (1);
}

// LOG-FILE-07
FT_TEST(test_logger_file_case_object_rollback)
{
    logger_allocations tracker;
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    const auto count = g_sinks.size();
    FT_ASSERT_EQ(1, tracker.begin());
    allocation_probe = &tracker;
    fail_ordinal = 1U;
    armed = FT_ERR_INTERNAL;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    f.trace.after_open = arm_after_open;
    const auto status = f.owner.set_file(f.path, 512U);
    f.trace.after_open = ft_nullptr;
    allocation_probe = ft_nullptr;
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT(f.trace.descriptor >= 0);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(count, g_sinks.size());
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(s_file_sink), tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(tracker.control));
    f.owner.info("previous");
    FT_ASSERT_EQ(1, f.deliveries);
    FT_ASSERT_EQ(1, f.configure(512U));
    FT_ASSERT_EQ(2, f.trace.opens);
    return (1);
}

// LOG-FILE-08
FT_TEST(test_logger_file_case_path_rollback)
{
    logger_allocations tracker;
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    const auto count = g_sinks.size();
    FT_ASSERT_EQ(1, tracker.begin());
    allocation_probe = &tracker;
    fail_ordinal = 2U;
    armed = FT_ERR_INTERNAL;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    f.trace.after_open = arm_after_open;
    const auto status = f.owner.set_file(f.path, 512U);
    f.trace.after_open = ft_nullptr;
    allocation_probe = ft_nullptr;
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT(f.trace.descriptor >= 0);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(count, g_sinks.size());
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(2U * std::strlen(f.path) + 1U, tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(tracker.control));
    f.owner.info("previous");
    FT_ASSERT_EQ(1, f.deliveries);
    FT_ASSERT_EQ(1, f.configure(512U));
    FT_ASSERT_EQ(2, f.trace.opens);
    return (1);
}

// LOG-FILE-09
FT_TEST(test_logger_file_case_mutex_rollback)
{
    logger_allocations tracker;
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    const auto count = g_sinks.size();
    FT_ASSERT_EQ(1, tracker.begin());
    allocation_probe = &tracker;
    fail_ordinal = 3U;
    armed = FT_ERR_INTERNAL;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    f.trace.after_open = arm_after_open;
    const auto status = f.owner.set_file(f.path, 512U);
    f.trace.after_open = ft_nullptr;
    allocation_probe = ft_nullptr;
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT(f.trace.descriptor >= 0);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(count, g_sinks.size());
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(pt_mutex), tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(tracker.control));
    f.owner.info("previous");
    FT_ASSERT_EQ(1, f.deliveries);
    FT_ASSERT_EQ(1, f.configure(512U));
    FT_ASSERT_EQ(2, f.trace.opens);
    return (1);
}

// LOG-FILE-10
FT_TEST(test_logger_file_case_native_rollback)
{
    logger_allocations tracker;
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    const auto count = g_sinks.size();
    FT_ASSERT_EQ(1, tracker.begin());
    allocation_probe = &tracker;
    fail_ordinal = 0U;
    armed = FT_ERR_INTERNAL;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    f.trace.after_open = arm_after_open;
    const auto status = f.owner.set_file(f.path, 512U);
    f.trace.after_open = ft_nullptr;
    allocation_probe = ft_nullptr;
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT(f.trace.descriptor >= 0);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(count, g_sinks.size());
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(tracker.control));
    f.owner.info("previous");
    FT_ASSERT_EQ(1, f.deliveries);
    FT_ASSERT_EQ(1, f.configure(512U));
    FT_ASSERT_EQ(2, f.trace.opens);
    return (1);
}

// LOG-FILE-11
FT_TEST(test_logger_file_case_registry_rollback)
{
    logger_allocations tracker;
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    const auto count = g_sinks.size();
    FT_ASSERT_EQ(1, tracker.begin());
    allocation_probe = &tracker;
    fail_ordinal = 5U;
    armed = FT_ERR_INTERNAL;
    const auto prior = pt_mutex_fail_native_allocation_for_test;
    f.trace.after_open = arm_after_open;
    const auto status = f.owner.set_file(f.path, 512U);
    f.trace.after_open = ft_nullptr;
    allocation_probe = ft_nullptr;
    const ft_bool consumed = !pt_mutex_fail_native_allocation_for_test;
    pt_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, armed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, f.owner.get_error());
    FT_ASSERT_EQ(1, f.trace.opens);
    FT_ASSERT(f.trace.descriptor >= 0);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(count, g_sinks.size());
    FT_ASSERT_EQ(0U, tracker.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(s_log_sink_registration), tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_end(tracker.control));
    f.owner.info("previous");
    FT_ASSERT_EQ(1, f.deliveries);
    FT_ASSERT_EQ(1, f.configure(512U));
    FT_ASSERT_EQ(2, f.trace.opens);
    return (1);
}

// LOG-FILE-12
FT_TEST(test_logger_file_case_append)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    f.owner.info("append_probe");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.get_error());
    const auto bytes = f.contents(f.path);
    FT_ASSERT(bytes.find("seed") == 0U);
    FT_ASSERT(bytes.find("append_probe", 4U) != std::string::npos);
    return (1);
}

// LOG-FILE-13
FT_TEST(test_logger_file_case_no_size)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    ft_size_t count = 12U;
    uint32_t age = 13U;
    const auto result = f.owner.get_rotation(ft_nullptr, &count, &age);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(12U, count);
    FT_ASSERT_EQ(13U, age);
    return (1);
}

// LOG-FILE-14
FT_TEST(test_logger_file_case_no_count)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    ft_size_t size = 11U;
    uint32_t age = 13U;
    const auto result = f.owner.get_rotation(&size, ft_nullptr, &age);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(11U, size);
    FT_ASSERT_EQ(13U, age);
    return (1);
}

// LOG-FILE-15
FT_TEST(test_logger_file_case_no_age)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    ft_size_t size = 11U;
    ft_size_t count = 12U;
    const auto result = f.owner.get_rotation(&size, &count, ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(11U, size);
    FT_ASSERT_EQ(12U, count);
    return (1);
}

// LOG-FILE-16
FT_TEST(test_logger_file_case_no_file)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, f.owner.add_sink(previous_sink, &f.deliveries));
    ft_size_t size = 11U;
    ft_size_t count = 12U;
    uint32_t age = 13U;
    const auto result = f.owner.get_rotation(&size, &count, &age);
    FT_ASSERT_EQ(FT_ERR_NOT_FOUND, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(11U, size);
    FT_ASSERT_EQ(12U, count);
    FT_ASSERT_EQ(13U, age);
    return (1);
}

// LOG-FILE-17
FT_TEST(test_logger_file_case_setter_lock)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.sink->mutex;
    const auto result = f.owner.set_rotation(99U, 5U, 42U);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(0U, f.sink->max_size);
    FT_ASSERT_EQ(1U, f.sink->retention_count);
    FT_ASSERT_EQ(0U, f.sink->max_age_seconds);
    return (1);
}

// LOG-FILE-18
FT_TEST(test_logger_file_case_getter_lock)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    ft_size_t size = 11U;
    ft_size_t count = 12U;
    uint32_t age = 13U;
    const auto prior = pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = f.sink->mutex;
    const auto result = f.owner.get_rotation(&size, &count, &age);
    const ft_bool consumed = !pt_mutex_fail_lock_for_test;
    pt_mutex_fail_lock_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(result, f.owner.get_error());
    FT_ASSERT_EQ(11U, size);
    FT_ASSERT_EQ(12U, count);
    FT_ASSERT_EQ(13U, age);
    return (1);
}

// LOG-FILE-19
FT_TEST(test_logger_file_case_disabled_rotation)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure());
    const auto fd = f.sink->file_descriptor;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_write_rotating_file(f.sink, "more"));
    FT_ASSERT_EQ(0, f.trace.queries);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(fd, f.sink->file_descriptor);
    FT_ASSERT(f.contents(f.path) == "seedmore");
    return (1);
}

// LOG-FILE-20
FT_TEST(test_logger_file_case_retention_0)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure(1U));
    f.sink->retention_count = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_write_rotating_file(f.sink, "more"));
    FT_ASSERT_EQ(1U, f.sink->retention_count);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(2, f.trace.opens);
    FT_ASSERT(f.sink->file_descriptor >= 0);
    FT_ASSERT(f.contents(f.archive.c_str()) == "seedmore");
    FT_ASSERT(f.contents(f.path).empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_sink("next", f.sink));
    FT_ASSERT(f.contents(f.path) == "next");
    return (1);
}

// LOG-FILE-21
FT_TEST(test_logger_file_case_retention_1025)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure(1U));
    f.sink->retention_count = 1025U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_write_rotating_file(f.sink, "more"));
    FT_ASSERT_EQ(1U, f.sink->retention_count);
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(2, f.trace.opens);
    FT_ASSERT(f.sink->file_descriptor >= 0);
    FT_ASSERT(f.contents(f.archive.c_str()) == "seedmore");
    FT_ASSERT(f.contents(f.path).empty());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ft_file_sink("next", f.sink));
    FT_ASSERT(f.contents(f.path) == "next");
    return (1);
}

// LOG-FILE-22
FT_TEST(test_logger_file_case_metadata_before)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure(512U));
    f.trace.reject_query = 1;
    const auto fd = f.sink->file_descriptor;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, logger_write_rotating_file(f.sink, "more"));
    FT_ASSERT_EQ(1, f.trace.queries);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(fd, f.sink->file_descriptor);
    FT_ASSERT(f.contents(f.path) == "seed");
    FT_ASSERT(f.contents(f.archive.c_str()) == "<missing>");
    return (1);
}

// LOG-FILE-23
FT_TEST(test_logger_file_case_metadata_after)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure(512U));
    f.trace.reject_query = 2;
    const auto fd = f.sink->file_descriptor;
    FT_ASSERT_EQ(FT_ERR_INVALID_OPERATION, logger_write_rotating_file(f.sink, "more"));
    FT_ASSERT_EQ(2, f.trace.queries);
    FT_ASSERT_EQ(0, f.trace.closes);
    FT_ASSERT_EQ(fd, f.sink->file_descriptor);
    FT_ASSERT(f.contents(f.path) == "seedmore");
    FT_ASSERT(f.contents(f.archive.c_str()) == "<missing>");
    return (1);
}

// LOG-FILE-24
FT_TEST(test_logger_file_case_reopen_error)
{
    file_probe f;
    FT_ASSERT_EQ(1, f.prepare());
    FT_ASSERT_EQ(1, f.configure(1U));
    f.trace.reject_open = FT_TRUE;
    f.owner.info("rotate_probe");
    const auto result = f.owner.get_error();
    FT_ASSERT_EQ(1, f.trace.closes);
    FT_ASSERT_EQ(2, f.trace.opens);
    FT_ASSERT_EQ(-1, f.sink->file_descriptor);
    const auto bytes = f.contents(f.archive.c_str());
    FT_ASSERT(bytes.find("seed") == 0U);
    FT_ASSERT(bytes.find("rotate_probe") != std::string::npos);
    FT_ASSERT_EQ(FT_ERR_IO, result);
    return (1);
}
