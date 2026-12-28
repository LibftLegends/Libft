#pragma once
#if defined(__APPLE__) && defined(LIBFT_TEST_BUILD)
#include "../../Backends/DUMB/dumb_render_internal.hpp"
struct mac_render_log
{
    int32_t stage;
    int32_t error;
    int32_t pixels;
    int32_t display;
    int32_t states;
    int32_t colors;
    int32_t windows;
    int32_t delegates;
    int32_t closes;
    int32_t contexts;
    int32_t released;
    int32_t images;
    int32_t screens;
    int32_t changes;
    ft_bool unchanged;
};
void mac_render_exercise(mac_render_log &log);
#endif
