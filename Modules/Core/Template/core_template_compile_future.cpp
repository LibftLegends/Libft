#include "future.hpp"
#include <cstdint>
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "promise.hpp"
#include "shared_ptr.hpp"

template class ft_future<int32_t>;
