#include "ft_gpu_window.hpp"
#include "ft_gpu_canvas.hpp"
#include "../../Core/Errno/errno.hpp"

#ifndef _WIN32
ft_gpu_window *ft_gpu_window::create_for_canvas() noexcept
{
    return (create());
}
#endif

ft_bool ft_gpu_window::uses_composition() const noexcept
{
    (void)this->get_width();
    return (FT_FALSE);
}

int32_t ft_gpu_window::present_canvas(const ft_gpu_canvas &canvas,
    int32_t width, int32_t height) noexcept
{
    const ft_render_size size = {this->get_width(), this->get_height()};
    if ((width || height) && (width != size.width || height != size.height))
        return (FT_ERR_INVALID_ARGUMENT);
    const int32_t status = canvas.present(size);
    if (status == FT_ERR_SUCCESS)
        this->swap_buffers();
    return (status);
}

ft_gpu_window::ft_gpu_window() noexcept
{
    return ;
}

ft_gpu_window::~ft_gpu_window() noexcept
{
    return ;
}

uint32_t ft_gpu_window::primary_press_count() const noexcept
{
    if (this->was_mouse_clicked() != FT_FALSE)
        return (1U);
    return (0U);
}
