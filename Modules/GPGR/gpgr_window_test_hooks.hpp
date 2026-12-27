#pragma once
#ifdef LIBFT_TEST_BUILD
# include "gpgr_window_windows.hpp"

struct gpgr_window_calls
{
    decltype(&::RegisterClassA) call_RegisterClassA = ::RegisterClassA;
    decltype(&::AdjustWindowRect) call_AdjustWindowRect = ::AdjustWindowRect;
    decltype(&::CreateWindowExA) call_CreateWindowExA = ::CreateWindowExA;
    decltype(&::GetDC) call_GetDC = ::GetDC;
    decltype(&::ChoosePixelFormat) call_ChoosePixelFormat = ::ChoosePixelFormat;
    decltype(&::SetPixelFormat) call_SetPixelFormat = ::SetPixelFormat;
    decltype(&::wglCreateContext) call_wglCreateContext = ::wglCreateContext;
    decltype(&::wglMakeCurrent) call_wglMakeCurrent = ::wglMakeCurrent;
    decltype(&::gpgr_load_gl_functions) call_gpgr_load_gl_functions = ::gpgr_load_gl_functions;
    decltype(&::SetWindowLongPtrA) call_SetWindowLongPtrA = ::SetWindowLongPtrA;
    decltype(&::wglDeleteContext) call_wglDeleteContext = ::wglDeleteContext;
    decltype(&::ReleaseDC) call_ReleaseDC = ::ReleaseDC;
    decltype(&::DestroyWindow) call_DestroyWindow = ::DestroyWindow;
    ft_bool hidden = FT_FALSE;
};

struct gpgr_window_snapshot
{
    HWND window;
    HDC dc;
    HGLRC context;
    uint8_t state;
};

inline thread_local gpgr_window_calls g_gpgr_window_calls;
gpgr_window_snapshot gpgr_window_inspect(const ft_gpu_window &owner) noexcept;
ft_size_t gpgr_window_owner_size() noexcept;
# define GPW_NATIVE(name) g_gpgr_window_calls.call_##name
#else
# define GPW_NATIVE(name) ::name
#endif
