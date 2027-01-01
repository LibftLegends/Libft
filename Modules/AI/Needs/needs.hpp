#ifndef FT_AI_NEEDS_HPP
# define FT_AI_NEEDS_HPP

#include "../../Core/Errno/errno.hpp"


struct ft_ai_needs
{
    int32_t hunger;
    int32_t fatigue;
    int32_t danger;
    int32_t exposure;
};

int32_t ai_advance_needs(ft_ai_needs &needs, ft_ai_needs rates, uint32_t ticks) noexcept;

#endif
