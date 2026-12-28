#include "system_utils.hpp"
#include <csignal>
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

void    su_sigfpe(void)
{
    std::raise(SIGFPE);
    return ;
}
