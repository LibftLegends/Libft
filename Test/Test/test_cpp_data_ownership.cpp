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

// DBN-L01
FT_TEST(test_cpp_data_buffer_dbn_l01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        DataBuffer owner;
        FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DBN-L02
FT_TEST(test_cpp_data_buffer_dbn_l02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// DBN-L03
FT_TEST(test_cpp_data_buffer_dbn_l03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// DBN-L04
FT_TEST(test_cpp_data_buffer_dbn_l04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// DBN-L05
FT_TEST(test_cpp_data_buffer_dbn_l05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    return (1);
}

// DBN-L06
FT_TEST(test_cpp_data_buffer_dbn_l06)
{
    DataBuffer owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "DataBuffer::initialize",
        "DataBuffer::initialize", [&]() { (void)owner.initialize(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// DBN-L07
FT_TEST(test_cpp_data_buffer_dbn_l07)
{
    DataBuffer owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "DataBuffer::move",
        "DataBuffer::move", [&]() { (void)owner.move(owner); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// DBN-L08
FT_TEST(test_cpp_data_buffer_dbn_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = source._mutex;
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == source._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBN-L09
FT_TEST(test_cpp_data_buffer_dbn_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = source._mutex;
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == source._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBN-L10
FT_TEST(test_cpp_data_buffer_dbn_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = source._mutex;
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == source._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBN-L11
FT_TEST(test_cpp_data_buffer_dbn_l11)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = source._mutex;
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == source._mutex);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBN-L12
FT_TEST(test_cpp_data_buffer_dbn_l12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// CDB-04
FT_TEST(test_cpp_data_buffer_cdb_04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// CDB-05
FT_TEST(test_cpp_data_buffer_cdb_05)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    return (1);
}

// DBD-L07
FT_TEST(test_cpp_data_buffer_dbd_l07)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner._operation_error);
    FT_ASSERT(trace.used > 0U && trace.events[0] == 97);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBD-L08
FT_TEST(test_cpp_data_buffer_dbd_l08)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner._operation_error);
    FT_ASSERT(trace.used > 0U && trace.events[0] == 97);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBD-L09
FT_TEST(test_cpp_data_buffer_dbd_l09)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._buffer.enable_thread_safety());
    const auto *identity = source._buffer.begin();
    const auto *mutex = parser_vector_probe::mutex(source._buffer);
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT(mutex != ft_nullptr);
    math_lock_trace trace(mutex, ft_nullptr, mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_error());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner._operation_error);
    FT_ASSERT(trace.used > 0U && trace.events[0] == 97);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(mutex == parser_vector_probe::mutex(source._buffer));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    return (1);
}

// DBN-L13
FT_TEST(test_cpp_data_buffer_dbn_l13)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(sizeof(pt_recursive_mutex), heap.control.denied_size);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// DBN-L14
FT_TEST(test_cpp_data_buffer_dbn_l14)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    const auto allocations = heap.control.allocation_attempts;
    const auto resizes = heap.control.reallocation_attempts;
    pt_recursive_mutex_fail_native_allocation_for_test = true;
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_error());
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(resizes + 0U, heap.control.reallocation_attempts);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !pt_recursive_mutex_fail_native_allocation_for_test);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    return (1);
}

// CDB-01
FT_TEST(test_cpp_data_buffer_cdb_01)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    const auto allocations = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 32U + sizeof(ft_size_t));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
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

// CDB-02
FT_TEST(test_cpp_data_buffer_cdb_02)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    const auto allocations = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 32U + sizeof(ft_size_t));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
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

// CDB-03
FT_TEST(test_cpp_data_buffer_cdb_03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("987654321098765432109876543210", 30U));
    FT_ASSERT(owner.seek(2U));
    const auto allocations = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.initialize(source));
    FT_ASSERT_EQ(allocations + 1U, heap.control.allocation_attempts);
    FT_ASSERT(heap.control.denied_size >= 32U + sizeof(ft_size_t));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._buffer.is_initialised());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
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
