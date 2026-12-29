Graphics_TARGET := Graphics.a
Graphics_DEBUG_TARGET := Graphics_debug.a
Graphics_FEATURES := Graphics/Renderer

Graphics/Renderer_TESTS := test_graphics_renderer_
Graphics/Renderer_SOURCES := graphics_renderer.cpp
Graphics/Renderer_HEADERS := renderer.hpp

Graphics_SOURCES := $(foreach group,$(Graphics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
Graphics_HEADERS := $(foreach group,$(Graphics_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
