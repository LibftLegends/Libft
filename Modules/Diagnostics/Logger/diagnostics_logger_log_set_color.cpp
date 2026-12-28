#include "logger_internal.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "../../Core/Errno/errno.hpp"

void ft_log_set_color(ft_bool enable)
{
    g_use_color.store(enable, std::memory_order_relaxed);
    return ;
}
