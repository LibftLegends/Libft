#include "../test_internal.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Math/ft_dual_number.hpp"
#include "test_parser_argument_fixture.hpp"

static ft_dual_number *guard_square(const ft_vector<ft_dual_number> &input,
    void *context)
{
    int32_t *calls = static_cast<int32_t *>(context);
    ++(*calls);
    return (input[0] * input[0]);
}

// MADG-01
FT_TEST(test_math_guard_dual_add_left_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator+",
        [&]() { (void)(owner + live); }));
    return (1);
}

// MADG-02
FT_TEST(test_math_guard_dual_add_left_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator+",
        [&]() { (void)(owner + live); }));
    return (1);
}

// MADG-03
FT_TEST(test_math_guard_dual_add_right_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator+",
        [&]() { (void)(live + owner); }));
    return (1);
}

// MADG-04
FT_TEST(test_math_guard_dual_add_right_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator+",
        [&]() { (void)(live + owner); }));
    return (1);
}

// MADG-05
FT_TEST(test_math_guard_dual_subtract_left_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator-",
        [&]() { (void)(owner - live); }));
    return (1);
}

// MADG-06
FT_TEST(test_math_guard_dual_subtract_left_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator-",
        [&]() { (void)(owner - live); }));
    return (1);
}

// MADG-07
FT_TEST(test_math_guard_dual_subtract_right_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator-",
        [&]() { (void)(live - owner); }));
    return (1);
}

// MADG-08
FT_TEST(test_math_guard_dual_subtract_right_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator-",
        [&]() { (void)(live - owner); }));
    return (1);
}

// MADG-09
FT_TEST(test_math_guard_dual_multiply_left_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator*",
        [&]() { (void)(owner * live); }));
    return (1);
}

// MADG-10
FT_TEST(test_math_guard_dual_multiply_left_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator*",
        [&]() { (void)(owner * live); }));
    return (1);
}

// MADG-11
FT_TEST(test_math_guard_dual_multiply_right_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator*",
        [&]() { (void)(live * owner); }));
    return (1);
}

// MADG-12
FT_TEST(test_math_guard_dual_multiply_right_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator*",
        [&]() { (void)(live * owner); }));
    return (1);
}

// MADG-13
FT_TEST(test_math_guard_dual_divide_left_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator/",
        [&]() { (void)(owner / live); }));
    return (1);
}

// MADG-14
FT_TEST(test_math_guard_dual_divide_left_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator/",
        [&]() { (void)(owner / live); }));
    return (1);
}

// MADG-15
FT_TEST(test_math_guard_dual_divide_right_uninitialised)
{
    ft_dual_number owner;
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::operator/",
        [&]() { (void)(live / owner); }));
    return (1);
}

// MADG-16
FT_TEST(test_math_guard_dual_divide_right_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    ft_dual_number live;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, live.initialize(2.0, 3.0));
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::operator/",
        [&]() { (void)(live / owner); }));
    return (1);
}

// MADG-17
FT_TEST(test_math_guard_dual_apply_sin_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::apply_sin",
        [&]() { (void)(owner.apply_sin()); }));
    return (1);
}

// MADG-18
FT_TEST(test_math_guard_dual_apply_sin_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::apply_sin",
        [&]() { (void)(owner.apply_sin()); }));
    return (1);
}

// MADG-19
FT_TEST(test_math_guard_dual_apply_cos_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::apply_cos",
        [&]() { (void)(owner.apply_cos()); }));
    return (1);
}

// MADG-20
FT_TEST(test_math_guard_dual_apply_cos_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::apply_cos",
        [&]() { (void)(owner.apply_cos()); }));
    return (1);
}

// MADG-21
FT_TEST(test_math_guard_dual_apply_exp_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::apply_exp",
        [&]() { (void)(owner.apply_exp()); }));
    return (1);
}

// MADG-22
FT_TEST(test_math_guard_dual_apply_exp_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::apply_exp",
        [&]() { (void)(owner.apply_exp()); }));
    return (1);
}

// MADG-23
FT_TEST(test_math_guard_dual_apply_log_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::apply_log",
        [&]() { (void)(owner.apply_log()); }));
    return (1);
}

// MADG-24
FT_TEST(test_math_guard_dual_apply_log_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::apply_log",
        [&]() { (void)(owner.apply_log()); }));
    return (1);
}

// MADG-25
FT_TEST(test_math_guard_dual_value_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::value",
        [&]() { (void)(owner.value()); }));
    return (1);
}

// MADG-26
FT_TEST(test_math_guard_dual_value_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::value",
        [&]() { (void)(owner.value()); }));
    return (1);
}

// MADG-27
FT_TEST(test_math_guard_dual_derivative_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::derivative",
        [&]() { (void)(owner.derivative()); }));
    return (1);
}

// MADG-28
FT_TEST(test_math_guard_dual_derivative_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::derivative",
        [&]() { (void)(owner.derivative()); }));
    return (1);
}

// MADG-29
FT_TEST(test_math_guard_dual_enable_thread_safety_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::enable_thread_safety",
        [&]() { (void)(owner.enable_thread_safety()); }));
    return (1);
}

// MADG-30
FT_TEST(test_math_guard_dual_enable_thread_safety_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::enable_thread_safety",
        [&]() { (void)(owner.enable_thread_safety()); }));
    return (1);
}

// MADG-31
FT_TEST(test_math_guard_dual_disable_thread_safety_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::disable_thread_safety",
        [&]() { (void)(owner.disable_thread_safety()); }));
    return (1);
}

// MADG-32
FT_TEST(test_math_guard_dual_disable_thread_safety_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::disable_thread_safety",
        [&]() { (void)(owner.disable_thread_safety()); }));
    return (1);
}

// MADG-33
FT_TEST(test_math_guard_dual_is_thread_safe_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::is_thread_safe",
        [&]() { (void)(owner.is_thread_safe()); }));
    return (1);
}

// MADG-34
FT_TEST(test_math_guard_dual_is_thread_safe_destroyed)
{
    ft_dual_number owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.destroy());
    FT_ASSERT(parser_guard(FT_CLASS_STATE_DESTROYED, "ft_dual_number::is_thread_safe",
        [&]() { (void)(owner.is_thread_safe()); }));
    return (1);
}

// MADG-35
FT_TEST(test_math_guard_dual_get_error_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::get_error",
        [&]() { (void)(owner.get_error()); },
        "called while object is uninitialised"));
    return (1);
}

// MADG-36
FT_TEST(test_math_guard_dual_get_error_str_uninitialised)
{
    ft_dual_number owner;
    FT_ASSERT(parser_guard(FT_CLASS_STATE_UNINITIALISED, "ft_dual_number::get_error_str",
        [&]() { (void)(owner.get_error_str()); },
        "called while object is uninitialised"));
    return (1);
}

// MADG-37
FT_TEST(test_math_guard_gradient_point_uninitialised)
{
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(3.0));
    double value = -8.0;
    int32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_autodiff_gradient",
        "ft_vector::", [&]() {
            (void)math_autodiff_gradient(guard_square, point, gradient, &value, &calls);
        }, [&]() { return (calls == 0 && value >= -8.0 && value <= -8.0); }));
    return (1);
}

// MADG-38
FT_TEST(test_math_guard_gradient_point_destroyed)
{
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.destroy());
    double value = -8.0;
    int32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_autodiff_gradient",
        "ft_vector::", [&]() {
            (void)math_autodiff_gradient(guard_square, point, gradient, &value, &calls);
        }, [&]() { return (calls == 0 && value >= -8.0 && value <= -8.0); }));
    return (1);
}

// MADG-39
FT_TEST(test_math_guard_gradient_gradient_uninitialised)
{
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    double value = -8.0;
    int32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_UNINITIALISED, "math_autodiff_gradient",
        "ft_vector::", [&]() {
            (void)math_autodiff_gradient(guard_square, point, gradient, &value, &calls);
        }, [&]() { return (calls == 1 && value >= -8.0 && value <= -8.0); }));
    return (1);
}

// MADG-40
FT_TEST(test_math_guard_gradient_gradient_destroyed)
{
    ft_vector<double> point;
    ft_vector<double> gradient;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, point.push_back(3.0));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, gradient.destroy());
    double value = -8.0;
    int32_t calls = 0;
    FT_ASSERT(argument_guard(FT_CLASS_STATE_DESTROYED, "math_autodiff_gradient",
        "ft_vector::", [&]() {
            (void)math_autodiff_gradient(guard_square, point, gradient, &value, &calls);
        }, [&]() { return (calls == 1 && value >= -8.0 && value <= -8.0); }));
    return (1);
}
