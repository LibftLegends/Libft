#include "shared_ptr.hpp"
#include <cstdint>
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

template class ft_sharedptr<int32_t>;
