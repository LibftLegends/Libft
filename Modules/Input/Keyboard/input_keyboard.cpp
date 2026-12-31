#include "keyboard.hpp"

int32_t input_keyboard_sample(ft_input &input, uint32_t instance,
    const uint32_t *keys, ft_size_t key_count, uint32_t modifiers,
    const ft_keyboard_chord *chords, ft_size_t chord_count) noexcept
{
    if ((!keys && key_count) || (!chords && chord_count))
        return (FT_ERR_INVALID_ARGUMENT);
    if (key_count > PTRDIFF_MAX / sizeof(uint32_t) || chord_count > FT_INPUT_BINDINGS)
        return (FT_ERR_OUT_OF_RANGE);
    uint32_t codes[FT_INPUT_BINDINGS];
    ft_size_t count = 0U;
    ft_size_t index = 0U;

    while (index < chord_count)
    {
        const ft_keyboard_chord &chord = chords[index++];

        if (chord.required & chord.forbidden)
            return (FT_ERR_INVALID_ARGUMENT);
        if ((modifiers & chord.required) != chord.required || (modifiers & chord.forbidden))
            continue ;
        ft_size_t key = 0U;

        while (key < key_count && keys[key] != chord.key)
            ++key;
        if (key < key_count)
            codes[count++] = chord.code;
    }
    return (input.sample(FT_INPUT_KEYBOARD, instance, codes, count));
}
