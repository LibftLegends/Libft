#include "../../Modules/Development/Documentation/documentation.hpp"
#include <cstdio>
#include <cstring>

int main()
{
    const char *last = "";
    ft_size_t index = 0U;
    while (index < development_feature_count())
    {
        ft_feature_help item = {};
        ft_feature_help match = {};
        if (development_feature_at(index, item) != FT_ERR_SUCCESS
            || std::strcmp(last, item.name) >= 0
            || development_feature_find(item.name, match) != FT_ERR_SUCCESS
            || std::strcmp(item.test_target, match.test_target)
            || std::strcmp(item.dependencies, match.dependencies)
            || std::strcmp(item.guide, match.guide))
            return (1);
        last = item.name;
        ++index;
    }
    std::printf("%u feature entries verified\n", static_cast<uint32_t>(index));
    if (!index)
        return (1);
    return (0);
}
