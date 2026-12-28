#include "pthread.hpp"
#include "../../Core/Errno/errno.hpp"
#include <atomic>

int pt_atomic_load(const std::atomic<int>& atomic_variable)
{
    int result;

    result = atomic_variable.load();
    return (result);
}
