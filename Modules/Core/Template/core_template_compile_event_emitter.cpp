#include "event_emitter.hpp"
#include <cstdint>
#include "../Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

template class ft_event_emitter<int32_t>;
