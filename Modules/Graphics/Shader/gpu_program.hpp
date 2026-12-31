#ifndef FT_GRAPHICS_GPU_PROGRAM_HPP
# define FT_GRAPHICS_GPU_PROGRAM_HPP

#include "../../Core/Basic/basic.hpp"

struct ft_gpu_program_source
{
    const char *vertex;
    const char *fragment;
};

enum ft_gpu_program_stage : uint8_t
{
    FT_GPU_PROGRAM_NONE,
    FT_GPU_PROGRAM_VERTEX,
    FT_GPU_PROGRAM_FRAGMENT,
    FT_GPU_PROGRAM_LINK
};

struct ft_gpu_program_diagnostic
{
    ft_gpu_program_stage stage;
    char message[1024];
};

#endif
