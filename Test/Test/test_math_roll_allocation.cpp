#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/roll.hpp"
#include "../../Modules/Math/math_internal.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cstring>


// Same layout as the private evaluator stack element in math_eval.cpp.
struct math_frame_layout
{
    int32_t sum;
    int32_t term;
    char sum_operator;
    char term_operator;
    ft_bool negate;
};

// MRAF-01
FT_TEST(test_math_roll_storage_flat_result)
{
    const char input[] = "7";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    int32_t *result = math_eval(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_eval(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-02
FT_TEST(test_math_roll_storage_frame_first)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    int32_t *result = math_eval(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.denied_size);
    result = math_eval(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-03
FT_TEST(test_math_roll_storage_frame_second)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    int32_t *result = math_eval(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.denied_size);
    result = math_eval(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-04
FT_TEST(test_math_roll_storage_deep_result)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    int32_t *result = math_eval(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[2]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[2]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_eval(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-05
FT_TEST(test_math_roll_storage_delegated_flat)
{
    const char input[] = "7";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-06
FT_TEST(test_math_roll_storage_delegated_first)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-07
FT_TEST(test_math_roll_storage_delegated_second)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-08
FT_TEST(test_math_roll_storage_delegated_result)
{
    const char input[] = "(((((((((((((((((7)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[2]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[2]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(7, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-09
FT_TEST(test_math_roll_storage_dice_copy)
{
    const char input[] = "1d1";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(sizeof(input), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(1, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-10
FT_TEST(test_math_roll_storage_dice_first)
{
    const char input[] = "(((((((((((((((((1d1)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(int32_t), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(16U * sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(1, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-11
FT_TEST(test_math_roll_storage_dice_second)
{
    const char input[] = "(((((((((((((((((1d1)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(int32_t), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(32U * sizeof(int32_t), heap.control.request_bytes[2]);
    FT_ASSERT_EQ(2U, heap.control.live_before_request[2]);
    FT_ASSERT_EQ(32U * sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(1, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-12
FT_TEST(test_math_roll_storage_dice_result)
{
    const char input[] = "1d1";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(1, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-13
FT_TEST(test_math_roll_storage_dice_deep_result)
{
    const char input[] = "(((((((((((((((((1d1)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(4U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(int32_t), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(32U * sizeof(int32_t), heap.control.request_bytes[2]);
    FT_ASSERT_EQ(2U, heap.control.live_before_request[2]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.request_bytes[3]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[3]);
    FT_ASSERT_EQ(sizeof(int32_t), heap.control.denied_size);
    result = math_roll(input);
    FT_ASSERT(result != ft_nullptr);
    const int32_t value = *result;
    cma_free(result);
    FT_ASSERT_EQ(1, value);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    return (1);
}

// MRAF-14
FT_TEST(test_math_roll_storage_punctuation)
{
    const char input[] = "1d1?";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    return (1);
}

// MRAF-15
FT_TEST(test_math_roll_storage_inner_division)
{
    const char input[] = "(((((((((((((((((1d1/0)))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(3U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(16U * sizeof(int32_t), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    FT_ASSERT_EQ(32U * sizeof(int32_t), heap.control.request_bytes[2]);
    FT_ASSERT_EQ(2U, heap.control.live_before_request[2]);
    return (1);
}

// MRAF-16
FT_TEST(test_math_roll_storage_top_division)
{
    const char input[] = "1d1/0";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t *result = math_roll(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(1U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(sizeof(input), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    return (1);
}

// MRAF-17
FT_TEST(test_math_roll_storage_unmatched)
{
    const char input[] = "(((((((((((((((((7))))))))))))))))";
    parser_heap heap;
    FT_ASSERT(heap.begin());
    int32_t *result = math_eval(input);
    FT_ASSERT(result == ft_nullptr);
    FT_ASSERT_EQ(0U, heap.control.allocation_slots);
    FT_ASSERT_EQ(2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(math_frame_layout), heap.control.request_bytes[0]);
    FT_ASSERT_EQ(0U, heap.control.live_before_request[0]);
    FT_ASSERT_EQ(32U * sizeof(math_frame_layout), heap.control.request_bytes[1]);
    FT_ASSERT_EQ(1U, heap.control.live_before_request[1]);
    return (1);
}
