#include "math.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"
#include "math_interval.hpp"

double math_negative_infinity(void)
{
    double negative_one;
    double zero;

    negative_one = -1.0;
    zero = 0.0;
    return (negative_one / zero);
}
