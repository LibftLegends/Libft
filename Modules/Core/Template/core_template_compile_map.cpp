#include "map.hpp"
#include <cstdint>
#include "../Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "pair.hpp"

template class ft_map<int32_t, int32_t>;
