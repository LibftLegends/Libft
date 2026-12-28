#pragma once
#ifndef LIBFT_INTERNAL_HEADERS
# error "Internal string staging helper"
#endif

#include "class_string.hpp"

// Both staged strings are initialized by their sole owner before publication.
// Exchanging only storage keeps each destination's mutex and retires its old
// buffer when the stage goes out of scope, outside the shared-memory lock.
struct ft_string_pair_stage
{
    ft_string _first;
    ft_string _second;

    int32_t publish(ft_string &left, ft_string &right) noexcept;
};
