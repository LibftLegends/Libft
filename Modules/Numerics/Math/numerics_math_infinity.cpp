#include "math.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "math_interval.hpp"

double math_infinity(void)
{
    double zero;
    double one;

    zero = 0.0;
    one = 1.0;
    return (one / zero);
}
