System_utils_TARGET := System_utils.a
System_utils_DEBUG_TARGET := System_utils_debug.a

System_utils_SOURCES := system_System_utils_assert.cpp \
        system_System_utils_env.cpp \
        system_System_utils_abort.cpp \
        system_System_utils_sigabrt.cpp \
        system_System_utils_sigfpe.cpp \
        system_System_utils_sigill.cpp \
        system_System_utils_sigint.cpp \
        system_System_utils_sigsegv.cpp \
        system_System_utils_sigterm.cpp \
        system_System_utils_sysinfo.cpp \
        system_System_utils_file_open.cpp \
        system_System_utils_file_io.cpp \
        system_System_utils_file_stream.cpp \
        system_System_utils_file_utils.cpp \
        system_System_utils_health.cpp \
        system_System_utils_resource_tracer.cpp \
        system_System_utils_service.cpp \
        system_System_utils_home.cpp \
        system_System_utils_locale.cpp \
        system_system_utils_test_runner.cpp

System_utils_TEST_ONLY_SOURCES := system_system_utils_test_runner.cpp

System_utils_HEADERS := system_utils.hpp test_system_utils_runner.hpp
