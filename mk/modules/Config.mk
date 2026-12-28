Config_TARGET := config.a
Config_DEBUG_TARGET := config_debug.a

Config_SOURCES :=         data_config_parse.cpp \
                data_config_write.cpp \
                data_config_merge.cpp \
                data_config_runtime.cpp \
                data_config_entry_thread_safety.cpp

Config_HEADERS := config.hpp
