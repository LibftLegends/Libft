#include "../test_internal.hpp"
#include "../../Modules/Buffer/byte_buffer.hpp"
#include "../../Modules/Buffer/byte_buffer_internal.hpp"
#include "../../Modules/Buffer/buffer_endian.hpp"
#include "../../Modules/Basic/basic.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_cma_failure_injection.hpp"
#include "test_lifecycle_guard_fixture.hpp"
#include "../../Modules/PThread/pthread_internal.hpp"

struct buffer_failure_scope
{
    test_cma_failure_controller controller = {};

    ~buffer_failure_scope()
    {
        test_cma_failure_controller_destroy(controller);
    }
};

static int32_t buffer_counting_reader(uint8_t *destination, ft_size_t length,
    void *context) noexcept
{
    uint32_t *calls = static_cast<uint32_t *>(context);
    *calls += 1U;
    ft_memset(destination, 0x5A, length);
    return (FT_ERR_SUCCESS);
}

// BUF-LC-01
FT_TEST(test_buffer_destructor_releases_resources)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    {
        ft_byte_buffer buffer;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
        FT_ASSERT(buffer._mutex != ft_nullptr);
        FT_ASSERT(controller.allocation_slots >= 2U);
    }
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    return (1);
}

// BUF-LC-02
FT_TEST(test_buffer_initialize_capacity_no_memory_retry)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.initialize(13U, FT_TRUE));
    FT_ASSERT_EQ(13U, controller.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, buffer._initialised_state);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT(buffer._data == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(13U, FT_TRUE));
    FT_ASSERT_EQ(13U, buffer.capacity());
    FT_ASSERT_EQ(FT_TRUE, buffer.is_fixed_capacity());
    return (1);
}

// BUF-LC-03
FT_TEST(test_buffer_initialize_reader_no_memory_retry)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    uint32_t calls = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.initialize_from_reader(13U, buffer_counting_reader, &calls));
    FT_ASSERT_EQ(13U, controller.denied_size);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, buffer._initialised_state);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    FT_ASSERT(buffer._data == ft_nullptr);
    FT_ASSERT_EQ(0U, calls);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize_from_reader(13U, buffer_counting_reader, &calls));
    FT_ASSERT_EQ(13U, buffer.capacity());
    FT_ASSERT_EQ(FT_TRUE, buffer.is_fixed_capacity());
    FT_ASSERT_EQ(1U, calls);
    FT_ASSERT_EQ(13U, buffer.size());
    FT_ASSERT_EQ(0x5AU, buffer.data()[12]);
    return (1);
}

// BUF-LC-10
FT_TEST(test_buffer_initialize_reader_twice)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(16U, FT_FALSE));
    uint32_t calls = 0U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)buffer.initialize_from_reader(13U, buffer_counting_reader, &calls);
        return ;
    }));
    FT_ASSERT_EQ(0U, calls);
    return (1);
}

// BUF-LC-08
FT_TEST(test_buffer_fresh_destroy_preserves_state)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, buffer._initialised_state);
    FT_ASSERT_EQ(0U, controller.allocation_attempts);
    FT_ASSERT_EQ(0U, controller.allocation_slots);
    return (1);
}

// FND-06l.2
FT_TEST(test_buffer_self_move_preserves_resources)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.move(buffer));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, buffer._initialised_state);
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-LC-06
FT_TEST(test_buffer_copy_storage_failure)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, destination.initialize(buffer));
    FT_ASSERT_EQ(8U, controller.denied_size);
    FT_ASSERT_EQ(1U, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._data == ft_nullptr);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, destination._capacity);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(buffer));
    FT_ASSERT_EQ(8U, destination.capacity());
    FT_ASSERT_EQ(8U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(destination.data(), "abcdefgh", 8U));
    FT_ASSERT(destination.data() != storage);
    return (1);
}

// BUF-LC-05
FT_TEST(test_buffer_initialize_locked_source_into_fresh)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    const ft_size_t slots = controller.allocation_slots;
    ft_byte_buffer destination;
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = destination.initialize(buffer);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._data == ft_nullptr);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, destination._capacity);
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(buffer));
    FT_ASSERT_EQ(8U, destination.capacity());
    FT_ASSERT_EQ(8U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(destination.data(), "abcdefgh", 8U));
    return (1);
}

// BMR-L01
FT_TEST(test_buffer_initialize_locked_source_into_live)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    const ft_size_t slots = controller.allocation_slots;
    ft_byte_buffer destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(slots + 1U, controller.allocation_slots);
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = destination.initialize(buffer);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._data == ft_nullptr);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, destination._capacity);
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(buffer));
    FT_ASSERT_EQ(8U, destination.capacity());
    FT_ASSERT_EQ(8U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(destination.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-LC-07
FT_TEST(test_buffer_move_locked_source_into_fresh)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    const ft_size_t slots = controller.allocation_slots;
    ft_byte_buffer destination;
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = destination.move(buffer);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._data == ft_nullptr);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, destination._capacity);
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(buffer));
    FT_ASSERT_EQ(8U, destination.capacity());
    FT_ASSERT_EQ(8U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(destination.data(), "abcdefgh", 8U));
    return (1);
}

// BMR-L02
FT_TEST(test_buffer_move_locked_source_into_live)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    const ft_size_t slots = controller.allocation_slots;
    ft_byte_buffer destination;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.initialize(4U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.append("old", 3U));
    FT_ASSERT_EQ(slots + 1U, controller.allocation_slots);
    pt_recursive_mutex_fail_lock_for_test = buffer._mutex;
    const int32_t result = destination.move(buffer);
    pt_recursive_mutex_fail_lock_for_test = ft_nullptr;
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, result);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, destination._initialised_state);
    FT_ASSERT(destination._data == ft_nullptr);
    FT_ASSERT(destination._mutex == ft_nullptr);
    FT_ASSERT_EQ(0U, destination._capacity);
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, destination.move(buffer));
    FT_ASSERT_EQ(8U, destination.capacity());
    FT_ASSERT_EQ(8U, destination.size());
    FT_ASSERT_EQ(2U, destination.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(destination.data(), "abcdefgh", 8U));
    return (1);
}

// BUF-TS-01
FT_TEST(test_buffer_disable_without_mutex)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, buffer._initialised_state);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    FT_ASSERT(buffer._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, buffer._initialised_state);
    return (1);
}

// BUF-TS-02
FT_TEST(test_buffer_native_mutex_allocation_retry)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    pt_recursive_mutex_fail_native_allocation_for_test = FT_TRUE;
    const int32_t result = buffer.enable_thread_safety();
    const ft_bool consumed = !pt_recursive_mutex_fail_native_allocation_for_test;
    pt_recursive_mutex_fail_native_allocation_for_test = FT_FALSE;
    FT_ASSERT(consumed);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result);
    FT_ASSERT(buffer._mutex == ft_nullptr);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT(buffer._mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    return (1);
}

// BUF-TS-P2
FT_TEST(test_buffer_wrapper_allocation_retry)
{
    buffer_failure_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.enable_thread_safety());
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), controller.denied_size);
    FT_ASSERT(buffer._mutex == ft_nullptr);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT(buffer._mutex != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    return (1);
}

// BUF-TS-03
FT_TEST(test_buffer_enable_twice_same_mutex)
{
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const pt_recursive_mutex *mutex = buffer._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    FT_ASSERT(buffer._mutex == mutex);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.consume(1U));
    FT_ASSERT_EQ(0U, mutex->_lock_depth.load());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.disable_thread_safety());
    return (1);
}
