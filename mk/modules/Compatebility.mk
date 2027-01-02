Compatebility_TARGET := Compatebility.a
Compatebility_DEBUG_TARGET := Compatebility_debug.a

Compatebility_SOURCES := system_Compatebility_file_io.cpp system_Compatebility_file_ops.cpp system_Compatebility_file_watch.cpp system_Compatebility_file_dir.cpp system_Compatebility_file_path.cpp system_Compatebility_path_canonical.cpp system_Compatebility_rng.cpp system_Compatebility_readline.cpp system_Compatebility_pthread.cpp system_Compatebility_system.cpp system_Compatebility_write.cpp system_Compatebility_syslog.cpp system_Compatebility_networking.cpp system_Compatebility_time.cpp system_Compatebility_cross_process_posix.cpp system_Compatebility_cross_process_windows.cpp system_Compatebility_cross_process_wire.cpp system_Compatebility_cma_platform.cpp system_Compatebility_service.cpp system_Compatebility_storage_memory_mapped.cpp system_Compatebility_stack_trace.cpp
Compatebility_MM_SOURCES :=
Compatebility_HEADERS := compatebility_internal.hpp \
        compatebility_cma_platform.hpp \
        compatebility_cross_process.hpp \
        compatebility_stack_trace.hpp

ifeq ($(OS),Windows_NT)
Compatebility_HEADERS += compatebility_gpu_surface.hpp
Compatebility_SOURCES += system_Compatebility_gpu_surface.cpp
Compatebility_SOURCES += system_Compatebility_dumb_render_win32.cpp
Compatebility_SOURCES += system_Compatebility_dumb_controls_win32.cpp
Compatebility_SOURCES += system_Compatebility_dumb_sound_win32.cpp
else
UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
Compatebility_HEADERS += compatebility_gpu_surface.hpp
Compatebility_SOURCES += system_Compatebility_gpu_surface.cpp
Compatebility_MM_SOURCES += system_Compatebility_dumb_render_platform_macos.mm
Compatebility_MM_SOURCES += system_Compatebility_dumb_controls_platform_macos.mm
Compatebility_MM_FLAGS += -x objective-c++
Compatebility_SOURCES += system_Compatebility_dumb_sound_macos_coreaudio.cpp
else
Compatebility_SOURCES += system_Compatebility_dumb_render_linux_x11.cpp
Compatebility_SOURCES += system_Compatebility_dumb_controls_linux_x11.cpp
Compatebility_SOURCES += system_Compatebility_dumb_sound_linux_alsa.cpp
endif
endif
