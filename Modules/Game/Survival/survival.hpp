#ifndef FT_GAME_SURVIVAL_HPP
# define FT_GAME_SURVIVAL_HPP

#include "../../Core/Errno/errno.hpp"
#include "../../AI/Needs/needs.hpp"

struct ft_survivor
{
    ft_ai_needs needs;
    uint32_t health;
};

int32_t game_survive(ft_survivor &actor, ft_ai_needs rates, uint32_t ticks) noexcept;

#endif
