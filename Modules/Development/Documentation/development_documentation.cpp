#include "documentation.hpp"
#include <cstring>

static const ft_feature_help features[] = {
#include "feature_index.inc"
};

ft_size_t development_feature_count() noexcept
{
    return (sizeof(features) / sizeof(features[0]));
}

int32_t development_feature_at(ft_size_t index, ft_feature_help &output) noexcept
{
    if (index >= development_feature_count())
        return (FT_ERR_OUT_OF_RANGE);
    output = features[index];
    return (FT_ERR_SUCCESS);
}

int32_t development_feature_find(const char *name, ft_feature_help &output) noexcept
{
    if (!name || !*name)
        return (FT_ERR_INVALID_ARGUMENT);
    ft_size_t first = 0U;
    ft_size_t end = development_feature_count();
    while (first < end)
    {
        const ft_size_t middle = first + (end - first) / 2U;
        const int32_t order = std::strcmp(name, features[middle].name);
        if (!order)
            return (development_feature_at(middle, output));
        if (order < 0)
            end = middle;
        else
            first = middle + 1U;
    }
    return (FT_ERR_NOT_FOUND);
}
