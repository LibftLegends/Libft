#pragma once
#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/math.hpp"
#include "test_math_lock_trace.hpp"
#include "test_parser_dom_fixture.hpp"
#include "test_parser_vector_probe.hpp"
#include <memory>

namespace
{
struct spline_fixture
{
    std::unique_ptr<ft_cubic_spline> owner;
    ft_vector<double> *parts[5] = {};
    ft_size_t lengths[5] = {16, 16, 15, 16, 15};
    double samples[5][16] = {};
    double *storage[5] = {};
    pt_recursive_mutex *locks[5] = {};
    pt_recursive_mutex *outer = ft_nullptr;

    int32_t build()
    {
        ft_vector<double> x;
        ft_vector<double> y;
        FT_ASSERT_EQ(FT_ERR_SUCCESS, x.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, y.initialize());
        int32_t index = 0;
        while (index < 16)
        {
            FT_ASSERT_EQ(FT_ERR_SUCCESS, x.push_back(static_cast<double>(index)));
            FT_ASSERT_EQ(FT_ERR_SUCCESS, y.push_back(2.0 * index + 1.0));
            ++index;
        }
        owner.reset(ft_cubic_spline_build(x, y));
        FT_ASSERT(owner.get() != ft_nullptr);
        parts[0] = &owner->_x_values;
        parts[1] = &owner->_a_coefficients;
        parts[2] = &owner->_b_coefficients;
        parts[3] = &owner->_c_coefficients;
        parts[4] = &owner->_d_coefficients;
        FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(*owner, 0.5));
        return (1);
    }

    int32_t capture()
    {
        outer = owner->_mutex;
        ft_size_t index = 0;
        while (index < 5U)
        {
            auto &part = *parts[index];
            FT_ASSERT_EQ(lengths[index], part.size());
            FT_ASSERT_EQ(lengths[index], part.capacity());
            locks[index] = parser_vector_probe::mutex(part);
            storage[index] = part.begin();
            FT_ASSERT(storage[index] != ft_nullptr);
            std::memcpy(samples[index], storage[index], lengths[index] * sizeof(double));
            ++index;
        }
        return (1);
    }

    int32_t intact() const
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, owner->_initialised_state);
        FT_ASSERT(owner->_mutex == outer);
        ft_size_t index = 0;
        while (index < 5U)
        {
            auto &part = *parts[index];
            FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, part.is_initialised());
            FT_ASSERT(locks[index] == parser_vector_probe::mutex(part));
            FT_ASSERT_EQ(FT_FALSE, part.has_active_lock());
            FT_ASSERT_EQ(lengths[index], part.size());
            FT_ASSERT_EQ(lengths[index], part.capacity());
            FT_ASSERT(storage[index] == part.begin());
            FT_ASSERT_EQ(0, std::memcmp(samples[index], storage[index], lengths[index] * sizeof(double)));
            ++index;
        }
        return (1);
    }
};

int32_t spline_released(ft_cubic_spline &value)
{
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, value._initialised_state);
    FT_ASSERT(value._mutex == ft_nullptr);
    ft_vector<double> *parts[] = {&value._x_values, &value._a_coefficients,
        &value._b_coefficients, &value._c_coefficients, &value._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, parts[index]->is_initialised());
        FT_ASSERT(parser_vector_probe::mutex(*parts[index]) == ft_nullptr);
        FT_ASSERT_EQ(0U, parser_vector_probe::count(*parts[index]));
        ++index;
    }
    return (1);
}

}
