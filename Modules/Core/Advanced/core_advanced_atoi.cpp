#include "advanced.hpp"
#include "../../Memory/CMA/CMA.hpp"
#include "../Basic/class_nullptr.hpp"
#include "../Errno/errno.hpp"
#include "../Basic/limits.hpp"

int32_t *adv_atoi(const char *string)
{
    if (ft_validate_int(string) != FT_ERR_SUCCESS)
        return (ft_nullptr);
    int32_t parsed_value = ft_atoi(string);
    int32_t *result = static_cast<int32_t *>(cma_malloc(sizeof(int32_t)));
    if (!result)
        return (ft_nullptr);
    *result = parsed_value;
    return (result);
}
