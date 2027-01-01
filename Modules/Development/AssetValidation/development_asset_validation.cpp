#include "asset_validation.hpp"

int32_t validate_asset_content(const ft_asset_record *records,
    const ft_asset_metadata *expected, ft_size_t count, ft_probe_asset probe,
    void *context, ft_size_t &failed) noexcept
{
    if (!probe || (!expected && count))
        return (FT_ERR_INVALID_ARGUMENT);
    int32_t status = development_validate_assets(records, count, nullptr, nullptr, failed);
    if (status)
        return (status);
    ft_size_t index = 0;
    while (index < count)
    {
        failed = index;
        ft_asset_metadata actual{};
        status = probe(context, records[index], actual);
        if (status)
            return (status);
        const ft_asset_metadata &requirement = expected[index++];
        if (!requirement.kind || requirement.kind != actual.kind
            || requirement.revision != actual.revision || requirement.bytes != actual.bytes)
            return (FT_ERR_CONFIGURATION);
    }
    failed = SIZE_MAX;
    return (FT_ERR_SUCCESS);
}
