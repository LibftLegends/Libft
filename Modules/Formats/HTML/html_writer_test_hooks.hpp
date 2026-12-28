#pragma once
#ifdef LIBFT_TEST_BUILD
#include "../../Core/Basic/class_nullptr.hpp"
#include <cstdint>

inline thread_local int32_t (*html_writer_close_for_test)(int32_t) = ft_nullptr;
inline thread_local void (*html_writer_open_for_test)(const char *) = ft_nullptr;
#endif
