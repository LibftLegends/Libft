#include "circular_buffer.hpp"
#include <cstdint>
#include "../Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

template class ft_circular_buffer<int32_t>;
