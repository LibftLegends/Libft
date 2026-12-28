#include "logger_internal.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Errno/errno.hpp"

void ft_log_error(const char *format_string, ...)
{
    va_list argument_list;
    va_start(argument_list, format_string);
    if (g_async_running.load(std::memory_order_relaxed) != FT_FALSE)
        logger_enqueue_running(LOG_LEVEL_ERROR, format_string, argument_list);
    else
        ft_log_vwrite(LOG_LEVEL_ERROR, format_string, argument_list);
    va_end(argument_list);
}
