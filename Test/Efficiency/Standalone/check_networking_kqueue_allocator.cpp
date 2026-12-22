#include "../../../Modules/CMA/CMA.hpp"
#include "../../../Modules/Errno/errno.hpp"
#include <cstdlib>

// The standalone kqueue check runs native syscalls without linking the rest of Libft.
static ft_size_t g_allocation_limit = 0U;

int32_t cma_set_alloc_limit(ft_size_t limit)
{
    g_allocation_limit = limit;
    return (FT_ERR_SUCCESS);
}

void *cma_malloc(ft_size_t size)
{
    if (g_allocation_limit != 0U && size > g_allocation_limit)
        return (nullptr);
    return (std::malloc(ft_platform_cast<std::size_t>(size)));
}

void cma_free(void *memory_pointer)
{
    std::free(memory_pointer);
    return ;
}
