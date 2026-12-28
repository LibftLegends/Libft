#ifndef VOXEL_SAVE_TEST_HPP
# define VOXEL_SAVE_TEST_HPP

#ifdef LIBFT_TEST_BUILD
#include "../../Core/Basic/basic.hpp"

struct voxel_save_probe
{
    ft_bool fail_open;
    ft_bool short_write;
    ft_bool short_read;
    ft_bool extra_byte;
    ft_bool stream_error;
    ft_bool stream_only;
    ft_bool fail_close;
    uint32_t writes;
    uint32_t reads;
    uint32_t probes;
    uint32_t closes;
    uint32_t decodes;
    uint32_t templates;
    ft_size_t template_start;
    ft_size_t streamed;
    ft_size_t discovered;
};

extern thread_local voxel_save_probe voxel_save_trace;
#endif
#endif
