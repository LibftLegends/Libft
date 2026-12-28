#include "time.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

t_duration_milliseconds  time_duration_ms_create(int64_t milliseconds)
{
    t_duration_milliseconds duration;

    duration.mutex = ft_nullptr;
    duration.thread_safe_enabled = FT_FALSE;
    duration.milliseconds = milliseconds;
    return (duration);
}
