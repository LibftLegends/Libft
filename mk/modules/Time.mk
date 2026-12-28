Time_TARGET         := time.a
Time_DEBUG_TARGET   := time_debug.a

Time_SOURCES := system_time_active_clock.cpp \
        system_time_now.cpp \
        system_time_now_ms.cpp \
        system_time_monotonic.cpp \
        system_time_monotonic_point.cpp \
        system_time_monotonic_point_thread_safety.cpp \
        system_time_duration.cpp \
        system_time_duration_thread_safety.cpp \
        system_time_info_thread_safety.cpp \
        system_time_local.cpp \
        system_time_sleep.cpp \
        system_time_sleep_ms.cpp \
        system_time_sleep_async.cpp \
        system_time_fps.cpp \
        system_time_timer.cpp \
        system_time_strftime.cpp \
        system_time_format.cpp \
        system_time_relative.cpp \
        system_time_relative_format.cpp \
        system_time_interval.cpp \
        system_time_parse.cpp \
        system_time_high_resolution.cpp \
        system_time_monotonic_translate.cpp \
        system_time_timezone.cpp \
        system_time_benchmark.cpp \
        system_time_trace.cpp \
        system_time_basic.cpp

Time_HEADERS := time.hpp \
           time_format_internal.hpp \
           time_fps.hpp \
           time_timer.hpp
