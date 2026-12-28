#include "CMA.hpp"
#include "cma_internal.hpp"
#include "../../Core/Errno/errno.hpp"
#include "../../Core/Basic/limits.hpp"

int32_t cma_set_alloc_limit(ft_size_t limit)
{
    g_cma_alloc_limit.store(limit, std::memory_order_relaxed);
    return (FT_ERR_SUCCESS);
}
