#pragma once
#ifdef LIBFT_TEST_BUILD
#include "sound_clip.hpp"

struct wav_trace
{
    inline static thread_local wav_trace *active = ft_nullptr;
    int32_t opens = 0;
    int32_t reads = 0;
    int32_t seeks = 0;
    int32_t closes = 0;
    int32_t size_error = FT_ERR_SUCCESS;
    int32_t short_read = 0;
    int32_t reject_seek = 0;
    ft_size_t offset = 0;
    ft_size_t requested = 0;
    ft_size_t accepted = 0;
    ft_bool reject_close = FT_FALSE;
};
#endif
