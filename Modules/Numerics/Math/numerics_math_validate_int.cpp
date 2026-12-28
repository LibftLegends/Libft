#include "math.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "math_interval.hpp"

int32_t math_validate_int(const char *input)
{
    return (ft_validate_int(input));
}
