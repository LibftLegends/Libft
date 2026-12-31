#include "controller.hpp"

static int32_t normalize_axis(int32_t value, int32_t dead_zone) noexcept
{
    if (value > dead_zone)
        return ((value - dead_zone) * INT16_MAX / (INT16_MAX - dead_zone));
    if (value < -dead_zone)
        return ((value + dead_zone) * INT16_MAX / (-INT16_MIN - dead_zone));
    return (0);
}

int32_t input_controller_sample(ft_input &input, uint32_t instance,
    const ft_controller_sample &sample, int32_t dead_zone, int32_t threshold,
    ft_controller_motion &motion) noexcept
{
    if (dead_zone < 0 || dead_zone >= INT16_MAX || threshold < 1 || threshold > INT16_MAX)
        return (FT_ERR_INVALID_ARGUMENT);
    uint32_t codes[FT_CONTROLLER_AXIS_BASE + FT_CONTROLLER_AXES];
    ft_size_t count = 0U;
    uint32_t index = 0U;

    while (index < FT_CONTROLLER_AXIS_BASE)
    {
        if (sample.buttons & (1U << index))
            codes[count++] = index;
        ++index;
    }
    index = 0U;
    while (index < FT_CONTROLLER_AXES)
    {
        const int32_t value = normalize_axis(sample.axes[index], dead_zone);
        const uint32_t code = FT_CONTROLLER_AXIS_BASE + index * 2U;

        motion.axes[index] = value;
        if (value <= -threshold)
            codes[count++] = code;
        if (value >= threshold)
            codes[count++] = code + 1U;
        ++index;
    }
    return (input.sample(FT_INPUT_CONTROLLER, instance, codes, count));
}
