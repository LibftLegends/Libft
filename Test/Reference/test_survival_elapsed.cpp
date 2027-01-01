#include "../../Modules/Game/Survival/survival.hpp"
#include <chrono>
#include <cstdio>

int main()
{
    auto start = std::chrono::steady_clock::now();
    uint32_t iteration = 0;
    while (iteration < 100000)
    {
        int32_t value = static_cast<int32_t>(iteration % 1001);
        int32_t rate = static_cast<int32_t>(iteration % 35) - 17;
        ft_survivor actor{{value,1000,0,1000 - value}, iteration % 111};
        ft_survivor reference = actor;
        ft_ai_needs rates{rate, rate / 3, 0, 4};
        uint32_t ticks = iteration % 100;
        if (game_survive(actor, rates, ticks))
            return (1);
        while (ticks)
        {
            if (game_survive(reference, rates, 1))
                return (2);
            ticks--;
        }
        if (reference.health != actor.health || reference.needs.hunger != actor.needs.hunger
            || reference.needs.exposure != actor.needs.exposure
            || reference.needs.fatigue != actor.needs.fatigue)
            return (3);
        iteration++;
    }
    std::printf("100000 intervals versus 4950000 single ticks in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
    return (0);
}
