#include "system_utils.hpp"
#include "../../Core/Basic/basic.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../Compatebility/compatebility_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

char    *su_get_home_directory(void)
{
    char *result;

    result = cmp_get_home_directory();
    return (result);
}
