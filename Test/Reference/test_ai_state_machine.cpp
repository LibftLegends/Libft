#include "../../Modules/AI/StateMachine/state_machine.hpp"
#include <cstdio>

int main()
{
    // Count consecutive hits up to three. A miss resets the streak.
    const ft_ai_rule streak[] = {{{0U, 1U, 1U}}, {{1U, 1U, 2U}}, {{2U, 1U, 3U}},
        {{3U, 1U, 3U}}, {{0U, 0U, 0U}}, {{1U, 0U, 0U}}, {{2U, 0U, 0U}}, {{3U, 0U, 0U}}};
    uint32_t sequence = 0U;

    while (sequence < 65536U)
    {
        uint32_t state = 0U;
        uint32_t history = 0U;
        uint32_t tick = 0U;
        while (tick < 16U)
        {
            const uint32_t event = (sequence >> tick) & 1U;
            history = (history << 1U) | event;
            if (ai_transition(state, event, streak, 8U, nullptr, state) != FT_ERR_SUCCESS)
                return (1);
            const uint32_t expected = static_cast<uint32_t>((history & 1U) != 0U)
                + static_cast<uint32_t>((history & 3U) == 3U)
                + static_cast<uint32_t>((history & 7U) == 7U);
            if (state != expected)
            {
                std::printf("Mismatch in sequence %u at tick %u\n", sequence, tick);
                return (1);
            }
            ++tick;
        }
        ++sequence;
    }
    std::printf("1048576 transitions verified\n");
    return (0);
}
