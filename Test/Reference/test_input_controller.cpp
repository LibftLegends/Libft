#include "../../Modules/Input/Controller/controller.hpp"

static int32_t check_axis(ft_input &input, int32_t zone)
{
    ft_controller_sample sample = {};
    ft_controller_motion motion = {};
    int32_t raw = INT16_MIN;
    int32_t previous = -32767;

    while (raw <= INT16_MAX)
    {
        sample.axes[0] = static_cast<int16_t>(raw);
        if (input_controller_sample(input, 0U, sample, zone, 16000, motion) != FT_ERR_SUCCESS)
            return (1);
        const int32_t value = motion.axes[0];
        if (value < previous || value > 32767)
            return (2);
        previous = value;
        int64_t magnitude = raw;
        int64_t range = 32767;
        int64_t output = value;
        if (raw < 0)
        {
            magnitude = -magnitude;
            output = -output;
            ++range;
        }
        if (magnitude <= zone)
        {
            if (value != 0)
                return (3);
        }
        else
        {
            const int64_t remainder = (magnitude - zone) * 32767 - output * (range - zone);
            if (remainder < 0 || remainder >= range - zone)
                return (4);
        }
        uint64_t expected = 0U;
        if (value <= -16000)
            expected = 1U;
        if (value >= 16000)
            expected = 2U;
        if (input.pending().held != expected)
            return (5);
        ++raw;
    }
    return (0);
}

int main()
{
    ft_input input;

    if (input.initialize() != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_CONTROLLER, 0U, 32U}, 0U) != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_CONTROLLER, 0U, 33U}, 1U) != FT_ERR_SUCCESS)
        return (6);
    if (check_axis(input, 0) || check_axis(input, 2000) || check_axis(input, 32766))
        return (7);
    return (0);
}
