#include "pool.hpp"
#include <cstdint>
#include "../Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "vector.hpp"

template class Pool<int32_t>;
