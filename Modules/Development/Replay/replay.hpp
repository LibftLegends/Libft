#ifndef FT_DEVELOPMENT_REPLAY_HPP
# define FT_DEVELOPMENT_REPLAY_HPP

#include "../../Engine/Simulation/simulation.hpp"
#include <cstdio>

constexpr ft_size_t FT_REPLAY_MAX_FIELDS = 32U;
constexpr uint64_t FT_REPLAY_MAX_TICKS = 1000000U;

struct ft_replay_field
{
    const char *entity;
    const char *name;
    uint64_t maximum;
    uint32_t origin;
};

struct ft_replay_game
{
    uint64_t binding;
    uint64_t revision;
    uint64_t supported_actions;
    const ft_replay_field *fields;
    ft_size_t count;
    ft_size_t streams;
    void *context;
    int32_t (*capture)(const void *context, uint64_t *values) noexcept;
    int32_t (*restore)(void *context, const uint64_t *values) noexcept;
};

struct ft_replay_difference
{
    uint64_t tick;
    const ft_replay_field *field;
    uint64_t expected;
    uint64_t actual;
};

// Borrow a binary stream and a live, single-threaded simulation.
// Verify into a fresh game. Discard it on failure, including a mismatch.
int32_t development_replay_begin(FILE *file, const ft_simulation &clock,
    const ft_replay_game &game) noexcept;
int32_t development_replay_step(FILE *file, ft_simulation &clock,
    const ft_replay_game &game, const ft_simulation_actions &actions) noexcept;
int32_t development_replay_finish(FILE *file, const ft_simulation &clock,
    const ft_replay_game &game) noexcept;
int32_t development_replay_verify(FILE *file, ft_simulation &clock,
    const ft_replay_game &game, ft_replay_difference &difference) noexcept;

#endif
