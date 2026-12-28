#include "unique_ptr.hpp"
#include <cstdint>
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

template class ft_uniqueptr<int32_t>;
