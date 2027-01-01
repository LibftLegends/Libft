GPGR_TARGET := GPGR.a
GPGR_DEBUG_TARGET := GPGR_debug.a

GPGR_SOURCES := backends_gpgr_scene.cpp  backends_gpgr_canvas.cpp \
    backends_gpgr_texture.cpp \
    backends_gpgr_gl_funcs.cpp \
    backends_gpgr_window.cpp \
    backends_gpgr_shader.cpp

GPGR_MM_SOURCES :=

GPGR_HEADERS := gpu_scene.hpp  ft_gpu_canvas.hpp \
    ft_gpu_texture.hpp gpgr_texture_internal.hpp \
    gpgr_gl_funcs.hpp \
    ft_gpu_window.hpp \
    ft_gpu_shader.hpp

ifeq ($(OS),Windows_NT)
    GPGR_SOURCES += backends_gpgr_window_windows.cpp
    GPGR_HEADERS += gpgr_window_windows.hpp
else
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    GPGR_MM_SOURCES += backends_gpgr_window_macos.mm
    GPGR_MM_FLAGS += -x objective-c++
    GPGR_HEADERS += gpgr_window_macos.hpp
else
    GPGR_SOURCES += backends_gpgr_window_linux.cpp
    GPGR_HEADERS += gpgr_window_linux.hpp
endif
endif
