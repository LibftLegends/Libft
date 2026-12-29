UI_TARGET := UI.a
UI_DEBUG_TARGET := UI_debug.a
UI_FEATURES := UI/Font UI/Layout

UI/Font_TESTS := test_ui_font_
UI/Font_DEPENDS := Graphics/Render2D
UI/Font_SOURCES := ui_font.cpp
UI/Font_HEADERS := font.hpp

UI/Layout_TESTS := test_ui_layout_
UI/Layout_DEPENDS := Graphics/Renderer
UI/Layout_SOURCES := ui_layout.cpp
UI/Layout_HEADERS := layout.hpp

UI_SOURCES := $(foreach group,$(UI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
UI_HEADERS := $(foreach group,$(UI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
