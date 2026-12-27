#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/GetNextLine/gnl_stream.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"
#include "test_cma_failure_injection.hpp"

namespace
{
struct callback_data
{
    int32_t calls = 0;
    int64_t result = 1;
    ft_size_t requested = 0U;
};

static int64_t scripted_read(void *context, char *buffer, ft_size_t capacity) noexcept
{
    auto *data = static_cast<callback_data *>(context);
    if (data == ft_nullptr)
        return (-1);
    ++data->calls;
    data->requested = capacity;
    if (data->result == 1 && buffer != ft_nullptr && capacity > 0)
        buffer[0] = 'Q';
    return (data->result);
}

static int32_t check_empty(gnl_stream &stream)
{
    FT_ASSERT(stream._read_callback == ft_nullptr);
    FT_ASSERT(stream._user_data == ft_nullptr);
    FT_ASSERT(stream._file_handle == ft_nullptr);
    FT_ASSERT_EQ(-1, stream._file_descriptor);
    FT_ASSERT_EQ(FT_FALSE, stream._close_on_reset);
    return (1);
}

static int32_t check_readable(gnl_stream &stream, callback_data &data)
{
    char buffer[] = "xy";
    const auto before = data.calls;
    FT_ASSERT(stream._user_data == &data);
    FT_ASSERT(stream._read_callback == scripted_read);
    FT_ASSERT_EQ(1, stream.read(buffer, 1));
    FT_ASSERT_EQ(before + 1, data.calls);
    FT_ASSERT_EQ(1U, data.requested);
    FT_ASSERT_EQ('Q', buffer[0]);
    FT_ASSERT_EQ('y', buffer[1]);
    return (1);
}

static int32_t check_enable_retry(gnl_stream &stream, ft_bool native)
{
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    if (!native)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(
            control, TEST_CMA_FAILURE_ALLOCATE));
    }
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto saved = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = native;
    const auto status = stream.enable_thread_safety();
    const ft_bool pending = pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = saved;
    const auto live = control.allocation_slots;
    const auto attempts = control.allocation_attempts;
    const auto state = stream._initialised_state;
    const ft_bool disabled = stream._mutex == ft_nullptr;
    const auto retry = stream.enable_thread_safety();
    const ft_bool tracked = control.allocation_slots == 1U
        && control.allocations[0].memory_pointer == stream._mutex;
    const auto released = stream.disable_thread_safety();
    const auto remaining = control.allocation_slots;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(FT_FALSE, pending);
    FT_ASSERT_EQ(1U, attempts);
    if (!native)
        FT_ASSERT_EQ(sizeof(pt_recursive_mutex), control.denied_size);
    FT_ASSERT_EQ(0U, live);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, state);
    FT_ASSERT_EQ(FT_TRUE, disabled);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, retry);
    FT_ASSERT_EQ(FT_TRUE, tracked);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, released);
    FT_ASSERT_EQ(0U, remaining);
    return (1);
}
}

// FND-09p1
FT_TEST(test_gnl_stream_disabled_after_initialize)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    return (1);
}

// FND-09p2
FT_TEST(test_gnl_stream_enabled_after_enable)
{
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT(stream._mutex != ft_nullptr);
    return (1);
}

// FND-09q1
FT_TEST(test_gnl_stream_direct_disable)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT(stream._mutex == ft_nullptr);
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// FND-09q2
FT_TEST(test_gnl_stream_repeated_disable)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT(stream._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT(stream._mutex == ft_nullptr);
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// FND-09q3
FT_TEST(test_gnl_stream_disable_and_reenable)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.disable_thread_safety());
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT(stream._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// GNR-L04
FT_TEST(test_gnl_stream_repeat_enable_no_allocations)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    auto *original = stream._mutex;
    test_cma_failure_controller control{};
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(control));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(control));
    const auto status = stream.enable_thread_safety();
    const auto attempts = control.allocation_attempts;
    const auto ended = test_cma_failure_controller_end(control);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, ended);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, status);
    FT_ASSERT_EQ(0U, attempts);
    FT_ASSERT(original == stream._mutex);
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// FND-10h1
FT_TEST(test_gnl_stream_enable_wrapper_failure)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(1, check_enable_retry(stream, FT_FALSE));
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// FND-10h2
FT_TEST(test_gnl_stream_enable_native_failure)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(1, check_enable_retry(stream, FT_TRUE));
    FT_ASSERT_EQ(FT_FALSE, stream.is_thread_safe());
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}

// FND-10a1
FT_TEST(test_gnl_stream_repeated_eof)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    char sample_char = 'x';
    data.result = 0;
    FT_ASSERT_EQ(0, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    FT_ASSERT_EQ(0, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(2, data.calls);
    FT_ASSERT_EQ('x', sample_char);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    return (1);
}

// FND-10b2
FT_TEST(test_gnl_stream_failure_after_data)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    char sample_char = 'x';
    FT_ASSERT_EQ(1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ('Q', sample_char);
    data.result = -1;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(2, data.calls);
    FT_ASSERT_EQ('Q', sample_char);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    return (1);
}

// FND-10f1
FT_TEST(test_gnl_stream_oversized_count)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    char sample_char = 'x';
    data.result = 2;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(1, data.calls);
    FT_ASSERT_EQ('x', sample_char);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    return (1);
}

// GNR-07
FT_TEST(test_gnl_stream_null_buffer)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    char sample_char = 'x';
    data.result = 0;
    FT_ASSERT_EQ(-1, stream.read(ft_nullptr, 1));
    FT_ASSERT_EQ(0, data.calls);
    FT_ASSERT_EQ('x', sample_char);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    return (1);
}

// GNR-08
FT_TEST(test_gnl_stream_size_above_signed_range)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    char sample_char = 'x';
    data.result = 0;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, UINT64_MAX));
    FT_ASSERT_EQ(0, data.calls);
    FT_ASSERT_EQ('x', sample_char);
    FT_ASSERT_EQ(FT_FALSE, stream._mutex->lockState());
    return (1);
}

// FND-09n2
FT_TEST(test_gnl_stream_reset_callback)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(1, check_readable(stream, data));
    stream.reset();
    FT_ASSERT_EQ(1, check_empty(stream));
    char sample_char = 0;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(1, data.calls);
    return (1);
}

// FND-09k4
FT_TEST(test_gnl_stream_callback_move_fresh)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, check_empty(stream));
    FT_ASSERT_EQ(1, check_readable(target, data));
    char sample_char = 0;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(1, data.calls);
    callback_data next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &next));
    FT_ASSERT_EQ(1, check_readable(stream, next));
    FT_ASSERT_EQ(1, check_readable(target, data));
    return (1);
}

// GNR-L05
FT_TEST(test_gnl_stream_callback_move_destroyed)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(1, check_empty(stream));
    FT_ASSERT_EQ(1, check_readable(target, data));
    char sample_char = 0;
    FT_ASSERT_EQ(-1, stream.read(&sample_char, 1));
    FT_ASSERT_EQ(1, data.calls);
    callback_data next;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &next));
    FT_ASSERT_EQ(1, check_readable(stream, next));
    FT_ASSERT_EQ(1, check_readable(target, data));
    return (1);
}

// FND-09l2
FT_TEST(test_gnl_stream_move_destroyed_source_to_fresh)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.destroy());
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(stream));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, stream._initialised_state);
    FT_ASSERT_EQ(1, check_empty(target));
    FT_ASSERT_EQ(0, data.calls);
    return (1);
}

// FND-09l4
FT_TEST(test_gnl_stream_move_rejects_source_lock_failure)
{
    callback_data data;
    gnl_stream stream;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.init_from_callback(scripted_read, &data));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, stream.enable_thread_safety());
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    callback_data replaced;
    gnl_stream target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.init_from_callback(scripted_read, &replaced));
    const auto saved = pt_recursive_mutex_lock_override_error_code.exchange(FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto result = target.move(stream);
    pt_recursive_mutex_lock_override_error_code.store(saved);
    FT_ASSERT_EQ(static_cast<uint32_t>(FT_ERR_SYS_MUTEX_LOCK_FAILED), result);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_EQ(1, check_empty(target));
    FT_ASSERT_EQ(0, replaced.calls);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, stream._initialised_state);
    FT_ASSERT_EQ(FT_TRUE, stream.is_thread_safe());
    FT_ASSERT_EQ(1, check_readable(stream, data));
    return (1);
}
