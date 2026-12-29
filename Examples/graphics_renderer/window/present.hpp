#ifndef EXAMPLE_WINDOW_PRESENT_HPP
# define EXAMPLE_WINDOW_PRESENT_HPP

#include "../../../Modules/Backends/DUMB/render_window.hpp"
#include "../../../Modules/Graphics/Renderer/renderer.hpp"

int32_t present_frame(void *context, const ft_render_frame &frame) noexcept;

#endif
