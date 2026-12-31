#include "validation.hpp"
#include <cstring>

static ft_bool relative_asset_path(const char *path) noexcept
{
    if (!path)
        return (FT_FALSE);
    const char *start = path;
    while (FT_TRUE)
    {
        if (*path == ':' || *path == '\\')
            return (FT_FALSE);
        if (!*path || *path == '/')
        {
            if (path == start || (path - start == 1 && *start == '.')
                || (path - start == 2 && start[0] == '.' && start[1] == '.'))
                return (FT_FALSE);
            if (!*path)
                return (FT_TRUE);
            start = path + 1;
        }
        ++path;
    }
}

static int32_t validate_chain(const ft_asset_record *records, ft_size_t count,
    ft_size_t index) noexcept
{
    ft_size_t remaining = count;
    while (records[index].dependency)
    {
        if (!remaining)
            return (FT_ERR_INVALID_STATE);
        const uint64_t id = records[index].dependency;
        index = 0U;
        while (index < count && records[index].id != id)
            ++index;
        if (index == count)
            return (FT_ERR_NOT_FOUND);
        --remaining;
    }
    return (FT_ERR_SUCCESS);
}

int32_t development_validate_assets(const ft_asset_record *records, ft_size_t count,
    ft_asset_check check, void *context, ft_size_t &failed) noexcept
{
    failed = SIZE_MAX;
    if (!records && count)
        return (FT_ERR_INVALID_ARGUMENT);
    if (count > PTRDIFF_MAX / sizeof(ft_asset_record))
        return (FT_ERR_OUT_OF_RANGE);
    ft_size_t index = 0U;
    while (index < count)
    {
        failed = index;
        const ft_asset_record &asset = records[index];
        if (!asset.id || asset.version != 1U || !relative_asset_path(asset.path))
            return (FT_ERR_INVALID_ARGUMENT);
        ft_size_t prior = 0U;
        while (prior < index)
        {
            if (records[prior].id == asset.id || std::strcmp(records[prior].path, asset.path) == 0)
                return (FT_ERR_ALREADY_EXISTS);
            ++prior;
        }
        ++index;
    }
    index = 0U;
    while (index < count)
    {
        failed = index;
        const int32_t status = validate_chain(records, count, index++);
        if (status != FT_ERR_SUCCESS)
            return (status);
    }
    if (check)
    {
        index = 0U;
        while (index < count)
        {
            failed = index;
            const int32_t status = check(context, records[index++]);
            if (status != FT_ERR_SUCCESS)
                return (status);
        }
    }
    failed = SIZE_MAX;
    return (FT_ERR_SUCCESS);
}
