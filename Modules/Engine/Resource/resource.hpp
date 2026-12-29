#ifndef FT_RESOURCE_HPP
# define FT_RESOURCE_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_resource_handle
{
    ft_size_t index;
    uint64_t generation;
};

struct ft_resource_provider
{
    int32_t (*load)(void *context, uint64_t asset_id, const void *dependency,
        void *&asset) noexcept;
    void (*release)(void *context, void *asset) noexcept;
    void *context;
};

struct ft_resource_slot;

// Single-threaded. Cache owns loaded assets. The provider context is borrowed.
class ft_resource_cache
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_resource_slot *_slots;
        ft_size_t _capacity;
        ft_resource_provider _provider;
        ft_bool _dispatching;

        ft_bool contains(ft_resource_handle handle) const noexcept;
        ft_bool in_use(ft_resource_handle handle) const noexcept;
        int32_t install(ft_size_t index, uint64_t asset_id,
            ft_resource_handle dependency, ft_resource_handle &handle) noexcept;
        void release(ft_size_t index) noexcept;

    public:
        ft_resource_cache() noexcept;
        ~ft_resource_cache() noexcept;
        ft_resource_cache(const ft_resource_cache &other) = delete;
        ft_resource_cache(ft_resource_cache &&other) = delete;
        ft_resource_cache &operator=(const ft_resource_cache &other) = delete;
        ft_resource_cache &operator=(ft_resource_cache &&other) = delete;

        int32_t initialize(ft_size_t capacity, const ft_resource_provider &provider) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_resource_cache &other) noexcept;
        int32_t load(uint64_t asset_id, ft_resource_handle &handle,
            ft_resource_handle dependency = {}) noexcept;
        int32_t find(uint64_t asset_id, ft_resource_handle &handle) const noexcept;
        int32_t borrow(ft_resource_handle handle, const void *&asset) const noexcept;
        int32_t reload(ft_resource_handle &handle) noexcept;
        int32_t unload(ft_resource_handle handle) noexcept;
        int32_t clear() noexcept;
};

#endif
