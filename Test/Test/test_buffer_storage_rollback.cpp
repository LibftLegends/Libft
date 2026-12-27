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

struct buffer_storage_scope
{
    test_cma_failure_controller controller = {};

    ~buffer_storage_scope()
    {
        test_cma_failure_controller_destroy(controller);
    }
};


// BMR-02
FT_TEST(test_buffer_slice_past_end_zero)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(12U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set_read_position(1U));
    const uint8_t *old_storage = output.data();
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, buffer.slice(9U, 0U, output));
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(output.data() == old_storage);
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(12U, output.capacity());
    FT_ASSERT_EQ(1U, output.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "old", 3U));
    return (1);
}

// BMR-03
FT_TEST(test_buffer_shrink_exact_no_reallocation)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.shrink_to_fit());
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    return (1);
}

// FND-07b.1
FT_TEST(test_buffer_reserve_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.reserve(12U));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.reserve(12U));
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}

// FND-07c.1
FT_TEST(test_buffer_append_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.append("wxyz", 4U));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("wxyz", 4U));
    FT_ASSERT_EQ(12U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefghwxyz", 12U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}

// FND-07d.1
FT_TEST(test_buffer_append_other_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    ft_byte_buffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(4U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("wxyz", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_read_position(1U));
    const uint8_t *source_data = source.data();
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.append_buffer(source));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(source.data() == source_data);
    FT_ASSERT_EQ(4U, source.size());
    FT_ASSERT_EQ(1U, source.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(source.data(), "wxyz", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_buffer(source));
    FT_ASSERT_EQ(12U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefghwxyz", 12U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}

// FND-07e.1
FT_TEST(test_buffer_shrink_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(32U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abc", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.shrink_to_fit());
    FT_ASSERT_EQ(3U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(32U, buffer.capacity());
    FT_ASSERT_EQ(3U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abc", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.shrink_to_fit());
    FT_ASSERT_EQ(3U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abc", 3U));
    FT_ASSERT_EQ(3U, buffer.capacity());
    return (1);
}

// BUF-OP-13
FT_TEST(test_buffer_prepend_other_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    ft_byte_buffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(4U, FT_TRUE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.append("wxyz", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.set_read_position(1U));
    const uint8_t *source_data = source.data();
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.prepend_buffer(source));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(source.data() == source_data);
    FT_ASSERT_EQ(4U, source.size());
    FT_ASSERT_EQ(1U, source.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(source.data(), "wxyz", 4U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.prepend_buffer(source));
    FT_ASSERT_EQ(12U, buffer.size());
    FT_ASSERT_EQ(6U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "wxyzabcdefgh", 12U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}

// BUF-OP-30
FT_TEST(test_buffer_slice_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    ft_byte_buffer output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize(12U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.append("old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.set_read_position(1U));
    const uint8_t *old_storage = output.data();
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_ALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.slice(2U, 4U, output));
    FT_ASSERT_EQ(4U, controller.denied_size);
    FT_ASSERT_EQ(allocations + 1U, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT(output.data() == old_storage);
    FT_ASSERT_EQ(3U, output.size());
    FT_ASSERT_EQ(12U, output.capacity());
    FT_ASSERT_EQ(1U, output.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "old", 3U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.slice(2U, 4U, output));
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_TRUE, output.is_initialised());
    FT_ASSERT_EQ(FT_TRUE, output.is_fixed_capacity());
    FT_ASSERT_EQ(0U, output.read_position());
    FT_ASSERT_EQ(4U, output.size());
    FT_ASSERT_EQ(0, ft_memcmp(output.data(), "cdef", 4U));
    return (1);
}

// BMR-05
FT_TEST(test_buffer_self_append_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.append_buffer(buffer));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append_buffer(buffer));
    FT_ASSERT_EQ(16U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefghabcdefgh", 16U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}

// BMR-06
FT_TEST(test_buffer_self_prepend_allocation_failure_retry)
{
    buffer_storage_scope scope;
    test_cma_failure_controller &controller = scope.controller;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_initialize(controller));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_begin(controller));
    ft_byte_buffer buffer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.initialize(8U, FT_FALSE));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.append("abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.set_read_position(2U));
    const uint8_t *storage = buffer.data();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.enable_thread_safety());
    const ft_size_t allocations = controller.allocation_attempts;
    const ft_size_t reallocations = controller.reallocation_attempts;
    const ft_size_t slots = controller.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, test_cma_failure_controller_fail_next(controller, TEST_CMA_FAILURE_REALLOCATE));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, buffer.prepend_buffer(buffer));
    FT_ASSERT_EQ(16U, controller.denied_size);
    FT_ASSERT_EQ(allocations, controller.allocation_attempts);
    FT_ASSERT_EQ(reallocations + 1U, controller.reallocation_attempts);
    FT_ASSERT_EQ(slots, controller.allocation_slots);
    FT_ASSERT_EQ(0U, buffer._mutex->_lock_depth.load());
    FT_ASSERT(buffer.data() == storage);
    FT_ASSERT_EQ(8U, buffer.capacity());
    FT_ASSERT_EQ(8U, buffer.size());
    FT_ASSERT_EQ(2U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefgh", 8U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, buffer.prepend_buffer(buffer));
    FT_ASSERT_EQ(16U, buffer.size());
    FT_ASSERT_EQ(10U, buffer.read_position());
    FT_ASSERT_EQ(0, ft_memcmp(buffer.data(), "abcdefghabcdefgh", 16U));
    FT_ASSERT_EQ(16U, buffer.capacity());
    return (1);
}
