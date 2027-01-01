#include "discovery.hpp"

static int32_t discovery_index(const ft_exploration &map, uint32_t x, uint32_t y,
    uint64_t &index) noexcept
{
    uint64_t size = static_cast<uint64_t>(map.width) * map.height;
    if (!map.words || !size || map.word_count < (size + 63) / 64)
        return (FT_ERR_INVALID_ARGUMENT);
    if (x >= map.width || y >= map.height)
        return (FT_ERR_OUT_OF_RANGE);
    index = static_cast<uint64_t>(y) * map.width + x;
    return (FT_ERR_SUCCESS);
}

int32_t game_known(const ft_exploration &map, uint32_t x, uint32_t y,
    ft_bool &known) noexcept
{
    uint64_t index = 0;
    int32_t status = discovery_index(map, x, y, index);
    if (status == FT_ERR_SUCCESS)
        known = (map.words[index / 64] >> (index % 64)) & 1U;
    return (status);
}

int32_t game_discover(ft_exploration map, uint32_t x, uint32_t y,
    ft_bool &first_visit) noexcept
{
    uint64_t index = 0;
    int32_t status = discovery_index(map, x, y, index);
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint64_t mask = UINT64_C(1) << (index % 64);
    first_visit = !(map.words[index / 64] & mask);
    map.words[index / 64] |= mask;
    return (FT_ERR_SUCCESS);
}
