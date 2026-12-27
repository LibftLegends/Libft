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

// DB-L01
FT_TEST(test_cpp_data_buffer_db_l01)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._ok && !owner._read_pos && !owner._mutex);
    return (1);
}

// DB-L05
FT_TEST(test_cpp_data_buffer_db_l05)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, owner._initialised_state);
    FT_ASSERT(owner._ok && !owner._read_pos && !owner._mutex);
    return (1);
}

// DB-L10
FT_TEST(test_cpp_data_buffer_db_l10)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    {
        DataBuffer owner;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
        FT_ASSERT(owner.seek(2U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
        FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    }
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DB-L14
FT_TEST(test_cpp_data_buffer_db_l14)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.seek(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT(identity != owner._buffer.begin());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    return (1);
}

// DB-L25
FT_TEST(test_cpp_data_buffer_db_l25)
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
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(owner.seek(1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    return (1);
}

// DB-L15
FT_TEST(test_cpp_data_buffer_db_l15)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    const auto *identity = owner._buffer.begin();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-L26
FT_TEST(test_cpp_data_buffer_db_l26)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    const auto *identity = owner._buffer.begin();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(owner));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-L17
FT_TEST(test_cpp_data_buffer_db_l17)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DB-L28
FT_TEST(test_cpp_data_buffer_db_l28)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, source._initialised_state);
    FT_ASSERT(!source._mutex && source._read_pos == 0U);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// DB-L18
FT_TEST(test_cpp_data_buffer_db_l18)
{
    DataBuffer owner;
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.initialize(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DB-L29
FT_TEST(test_cpp_data_buffer_db_l29)
{
    DataBuffer owner;
    DataBuffer source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(source.seek(2U));
    const auto *identity = source._buffer.begin();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    math_lock_trace trace(source._mutex, ft_nullptr, source._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.move(source);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, owner._initialised_state);
    FT_ASSERT(!owner._mutex && owner._read_pos == 0U);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_EQ(2U, source._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), source._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(source._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == source._buffer.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DB-G17
FT_TEST(test_cpp_data_buffer_db_g17)
{
    DataBuffer owner;
    int32_t value = 73;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "DataBuffer::operator<<",
        "DataBuffer::operator<<", [&]() { (void)(owner << value); },
        [&]() { return (value == 73); }));
    return (1);
}

// DB-G19
FT_TEST(test_cpp_data_buffer_db_g19)
{
    DataBuffer owner;
    int32_t value = 73;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "DataBuffer::operator>>",
        "DataBuffer::operator>>", [&]() { (void)(owner >> value); },
        [&]() { return (value == 73); }));
    return (1);
}

// DB-G29
FT_TEST(test_cpp_data_buffer_db_g29)
{
    DataBuffer owner;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "DataBuffer::get_error_str",
        "DataBuffer::get_error_str", [&]() { (void)owner.get_error_str(); },
        [&]() { return (FT_TRUE); }));
    return (1);
}

// DB-G30
FT_TEST(test_cpp_data_buffer_db_g30)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT_EQ(0, std::strcmp(owner.get_error_str(), ft_strerror(owner.get_error())));
    return (1);
}

// DB-T02
FT_TEST(test_cpp_data_buffer_db_t02)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *previous = owner._mutex;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT(previous && owner._mutex == previous);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DB-T03
FT_TEST(test_cpp_data_buffer_db_t03)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DB-T04
FT_TEST(test_cpp_data_buffer_db_t04)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    FT_ASSERT_EQ(2U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.disable_thread_safety());
    FT_ASSERT_EQ(1U, heap.control.allocation_slots);
    FT_ASSERT(!owner._mutex && !owner.is_thread_safe());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    return (1);
}

// DB-T08
FT_TEST(test_cpp_data_buffer_db_t08)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.size();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-T09
FT_TEST(test_cpp_data_buffer_db_t09)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.tell();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-T10
FT_TEST(test_cpp_data_buffer_db_t10)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.seek(1U);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(0U, status);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-T11
FT_TEST(test_cpp_data_buffer_db_t11)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    owner.clear();
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-R19
FT_TEST(test_cpp_data_buffer_db_r19)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    int32_t value = 73;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.operator>>(value);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status.get_error());
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-R20
FT_TEST(test_cpp_data_buffer_db_r20)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.enable_thread_safety());
    const auto *identity = owner._buffer.begin();
    int32_t value = 73;
    math_lock_trace trace(owner._mutex, ft_nullptr, owner._mutex, FT_ERR_SYS_MUTEX_LOCK_FAILED);
    const auto status = owner.operator<<(value);
    trace.stop();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, owner.get_operation_error());
    FT_ASSERT_EQ(FT_ERR_SYS_MUTEX_LOCK_FAILED, status.get_error());
    FT_ASSERT_EQ(73, value);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner._initialised_state);
    FT_ASSERT_EQ(2U, owner._read_pos);
    FT_ASSERT_EQ(32U + sizeof(ft_size_t), owner._buffer.size());
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + sizeof(ft_size_t), "12345678901234567890123456789012", 32U));
    FT_ASSERT(identity == owner._buffer.begin());
    return (1);
}

// DB-R22
FT_TEST(test_cpp_data_buffer_db_r22)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    const auto last = owner.size();
    FT_ASSERT(owner.seek(last));
    FT_ASSERT_EQ(last, owner.tell());
    return (1);
}

// DB-R23
FT_TEST(test_cpp_data_buffer_db_r23)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12345678901234567890123456789012", 32U));
    FT_ASSERT(owner.seek(2U));
    owner.clear();
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.get_operation_error());
    FT_ASSERT_EQ(0U, owner.size());
    FT_ASSERT_EQ(0U, owner.tell());
    return (1);
}
