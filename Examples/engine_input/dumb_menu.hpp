#ifndef DUMB_MENU_HPP
# define DUMB_MENU_HPP

#include "../../Modules/Engine/Input/input.hpp"
#include "../../Modules/Backends/DUMB/controls.hpp"

constexpr ft_input_control MENU_ENTER = {FT_INPUT_KEYBOARD, 0U, FT_DUMB_CONTROL_CONFIRM};
constexpr ft_input_control MENU_CLICK = {FT_INPUT_MOUSE, 0U, FT_DUMB_CONTROL_MOUSE_PRIMARY};

int32_t sample_menu(ft_input &input) noexcept;

#endif
