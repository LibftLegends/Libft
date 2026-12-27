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
#include <stdexcept>

namespace
{
struct record_value
{
    int32_t number = 73;
    mutable uint32_t calls = 0;
    int32_t failure = FT_ERR_SUCCESS;
};

std::ostream &operator<<(std::ostream &output, const record_value &value)
{
    ++value.calls;
    if (value.failure == FT_ERR_IO)
        output.setstate(std::ios::failbit);
    if (value.failure == FT_ERR_INTERNAL)
        throw std::runtime_error("record");
    return (output << value.number);
}

ft_istringstream &operator>>(ft_istringstream &input, record_value &value)
{
    ++value.calls;
    if (value.failure != FT_ERR_SUCCESS)
    {
        (void)input.set_error(value.failure);
        return (input);
    }
    return (input >> value.number);
}
}

// DB-R02
FT_TEST(test_cpp_data_buffer_db_r02)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    record_value value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner << value).get_error());
    FT_ASSERT_EQ(1U, value.calls);
    ft_size_t length = 0;
    FT_ASSERT_EQ(0U + sizeof(length) + 2U, owner.size());
    std::memcpy(&length, owner._buffer.begin() + 0U, sizeof(length));
    FT_ASSERT_EQ(2U, length);
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + 0U + sizeof(length), "73", length));
    return (1);
}

// DB-R04
FT_TEST(test_cpp_data_buffer_db_r04)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("9", 1U));
    record_value value;
    value.failure = FT_ERR_IO;
    FT_ASSERT_EQ(FT_ERR_IO, (owner << value).get_error());
    FT_ASSERT_EQ(FT_ERR_IO, owner.get_operation_error());
    FT_ASSERT_EQ(1U, value.calls);
    ft_size_t length = 0;
    FT_ASSERT_EQ(0U + sizeof(length) + 1U, owner.size());
    std::memcpy(&length, owner._buffer.begin() + 0U, sizeof(length));
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + 0U + sizeof(length), "9", length));
    value.failure = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner << value).get_error());
    FT_ASSERT_EQ(2U, value.calls);
    FT_ASSERT_EQ(2U * sizeof(ft_size_t) + 3U, owner.size());
    return (1);
}

// DB-R05
FT_TEST(test_cpp_data_buffer_db_r05)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("9", 1U));
    record_value value;
    value.failure = FT_ERR_INTERNAL;
    FT_ASSERT_EQ(FT_ERR_INTERNAL, (owner << value).get_error());
    FT_ASSERT_EQ(FT_ERR_INTERNAL, owner.get_operation_error());
    FT_ASSERT_EQ(1U, value.calls);
    ft_size_t length = 0;
    FT_ASSERT_EQ(0U + sizeof(length) + 1U, owner.size());
    std::memcpy(&length, owner._buffer.begin() + 0U, sizeof(length));
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + 0U + sizeof(length), "9", length));
    value.failure = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner << value).get_error());
    FT_ASSERT_EQ(2U, value.calls);
    FT_ASSERT_EQ(2U * sizeof(ft_size_t) + 3U, owner.size());
    return (1);
}

// DB-R08
FT_TEST(test_cpp_data_buffer_db_r08)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    record_value value;
    value.failure = FT_ERR_IO;
    record_value skipped;
    auto result = owner << 9 << value << skipped;
    FT_ASSERT_EQ(FT_ERR_IO, result.get_error());
    FT_ASSERT_EQ(1U, value.calls);
    FT_ASSERT_EQ(0U, skipped.calls);
    ft_size_t length = 0;
    FT_ASSERT_EQ(0U + sizeof(length) + 1U, owner.size());
    std::memcpy(&length, owner._buffer.begin() + 0U, sizeof(length));
    FT_ASSERT_EQ(1U, length);
    FT_ASSERT_EQ(0, std::memcmp(owner._buffer.begin() + 0U + sizeof(length), "9", length));
    return (1);
}

// DB-R14
FT_TEST(test_cpp_data_buffer_db_r14)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("abc", 3U));
    int32_t output = 71;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, (owner >> output).get_error());
    FT_ASSERT_EQ(71, output);
    FT_ASSERT_EQ(0U, owner._read_pos);
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> text).get_error());
    FT_ASSERT_EQ(0, std::strcmp(text.c_str(), "abc"));
    return (1);
}

// DBN-O09
FT_TEST(test_cpp_data_buffer_dbn_o09)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("12a", 3U));
    int32_t output = 71;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, (owner >> output).get_error());
    FT_ASSERT_EQ(71, output);
    FT_ASSERT_EQ(0U, owner._read_pos);
    ft_string text;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, text.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> text).get_error());
    FT_ASSERT_EQ(0, std::strcmp(text.c_str(), "12a"));
    return (1);
}

// DB-R16
FT_TEST(test_cpp_data_buffer_db_r16)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("42", 2U));
    record_value value;
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, (owner >> value).get_error());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.get_operation_error());
    FT_ASSERT_EQ(0U, value.calls);
    FT_ASSERT_EQ(0U, owner._read_pos);
    FT_ASSERT_EQ(73, value.number);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(5U, heap.control.request_bytes[0]);
    FT_ASSERT_EQ(3U, heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    value.failure = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> value).get_error());
    FT_ASSERT_EQ(42, value.number);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DB-R17
FT_TEST(test_cpp_data_buffer_db_r17)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("42", 2U));
    record_value value;
    value.failure = FT_ERR_INVALID_ARGUMENT;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, (owner >> value).get_error());
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, owner.get_operation_error());
    FT_ASSERT_EQ(1U, value.calls);
    FT_ASSERT_EQ(0U, owner._read_pos);
    FT_ASSERT_EQ(73, value.number);
    value.failure = FT_ERR_SUCCESS;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> value).get_error());
    FT_ASSERT_EQ(42, value.number);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DBN-O01
FT_TEST(test_cpp_data_buffer_dbn_o01)
{
    data_buffer_proxy proxy;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    FT_ASSERT(proxy._data_buffer == ft_nullptr);
    return (1);
}

// DBN-O02
FT_TEST(test_cpp_data_buffer_dbn_o02)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto proxy = owner << 7;
    data_buffer_proxy copy(proxy);
    FT_ASSERT(copy._data_buffer == &owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, copy.get_error());
    return (1);
}

// DBN-O03
FT_TEST(test_cpp_data_buffer_dbn_o03)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    int32_t output = 71;
    auto failed = owner >> output;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, failed.get_error());
    data_buffer_proxy moved(ft_move(failed));
    FT_ASSERT(moved._data_buffer == &owner && !failed._data_buffer);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, moved.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, failed.get_error());
    return (1);
}

// DBN-O04
FT_TEST(test_cpp_data_buffer_dbn_o04)
{
    data_buffer_proxy proxy;
    record_value value;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, (proxy << value).get_error());
    FT_ASSERT_EQ(0U, value.calls);
    return (1);
}

// DBN-O05
FT_TEST(test_cpp_data_buffer_dbn_o05)
{
    data_buffer_proxy proxy;
    int32_t output = 71;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, (proxy >> output).get_error());
    FT_ASSERT_EQ(71, output);
    return (1);
}

// DBN-O06
FT_TEST(test_cpp_data_buffer_dbn_o06)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("x", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("25", 2U));
    int32_t output = 71;
    int32_t second = 17;
    auto first = owner >> output;
    auto next = first >> second;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, first.get_error());
    FT_ASSERT_EQ(first.get_error(), next.get_error());
    FT_ASSERT_EQ(17, second);
    FT_ASSERT_EQ(0U, owner.tell());
    FT_ASSERT(owner.seek(sizeof(ft_size_t) + 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> second).get_error());
    FT_ASSERT_EQ(25, second);
    return (1);
}

// DBN-O07
FT_TEST(test_cpp_data_buffer_dbn_o07)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    auto first = owner << 7;
    auto next = first << 15;
    int32_t x = 0;
    int32_t y = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> x >> y).get_error());
    FT_ASSERT(first._data_buffer == &owner && next._data_buffer == &owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.get_error());
    FT_ASSERT_EQ(7, x);
    FT_ASSERT_EQ(15, y);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DBN-O08
FT_TEST(test_cpp_data_buffer_dbn_o08)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("7", 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("15", 2U));
    int32_t x = 0;
    int32_t y = 0;
    auto first = owner >> x;
    auto next = first >> y;
    FT_ASSERT(first._data_buffer == &owner && next._data_buffer == &owner);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, first.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, next.get_error());
    FT_ASSERT_EQ(7, x);
    FT_ASSERT_EQ(15, y);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DBN-O10
FT_TEST(test_cpp_data_buffer_dbn_o10)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("-2147483648", 11U));
    int32_t output = 71;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> output).get_error());
    FT_ASSERT_EQ(FT_INT32_MIN, output);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DBN-O11
FT_TEST(test_cpp_data_buffer_dbn_o11)
{
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("2147483647", 10U));
    int32_t output = 71;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (owner >> output).get_error());
    FT_ASSERT_EQ(FT_INT32_MAX, output);
    FT_ASSERT_EQ(owner.size(), owner.tell());
    return (1);
}

// DBN-O12
FT_TEST(test_cpp_data_buffer_dbn_o12)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    DataBuffer owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("", 0U));
    FT_ASSERT_EQ(owner._buffer.capacity(), owner.size());
    const auto baseline = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, owner.write_record_locked("x", 1U));
    FT_ASSERT_EQ(baseline + 1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(ft_size_t), owner.size());
    ft_size_t old = 1U;
    std::memcpy(&old, owner._buffer.begin(), sizeof(old));
    FT_ASSERT_EQ(0U, old);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.write_record_locked("x", 1U));
    FT_ASSERT_EQ(2U * sizeof(ft_size_t) + 1U, owner.size());
    return (1);
}
