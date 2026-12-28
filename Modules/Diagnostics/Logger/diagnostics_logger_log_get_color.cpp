#include "logger_internal.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Errno/errno.hpp"

ft_bool ft_log_get_color()
{
    return (g_use_color.load(std::memory_order_relaxed));
}
