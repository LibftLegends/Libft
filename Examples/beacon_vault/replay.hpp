#pragma once

#include "vault.hpp"
#include <cstdio>

// Borrow a binary stream and an initialised room. Discard the stream after
// any failure. A failed write can follow a successfully committed tick.
ft_bool vault_replay_begin(FILE *file, const vault &room) noexcept;
ft_bool vault_replay_step(FILE *file, vault &room, uint64_t held) noexcept;
ft_bool vault_replay_finish(FILE *file, const vault &room) noexcept;

struct vault_replay_result
{
    uint64_t ticks;
    int32_t horizontal;
    int32_t depth;
    uint32_t keys;
    ft_bool won;
};

// Verification owns its temporary room and publishes only a complete result.
ft_bool vault_replay_verify(FILE *file, vault_replay_result &output) noexcept;
int32_t vault_replay_command(int32_t count, char **arguments) noexcept;
