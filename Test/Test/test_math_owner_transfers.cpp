#include "test_math_spline_fixture.hpp"
#include "../../Modules/Math/ft_dual_number.hpp"
#include "test_api_mutex_failure.hpp"
#include "test_parser_guard_fixture.hpp"

// MATH-DL-01
FT_TEST(test_math_ft_dual_number_owner_never_live_destroy)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, target._initialised_state);
    return (1);
}

// MATH-DL-03
FT_TEST(test_math_ft_dual_number_owner_reinitialize)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, target._value);
    FT_ASSERT_DOUBLE_EQ(0.0, target._derivative);
    FT_ASSERT(target._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    return (1);
}

// MATH-DL-04
FT_TEST(test_math_ft_dual_number_owner_live_default)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_dual_number::initialize",
        [&]() { (void)target.initialize(); },
        "called while object is already initialised"));
    return (1);
}

// MATH-DL-05
FT_TEST(test_math_ft_dual_number_owner_live_value)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_dual_number::initialize",
        [&]() { (void)target.initialize(2.0, 5.0); },
        "called while object is already initialised"));
    return (1);
}

// MATH-DL-06
FT_TEST(test_math_ft_dual_number_owner_self_copy)
{
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    ft_dual_number &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-07
FT_TEST(test_math_ft_dual_number_owner_self_move)
{
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    ft_dual_number &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-08
FT_TEST(test_math_ft_dual_number_owner_self_rvalue)
{
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    ft_dual_number &target = source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-09
FT_TEST(test_math_ft_dual_number_owner_uninitialized_source_copy)
{
    ft_dual_number target;
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dual_number::initialize(const ft_dual_number &) source", [&]() { (void)target.initialize(source); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-DL-10
FT_TEST(test_math_ft_dual_number_owner_uninitialized_source_move)
{
    ft_dual_number target;
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dual_number::move source", [&]() { (void)target.move(source); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-DL-11
FT_TEST(test_math_ft_dual_number_owner_uninitialized_source_rvalue)
{
    ft_dual_number target;
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_dual_number::move source", [&]() { (void)target.initialize(ft_move(source)); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-DL-12
FT_TEST(test_math_ft_dual_number_owner_destroyed_source_copy)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, target._value);
    FT_ASSERT_DOUBLE_EQ(0.0, target._derivative);
    FT_ASSERT(target._mutex == ft_nullptr);
    return (1);
}

// MATH-DL-13
FT_TEST(test_math_ft_dual_number_owner_destroyed_source_move)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, target._value);
    FT_ASSERT_DOUBLE_EQ(0.0, target._derivative);
    FT_ASSERT(target._mutex == ft_nullptr);
    return (1);
}

// MATH-DL-14
FT_TEST(test_math_ft_dual_number_owner_destroyed_source_rvalue)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, target._value);
    FT_ASSERT_DOUBLE_EQ(0.0, target._derivative);
    FT_ASSERT(target._mutex == ft_nullptr);
    return (1);
}

// MATH-DL-15
FT_TEST(test_math_ft_dual_number_owner_overwrite_copy)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-16
FT_TEST(test_math_ft_dual_number_owner_overwrite_move)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.value());
    FT_ASSERT_DOUBLE_EQ(0.0, source.derivative());
    return (1);
}

// MATH-DL-17
FT_TEST(test_math_ft_dual_number_owner_overwrite_rvalue)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.value());
    FT_ASSERT_DOUBLE_EQ(0.0, source.derivative());
    return (1);
}

// MATH-DL-18
FT_TEST(test_math_ft_dual_number_owner_revive_copy)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-19
FT_TEST(test_math_ft_dual_number_owner_revive_move)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.value());
    FT_ASSERT_DOUBLE_EQ(0.0, source.derivative());
    return (1);
}

// MATH-DL-20
FT_TEST(test_math_ft_dual_number_owner_revive_rvalue)
{
    ft_dual_number target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(9.0, 1.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, source.value());
    FT_ASSERT_DOUBLE_EQ(0.0, source.derivative());
    return (1);
}

// MATH-DL-F1
FT_TEST(test_math_ft_dual_number_owner_outer_lock_copy)
{
    ft_dual_number target;
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = target.initialize(source);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(source._mutex == mutex);
    FT_ASSERT_EQ(FT_CLASS_STATE_DESTROYED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(0.0, target._value);
    FT_ASSERT_DOUBLE_EQ(0.0, target._derivative);
    FT_ASSERT(target._mutex == ft_nullptr);
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, target.value());
    FT_ASSERT_DOUBLE_EQ(3.0, target.derivative());
    return (1);
}

// MATH-DL-F2
FT_TEST(test_math_ft_dual_number_owner_wrapper_denial)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT(api_mutex_failure(source, heap, FT_FALSE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-DL-F3
FT_TEST(test_math_ft_dual_number_owner_native_denial)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_dual_number source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize(7.0, 3.0));
    FT_ASSERT(api_mutex_failure(source, heap, FT_TRUE));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._initialised_state);
    FT_ASSERT_DOUBLE_EQ(7.0, source.value());
    FT_ASSERT_DOUBLE_EQ(3.0, source.derivative());
    return (1);
}

// MATH-CS-01
FT_TEST(test_math_ft_cubic_spline_owner_never_live_destroy)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT_EQ(FT_CLASS_STATE_UNINITIALISED, target._initialised_state);
    return (1);
}

// MATH-CS-03
FT_TEST(test_math_ft_cubic_spline_owner_reinitialize)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    FT_ASSERT(spline_released(target));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._x_values.is_initialised());
    FT_ASSERT_EQ(0U, target._x_values.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._a_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, target._a_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._b_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, target._b_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._c_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, target._c_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._d_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, target._d_coefficients.size());
    return (1);
}

// MATH-CS-04
FT_TEST(test_math_ft_cubic_spline_owner_live_default)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_INITIALISED, "ft_cubic_spline::initialize",
        [&]() { (void)target.initialize(); },
        "called while object is already initialised"));
    return (1);
}

// MATH-CS-05
FT_TEST(test_math_ft_cubic_spline_owner_self_copy)
{
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    ft_cubic_spline &target = source;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-06
FT_TEST(test_math_ft_cubic_spline_owner_self_move)
{
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    ft_cubic_spline &target = source;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-07
FT_TEST(test_math_ft_cubic_spline_owner_self_rvalue)
{
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    ft_cubic_spline &target = source;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-08
FT_TEST(test_math_ft_cubic_spline_owner_uninitialized_source_copy)
{
    ft_cubic_spline target;
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_cubic_spline::initialize(const ft_cubic_spline &) source", [&]() { (void)target.initialize(source); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-CS-09
FT_TEST(test_math_ft_cubic_spline_owner_uninitialized_source_move)
{
    ft_cubic_spline target;
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_cubic_spline::move source", [&]() { (void)target.move(source); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-CS-10
FT_TEST(test_math_ft_cubic_spline_owner_uninitialized_source_rvalue)
{
    ft_cubic_spline target;
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED,
        "ft_cubic_spline::move source", [&]() { (void)target.initialize(ft_move(source)); },
        "called with uninitialised source object"));
    return (1);
}

// MATH-CS-11
FT_TEST(test_math_ft_cubic_spline_owner_destroyed_source_copy)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT(spline_released(target));
    return (1);
}

// MATH-CS-12
FT_TEST(test_math_ft_cubic_spline_owner_destroyed_source_move)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT(spline_released(target));
    return (1);
}

// MATH-CS-13
FT_TEST(test_math_ft_cubic_spline_owner_destroyed_source_rvalue)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT(spline_released(target));
    return (1);
}

// MATH-CS-14
FT_TEST(test_math_ft_cubic_spline_owner_overwrite_copy)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() != fixture.storage[index]);
        ++index;
    }
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-15
FT_TEST(test_math_ft_cubic_spline_owner_overwrite_move)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() == fixture.storage[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._x_values.is_initialised());
    FT_ASSERT_EQ(0U, source._x_values.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._a_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._a_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._b_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._b_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._c_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._c_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._d_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._d_coefficients.size());
    return (1);
}

// MATH-CS-16
FT_TEST(test_math_ft_cubic_spline_owner_overwrite_rvalue)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() == fixture.storage[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._x_values.is_initialised());
    FT_ASSERT_EQ(0U, source._x_values.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._a_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._a_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._b_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._b_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._c_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._c_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._d_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._d_coefficients.size());
    return (1);
}

// MATH-CS-17
FT_TEST(test_math_ft_cubic_spline_owner_revive_copy)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() != fixture.storage[index]);
        ++index;
    }
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-18
FT_TEST(test_math_ft_cubic_spline_owner_revive_move)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() == fixture.storage[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._x_values.is_initialised());
    FT_ASSERT_EQ(0U, source._x_values.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._a_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._a_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._b_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._b_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._c_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._c_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._d_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._d_coefficients.size());
    return (1);
}

// MATH-CS-19
FT_TEST(test_math_ft_cubic_spline_owner_revive_rvalue)
{
    ft_cubic_spline target;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target._x_values.push_back(8.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.destroy());
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(ft_move(source)));
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, target._initialised_state);
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    ft_vector<double> *parts[] = {&target._x_values, &target._a_coefficients,
        &target._b_coefficients, &target._c_coefficients, &target._d_coefficients};
    ft_size_t index = 0;
    while (index < 5U)
    {
        FT_ASSERT_EQ(fixture.lengths[index], parts[index]->size());
        FT_ASSERT_EQ(0, std::memcmp(fixture.samples[index], parts[index]->begin(),
            fixture.lengths[index] * sizeof(double)));
        FT_ASSERT(parts[index]->begin() == fixture.storage[index]);
        ++index;
    }
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._x_values.is_initialised());
    FT_ASSERT_EQ(0U, source._x_values.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._a_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._a_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._b_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._b_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._c_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._c_coefficients.size());
    FT_ASSERT_EQ(FT_CLASS_STATE_INITIALISED, source._d_coefficients.is_initialised());
    FT_ASSERT_EQ(0U, source._d_coefficients.size());
    return (1);
}

// MATH-CS-F1
FT_TEST(test_math_ft_cubic_spline_owner_outer_lock_copy)
{
    ft_cubic_spline target;
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    FT_ASSERT(fixture.capture());
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = target.initialize(source);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(source._mutex == mutex);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(fixture.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MATH-CS-F2
FT_TEST(test_math_ft_cubic_spline_owner_outer_lock_move)
{
    ft_cubic_spline target;
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.enable_thread_safety());
    FT_ASSERT(source._mutex);
    FT_ASSERT(fixture.capture());
    const auto *mutex = source._mutex;
    math_lock_trace trace(mutex, ft_nullptr, mutex);
    const auto status = target.move(source);
    FT_ASSERT(trace.matches("a"));
    FT_ASSERT_EQ(FT_ERR_INTERNAL, status);
    FT_ASSERT(source._mutex == mutex);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(fixture.intact());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.move(source));
    FT_ASSERT_DOUBLE_EQ(2.0, ft_cubic_spline_evaluate(target, 0.5));
    return (1);
}

// MATH-CS-F3
FT_TEST(test_math_ft_cubic_spline_owner_first_copy_denied)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    ft_cubic_spline target;
    ft_cubic_spline source;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source.initialize());
    source._x_values.resize(16U, 7.0);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, source._x_values.get_error());
    const auto *storage = source._x_values.begin();
    const auto live = heap.control.allocation_slots;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, heap.deny());
    FT_ASSERT_EQ(FT_ERR_NO_MEMORY, target.initialize(source));
    FT_ASSERT_EQ(16U * sizeof(double), heap.control.denied_size);
    FT_ASSERT_EQ(live, heap.control.allocation_slots);
    FT_ASSERT(spline_released(target));
    FT_ASSERT(storage == source._x_values.begin());
    FT_ASSERT_EQ(16U, source._x_values.size());
    FT_ASSERT_DOUBLE_EQ(7.0, source._x_values[15]);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, target.initialize(source));
    FT_ASSERT_EQ(16U, target._x_values.size());
    FT_ASSERT_DOUBLE_EQ(7.0, target._x_values[15]);
    return (1);
}

// MATH-CS-F4
FT_TEST(test_math_ft_cubic_spline_owner_wrapper_denial)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT(api_mutex_failure(source, heap, FT_FALSE));
    FT_ASSERT(fixture.intact());
    return (1);
}

// MATH-CS-F5
FT_TEST(test_math_ft_cubic_spline_owner_native_denial)
{
    parser_heap heap;
    FT_ASSERT(heap.begin());
    spline_fixture fixture;
    FT_ASSERT(fixture.build());
    ft_cubic_spline &source = *fixture.owner;
    FT_ASSERT(fixture.capture());
    FT_ASSERT(api_mutex_failure(source, heap, FT_TRUE));
    FT_ASSERT(fixture.intact());
    return (1);
}
