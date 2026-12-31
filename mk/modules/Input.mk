Input_TARGET := Input.a
Input_DEBUG_TARGET := Input_debug.a
Input_FEATURES := Input/Keyboard Input/Mouse Input/Controller Input/Touch

Input/Keyboard_TESTS := test_input_keyboard_
Input/Keyboard_DEPENDS := Engine/Input
Input/Keyboard_SOURCES := input_keyboard.cpp
Input/Keyboard_HEADERS := keyboard.hpp

Input/Mouse_TESTS := test_input_mouse_
Input/Mouse_DEPENDS := Engine/Input Graphics/Renderer
Input/Mouse_SOURCES := input_mouse.cpp
Input/Mouse_HEADERS := mouse.hpp

Input/Controller_TESTS := test_input_controller_
Input/Controller_DEPENDS := Engine/Input
Input/Controller_SOURCES := input_controller.cpp
Input/Controller_HEADERS := controller.hpp

Input/Touch_TESTS := test_input_touch_
Input/Touch_DEPENDS := Engine/Input Graphics/Renderer
Input/Touch_SOURCES := input_touch.cpp
Input/Touch_HEADERS := touch.hpp

Input_SOURCES := $(foreach group,$(Input_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Input_HEADERS := $(foreach group,$(Input_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
