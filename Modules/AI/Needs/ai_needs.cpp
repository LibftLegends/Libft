#include "needs.hpp"

static int32_t bounded_need(int32_t value, int32_t rate, uint32_t ticks) noexcept
{
    int64_t next = value + static_cast<int64_t>(rate) * ticks;
    if (next < 0)
        return (0);
    if (next > 1000)
        return (1000);
    return (static_cast<int32_t>(next));
}

int32_t ai_advance_needs(ft_ai_needs &needs, ft_ai_needs rates, uint32_t ticks) noexcept
{
    if (needs.hunger < 0 || needs.hunger > 1000 || needs.fatigue < 0 || needs.fatigue > 1000
        || needs.danger < 0 || needs.danger > 1000 || needs.exposure < 0 || needs.exposure > 1000)
        return (FT_ERR_INVALID_ARGUMENT);
    needs = {bounded_need(needs.hunger, rates.hunger, ticks),
        bounded_need(needs.fatigue, rates.fatigue, ticks),
        bounded_need(needs.danger, rates.danger, ticks),
        bounded_need(needs.exposure, rates.exposure, ticks)};
    return (FT_ERR_SUCCESS);
}
