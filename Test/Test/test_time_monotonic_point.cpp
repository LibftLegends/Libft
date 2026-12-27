#include "../test_internal.hpp"
#include "../../Modules/Time/time.hpp"
#include "../../Modules/System_utils/test_system_utils_runner.hpp"
#include <climits>

#include "../../Modules/Basic/class_nullptr.hpp"
#include "../../Modules/PThread/mutex.hpp"
#include "../../Modules/PThread/recursive_mutex.hpp"
#include "../../Modules/Time/time_clock_test_hooks.hpp"

FT_TEST(test_time_monotonic_point_add_ms_positive_offset)
{
    t_monotonic_time_point baseline;
    t_monotonic_time_point adjusted;

    baseline = time_monotonic_point_create(1250);
    adjusted = time_monotonic_point_add_ms(baseline, 750);
    FT_ASSERT_EQ(2000LL, adjusted.milliseconds);
    return (1);
}

FT_TEST(test_time_monotonic_point_add_ms_negative_offset)
{
    t_monotonic_time_point baseline;
    t_monotonic_time_point adjusted;

    baseline = time_monotonic_point_create(500);
    adjusted = time_monotonic_point_add_ms(baseline, -250);
    FT_ASSERT_EQ(250LL, adjusted.milliseconds);
    return (1);
}

FT_TEST(test_time_monotonic_point_add_ms_clamps_overflow)
{
    t_monotonic_time_point baseline;
    t_monotonic_time_point adjusted;

    baseline = time_monotonic_point_create(LLONG_MAX - 5);
    adjusted = time_monotonic_point_add_ms(baseline, 10);
    FT_ASSERT_EQ(LLONG_MAX, adjusted.milliseconds);
    baseline = time_monotonic_point_create(LLONG_MIN + 5);
    adjusted = time_monotonic_point_add_ms(baseline, -10);
    FT_ASSERT_EQ(LLONG_MIN, adjusted.milliseconds);
    return (1);
}

FT_TEST(test_time_monotonic_point_diff_ms_forward_interval)
{
    t_monotonic_time_point start_point;
    t_monotonic_time_point end_point;
    long long difference;

    start_point = time_monotonic_point_create(100);
    end_point = time_monotonic_point_create(425);
    difference = time_monotonic_point_diff_ms(start_point, end_point);
    FT_ASSERT_EQ(325LL, difference);
    return (1);
}

FT_TEST(test_time_monotonic_point_diff_ms_clamps_overflow)
{
    t_monotonic_time_point start_point;
    t_monotonic_time_point end_point;
    long long difference;

    start_point = time_monotonic_point_create(LLONG_MIN);
    end_point = time_monotonic_point_create(LLONG_MAX);
    difference = time_monotonic_point_diff_ms(start_point, end_point);
    FT_ASSERT_EQ(LLONG_MAX, difference);
    start_point = time_monotonic_point_create(LLONG_MAX);
    end_point = time_monotonic_point_create(LLONG_MIN);
    difference = time_monotonic_point_diff_ms(start_point, end_point);
    FT_ASSERT_EQ(LLONG_MIN, difference);
    return (1);
}

FT_TEST(test_time_monotonic_point_diff_ms_reverse_interval)
{
    t_monotonic_time_point start_point;
    t_monotonic_time_point end_point;
    long long difference;

    start_point = time_monotonic_point_create(900);
    end_point = time_monotonic_point_create(450);
    difference = time_monotonic_point_diff_ms(start_point, end_point);
    FT_ASSERT_EQ(-450LL, difference);
    return (1);
}

FT_TEST(test_time_monotonic_point_compare_orders_points)
{
    t_monotonic_time_point first_point;
    t_monotonic_time_point second_point;

    first_point = time_monotonic_point_create(5000);
    second_point = time_monotonic_point_create(7500);
    FT_ASSERT_EQ(-1, time_monotonic_point_compare(first_point, second_point));
    FT_ASSERT_EQ(1, time_monotonic_point_compare(second_point, first_point));
    second_point = time_monotonic_point_create(5000);
    FT_ASSERT_EQ(0, time_monotonic_point_compare(first_point, second_point));
    return (1);
}

FT_TEST(test_time_monotonic_point_now_is_monotonic)
{
    t_monotonic_time_point first_point;
    t_monotonic_time_point second_point;
    long long elapsed;

    first_point = time_monotonic_point_now();
    time_sleep_ms(2);
    second_point = time_monotonic_point_now();
    elapsed = time_monotonic_point_diff_ms(first_point, second_point);
    FT_ASSERT(elapsed >= 0);
    return (1);
}

FT_TEST(test_time_get_monotonic_wall_anchor_midpoint)
{
    t_monotonic_time_point before_point;
    t_monotonic_time_point anchor_point;
    t_monotonic_time_point after_point;
    int64_t                 anchor_wall_ms;
    int                     compare_before;
    int                     compare_after;

    before_point = time_monotonic_point_now();
    FT_ASSERT(time_get_monotonic_wall_anchor(anchor_point, anchor_wall_ms));
    after_point = time_monotonic_point_now();
    compare_before = time_monotonic_point_compare(before_point, anchor_point);
    compare_after = time_monotonic_point_compare(after_point, anchor_point);
    FT_ASSERT(compare_before <= 0);
    FT_ASSERT(compare_after >= 0);
    (void)anchor_wall_ms;
    return (1);
}

FT_TEST(test_time_monotonic_to_wall_ms_translates_forward)
{
    t_monotonic_time_point anchor_point;
    t_monotonic_time_point target_point;
    int64_t                 anchor_wall_ms;
    int64_t                 translated_wall_ms;

    anchor_point = time_monotonic_point_create(1000);
    anchor_wall_ms = 5000;
    target_point = time_monotonic_point_add_ms(anchor_point, 250);
    FT_ASSERT(time_monotonic_to_wall_ms(target_point, anchor_point,
            anchor_wall_ms, translated_wall_ms));
    FT_ASSERT_EQ(5250LL, translated_wall_ms);
    return (1);
}

FT_TEST(test_time_wall_ms_to_monotonic_translates_backward)
{
    t_monotonic_time_point anchor_point;
    t_monotonic_time_point translated_point;
    int64_t                 anchor_wall_ms;

    anchor_point = time_monotonic_point_create(-2000);
    anchor_wall_ms = -3000;
    FT_ASSERT(time_wall_ms_to_monotonic(-2500, anchor_point, anchor_wall_ms,
            translated_point));
    FT_ASSERT_EQ(-1500LL, translated_point.milliseconds);
    return (1);
}

FT_TEST(test_time_clock_translation_leaves_outputs_on_overflow)
{
    const t_monotonic_time_point zero = time_monotonic_point_create(0);
    const t_monotonic_time_point one = time_monotonic_point_create(1);
    int64_t wall = 23;
    t_monotonic_time_point monotonic = time_monotonic_point_create(29);
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_to_wall_ms(one, zero, INT64_MAX, wall));
    FT_ASSERT_EQ(23, wall);
    FT_ASSERT_EQ(FT_FALSE, time_wall_ms_to_monotonic(INT64_MAX, one, 0, monotonic));
    FT_ASSERT_EQ(29, monotonic.milliseconds);
    return (1);
}

// TCK-14
FT_TEST(test_time_clock_boundary_to_wall_positive_delta)
{
    const auto input = time_monotonic_point_create(INT64_MAX);
    const auto anchor = time_monotonic_point_create(-1);
    int64_t output = 91;
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_to_wall_ms(input, anchor, -10, output));
    FT_ASSERT_EQ(91, output);
    return (1);
}

// TCK-15
FT_TEST(test_time_clock_boundary_to_wall_negative_delta)
{
    const auto input = time_monotonic_point_create(INT64_MIN);
    const auto anchor = time_monotonic_point_create(1);
    int64_t output = 91;
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_to_wall_ms(input, anchor, 10, output));
    FT_ASSERT_EQ(91, output);
    return (1);
}

// TCK-16
FT_TEST(test_time_clock_boundary_to_wall_addition_underflow)
{
    const auto input = time_monotonic_point_create(-1);
    const auto anchor = time_monotonic_point_create(0);
    int64_t output = 91;
    FT_ASSERT_EQ(FT_FALSE, time_monotonic_to_wall_ms(input, anchor, INT64_MIN, output));
    FT_ASSERT_EQ(91, output);
    return (1);
}

// TCK-17
FT_TEST(test_time_clock_boundary_from_wall_positive_delta)
{
    const auto anchor = time_monotonic_point_create(-10);
    auto output = time_monotonic_point_create(91);
    output.thread_safe_enabled = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, time_wall_ms_to_monotonic(INT64_MAX, anchor, -1, output));
    FT_ASSERT_EQ(91, output.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, output.thread_safe_enabled);
    FT_ASSERT(output.mutex == ft_nullptr);
    return (1);
}

// TCK-18
FT_TEST(test_time_clock_boundary_from_wall_negative_delta)
{
    const auto anchor = time_monotonic_point_create(10);
    auto output = time_monotonic_point_create(91);
    output.thread_safe_enabled = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, time_wall_ms_to_monotonic(INT64_MIN, anchor, 1, output));
    FT_ASSERT_EQ(91, output.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, output.thread_safe_enabled);
    FT_ASSERT(output.mutex == ft_nullptr);
    return (1);
}

// TCK-19
FT_TEST(test_time_clock_boundary_from_wall_addition_underflow)
{
    const auto anchor = time_monotonic_point_create(INT64_MIN);
    auto output = time_monotonic_point_create(91);
    output.thread_safe_enabled = FT_TRUE;
    FT_ASSERT_EQ(FT_FALSE, time_wall_ms_to_monotonic(-1, anchor, 0, output));
    FT_ASSERT_EQ(91, output.milliseconds);
    FT_ASSERT_EQ(FT_TRUE, output.thread_safe_enabled);
    FT_ASSERT(output.mutex == ft_nullptr);
    return (1);
}

namespace
{
thread_local int64_t first_sample;
thread_local int64_t second_sample;
thread_local uint32_t query_order;

static int64_t sample_monotonic()
{
    query_order = query_order * 10U + 1U;
    if (query_order == 1U)
        return (first_sample);
    return (second_sample);
}

static std::chrono::system_clock::time_point sample_wall()
{
    query_order = query_order * 10U + 2U;
    return (std::chrono::system_clock::time_point(std::chrono::milliseconds(30)));
}

static int32_t check_anchor(int64_t before, int64_t after, ft_bool success,
    int64_t expected_point, int64_t expected_wall)
{
    auto point = time_monotonic_point_create(91);
    point.thread_safe_enabled = FT_TRUE;
    int64_t wall = 55;
    const auto saved = g_time_anchor_read;
    first_sample = before;
    second_sample = after;
    query_order = 0;
    g_time_anchor_read = sample_monotonic;
    time_set_clock_now_hook(sample_wall);
    const ft_bool result = time_get_monotonic_wall_anchor(point, wall);
    time_reset_clock_now_hook();
    g_time_anchor_read = saved;
    FT_ASSERT_EQ(121U, query_order);
    FT_ASSERT_EQ(success, result);
    FT_ASSERT_EQ(expected_point, point.milliseconds);
    FT_ASSERT_EQ(expected_wall, wall);
    FT_ASSERT_EQ(!success, point.thread_safe_enabled);
    FT_ASSERT(point.mutex == ft_nullptr);
    return (1);
}
}

// TCK-20
FT_TEST(test_time_clock_boundary_anchor_midpoint)
{
    FT_ASSERT_EQ(1, check_anchor(10, 15, FT_TRUE, 12, 30));
    return (1);
}

// TCK-21
FT_TEST(test_time_clock_boundary_anchor_overflow)
{
    FT_ASSERT_EQ(1, check_anchor(-1, INT64_MAX, FT_FALSE, 91, 55));
    return (1);
}

// TCK-22
FT_TEST(test_time_clock_boundary_anchor_endpoint)
{
    FT_ASSERT_EQ(1, check_anchor(0, INT64_MAX, FT_FALSE, 91, 55));
    return (1);
}
