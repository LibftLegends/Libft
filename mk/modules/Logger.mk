Logger_TARGET := Logger.a
Logger_DEBUG_TARGET := Logger_debug.a

Logger_SOURCES := \
    diagnostics_logger_log_state.cpp \
    diagnostics_logger_log_rotate.cpp \
    diagnostics_logger_log_level_to_str.cpp \
    diagnostics_logger_log_vwrite.cpp \
    diagnostics_logger_log_set_level.cpp \
    diagnostics_logger_log_set_file.cpp \
    diagnostics_logger_log_set_rotation.cpp \
    diagnostics_logger_log_add_sink.cpp \
    diagnostics_logger_log_remove_sink.cpp \
    diagnostics_logger_log_set_alloc_logging.cpp \
    diagnostics_logger_log_get_alloc_logging.cpp \
    diagnostics_logger_log_set_api_logging.cpp \
    diagnostics_logger_log_get_api_logging.cpp \
    diagnostics_logger_log_set_color.cpp \
    diagnostics_logger_log_get_color.cpp \
    diagnostics_logger_log_redaction.cpp \
    diagnostics_logger_log_field_thread_safety.cpp \
    diagnostics_logger_log_sink_thread_safety.cpp \
    diagnostics_logger_file_sink_thread_safety.cpp \
    diagnostics_logger_network_sink_thread_safety.cpp \
    diagnostics_logger_log_close.cpp \
    diagnostics_logger_log_health.cpp \
    diagnostics_logger_lock_contention.cpp \
    diagnostics_logger_log_async_metrics_thread_safety.cpp \
    diagnostics_logger_log_debug.cpp \
    diagnostics_logger_log_info.cpp \
    diagnostics_logger_log_warn.cpp \
    diagnostics_logger_log_error.cpp \
    diagnostics_logger_log_context.cpp \
    diagnostics_logger_log_context_guard.cpp \
    diagnostics_logger_log_structured.cpp \
    diagnostics_logger_log_async.cpp \
    diagnostics_logger.cpp \
    diagnostics_logger_syslog.cpp \
    diagnostics_logger_network.cpp

Logger_HEADERS := logger.hpp logger_internal.hpp

Logger_CPP_FLAGS := -pthread
