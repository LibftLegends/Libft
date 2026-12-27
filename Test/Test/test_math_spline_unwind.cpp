#include "test_math_spline_fixture.hpp"

namespace
{
struct spline_release_trace
{
    static inline thread_local spline_release_trace *active{};
    decltype(pt_recursive_mutex_after_destroy_for_test) prior = pt_recursive_mutex_after_destroy_for_test;
    const pt_recursive_mutex *targets[6] = {};
    ft_size_t position = 0;
    ft_size_t fail;
    ft_bool ordered = FT_TRUE;
    ft_bool also_first;
    ft_bool stopped = FT_FALSE;

    spline_release_trace(spline_fixture &fixture, ft_size_t selected, ft_bool second)
        : fail(selected), also_first(second)
    {
        targets[0] = fixture.outer;
        ft_size_t index = 0;
        while (index < 5U)
        {
            targets[index + 1U] = fixture.locks[index];
            ++index;
        }
        active = this;
        pt_recursive_mutex_after_destroy_for_test = [](const pt_recursive_mutex *value) -> int32_t
        {
            auto &trace = *active;
            const ft_size_t step = trace.position++;
            if (step >= 6U || trace.targets[step] != value)
                trace.ordered = FT_FALSE;
            if (step == trace.fail)
                return (FT_ERR_INTERNAL);
            if (step == 1U && trace.also_first)
                return (FT_ERR_INVALID_STATE);
            return (FT_ERR_SUCCESS);
        };
    }

    void stop()
    {
        if (stopped)
            return ;
        pt_recursive_mutex_after_destroy_for_test = prior;
        active = ft_nullptr;
        stopped = FT_TRUE;
    }

    ~spline_release_trace()
    {
        stop();
    }
};
}

// MSOWN-01
FT_TEST(test_math_spline_copy_allocation_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[1] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-02
FT_TEST(test_math_spline_copy_allocation_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[2] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-03
FT_TEST(test_math_spline_copy_allocation_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[3] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-04
FT_TEST(test_math_spline_copy_allocation_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[4] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-05
FT_TEST(test_math_spline_move_allocation_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    const int32_t status = target.move(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[1] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-06
FT_TEST(test_math_spline_move_allocation_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const int32_t status = target.move(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[2] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-07
FT_TEST(test_math_spline_move_allocation_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const int32_t status = target.move(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[3] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-08
FT_TEST(test_math_spline_move_allocation_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
    const int32_t status = target.move(*source.owner);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[4] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-09
FT_TEST(test_math_spline_rvalue_allocation_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(1U));
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT(before + 1U <= 32U);
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[0] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-10
FT_TEST(test_math_spline_rvalue_allocation_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2U));
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[1] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-11
FT_TEST(test_math_spline_rvalue_allocation_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(3U));
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[2] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-12
FT_TEST(test_math_spline_rvalue_allocation_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(4U));
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[3] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-13
FT_TEST(test_math_spline_rvalue_allocation_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(5U));
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT_EQ(source.lengths[4] * sizeof(double), heap.control.denied_size);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-14
FT_TEST(test_math_spline_copy_nested_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.locks[0],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 0U, heap.control.allocation_attempts);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-15
FT_TEST(test_math_spline_copy_nested_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[1]);
    math_lock_trace trace(source.outer, source.locks[1], source.locks[1],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT(before + 1U <= 32U);
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-16
FT_TEST(test_math_spline_copy_nested_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[2]);
    math_lock_trace trace(source.outer, source.locks[2], source.locks[2],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-17
FT_TEST(test_math_spline_copy_nested_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[3]);
    math_lock_trace trace(source.outer, source.locks[3], source.locks[3],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-18
FT_TEST(test_math_spline_copy_nested_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[4]);
    math_lock_trace trace(source.outer, source.locks[4], source.locks[4],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-19
FT_TEST(test_math_spline_move_nested_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.locks[0],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 0U, heap.control.allocation_attempts);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-20
FT_TEST(test_math_spline_move_nested_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[1]);
    math_lock_trace trace(source.outer, source.locks[1], source.locks[1],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT(before + 1U <= 32U);
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-21
FT_TEST(test_math_spline_move_nested_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[2]);
    math_lock_trace trace(source.outer, source.locks[2], source.locks[2],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-22
FT_TEST(test_math_spline_move_nested_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[3]);
    math_lock_trace trace(source.outer, source.locks[3], source.locks[3],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-23
FT_TEST(test_math_spline_move_nested_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[4]);
    math_lock_trace trace(source.outer, source.locks[4], source.locks[4],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-24
FT_TEST(test_math_spline_rvalue_nested_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.locks[0],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 0U, heap.control.allocation_attempts);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-25
FT_TEST(test_math_spline_rvalue_nested_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[1]);
    math_lock_trace trace(source.outer, source.locks[1], source.locks[1],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_attempts);
    FT_ASSERT(before + 1U <= 32U);
    ft_size_t index = 0;
    while (index < 1U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-26
FT_TEST(test_math_spline_rvalue_nested_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[2]);
    math_lock_trace trace(source.outer, source.locks[2], source.locks[2],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 2U, heap.control.allocation_attempts);
    FT_ASSERT(before + 2U <= 32U);
    ft_size_t index = 0;
    while (index < 2U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-27
FT_TEST(test_math_spline_rvalue_nested_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[3]);
    math_lock_trace trace(source.outer, source.locks[3], source.locks[3],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 3U, heap.control.allocation_attempts);
    FT_ASSERT(before + 3U <= 32U);
    ft_size_t index = 0;
    while (index < 3U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-28
FT_TEST(test_math_spline_rvalue_nested_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[4]);
    math_lock_trace trace(source.outer, source.locks[4], source.locks[4],
        FT_ERR_INTERNAL, 1U);
    const int32_t status = target.initialize(ft_move(*source.owner));
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 4U, heap.control.allocation_attempts);
    FT_ASSERT(before + 4U <= 32U);
    ft_size_t index = 0;
    while (index < 4U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-29
FT_TEST(test_math_spline_move_commit_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.locks[0],
        FT_ERR_INTERNAL, 2U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAbB2b1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-30
FT_TEST(test_math_spline_move_commit_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[1]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[1]);
    math_lock_trace trace(source.outer, source.locks[1], source.locks[1],
        FT_ERR_INTERNAL, 2U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAbB2b1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-31
FT_TEST(test_math_spline_move_commit_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[2]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[2]);
    math_lock_trace trace(source.outer, source.locks[2], source.locks[2],
        FT_ERR_INTERNAL, 2U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAbB2b1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-32
FT_TEST(test_math_spline_move_commit_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[3]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[3]);
    math_lock_trace trace(source.outer, source.locks[3], source.locks[3],
        FT_ERR_INTERNAL, 2U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAbB2b1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-33
FT_TEST(test_math_spline_move_commit_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[4]->enable_thread_safety());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_attempts;
    const auto live = heap.control.allocation_slots;
    FT_ASSERT(source.outer && source.locks[4]);
    math_lock_trace trace(source.outer, source.locks[4], source.locks[4],
        FT_ERR_INTERNAL, 2U);
    const int32_t status = target.move(*source.owner);
    FT_ASSERT(trace.matches("aAbB2b1"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT_EQ(before + 5U, heap.control.allocation_attempts);
    FT_ASSERT(before + 5U <= 32U);
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(source.lengths[index] * sizeof(double), heap.control.request_bytes[before + index]);
        ++index;
    }
    FT_ASSERT(spline_released(target));
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MSOWN-34
FT_TEST(test_math_spline_replace_copy)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 0U, FT_FALSE);
    const int32_t status = (*receiver.owner).initialize(*source.owner);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (*receiver.owner).initialize(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*receiver.owner, 0.5));
    return (1);
}

// MSOWN-35
FT_TEST(test_math_spline_replace_move)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 0U, FT_FALSE);
    const int32_t status = (*receiver.owner).move(*source.owner);
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (*receiver.owner).move(*source.owner));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*receiver.owner, 0.5));
    return (1);
}

// MSOWN-36
FT_TEST(test_math_spline_replace_rvalue)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    FT_ASSERT(source.capture());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 0U, FT_FALSE);
    const int32_t status = (*receiver.owner).initialize(ft_move(*source.owner));
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT(source.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, (*receiver.owner).initialize(ft_move(*source.owner)));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*receiver.owner, 0.5));
    return (1);
}

// MSOWN-37
FT_TEST(test_math_spline_disable_outer)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    const auto live = heap.control.allocation_slots;
    spline_release_trace trace(receiver, 0U, FT_FALSE);
    const int32_t status = receiver.owner->disable_thread_safety();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(1U, trace.position);
    FT_ASSERT(live > before);
    FT_ASSERT_EQ(live - 1U, heap.control.allocation_slots);
    receiver.outer = ft_nullptr;
    FT_ASSERT(receiver.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    FT_ASSERT(receiver.owner->is_thread_safe());
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*receiver.owner, 0.5));
    return (1);
}

// MSOWN-38
FT_TEST(test_math_spline_destroy_x)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 1U, FT_FALSE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-39
FT_TEST(test_math_spline_destroy_a)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 2U, FT_FALSE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-40
FT_TEST(test_math_spline_destroy_b)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 3U, FT_FALSE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-41
FT_TEST(test_math_spline_destroy_c)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 4U, FT_FALSE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-42
FT_TEST(test_math_spline_destroy_d)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 5U, FT_FALSE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-43
FT_TEST(test_math_spline_destroy_first_error)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    const auto before = heap.control.allocation_slots;
    spline_fixture receiver;
    FT_ASSERT(receiver.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->enable_thread_safety());
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.parts[index]->enable_thread_safety());
        ++index;
    }
    FT_ASSERT(receiver.capture());
    spline_release_trace trace(receiver, 0U, FT_TRUE);
    const int32_t status = receiver.owner->destroy();
    trace.stop();
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(trace.ordered);
    FT_ASSERT_EQ(6U, trace.position);
    FT_ASSERT(spline_released(*receiver.owner));
    FT_ASSERT_EQ(before + 1U, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, receiver.owner->destroy());
    receiver.owner.reset();
    FT_ASSERT_EQ(before, heap.control.allocation_slots);
    return (1);
}

// MSOWN-44
FT_TEST(test_math_spline_evaluate_parent)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.outer);
    const double result = ft_cubic_spline_evaluate(*source.owner, 0.5);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_DOUBLE_EQ(0.0, result);
    FT_ASSERT(source.intact());
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*source.owner, 0.5));
    return (1);
}

// MSOWN-45
FT_TEST(test_math_spline_evaluate_knots)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture source;
    FT_ASSERT(source.build());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.owner->enable_thread_safety());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.parts[0]->enable_thread_safety());
    FT_ASSERT(source.capture());
    FT_ASSERT(source.outer && source.locks[0]);
    math_lock_trace trace(source.outer, source.locks[0], source.locks[0]);
    const double result = ft_cubic_spline_evaluate(*source.owner, 0.5);
    FT_ASSERT(trace.matches("aAb1"));
    FT_ASSERT_DOUBLE_EQ(0.0, result);
    FT_ASSERT(source.intact());
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*source.owner, 0.5));
    return (1);
}
