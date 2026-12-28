#include "math.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "math_interval.hpp"

double math_indeterminate(void)
{
    double zero;

    zero = 0.0;
    return (zero / zero);
}
