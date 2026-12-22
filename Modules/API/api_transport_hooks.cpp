#include "api.hpp"
#include <atomic>
#include <mutex>

static std::atomic<ft_bool> g_api_transport_enabled{FT_FALSE};
static std::mutex g_api_transport_mutex;
static api_transport_hooks g_api_transport_hooks{};

void api_set_transport_hooks(const api_transport_hooks *hooks)
{
    if (hooks == ft_nullptr)
    {
        api_clear_transport_hooks();
        return ;
    }
    g_api_transport_mutex.lock();
    g_api_transport_hooks = *hooks;
    g_api_transport_enabled.store(FT_TRUE, std::memory_order_release);
    g_api_transport_mutex.unlock();
    return ;
}

void api_clear_transport_hooks(void)
{
    g_api_transport_mutex.lock();
    g_api_transport_enabled.store(FT_FALSE, std::memory_order_release);
    g_api_transport_mutex.unlock();
    return ;
}

const api_transport_hooks *api_get_transport_hooks(void)
{
    if (!g_api_transport_enabled.load(std::memory_order_acquire))
        return (ft_nullptr);
    static thread_local api_transport_hooks snapshot;
    g_api_transport_mutex.lock();
    const ft_bool enabled = g_api_transport_enabled.load(std::memory_order_relaxed);
    if (enabled)
        snapshot = g_api_transport_hooks;
    g_api_transport_mutex.unlock();
    if (!enabled)
        return (ft_nullptr);
    return (&snapshot);
}
