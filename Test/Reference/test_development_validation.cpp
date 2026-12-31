#include "../../Modules/Development/Validation/validation.hpp"
#include <cstdio>

int main()
{
    ft_asset_record entries[] = {{1U, "a", 1U}, {2U, "b", 1U}, {3U, "c", 1U}, {4U, "d", 1U}};
    uint32_t mask = 0U;
    while (mask < 625U)
    {
        uint32_t code = mask;
        ft_size_t index = 0U;
        ft_bool resolved[5] = {FT_TRUE, FT_FALSE, FT_FALSE, FT_FALSE, FT_FALSE};
        while (index < 4U)
        {
            entries[index++].dependency = code % 5U;
            code /= 5U;
        }
        uint32_t pass = 0U;
        while (pass++ < 4U)
        {
            index = 0U;
            while (index < 4U)
            {
                if (resolved[entries[index].dependency])
                    resolved[index + 1U] = FT_TRUE;
                ++index;
            }
        }
        index = 0U;
        while (index < 4U && resolved[index + 1U])
            ++index;
        ft_size_t failed = 0U;
        const int32_t result = development_validate_assets(entries, 4U, nullptr, nullptr, failed);
        if (index == 4U && (result != FT_ERR_SUCCESS || failed != SIZE_MAX))
            return (1);
        if (index != 4U && (result != FT_ERR_INVALID_STATE || failed != index))
            return (1);
        ++mask;
    }
    std::printf("625 asset graphs verified\n");
    return (0);
}
