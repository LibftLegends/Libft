#include "math.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "math_interval.hpp"

int32_t math_min(int32_t first_number, int32_t second_number)
{
    if (first_number < second_number)
        return (first_number);
    return (second_number);
}

int64_t math_min(int64_t first_number, int64_t second_number)
{
    if (first_number < second_number)
        return (first_number);
    return (second_number);
}

double math_min(double first_number, double second_number)
{
    if (first_number < second_number)
        return (first_number);
    return (second_number);
}
