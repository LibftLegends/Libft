#include "../../Modules/Input/Keyboard/keyboard.hpp"

int main()
{
    ft_input input;
    const uint32_t keys[] = {UINT32_MAX};
    ft_keyboard_chord chord = {UINT32_MAX, 0U, 0U, 5U};
    uint32_t pattern = 0U;

    if (input.initialize() != FT_ERR_SUCCESS
        || input.bind({FT_INPUT_KEYBOARD, UINT32_MAX, 5U}, 63U) != FT_ERR_SUCCESS)
        return (1);
    while (pattern < 4096U)
    {
        chord.required = pattern & 15U;
        chord.forbidden = (pattern >> 4U) & 15U;
        const uint32_t mask = pattern >> 8U;
        uint32_t bit = 1U;
        ft_bool invalid = FT_FALSE;
        ft_bool active = FT_TRUE;
        while (bit <= 8U)
        {
            if ((chord.required & bit) && (chord.forbidden & bit))
                invalid = FT_TRUE;
            if ((chord.required & bit) && !(mask & bit))
                active = FT_FALSE;
            if ((chord.forbidden & bit) && (mask & bit))
                active = FT_FALSE;
            bit <<= 1U;
        }
        const ft_simulation_actions before = input.pending();
        const int32_t status = input_keyboard_sample(input, UINT32_MAX,
            keys, 1U, mask, &chord, 1U);
        const ft_simulation_actions after = input.pending();
        if (invalid)
        {
            if (status != FT_ERR_INVALID_ARGUMENT || before.held != after.held
                || before.pressed != after.pressed || before.released != after.released)
                return (2);
        }
        else if (status != FT_ERR_SUCCESS || after.held != (uint64_t{active} << 63U))
            return (3);
        ++pattern;
    }
    return (input.destroy() != FT_ERR_SUCCESS);
}
