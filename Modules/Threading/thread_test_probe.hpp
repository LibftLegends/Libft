#pragma once
#ifdef LIBFT_TEST_BUILD
#include <atomic>
#include <memory>
#include <cstdint>
#include <cerrno>

namespace thread_probe
{
struct events
{
    const void *target{};
    int32_t creates{};
    int32_t joins{};
    int32_t joined{};
    int32_t payloads_freed{};
    int32_t capsules_freed{};
    int32_t wakes_freed{};
    int32_t controls{};
    ft_bool fail_control{};
    ft_bool fail_create{};
    int32_t fail_create_at{};
    ft_bool all_joins{};
    void (*on_create)(){};
    ft_bool fail_join{};
    ft_bool fail_detach{};
    int32_t detaches{};
    int32_t detached{};
    ft_bool fail_wake{};
};
inline thread_local events *current{};
inline thread_local void (*scheduler_cleanup)(char){};
inline std::atomic<bool (*)(const void *, const char *)> scheduler_site{};
inline bool scheduler_at(const void *owner, const char *site)
{
    const auto observe = scheduler_site.load();
    return (observe && observe(owner, site));
}
inline std::atomic<void (*)(const void *)> pool_stopping{};
inline std::atomic<void (*)(const void *)> pool_worker_exit{};
inline std::atomic<int32_t (*)(const void *, uint32_t)> pool_wait{};
inline std::atomic<const void *> watched_latch{};
inline std::atomic<uint32_t> wait_count{};
inline std::atomic<uint32_t> last_timeout{};

template <typename T>
struct deny_control
{
    using value_type = T;
    deny_control() = default;
    template <typename U>
    deny_control(const deny_control<U> &) noexcept {}
    T *allocate(std::size_t)
    {
        ++current->controls;
        throw std::bad_alloc();
    }
    void deallocate(T *, std::size_t) noexcept
    {
        return ;
    }
};
}
#endif
