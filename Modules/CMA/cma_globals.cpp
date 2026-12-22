#include "cma_internal.hpp"

Page *page_list = nullptr;
uint64_t g_cma_page_generation = 0;
Block *g_cma_free_bins[CMA_FREE_BIN_COUNT] = {nullptr};
std::atomic<ft_size_t> g_cma_alloc_limit{0};
std::atomic<ft_bool> g_cma_alloc_logging{FT_FALSE};
ft_size_t    g_cma_allocation_count = 0;
ft_size_t    g_cma_free_count = 0;
ft_size_t    g_cma_current_bytes = 0;
ft_size_t    g_cma_peak_bytes = 0;
int64_t    g_cma_metadata_access_depth = 0;

#ifdef LIBFT_TEST_BUILD
thread_local cma_native_probe g_cma_native_probe = {};

ft_bool cma_fail_native_for_test(cma_native_site site)
{
    if (g_cma_native_probe.pending != site)
        return (FT_FALSE);
    g_cma_native_probe.pending = CMA_NATIVE_NONE;
    g_cma_native_probe.hit = site;
    return (FT_TRUE);
}
#endif
