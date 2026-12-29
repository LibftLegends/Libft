#ifndef FT_RENDERER_HPP
# define FT_RENDERER_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_render_size
{
    int32_t width;
    int32_t height;
};

struct ft_render_point
{
    int32_t x;
    int32_t y;
};

struct ft_render_rect
{
    int32_t x;
    int32_t y;
    int32_t width;
    int32_t height;
};

struct ft_render_surface
{
    ft_render_size canvas;
    ft_render_size window;
    ft_render_size framebuffer;
};

struct ft_render_layout
{
    ft_render_surface surface;
    ft_render_rect viewport;
};

struct ft_render_frame
{
    ft_render_layout layout;
    const uint32_t *pixels;
    uint64_t number;
};

typedef int32_t (*ft_render_present)(void *context, const ft_render_frame &frame) noexcept;

constexpr uint32_t FT_RENDER_FILL = 1U;
constexpr uint32_t FT_RENDER_READBACK = 2U;
constexpr uint32_t FT_RENDER_PRESENT = 4U;

// Single-threaded. Pixel rows start at the top left. The presenter is borrowed.
class ft_renderer
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        friend struct ft_renderer_access;

        uint8_t _initialised_state;
        ft_render_layout _layout;
        uint32_t *_storage;
        uint32_t *_front;
        uint32_t *_back;
        uint64_t _number;
        ft_bool _drawing;
        ft_bool _presenting;
        ft_render_present _present;
        void *_context;

        int32_t configure(const ft_render_surface &surface) noexcept;
        void reset() noexcept;

    public:
        ft_renderer() noexcept;
        ~ft_renderer() noexcept;
        ft_renderer(const ft_renderer &other) = delete;
        ft_renderer(ft_renderer &&other) = delete;
        ft_renderer &operator=(const ft_renderer &other) = delete;
        ft_renderer &operator=(ft_renderer &&other) = delete;

        int32_t initialize(const ft_render_surface &surface,
            ft_render_present present = nullptr, void *context = nullptr) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_renderer &other) noexcept;
        int32_t resize(const ft_render_surface &surface) noexcept;
        ft_render_layout layout() const noexcept;
        uint32_t capabilities() const noexcept;
        int32_t require(uint32_t features) const noexcept;
        int32_t window_to_canvas(ft_render_point point, ft_render_point &output) const noexcept;
        int32_t begin(uint32_t background, uint32_t border = 0U) noexcept;
        int32_t fill(ft_render_rect rectangle, uint32_t color) noexcept;
        int32_t finish() noexcept;
        int32_t cancel() noexcept;
        int32_t capture(ft_render_frame &output) const noexcept;
};

#endif
