#include "survival.hpp"

static uint32_t exposed_ticks(int32_t value, int32_t rate, uint32_t ticks) noexcept
{
    if (rate < 0)
        return (0);
    if (value == 1000)
        return (ticks);
    if (!rate)
        return (0);
    uint32_t safe = static_cast<uint32_t>((999 - value) / rate);
    if (safe >= ticks)
        return (0);
    return (ticks - safe);
}

int32_t game_survive(ft_survivor &actor, ft_ai_needs rates, uint32_t ticks) noexcept
{
    ft_ai_needs next = actor.needs;
    int32_t status = ai_advance_needs(next, rates, ticks);
    if (status != FT_ERR_SUCCESS)
        return (status);
    uint64_t damage = exposed_ticks(actor.needs.hunger, rates.hunger, ticks);
    damage += exposed_ticks(actor.needs.fatigue, rates.fatigue, ticks);
    damage += exposed_ticks(actor.needs.exposure, rates.exposure, ticks);
    if (damage >= actor.health)
        actor.health = 0;
    else
        actor.health -= static_cast<uint32_t>(damage);
    actor.needs = next;
    return (FT_ERR_SUCCESS);
}
