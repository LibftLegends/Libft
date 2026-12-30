UI_TARGET := UI.a
UI_DEBUG_TARGET := UI_debug.a
UI_FEATURES := UI/Font UI/Layout UI/Widget UI/Theme UI/Menu UI/Accessibility

UI/Font_TESTS := test_ui_font_
UI/Font_DEPENDS := Graphics/Render2D
UI/Font_SOURCES := ui_font.cpp
UI/Font_HEADERS := font.hpp

UI/Layout_TESTS := test_ui_layout_
UI/Layout_DEPENDS := Graphics/Renderer
UI/Layout_SOURCES := ui_layout.cpp
UI/Layout_HEADERS := layout.hpp

UI/Widget_TESTS := test_ui_widget_
UI/Widget_DEPENDS := UI/Layout
UI/Widget_SOURCES := ui_widget.cpp
UI/Widget_HEADERS := widget.hpp

UI/Theme_TESTS := test_ui_theme_
UI/Theme_DEPENDS := UI/Widget UI/Font
UI/Theme_SOURCES := ui_theme.cpp
UI/Theme_HEADERS := theme.hpp

UI/Menu_TESTS := test_ui_menu_
UI/Menu_DEPENDS := UI/Widget
UI/Menu_SOURCES := ui_menu.cpp
UI/Menu_HEADERS := menu.hpp

UI/Accessibility_TESTS := test_ui_accessibility_
UI/Accessibility_DEPENDS := UI/Theme UI/Menu
UI/Accessibility_SOURCES := ui_accessibility.cpp
UI/Accessibility_HEADERS := accessibility.hpp

UI_SOURCES := $(foreach group,$(UI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_SOURCES)))
UI_HEADERS := $(foreach group,$(UI_FEATURES),$(addprefix $(notdir $(group))/,$($(group)_HEADERS)))
