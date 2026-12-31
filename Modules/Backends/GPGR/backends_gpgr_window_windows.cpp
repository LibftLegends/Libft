#if defined(_WIN32)

#include "gpgr_window_windows.hpp"
#include "ft_gpu_canvas.hpp"
#include "../../System/Compatebility/compatebility_gpu_surface.hpp"
#include "gpgr_window_test_hooks.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../System/Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno_internal.hpp"

#define WIN32_LEAN_AND_MEAN

class ft_gpu_window_windows : public ft_gpu_window
{
#ifdef LIBFT_TEST_BUILD
    public:
#endif
    int32_t release_native() noexcept;
    cmp_gpu_surface *_surface = nullptr;
    ft_bool _canvas_mode = FT_FALSE;
    HWND _hwnd;
    HWND input_window() const noexcept
    {
        if (this->_surface)
            return (cmp_gpu_surface_window(this->_surface));
        return (this->_hwnd);
    }
    HDC _dc;
    HGLRC _ctx;
    uint8_t _initialised_state;
    ft_bool _close_flag;
    int32_t _width;
    int32_t _height;
    int32_t _mouse_x;
    int32_t _mouse_y;
    uint32_t _primary_presses;
    ft_bool _settings_key_pressed;
    ft_bool _cursor_visible;

    public:
        explicit ft_gpu_window_windows(ft_bool canvas_mode = FT_FALSE) noexcept
            : _canvas_mode(canvas_mode), _hwnd(nullptr), _dc(nullptr), _ctx(nullptr),
              _initialised_state(FT_CLASS_STATE_UNINITIALISED),
              _close_flag(FT_FALSE), _width(0), _height(0), _mouse_x(0),
              _mouse_y(0), _primary_presses(0U),
              _settings_key_pressed(FT_FALSE), _cursor_visible(FT_TRUE) {}
        ft_gpu_window_windows(const ft_gpu_window_windows &other) = delete;
        ft_gpu_window_windows(ft_gpu_window_windows &&other) = delete;
        ft_gpu_window_windows &operator=(const ft_gpu_window_windows &other)
            = delete;
        ft_gpu_window_windows &operator=(ft_gpu_window_windows &&other)
            = delete;
        ~ft_gpu_window_windows() override { (void)destroy(); }

        ft_bool initialize(const char *title, int32_t width, int32_t height,
            ft_bool fullscreen) noexcept override;
        int32_t destroy() noexcept override;
        void poll_events() noexcept override;
        void swap_buffers() noexcept override;
        ft_bool uses_composition() const noexcept override;
        int32_t present_canvas(const ft_gpu_canvas &canvas,
            int32_t width, int32_t height) noexcept override;
        ft_bool should_close() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::should_close");
            return (this->_close_flag);
        }
        int32_t get_width() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::get_width");
            return (this->_width);
        }
        int32_t get_height() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::get_height");
            return (this->_height);
        }
        int32_t get_mouse_x() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::get_mouse_x");
            return (this->_mouse_x);
        }
        int32_t get_mouse_y() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::get_mouse_y");
            return (this->_mouse_y);
        }
        uint32_t primary_press_count() const noexcept override;
        ft_bool was_mouse_clicked() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::was_mouse_clicked");
            return (this->_primary_presses != 0U);
        }
        void set_cursor_visible(ft_bool visible) noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::set_cursor_visible");
            if (this->_cursor_visible == visible)
                return ;
            if (visible == FT_TRUE)
                ft_dumb_controls_win32_unregister_capture_window(this->input_window());
            else if (this->_hwnd != nullptr)
                ft_dumb_controls_win32_register_capture_window(this->input_window());
            this->_cursor_visible = visible;
            return ;
        }
        ft_bool was_settings_key_pressed() const noexcept override
        {
            errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
                "ft_gpu_window_windows::was_settings_key_pressed");
            return (this->_settings_key_pressed);
        }
        int32_t move(ft_gpu_window &other) noexcept override;
        void request_close() noexcept { this->_close_flag = FT_TRUE; }
        void set_size(int32_t width, int32_t height) noexcept
        {
            this->_width = width;
            this->_height = height;
        }
        void set_mouse_position(int32_t x, int32_t y) noexcept
        {
            this->_mouse_x = x;
            this->_mouse_y = y;
        }
        void record_primary_press() noexcept
        {
            if (this->_primary_presses < UINT32_MAX)
                this->_primary_presses += 1U;
        }
        void set_settings_key_pressed(ft_bool pressed) noexcept
        {
            this->_settings_key_pressed = pressed;
            return ;
        }
        ft_bool is_cursor_visible() const noexcept
        {
            return (this->_cursor_visible);
        }
};

#ifdef LIBFT_TEST_BUILD
gpgr_window_snapshot gpgr_window_inspect(const ft_gpu_window &owner) noexcept
{
    const auto &window = static_cast<const ft_gpu_window_windows &>(owner);
    return (gpgr_window_snapshot{window.input_window(), window._dc, window._ctx, window._initialised_state});
}

ft_size_t gpgr_window_owner_size() noexcept
{
    return (sizeof(ft_gpu_window_windows));
}
#endif

static LRESULT CALLBACK gpgr_window_proc(HWND hwnd, UINT msg, WPARAM wparam,
    LPARAM lparam)
{
    ft_gpu_window_windows *window = reinterpret_cast<ft_gpu_window_windows *>(
        GetWindowLongPtrA(hwnd, GWLP_USERDATA));

    switch (msg)
    {
        case WM_NCCREATE:
        {
            CREATESTRUCTA *create = reinterpret_cast<CREATESTRUCTA *>(lparam);
            SetWindowLongPtrA(hwnd, GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(create->lpCreateParams));
            return (TRUE);
        }
        case WM_CLOSE:
            if (window != nullptr)
                window->request_close();
            return (0);
        case WM_ACTIVATE:
            if (LOWORD(wparam) == WA_INACTIVE)
                ft_dumb_controls_win32_unregister_capture_window(hwnd);
            else if (window != nullptr && window->is_cursor_visible() == FT_FALSE)
                ft_dumb_controls_win32_register_capture_window(hwnd);
            return (0);
        case WM_KEYDOWN:
            if (window != nullptr && wparam == VK_F1)
                window->set_settings_key_pressed(FT_TRUE);
            return (0);
        case WM_LBUTTONDOWN:
            if (window != nullptr)
                window->record_primary_press();
            return (0);
        case WM_MOUSEMOVE:
            if (window != nullptr)
                window->set_mouse_position(GET_X_LPARAM(lparam),
                    GET_Y_LPARAM(lparam));
            return (0);
        case WM_DESTROY:
            ft_dumb_controls_win32_unregister_capture_window(hwnd);
            if (window != nullptr)
                window->request_close();
            return (0);
        case WM_SIZE:
            if (window != nullptr)
                window->set_size(LOWORD(lparam), HIWORD(lparam));
            return (0);
        default:
            return (DefWindowProcA(hwnd, msg, wparam, lparam));
    }
    return (DefWindowProcA(hwnd, msg, wparam, lparam));
}

ft_bool ft_gpu_window_windows::initialize(const char *title, int32_t width,
    int32_t height, ft_bool fullscreen) noexcept
{
    if (this->_initialised_state == FT_CLASS_STATE_INITIALISED)
        errno_abort_lifecycle(this->_initialised_state,
            "ft_gpu_window_windows::initialize", "called while object is already initialised");
    static const char *class_name = "ft_vox_gpu_window";

    HINSTANCE instance = GetModuleHandleA(nullptr);
    WNDCLASSA wc;
    ft_memset(&wc, 0, sizeof(wc));
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = gpgr_window_proc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = class_name;

    if (GPW_NATIVE(RegisterClassA)(&wc) == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
        return (FT_FALSE);

    DWORD style;
    int32_t window_x;
    int32_t window_y;

    if (fullscreen == FT_TRUE)
    {
        width = GetSystemMetrics(SM_CXSCREEN);
        height = GetSystemMetrics(SM_CYSCREEN);
    }

    if (fullscreen == FT_TRUE)
        style = WS_POPUP;
    else
        style = WS_OVERLAPPEDWINDOW;
    RECT rect = {0, 0, width, height};
    if (!GPW_NATIVE(AdjustWindowRect)(&rect, style, FALSE))
        return (FT_FALSE);

    this->_width = width;
    this->_height = height;
    this->_close_flag = FT_FALSE;
    this->_mouse_x = 0;
    this->_mouse_y = 0;
    this->_primary_presses = 0U;
    this->_settings_key_pressed = FT_FALSE;
    this->_cursor_visible = FT_TRUE;
    window_x = CW_USEDEFAULT;
    window_y = CW_USEDEFAULT;
    if (fullscreen == FT_TRUE)
    {
        window_x = 0;
        window_y = 0;
    }

    this->_hwnd = GPW_NATIVE(CreateWindowExA)(0, class_name, title, style,
        window_x, window_y, rect.right - rect.left,
        rect.bottom - rect.top, nullptr, nullptr, instance, this);
    if (this->_hwnd == nullptr)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_FALSE);
    }

    this->_dc = GPW_NATIVE(GetDC)(this->_hwnd);
    if (this->_dc == nullptr)
    {
        (void)this->release_native();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_FALSE);
    }

    PIXELFORMATDESCRIPTOR pfd;
    ft_memset(&pfd, 0, sizeof(pfd));
    pfd.nSize = sizeof(pfd);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;
    pfd.iLayerType = PFD_MAIN_PLANE;

    int32_t pixel_format = GPW_NATIVE(ChoosePixelFormat)(this->_dc, &pfd);
    if (pixel_format == 0 || GPW_NATIVE(SetPixelFormat)(this->_dc, pixel_format, &pfd) == FALSE)
    {
        (void)this->release_native();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_FALSE);
    }

    this->_ctx = GPW_NATIVE(wglCreateContext)(this->_dc);
    if (this->_ctx == nullptr || GPW_NATIVE(wglMakeCurrent)(this->_dc, this->_ctx) == FALSE)
    {
        (void)this->release_native();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_FALSE);
    }

    if (GPW_NATIVE(gpgr_load_gl_functions)() == FT_FALSE)
    {
        (void)this->release_native();
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_FALSE);
    }

    ft_bool hidden = FT_FALSE;
#ifdef LIBFT_TEST_BUILD
    hidden = g_gpgr_window_calls.hidden;
#endif
    const char *vendor = nullptr;
    if (this->_canvas_mode)
        vendor = reinterpret_cast<const char *>(glGetString(GL_VENDOR));
    if (vendor && std::strstr(vendor, "Intel"))
    {
        this->_surface = cmp_gpu_surface_create(this->_hwnd, title, gpgr_window_proc,
            this, width, height, hidden);
        if (!this->_surface)
        {
            (void)this->release_native();
            this->_initialised_state = FT_CLASS_STATE_DESTROYED;
            return (FT_FALSE);
        }
    }
    else if (!hidden)
    {
        ShowWindow(this->_hwnd, SW_SHOW);
        UpdateWindow(this->_hwnd);
    }
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    return (FT_TRUE);
}

static void gpgr_record_cleanup_error(int32_t &status) noexcept
{
    const DWORD error = GetLastError();
    if (status != FT_ERR_SUCCESS)
        return ;
    if (error == ERROR_SUCCESS)
        status = FT_ERR_INTERNAL;
    else
        status = cmp_map_system_error_to_ft(static_cast<int32_t>(error));
}

int32_t ft_gpu_window_windows::release_native() noexcept
{
    int32_t status = FT_ERR_SUCCESS;
    if (this->_surface)
    {
        ft_dumb_controls_win32_unregister_capture_window(this->input_window());
        status = cmp_gpu_surface_destroy(this->_surface);
        this->_surface = nullptr;
    }
    if (this->_ctx != ft_nullptr)
    {
        if (wglGetCurrentContext() == this->_ctx)
        {
            SetLastError(ERROR_SUCCESS);
            if (!GPW_NATIVE(wglMakeCurrent)(ft_nullptr, ft_nullptr))
                gpgr_record_cleanup_error(status);
        }
        SetLastError(ERROR_SUCCESS);
        if (!GPW_NATIVE(wglDeleteContext)(this->_ctx))
            gpgr_record_cleanup_error(status);
        this->_ctx = ft_nullptr;
    }
    if (this->_dc != ft_nullptr && this->_hwnd != ft_nullptr)
    {
        SetLastError(ERROR_SUCCESS);
        if (!GPW_NATIVE(ReleaseDC)(this->_hwnd, this->_dc))
            gpgr_record_cleanup_error(status);
        this->_dc = ft_nullptr;
    }
    if (this->_hwnd != ft_nullptr)
    {
        ft_dumb_controls_win32_unregister_capture_window(this->_hwnd);
        SetLastError(ERROR_SUCCESS);
        if (!GPW_NATIVE(DestroyWindow)(this->_hwnd))
        {
            gpgr_record_cleanup_error(status);
            if (IsWindow(this->_hwnd))
                (void)SetWindowLongPtrA(this->_hwnd, GWLP_USERDATA, 0);
        }
        this->_hwnd = ft_nullptr;
    }
    return (status);
}

int32_t ft_gpu_window_windows::destroy() noexcept
{
    if (this->_initialised_state != FT_CLASS_STATE_INITIALISED)
        return (FT_ERR_SUCCESS);
    const int32_t status = this->release_native();
    this->_initialised_state = FT_CLASS_STATE_DESTROYED;
    return (status);
}

int32_t ft_gpu_window_windows::move(ft_gpu_window &other) noexcept
{
    ft_gpu_window_windows &other_window =
        static_cast<ft_gpu_window_windows &>(other);

    if (this == &other_window)
        return (FT_ERR_SUCCESS);
    if (other_window._initialised_state == FT_CLASS_STATE_UNINITIALISED)
    {
        errno_abort_lifecycle(other_window._initialised_state,
            "ft_gpu_window_windows::move", "source object is uninitialised");
    }
    if (other_window._initialised_state == FT_CLASS_STATE_INITIALISED
        && this->_ctx != nullptr && wglGetCurrentContext() == this->_ctx)
    {
        if (!GPW_NATIVE(wglMakeCurrent)(other_window._dc, other_window._ctx))
        {
            (void)this->destroy();
            return (FT_ERR_INTERNAL);
        }
        if (!GPW_NATIVE(gpgr_load_gl_functions)())
        {
            (void)this->destroy();
            // The source still owns the current context. Restore its dispatch table.
            if (!GPW_NATIVE(gpgr_load_gl_functions)())
                (void)GPW_NATIVE(wglMakeCurrent)(ft_nullptr, ft_nullptr);
            return (FT_ERR_INTERNAL);
        }
    }
    const int32_t cleanup_status = this->destroy();
    if (cleanup_status != FT_ERR_SUCCESS)
        return (cleanup_status);
    if (other_window._initialised_state == FT_CLASS_STATE_DESTROYED)
    {
        this->_hwnd = nullptr;
        this->_dc = nullptr;
        this->_ctx = nullptr;
        this->_close_flag = FT_FALSE;
        this->_width = 0;
        this->_height = 0;
        this->_mouse_x = 0;
        this->_mouse_y = 0;
        this->_primary_presses = 0U;
        this->_settings_key_pressed = FT_FALSE;
        this->_cursor_visible = FT_TRUE;
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_SUCCESS);
    }
    SetLastError(ERROR_SUCCESS);
    if (GPW_NATIVE(SetWindowLongPtrA)(other_window.input_window(), GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(this)) == 0 && GetLastError() != ERROR_SUCCESS)
    {
        this->_initialised_state = FT_CLASS_STATE_DESTROYED;
        return (FT_ERR_INTERNAL);
    }
    this->_surface = other_window._surface;
    other_window._surface = nullptr;
    this->_canvas_mode = other_window._canvas_mode;
    this->_hwnd = other_window._hwnd;
    this->_dc = other_window._dc;
    this->_ctx = other_window._ctx;
    this->_close_flag = other_window._close_flag;
    this->_width = other_window._width;
    this->_height = other_window._height;
    this->_mouse_x = other_window._mouse_x;
    this->_mouse_y = other_window._mouse_y;
    this->_primary_presses = other_window._primary_presses;
    this->_settings_key_pressed = other_window._settings_key_pressed;
    this->_cursor_visible = other_window._cursor_visible;
    this->_initialised_state = FT_CLASS_STATE_INITIALISED;
    other_window._hwnd = nullptr;
    other_window._dc = nullptr;
    other_window._ctx = nullptr;
    other_window._close_flag = FT_FALSE;
    other_window._width = 0;
    other_window._height = 0;
    other_window._mouse_x = 0;
    other_window._mouse_y = 0;
    other_window._primary_presses = 0U;
    other_window._settings_key_pressed = FT_FALSE;
    other_window._cursor_visible = FT_TRUE;
    other_window._initialised_state = FT_CLASS_STATE_DESTROYED;
    return (FT_ERR_SUCCESS);
}

uint32_t ft_gpu_window_windows::primary_press_count() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_window_windows::primary_press_count");
    return (this->_primary_presses);
}

void ft_gpu_window_windows::poll_events() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_window_windows::poll_events");
    MSG msg;

    this->_primary_presses = 0U;
    this->_settings_key_pressed = FT_FALSE;
    while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
        if (msg.message == WM_QUIT)
            this->_close_flag = FT_TRUE;
    }
}

void ft_gpu_window_windows::swap_buffers() noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_window_windows::swap_buffers");
    if (!this->_surface && this->_dc != nullptr)
        SwapBuffers(this->_dc);
}

ft_gpu_window *ft_gpu_window::create_for_canvas() noexcept
{
    return (new (std::nothrow) ft_gpu_window_windows(FT_TRUE));
}

ft_bool ft_gpu_window_windows::uses_composition() const noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_window_windows::uses_composition");
    return (this->_surface != nullptr);
}

int32_t ft_gpu_window_windows::present_canvas(const ft_gpu_canvas &canvas,
    int32_t width, int32_t height) noexcept
{
    errno_abort_if_uninitialised_or_destroyed(this->_initialised_state,
        "ft_gpu_window_windows::present_canvas");
    if (wglGetCurrentContext() != this->_ctx)
        return (FT_ERR_INVALID_STATE);
    if (!this->_surface)
        return (ft_gpu_window::present_canvas(canvas, width, height));
    if (!width && !height)
    {
        width = this->_width;
        height = this->_height;
    }
    if (width <= 0 || height <= 0)
        return (FT_ERR_INVALID_ARGUMENT);
    if (width > 65535 || height > 65535)
        return (FT_ERR_OUT_OF_RANGE);
    const ft_render_size size = canvas.size();
    uint32_t *pixels = nullptr;
    int32_t status = cmp_gpu_surface_prepare(this->_surface, size.width, size.height, &pixels);
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = canvas.capture(pixels, static_cast<ft_size_t>(size.width)
        * static_cast<ft_size_t>(size.height));
    if (status != FT_ERR_SUCCESS)
        return (status);
    status = cmp_gpu_surface_present(this->_surface, width, height);
    if (status == FT_ERR_SUCCESS)
        this->set_size(width, height);
    return (status);
}

ft_gpu_window *ft_gpu_window::create() noexcept
{
    return (new (std::nothrow) ft_gpu_window_windows());
}

#endif
