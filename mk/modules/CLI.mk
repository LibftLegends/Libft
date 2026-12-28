CLI_TARGET := cli.a
CLI_DEBUG_TARGET := cli_debug.a

CLI_SOURCES := services_cli.cpp \
        services_cli_completion.cpp \
        services_cli_config.cpp \
        services_cli_get_bool.cpp \
        services_cli_get_double.cpp \
        services_cli_get_int64.cpp \
        services_cli_get_option.cpp \
        services_cli_get_string.cpp \
        services_cli_get_uint64.cpp \
        services_cli_validate.cpp

CLI_HEADERS := cli.hpp
