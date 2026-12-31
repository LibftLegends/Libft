#include "../../Modules/Multiplayer/Matchmaking/matchmaking.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>

int main()
{
    uint32_t settings = 0U;
    while (settings < 64U)
    {
        ft_match_ticket sorted[6] = {};
        uint32_t index = 0U;
        while (index < 6U)
        {
            sorted[index] = {index + 1U, index / 2U, (settings >> index) & 1U,
                (index * 7U) % 13U, 5U};
            ++index;
        }
        ft_match_pair expected = {};
        uint32_t first = 0U;
        while (first < 6U && !expected.first)
        {
            int32_t best = 6;
            uint32_t second = first + 1U;
            while (second < 6U)
            {
                const int32_t gap = std::abs(static_cast<int32_t>(sorted[first].rating)
                    - static_cast<int32_t>(sorted[second].rating));
                if (sorted[first].mode == sorted[second].mode && gap < best)
                {
                    expected = {first + 1U, second + 1U};
                    best = gap;
                }
                ++second;
            }
            ++first;
        }
        uint32_t order[] = {0U, 1U, 2U, 3U, 4U, 5U};
        ft_bool more = FT_TRUE;
        while (more)
        {
            ft_match_ticket tickets[6];
            index = 0U;
            while (index < 6U)
            {
                tickets[index] = sorted[order[index]];
                ++index;
            }
            ft_match_pair actual = {};
            const int32_t result = matchmaking_select(tickets, 6U, actual);
            if ((expected.first && result != FT_ERR_SUCCESS)
                || (!expected.first && result != FT_ERR_NOT_FOUND)
                || actual.first != expected.first || actual.second != expected.second)
                return (1);
            more = std::next_permutation(order, order + 6U);
        }
        ++settings;
    }
    std::printf("46080 queue orderings verified\n");
    return (0);
}
