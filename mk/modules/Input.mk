Input_TARGET := Input.a
Input_DEBUG_TARGET := Input_debug.a
Input_FEATURES := Input/Keyboard

Input/Keyboard_TESTS := test_input_keyboard_
Input/Keyboard_DEPENDS := Engine/Input
Input/Keyboard_SOURCES := input_keyboard.cpp
Input/Keyboard_HEADERS := keyboard.hpp

Input_SOURCES := $(foreach group,$(Input_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Input_HEADERS := $(foreach group,$(Input_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
