#pragma once
#ifdef LIBFT_TEST_BUILD
#include "rng.hpp"

inline thread_local int32_t (*rng_bytes_for_test)(unsigned char *, ft_size_t) = ft_nullptr;
inline thread_local uint32_t (*rng_word_for_test)() = ft_nullptr;
inline thread_local uint32_t (*rng_entropy_for_test)() = ft_nullptr;
#endif
