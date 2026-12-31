#ifndef FT_INPUT_KEYBOARD_HPP
# define FT_INPUT_KEYBOARD_HPP

#include "../../Engine/Input/input.hpp"

struct ft_keyboard_chord
{
    uint32_t key;
    uint32_t required;
    uint32_t forbidden;
    uint32_t code;
};

int32_t input_keyboard_sample(ft_input &input, uint32_t instance,
    const uint32_t *keys, ft_size_t key_count, uint32_t modifiers,
    const ft_keyboard_chord *chords, ft_size_t chord_count) noexcept;

#endif
