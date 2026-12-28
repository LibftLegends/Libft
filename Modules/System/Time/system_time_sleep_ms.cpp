#include "time.hpp"
#include "../../Concurrency/PThread/pthread.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

void    time_sleep_ms(uint32_t milliseconds)
{
    pt_thread_sleep(milliseconds);
    return ;
}

