#include "readline.hpp"
#include "readline_internal.hpp"
#include "../../Core/Basic/class_nullptr.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"
#include "../../Concurrency/PThread/mutex.hpp"
#include "../../Concurrency/PThread/recursive_mutex.hpp"

void rl_clear_history()
{
    int32_t index;

    index = 0;
    while (index < history_count)
    {
        cma_free(history[index]);
        history[index] = ft_nullptr;
        index++;
    }
    history_count = 0;
    return ;
}
