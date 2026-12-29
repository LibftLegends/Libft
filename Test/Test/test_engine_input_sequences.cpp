#include "../test_internal.hpp"
#include "../../Modules/System/System_utils/test_system_utils_runner.hpp"
#include "../../Modules/Engine/Input/input.hpp"

FT_TEST(test_engine_input_exhaustive_two_source_sequences)
{
    const ft_input_control left = {FT_INPUT_MOUSE, UINT32_MAX, UINT32_MAX};
    const ft_input_control right = {FT_INPUT_TOUCH, 0U, 0U};
    uint32_t sequence = 0U;

    // Every length-six sequence of press/release on either source or focus loss.
    while (sequence < 15625U)
    {
        ft_input input;
        ft_bool left_down = FT_FALSE;
        ft_bool right_down = FT_FALSE;
        ft_bool pressed = FT_FALSE;
        ft_bool released = FT_FALSE;
        uint32_t digits = sequence;
        uint32_t step = 0U;

        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.initialize());
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(left, 0U));
        FT_ASSERT_EQ(FT_ERR_SUCCESS, input.bind(right, 0U));
        while (step < 6U)
        {
            const uint32_t operation = digits % 5U;
            const ft_bool previous = left_down || right_down;

            if (operation < 2U)
            {
                left_down = operation == 1U;
                FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({left, left_down}));
            }
            else if (operation < 4U)
            {
                right_down = operation == 3U;
                FT_ASSERT_EQ(FT_ERR_SUCCESS, input.feed({right, right_down}));
            }
            else
            {
                input.release_all();
                left_down = FT_FALSE;
                right_down = FT_FALSE;
            }
            const ft_bool current = left_down || right_down;

            if (!previous && current)
                pressed = FT_TRUE;
            if (previous && !current)
                released = FT_TRUE;
            FT_ASSERT_EQ(current, input.pending().held);
            FT_ASSERT_EQ(pressed, input.pending().pressed);
            FT_ASSERT_EQ(released, input.pending().released);
            digits /= 5U;
            ++step;
        }
        ++sequence;
    }
    return (1);
}
