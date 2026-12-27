#include "../test_internal.hpp"
#include "test_parser_vector_probe.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/ft_dual_number.hpp"
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include <cmath>

namespace
{
struct differentiation_spy
{
    ft_size_t calls = 0;
    ft_size_t refuse = 0;
    ft_bool seeds = FT_TRUE;
    math_lock_trace *fault = ft_nullptr;

    ft_dual_number *observe(ft_dual_number *result)
    {
        if (fault && result && result->enable_thread_safety() == FT_ERR_SUCCESS)
        {
            fault->first = result->_mutex;
            fault->target = result->_mutex;
            fault->occurrence = 1;
        }
        return (result);
    }
};

ft_dual_number *seeded_square(const ft_dual_number &input, void *data)
{
    auto &spy = *static_cast<differentiation_spy *>(data);
    ++spy.calls;
    if (spy.calls == spy.refuse)
        return (ft_nullptr);
    return (spy.observe(input * input));
}

ft_dual_number *seeded_sum(const ft_vector<ft_dual_number> &input, void *data)
{
    auto &spy = *static_cast<differentiation_spy *>(data);
    ft_size_t index = 0;
    while (index < input.size())
    {
        double expected = 0.0;
        if (index == spy.calls)
            expected = 1.0;
        if (std::fpclassify(input[index].derivative() - expected) != FP_ZERO)
            spy.seeds = FT_FALSE;
        ++index;
    }
    ++spy.calls;
    if (spy.calls == spy.refuse)
        return (ft_nullptr);
    const ft_dual_number_proxy squared = input[0] * input[0];
    return (spy.observe(squared + input[1]));
}
}

// MADF-01
FT_TEST(test_math_autodiff_pending_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    point.resize(16U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(2));
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(attempts + 2U, heap.control.allocation_attempts);
    FT_ASSERT_EQ(16U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(16U * sizeof(ft_dual_number), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(16U * sizeof(double), heap.control.request_bytes[attempts + 1U]);
    FT_ASSERT_EQ(0U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(16U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(16U, spy.calls);
    FT_ASSERT_EQ(16U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    ft_size_t index = 2;
    while (index < 16U)
    {
        FT_ASSERT_DOUBLE_EQ(0.0, point[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, gradient[index]);
        ++index;
    }
    return (1);
}

// MADF-02
FT_TEST(test_math_autodiff_publication_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    point.resize(16U, 0.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.get_error());
    const auto attempts = heap.control.allocation_attempts;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny(19));
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(attempts + 19U, heap.control.allocation_attempts);
    FT_ASSERT(attempts + 19U <= 32U);
    ft_size_t sample = 2U;
    while (sample < 18U)
    {
        FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.request_bytes[attempts + sample]);
        ++sample;
    }
    FT_ASSERT_EQ(16U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(16U * sizeof(ft_dual_number), heap.control.request_bytes[attempts]);
    FT_ASSERT_EQ(16U * sizeof(double), heap.control.request_bytes[attempts + 1U]);
    FT_ASSERT_EQ(16U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(16U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(16U, spy.calls);
    FT_ASSERT_EQ(16U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    ft_size_t index = 2;
    while (index < 16U)
    {
        FT_ASSERT_DOUBLE_EQ(0.0, point[index]);
        FT_ASSERT_DOUBLE_EQ(0.0, gradient[index]);
        ++index;
    }
    return (1);
}

// MADF-03
FT_TEST(test_math_autodiff_second_null)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    spy.refuse = 2;
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-04
FT_TEST(test_math_autodiff_point_entry)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(point));
    math_lock_trace trace(parser_vector_probe::mutex(point), ft_nullptr, parser_vector_probe::mutex(point), FT_ERR_INTERNAL, 1);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-05
FT_TEST(test_math_autodiff_point_size)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(point));
    math_lock_trace trace(parser_vector_probe::mutex(point), ft_nullptr, parser_vector_probe::mutex(point), FT_ERR_INTERNAL, 2);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("aAa1"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-06
FT_TEST(test_math_autodiff_point_data)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(point));
    math_lock_trace trace(parser_vector_probe::mutex(point), ft_nullptr, parser_vector_probe::mutex(point), FT_ERR_INTERNAL, 3);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("aAaA1a1"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(0U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-07
FT_TEST(test_math_autodiff_output_entry)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(gradient));
    math_lock_trace trace(parser_vector_probe::mutex(gradient), ft_nullptr, parser_vector_probe::mutex(gradient), FT_ERR_INTERNAL, 1);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-08
FT_TEST(test_math_autodiff_output_resize)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(gradient));
    math_lock_trace trace(parser_vector_probe::mutex(gradient), ft_nullptr, parser_vector_probe::mutex(gradient), FT_ERR_INTERNAL, 2);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("aAa1"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-09
FT_TEST(test_math_autodiff_output_data)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.enable_thread_safety());
    FT_ASSERT(parser_vector_probe::mutex(gradient));
    math_lock_trace trace(parser_vector_probe::mutex(gradient), ft_nullptr, parser_vector_probe::mutex(gradient), FT_ERR_INTERNAL, 3);
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    FT_ASSERT(trace.matches("aAaA1a1"));
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-10
FT_TEST(test_math_autodiff_optional_value)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, ft_nullptr, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    return (1);
}

// MADF-11
FT_TEST(test_math_autodiff_gradient_result_lock)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(7.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(11.0));
    math_lock_trace trace(ft_nullptr, ft_nullptr, ft_nullptr);
    spy.fault = &trace;
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy);
    trace.stop();
    FT_ASSERT(trace.target != ft_nullptr);
    FT_ASSERT_EQ(0U, trace.occurrence);
    spy.fault = ft_nullptr;
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_EQ(2U, point.size());
    FT_ASSERT_DOUBLE_EQ(3.0, point[0]);
    FT_ASSERT_DOUBLE_EQ(7.0, point[1]);
    FT_ASSERT_EQ(1U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(11.0, gradient[0]);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_gradient(seeded_sum, point, gradient, &value, &spy));
    FT_ASSERT(spy.seeds);
    FT_ASSERT_EQ(2U, spy.calls);
    FT_ASSERT_EQ(2U, gradient.size());
    FT_ASSERT_DOUBLE_EQ(6.0, gradient[0]);
    FT_ASSERT_DOUBLE_EQ(1.0, gradient[1]);
    FT_ASSERT_DOUBLE_EQ(16.0, value);
    return (1);
}

// MADF-12
FT_TEST(test_math_autodiff_single_null)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    double slope = -9.0;
    spy.refuse = 1;
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_univariate(seeded_square, 3.0, &value, &slope, &spy);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, status);
    FT_ASSERT_EQ(1U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_DOUBLE_EQ(-9.0, slope);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_univariate(seeded_square, 3.0, &value, &slope, &spy));
    FT_ASSERT_EQ(1U, spy.calls);
    FT_ASSERT_DOUBLE_EQ(9.0, value);
    FT_ASSERT_DOUBLE_EQ(6.0, slope);
    return (1);
}

// MADF-13
FT_TEST(test_math_autodiff_single_result_lock)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    differentiation_spy spy;
    double value = 20.0;
    double slope = -9.0;
    math_lock_trace trace(ft_nullptr, ft_nullptr, ft_nullptr);
    spy.fault = &trace;
    const auto baseline = heap.control.allocation_slots;
    const auto status = math_autodiff_univariate(seeded_square, 3.0, &value, &slope, &spy);
    trace.stop();
    FT_ASSERT(trace.target != ft_nullptr);
    FT_ASSERT_EQ(0U, trace.occurrence);
    spy.fault = ft_nullptr;
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT_EQ(1U, spy.calls);
    FT_ASSERT(spy.seeds);
    FT_ASSERT_DOUBLE_EQ(20.0, value);
    FT_ASSERT_DOUBLE_EQ(-9.0, slope);
    spy.calls = 0;
    spy.refuse = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, math_autodiff_univariate(seeded_square, 3.0, &value, &slope, &spy));
    FT_ASSERT_EQ(1U, spy.calls);
    FT_ASSERT_DOUBLE_EQ(9.0, value);
    FT_ASSERT_DOUBLE_EQ(6.0, slope);
    return (1);
}

// MADF-14
FT_TEST(test_math_autodiff_constant_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = ft_dual_number::constant(2.5);
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = ft_dual_number::constant(2.5);
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-15
FT_TEST(test_math_autodiff_variable_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = ft_dual_number::variable(2.5);
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = ft_dual_number::variable(2.5);
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-16
FT_TEST(test_math_autodiff_sin_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = input.apply_sin();
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = input.apply_sin();
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-17
FT_TEST(test_math_autodiff_cos_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = input.apply_cos();
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = input.apply_cos();
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-18
FT_TEST(test_math_autodiff_exp_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = input.apply_exp();
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = input.apply_exp();
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-19
FT_TEST(test_math_autodiff_log_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = input.apply_log();
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    raw = input.apply_log();
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    return (1);
}

// MADF-20
FT_TEST(test_math_autodiff_conversion_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    ft_dual_number_proxy proxy = input + input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = proxy;
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT_EQ(sizeof(ft_dual_number), heap.control.denied_size);
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    FT_ASSERT_DOUBLE_EQ(5.0, proxy._value.value());
    FT_ASSERT_DOUBLE_EQ(6.0, proxy._value.derivative());
    raw = proxy;
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(5.0, result->value());
    FT_ASSERT_DOUBLE_EQ(6.0, result->derivative());
    return (1);
}

// MADF-21
FT_TEST(test_math_autodiff_copy_lock_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    ft_dual_number_proxy proxy = input + input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy._value.enable_thread_safety());
    FT_ASSERT(proxy._value._mutex);
    math_lock_trace trace(proxy._value._mutex, ft_nullptr, proxy._value._mutex);
    const auto baseline = heap.control.allocation_slots;
    const auto attempts = heap.control.allocation_attempts;
    ft_dual_number *raw = proxy;
    const int32_t error = input.get_error();
    std::unique_ptr<ft_dual_number> result(raw);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INITIALIZATION_FAILED, error);
    FT_ASSERT_EQ(baseline, heap.control.allocation_slots);
    FT_ASSERT_EQ(attempts + 1U, heap.control.allocation_attempts);
    FT_ASSERT(raw == ft_nullptr);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, proxy.get_error());
    FT_ASSERT_DOUBLE_EQ(5.0, proxy._value.value());
    FT_ASSERT_DOUBLE_EQ(6.0, proxy._value.derivative());
    raw = proxy;
    result.reset(raw);
    FT_ASSERT(raw != ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, result->get_error());
    FT_ASSERT_DOUBLE_EQ(5.0, result->value());
    FT_ASSERT_DOUBLE_EQ(6.0, result->derivative());
    return (1);
}

// MADF-22
FT_TEST(test_math_autodiff_value_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, ft_nullptr, input._mutex);
    const double sample = input.value();
    const int32_t error = input.get_error();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, error);
    FT_ASSERT_DOUBLE_EQ(0.0, sample);
    FT_ASSERT_DOUBLE_EQ(2.5, input.value());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    return (1);
}

// MADF-23
FT_TEST(test_math_autodiff_derivative_fault)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number input;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize(2.5, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.enable_thread_safety());
    FT_ASSERT(input._mutex);
    math_lock_trace trace(input._mutex, ft_nullptr, input._mutex);
    const double sample = input.derivative();
    const int32_t error = input.get_error();
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, error);
    FT_ASSERT_DOUBLE_EQ(0.0, sample);
    FT_ASSERT_DOUBLE_EQ(3.0, input.derivative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.get_error());
    return (1);
}
