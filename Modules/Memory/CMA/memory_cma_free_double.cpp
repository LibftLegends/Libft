#include "CMA.hpp"
#include "../../Core/Basic/limits.hpp"

void    cma_free_double(char **content)
{
    if (content == nullptr)
        return ;
    ft_size_t index = 0;
    ft_size_t pointer_capacity = cma_alloc_size(content);

    if (pointer_capacity != 0)
        pointer_capacity /= sizeof(char *);
    while (content[index])
    {
        cma_free(content[index]);
        index++;
        if (pointer_capacity != 0 && index >= pointer_capacity)
            break ;
    }
    cma_free(content);
    return ;
}
