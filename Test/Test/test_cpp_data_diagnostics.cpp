#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_data_buffer.hpp"
#include "test_parser_vector_probe.hpp"

namespace
{
struct release_log
{
    static inline thread_local release_log *current = ft_nullptr;
    decltype(pt_recursive_mutex_after_destroy_for_test) previous = pt_recursive_mutex_after_destroy_for_test;
    const pt_recursive_mutex *outer = ft_nullptr;
    const pt_recursive_mutex *inner = ft_nullptr;
    int32_t outer_status;
    int32_t inner_status;
    uint32_t order = 0;

    release_log(int32_t first, int32_t second) : outer_status(first), inner_status(second)
    {
        current = this;
        pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
            if (mutex == current->outer)
            {
                current->order = current->order * 10U + 1U;
                return (current->outer_status);
            }
            if (mutex == current->inner)
            {
                current->order = current->order * 10U + 2U;
                return (current->inner_status);
            }
            return (FT_ERR_SUCCESS);
        };
    }

    void watch(DataBuffer &value)
    {
        outer = value._mutex;
        inner = parser_vector_probe::mutex(value._buffer);
    }

    ~release_log()
    {
        pt_recursive_mutex_after_destroy_for_test = previous;
        current = ft_nullptr;
    }
};
}

// DBN-X03
FT_TEST(test_cpp_data_buffer_dbn_x03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_INTERNAL, FT_ERR_SUCCESS);
        releases.watch(owner);
        math_lock_trace trace(source._mutex, ft_nullptr, ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
        trace.stop();
        FT_ASSERT(trace.matches(""));
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DBN-X04
FT_TEST(test_cpp_data_buffer_dbn_x04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_INTERNAL, FT_ERR_SUCCESS);
        releases.watch(owner);
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.initialize(source));
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBN-X05
FT_TEST(test_cpp_data_buffer_dbn_x05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_INTERNAL, FT_ERR_SUCCESS);
        releases.watch(owner);
        math_lock_trace trace(source._mutex, ft_nullptr, ft_nullptr);
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.move(source));
        trace.stop();
        FT_ASSERT(trace.matches(""));
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DBN-X06
FT_TEST(test_cpp_data_buffer_dbn_x06)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_INTERNAL, FT_ERR_SUCCESS);
        releases.watch(owner);
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.move(source));
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBN-X07
FT_TEST(test_cpp_data_buffer_dbn_x07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_INTERNAL, FT_ERR_IO);
        releases.watch(owner);
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.destroy());
        FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DBD-L04
FT_TEST(test_cpp_data_buffer_dbd_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner._buffer.enable_thread_safety());
    {
        release_log releases(FT_ERR_SUCCESS, FT_ERR_IO);
        releases.watch(owner);
        FT_ASSERT_EQ(FT_ERR_IO, owner.destroy());
        FT_ASSERT_EQ(FT_ERR_IO, owner.get_error());
        FT_ASSERT_EQ(12U, releases.order);
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DBD-L01
FT_TEST(test_cpp_data_buffer_dbd_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    {
        DataBuffer owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
        FT_ASSERT(owner.seek(2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT(!peer.seek(1000U));
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_operation_error());
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DBD-L05
FT_TEST(test_cpp_data_buffer_dbd_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    release_log releases(FT_ERR_INTERNAL, FT_ERR_SUCCESS);
    {
        DataBuffer owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
        FT_ASSERT(owner.seek(2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        releases.watch(owner);
        FT_ASSERT(!peer.seek(1000U));
        FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_operation_error());
    }
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, peer.get_error());
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, releases.order);
    return (1);
}

// DBD-L02
FT_TEST(test_cpp_data_buffer_dbd_l02)
{
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT(!source.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_operation_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner._operation_error);
    FT_ASSERT(!owner._ok);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBD-L06
FT_TEST(test_cpp_data_buffer_dbd_l06)
{
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT(!source.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, source.get_operation_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner._operation_error);
    FT_ASSERT(!owner._ok);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBD-L03
FT_TEST(test_cpp_data_buffer_dbd_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    const auto prior = pt_recursive_mutex_after_destroy_for_test;
    static thread_local const pt_recursive_mutex *target;
    target = owner._mutex;
    pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *mutex) -> int32_t {
        if (target != mutex)
            return (FT_ERR_SUCCESS);
        target = ft_nullptr;
        return (FT_ERR_INTERNAL);
    };
    const auto status = owner.disable_thread_safety();
    pt_recursive_mutex_after_destroy_for_test = prior;
    FT_ASSERT(target == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_error());
    FT_ASSERT(owner._mutex == ft_nullptr);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DBD-O01
FT_TEST(test_cpp_data_buffer_dbd_o01)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(!owner.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    FT_ASSERT_EQ(FT_FALSE, owner.good());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    return (1);
}

// DBD-O02
FT_TEST(test_cpp_data_buffer_dbd_o02)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(!owner.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    FT_ASSERT_EQ(FT_TRUE, owner.bad());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    return (1);
}

// DBD-O03
FT_TEST(test_cpp_data_buffer_dbd_o03)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(!owner.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    FT_ASSERT_EQ(FT_FALSE, static_cast<ft_bool>(owner));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    return (1);
}

// DBD-O04
FT_TEST(test_cpp_data_buffer_dbd_o04)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    DataBuffer peer;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, peer.initialize());
    FT_ASSERT(!owner.seek(1000U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    FT_ASSERT(peer.seek(0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    return (1);
}
