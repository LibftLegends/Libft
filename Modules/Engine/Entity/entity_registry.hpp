#ifndef FT_ENTITY_REGISTRY_HPP
# define FT_ENTITY_REGISTRY_HPP

#include "../../Core/Errno/errno.hpp"

struct ft_entity_handle
{
    uint32_t index;
    uint64_t generation;
};

struct ft_entity_slot;

typedef int32_t (*ft_entity_visitor)(void *context, uint64_t stable_id,
    ft_entity_handle handle) noexcept;

// Single-threaded. The registry owns identity only. Game data stays with the caller.
class ft_entity_registry
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_entity_slot *_slots;
        uint32_t _capacity;
        uint32_t _count;
        uint32_t _free;
        uint32_t _pending;
        ft_bool _visiting;

        void reset() noexcept;
        uint32_t bucket(uint64_t stable_id) const noexcept;
        uint32_t lookup(uint64_t stable_id) const noexcept;
        ft_bool contains(ft_entity_handle handle) const noexcept;
        void erase(uint32_t index) noexcept;
        void rollback(uint32_t checkpoint) noexcept;

    public:
        ft_entity_registry() noexcept;
        ~ft_entity_registry() noexcept;
        ft_entity_registry(const ft_entity_registry &other) = delete;
        ft_entity_registry(ft_entity_registry &&other) = delete;
        ft_entity_registry &operator=(const ft_entity_registry &other) = delete;
        ft_entity_registry &operator=(ft_entity_registry &&other) = delete;

        int32_t initialize(ft_size_t capacity) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_entity_registry &other) noexcept;

        ft_size_t size() const noexcept;
        int32_t create(uint64_t stable_id, ft_entity_handle &output) noexcept;
        int32_t find(uint64_t stable_id, ft_entity_handle &output) const noexcept;
        int32_t resolve(ft_entity_handle handle, uint64_t &stable_id) const noexcept;
        int32_t visit(ft_entity_visitor visitor, void *context) noexcept;
        int32_t defer_remove(ft_entity_handle handle) noexcept;
        int32_t commit() noexcept;
        int32_t cancel() noexcept;
};

#endif
