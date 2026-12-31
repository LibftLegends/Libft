#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Input/Keyboard/keyboard.hpp"
#include "test_lifecycle_guard_fixture.hpp"

FT_TEST(test_input_keyboard_shift)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    modifiers = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(9223372036854775808ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_partial)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    modifiers = 1U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_extra)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    modifiers = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(9223372036854775808ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775808ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_duplicate)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    keys[0] = 5U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_miss)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    keys[1] = UINT32_MAX;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_simultaneous)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    chords[1].required = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_shared_action)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    modifiers = 3U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().held);
    FT_ASSERT_EQ(9223372036854775809ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_other_device)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_MOUSE, 1U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_instance)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 2U, 10U}, 1U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 2U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(3ULL, input.pending().held);
    FT_ASSERT_EQ(3ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_capacity)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    ft_keyboard_chord many[FT_INPUT_BINDINGS] = {};
    ft_size_t index = 0U;
    while (index < FT_INPUT_BINDINGS)
        many[index++] = chords[0];
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, many, FT_INPUT_BINDINGS));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_no_keys)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, nullptr, 0U, modifiers, chords, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_no_chords)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, nullptr, 0U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_null_keys)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_keyboard_sample(input, 1U, nullptr, 1U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_null_chords)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_keyboard_sample(input, 1U, keys, 2U, modifiers, nullptr, 1U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_huge)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, input_keyboard_sample(input, 1U, keys, SIZE_MAX, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_excess)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_OUT_OF_RANGE, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, FT_INPUT_BINDINGS + 1U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_late_conflict)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    chords[1].forbidden = 2U;
    FT_ASSERT_EQ(FT_ERR_INVALID_ARGUMENT, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    chords[1].forbidden = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_disconnect_and_recover)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.disconnect(FT_INPUT_KEYBOARD, 1U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(1ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_move_and_reuse)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(1ULL, owner.pending().held);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.move(owner));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_destroy_and_rebind)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 10U}, 0U));
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind({FT_INPUT_KEYBOARD, 1U, 11U}, 63U));
    FT_ASSERT_EQ(0ULL, input.pending().held);
    FT_ASSERT_EQ(0ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U));
    FT_ASSERT_EQ(1ULL, input.pending().held);
    FT_ASSERT_EQ(1ULL, input.pending().pressed);
    FT_ASSERT_EQ(0ULL, input.pending().released);
    return (1);
}

FT_TEST(test_input_keyboard_fresh_aborts)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_keyboard_destroyed_aborts)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.destroy());
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U);
        return ;
    }));
    return (1);
}

FT_TEST(test_input_keyboard_moved_aborts)
{
    ft_input input;
    uint32_t keys[] = {7U, 5U};
    ft_keyboard_chord chords[] = {{5U, 0U, 3U, 10U}, {5U, 3U, 0U, 11U}};
    uint32_t modifiers = 0U;
    ft_input owner;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.move(input));
    FT_ASSERT_EQ(1, test_guard_abort([&]()
    {
        (void)input_keyboard_sample(input, 1U, keys, 2U, modifiers, chords, 2U);
        return ;
    }));
    return (1);
}
