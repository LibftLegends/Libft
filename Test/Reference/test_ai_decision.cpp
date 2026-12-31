#include "../../Modules/AI/Decision/decision.hpp"
#include <cstdio>

static int32_t utility_at(void *context, ft_size_t index, ft_ai_utility &utility) noexcept
{
    utility = static_cast<const ft_ai_utility *>(context)[index];
    return (FT_ERR_SUCCESS);
}

// Give the incumbent a bonus and break ties in its favor. This computes
// the winner without subtracting the two best scores.
static int32_t compare(uint32_t code, ft_size_t current, uint32_t margin)
{
    ft_ai_utility options[3];
    ft_size_t expected = SIZE_MAX;
    int64_t highest = INT64_MIN;
    ft_size_t index = 0U;

    while (index < 3U)
    {
        const uint32_t digit = code % 8U;
        code /= 8U;
        if (digit != 0U)
        {
            options[index] = {static_cast<int32_t>(digit) - 4, FT_TRUE};
            int64_t rank = options[index].score;
            if (index == current)
                rank += margin;
            if (rank > highest || (rank == highest && index == current))
            {
                highest = rank;
                expected = index;
            }
        }
        ++index;
    }
    ft_ai_choice choice = {9U, -12};
    const int32_t status = ai_decide(3U, utility_at, options, current, margin, choice);
    if (expected == SIZE_MAX)
        return (status == FT_ERR_NOT_FOUND && choice.index == 9U && choice.score == -12);
    return (status == FT_ERR_SUCCESS && choice.index == expected && choice.score == options[expected].score);
}

int main()
{
    const ft_size_t previous[] = {SIZE_MAX, 0U, 1U, 2U};
    uint32_t test = 0U;

    while (test < 20480U)
    {
        if (!compare(test / 40U, previous[test / 10U % 4U], test % 10U))
        {
            std::printf("Decision mismatch at %u\n", test);
            return (1);
        }
        ++test;
    }
    std::printf("%u decisions verified\n", test);
    return (0);
}
