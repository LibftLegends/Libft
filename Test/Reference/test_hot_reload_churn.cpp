#include "../../Modules/Development/HotReload/hot_reload.hpp"
#include <new>
#include <cstdio>
#include <chrono>

static int32_t load_revision(void *context, uint64_t id, const void *, void *&payload) noexcept
{
    payload = new (std::nothrow) uint64_t(id);
    if (!payload)
        return (FT_ERR_NO_MEMORY);
    (*static_cast<uint64_t *>(context))++;
    return (FT_ERR_SUCCESS);
}

static void retire_revision(void *context, void *payload) noexcept
{
    delete static_cast<uint64_t *>(payload);
    (*static_cast<uint64_t *>(context))--;
    return ;
}

static int32_t accept_revision(const void *, const void *) noexcept
{
    return (FT_ERR_SUCCESS);
}

static int32_t reject_revision(const void *, const void *) noexcept
{
    return (FT_ERR_CONFIGURATION);
}

int main()
{
    auto start = std::chrono::steady_clock::now();
    uint64_t alive = 0;
    ft_live_asset asset{1,0,nullptr,{load_revision,retire_revision,&alive}};
    uint64_t revision = 1;
    while (revision <= 1000000)
    {
        if (reload_asset(asset,revision,accept_revision) || alive != 1)
            return (1);
        if (reload_asset(asset,revision + 1,reject_revision) != FT_ERR_CONFIGURATION
            || alive != 1 || asset.revision != revision)
            return (2);
        revision++;
    }
    reload_clear(asset);
    if (alive)
        return (3);
    std::printf("2000000 allocations and releases in %.3f ms\n",
        std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now()-start).count());
    return (0);
}
