#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "test_parser_argument_fixture.hpp"
#include "../../Modules/CPP_class/class_string.hpp"
#include <cstring>
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "../../Modules/Basic/limits.hpp"
#include "../../Modules/CPP_class/class_big_number.hpp"

// BN-S01
FT_TEST(test_cpp_hex_parse_zero_1)
{
    auto *result = big_number_from_hex_string("G");
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result->get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
    FT_ASSERT(!result->is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BN-S02
FT_TEST(test_cpp_hex_parse_zero_2)
{
    auto *result = big_number_from_hex_string(ft_nullptr);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, result->get_error());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, result->_initialised_state);
    FT_ASSERT_EQ(0, std::strcmp((*result).c_str(), "0"));
    FT_ASSERT(!result->is_negative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    return (1);
}

// BN-F02
FT_TEST(test_cpp_number_format_stage_2)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("43981");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    auto *result = value.to_string_base(16);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result->get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "43981"));
    result = value.to_string_base(16);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), "ABCD"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-F04
FT_TEST(test_cpp_number_format_stage_4)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("1000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000013");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    auto *result = value.to_string_base(16);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result->get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(544U, heap.control.request_bytes[0]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "1000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000013"));
    result = value.to_string_base(16);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), "3954002148FB4866B8573E6FBAF41137BA3EAAD82AEBF2A53BBECC58CE1775FB2796242FFAF06C4955DF4A2F7EE547354A5EEBB607BB6598B9496998C05D301900DB46C66F27FEFD77987CE701029FD81CA52A2ADE17EF4DE5B7A0010BE84896DA538C31CCF853A8775AEDDF86779918980A5C18261DA7792963D269AF341777CB0B90BC37452F4EDC7D9B29D45DA512F9EBB2895DF4E0EB41525C9E1100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000D"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-F05
FT_TEST(test_cpp_number_format_stage_5)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("43981");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    auto *result = value.to_string_base(10);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(sizeof(ft_string), heap.control.denied_size);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "43981"));
    result = value.to_string_base(10);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), "43981"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// BN-F06
FT_TEST(test_cpp_number_format_stage_6)
{
    ft_big_number value;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.initialize());
    value.assign("43981");
    FT_ASSERT_EQ(FT_ERR_SUCCESS, value.get_error());
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    auto *result = big_number_to_hex_string(value);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, value.get_error());
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, result->get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(0, std::strcmp(value.c_str(), "43981"));
    result = big_number_to_hex_string(value);
    FT_ASSERT(result != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_EQ(0, std::strcmp(result->c_str(), "ABCD"));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->destroy());
    delete result;
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}
