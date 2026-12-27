#include "test_logger_allocation_fixture.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/System_utils/system_utils.hpp"
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>

namespace
{
struct clear_context
{
    ~clear_context()
    {
        logger_context_clear();
    }
};

struct private_log
{
    char path[256]{};
    ft_bool created = FT_FALSE;
    const t_log_level old_level = g_level.load();

    int32_t prepare()
    {
        ft_log_close();
        ft_log_enable_async(FT_FALSE);
        const int32_t descriptor = test_create_temp_file_from_template(path, sizeof(path), ft_nullptr);
        if (descriptor < 0)
            return (0);
        created = FT_TRUE;
        return (close(descriptor) == 0);
    }

    ~private_log()
    {
        ft_log_close();
        ft_log_set_level(old_level);
        if (created)
            (void)unlink(path);
    }
};

thread_local int32_t failed_writes;

int64_t fail_log_write(int32_t, const void *, ft_size_t)
{
    ++failed_writes;
    errno = EIO;
    return (-1);
}

int32_t later_sink(const char *message, void *data)
{
    if (std::strstr(message, "delivery_probe"))
        ++*static_cast<int32_t *>(data);
    return (FT_ERR_SUCCESS);
}
}

// LOG-LT-02
FT_TEST(test_logger_configured_fresh_file)
{
    private_log file;
    FT_ASSERT_EQ(1, file.prepare());
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(file.path, 4096U, LOG_LEVEL_WARN));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    owner.info("below_threshold");
    owner.warn("visible_probe");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    owner.close();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    const int32_t descriptor = open(file.path, O_RDONLY);
    FT_ASSERT(descriptor >= 0);
    char bytes[512]{};
    const auto count = read(descriptor, bytes, sizeof(bytes) - 1U);
    (void)close(descriptor);
    FT_ASSERT(count > 0);
    FT_ASSERT(std::strstr(bytes, "visible_probe"));
    FT_ASSERT(!std::strstr(bytes, "below_threshold"));
    return (1);
}

// LOG-O3a
FT_TEST(test_logger_file_write_failure_continues)
{
    int32_t delivered = 0;
    private_log file;
    FT_ASSERT_EQ(1, file.prepare());
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(file.path, 4096U, LOG_LEVEL_INFO));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.add_sink(later_sink, &delivered));
    failed_writes = 0;
    su_set_write_syscall_hook(fail_log_write);
    owner.info("delivery_probe");
    su_reset_write_syscall_hook();
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
    FT_ASSERT(failed_writes > 0);
    FT_ASSERT_EQ(1, delivered);
    return (1);
}

// LOG-LT-06
FT_TEST(test_logger_allocation_enable_wrapper)
{
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = tracker.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    const auto result = owner.enable_thread_safety();
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// LOG-LT-07
FT_TEST(test_logger_allocation_enable_native)
{
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    ft_logger owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    const auto live = tracker.control.allocation_slots;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT(!owner.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// LOG-LT-08
FT_TEST(test_logger_allocation_copy_wrapper)
{
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *mutex = source._mutex;
    source._api_logging.store(FT_TRUE);
    const auto live = tracker.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny());
    const auto result = owner.initialize(source);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), tracker.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && source.is_thread_safe());
    FT_ASSERT(source._api_logging.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// LOG-LT-09
FT_TEST(test_logger_allocation_copy_native)
{
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    ft_logger owner;
    ft_logger source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    auto *mutex = source._mutex;
    source._api_logging.store(FT_TRUE);
    const auto live = tracker.control.allocation_slots;
    const auto prior = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const auto result = owner.initialize(source);
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = prior;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(!owner._mutex && !owner._thread_safe_enabled);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT(source._mutex == mutex && source.is_thread_safe());
    FT_ASSERT(source._api_logging.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT(owner.is_thread_safe());
    return (1);
}

// LOG-LT-19
FT_TEST(test_logger_context_failed_group)
{
    logger_context_clear();
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    clear_context cleanup;
    ft_log_context_guard guard;
    s_log_field field;
    field.key = "previous";
    field.value = "retained";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(&field, 1U));
    auto *group = guard._group;
    FT_ASSERT(group);
    field.key = "replacement_field_long_enough_to_require_a_separate_string_allocation_0123456789";
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(1U));
    const auto result = guard.initialize(&field, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(attempts + 1U, tracker.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(s_log_context_group), tracker.control.denied_size);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT(guard._group == group && guard.is_active());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(std::strstr(text.c_str(), "previous"));
    FT_ASSERT(!std::strstr(text.c_str(), "replacement_field"));
    return (1);
}

// LOG-LT-20
FT_TEST(test_logger_context_failed_key)
{
    logger_context_clear();
    logger_allocations tracker;
    FT_ASSERT_EQ(1, tracker.begin());
    clear_context cleanup;
    ft_log_context_guard guard;
    s_log_field field;
    field.key = "previous";
    field.value = "retained";
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, guard.initialize(&field, 1U));
    auto *group = guard._group;
    FT_ASSERT(group);
    field.key = "replacement_field_long_enough_to_require_a_separate_string_allocation_0123456789";
    const auto live = tracker.control.allocation_slots;
    const auto attempts = tracker.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, tracker.deny(2U));
    const auto result = guard.initialize(&field, 1U);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT_EQ(attempts + 2U, tracker.control.allocation_attempts);
    FT_ASSERT(tracker.control.denied_size >= std::strlen(field.key) + 1U);
    FT_ASSERT_EQ(live, tracker.control.allocation_slots);
    FT_ASSERT(guard._group == group && guard.is_active());
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, logger_context_format_flat(text));
    FT_ASSERT(std::strstr(text.c_str(), "previous"));
    FT_ASSERT(!std::strstr(text.c_str(), "replacement_field"));
    return (1);
}
