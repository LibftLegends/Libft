#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Input/Controller/controller.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_input_controller_isolation)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 2U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_all_buttons)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 31U}, 1U));
    sample.buttons = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(9223372036854775811ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775811ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_reverse)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 32U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 33U}, 2U));
    sample.axes[0] = INT16_MIN;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    sample.axes[0] = INT16_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(5ULL, input.pending().held);
    FT_ASSERT_EQ(7ULL, input.pending().pressed);
    FT_ASSERT_EQ(2ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_clear)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    sample.buttons = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_all_axes)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    uint32_t index = 0U;
    while (index < FT_CONTROLLER_AXES)
    {
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 33U + index * 2U}, index + 1U));
        sample.axes[index++] = INT16_MAX;
    }
    sample.buttons = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(9223372036854776319ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854776319ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_preserve)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    motion.axes[7] = 77;
    sample.axes[0] = INT16_MAX;
    zone = -1;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(77, motion.axes[7]);
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_min)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = -32768;
    zone = 0;
    threshold = 32767;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(-32767, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_max)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 32767;
    zone = 0;
    threshold = 32767;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(32767, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(5ULL, input.pending().held);
    FT_ASSERT_EQ(5ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_center)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 0;
    zone = 0;
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_positive_edge)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 2000;
    zone = 2000;
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_negative_edge)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = -2000;
    zone = 2000;
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_positive_outside)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 2001;
    zone = 2000;
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(5ULL, input.pending().held);
    FT_ASSERT_EQ(5ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_negative_outside)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = -2001;
    zone = 2000;
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(-1, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_exact)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 16000;
    zone = 0;
    threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(16000, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(5ULL, input.pending().held);
    FT_ASSERT_EQ(5ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_below)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 15999;
    zone = 0;
    threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(15999, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_extreme_positive)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = 32767;
    zone = 32766;
    threshold = 32767;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(32767, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(5ULL, input.pending().held);
    FT_ASSERT_EQ(5ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_extreme_negative)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = -32767;
    zone = 32766;
    threshold = 16383;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(-16383, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_negative_below)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 46U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 47U}, 2U));
    sample.axes[7] = -16000;
    zone = 0;
    threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(-15999, motion.axes[7]);
    FT_ASSERT_EQ(0, motion.axes[0]);
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_negative_zone)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    zone = INT32_MIN;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    zone = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_large_zone)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    zone = 32767;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    zone = 0;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_zero_threshold)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    threshold = 0;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_large_threshold)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    threshold = INT32_MAX;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    threshold = 1;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_disconnect_and_recover)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_CONTROLLER, 1U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_move_and_reuse)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(1ULL, owner.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_destroy_and_rebind)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_CONTROLLER, 1U, 11U}, 63U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_controller_sample(input, 1U, sample, zone, threshold, motion));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_controller_fresh_aborts)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_controller_sample(input, 1U, sample, zone, threshold, motion);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_controller_destroyed_aborts)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_controller_sample(input, 1U, sample, zone, threshold, motion);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_controller_moved_aborts)
{
    ft_input input;
    ft_controller_sample sample = {1U << 10U, {}};
    ft_controller_motion motion = {};
    int32_t zone = 0;
    int32_t threshold = 16000;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_controller_sample(input, 1U, sample, zone, threshold, motion);
        return ;
    }));
    return (1);
}
