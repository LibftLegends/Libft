ReadLine_TARGET := ReadLine.a
ReadLine_DEBUG_TARGET := ReadLine_debug.a

ReadLine_SOURCES := io_readline.cpp \
    io_readline_clear_history.cpp \
    io_readline_handle_keypress.cpp \
    io_readline_suggestions.cpp \
    io_readline_utilities.cpp \
    io_readline_customization.cpp \
    io_readline_tab_completion.cpp \
    io_readline_printeble_char.cpp \
    io_readline_raw_mode.cpp \
    io_readline_initialize.cpp \
    io_readline_state.cpp \
    io_readline_thread_safety.cpp \
    io_readline_get_terminal_width.cpp
ReadLine_SOURCES += io_readline_utf8.cpp

ReadLine_HEADERS := readline.hpp \
           readline_internal.hpp
