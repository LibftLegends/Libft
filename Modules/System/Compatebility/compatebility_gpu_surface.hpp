#pragma once
#include "../../Core/Basic/basic.hpp"

#ifdef __APPLE__
ft_bool cmp_gpu_context_current() noexcept;
#elif defined(_WIN32)
#include <windows.h>

struct cmp_gpu_surface;

cmp_gpu_surface *cmp_gpu_surface_create(HWND host, const char *title, WNDPROC procedure,
    void *owner, int32_t width, int32_t height, ft_bool hidden) noexcept;
HWND cmp_gpu_surface_window(const cmp_gpu_surface *surface) noexcept;
int32_t cmp_gpu_surface_destroy(cmp_gpu_surface *surface) noexcept;
int32_t cmp_gpu_surface_prepare(cmp_gpu_surface *surface, int32_t width,
    int32_t height, uint32_t **pixels) noexcept;
int32_t cmp_gpu_surface_present(cmp_gpu_surface *surface, int32_t width,
    int32_t height) noexcept;

#ifdef LIBFT_TEST_BUILD
struct cmp_gpu_surface_calls
{
    decltype(&::CreateDIBSection) bitmap = ::CreateDIBSection;
    decltype(&::StretchDIBits) scale = ::StretchDIBits;
    decltype(&::UpdateLayeredWindow) submit = ::UpdateLayeredWindow;
};
inline thread_local cmp_gpu_surface_calls g_cmp_gpu_surface_calls;
#endif
#endif
