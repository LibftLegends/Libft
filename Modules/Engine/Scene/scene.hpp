#ifndef FT_SCENE_HPP
# define FT_SCENE_HPP

#include "../Simulation/simulation.hpp"

struct ft_scene_callbacks
{
    int32_t (*create)(void *context, uint64_t scene_id, void *&scene) noexcept;
    void (*release)(void *context, void *scene) noexcept;
    int32_t (*update)(void *context, void *scene, const ft_simulation_tick &tick,
        uint64_t &requested_id) noexcept;
    int32_t (*present)(void *context, const void *scene) noexcept;
};

// Single-threaded. Owns the active scene and borrows the callback context.
class ft_scene_manager
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        uint8_t _initialised_state;
        ft_scene_callbacks _callbacks;
        void *_context;
        void *_active;
        uint64_t _active_id;
        uint64_t _pending_id;
        ft_bool _dispatching;

        void reset() noexcept;

    public:
        ft_scene_manager() noexcept;
        ~ft_scene_manager() noexcept;
        ft_scene_manager(const ft_scene_manager &other) = delete;
        ft_scene_manager(ft_scene_manager &&other) = delete;
        ft_scene_manager &operator=(const ft_scene_manager &other) = delete;
        ft_scene_manager &operator=(ft_scene_manager &&other) = delete;

        int32_t initialize(const ft_scene_callbacks &callbacks, void *context) noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_scene_manager &other) noexcept;
        int32_t request(uint64_t scene_id) noexcept;
        int32_t cancel() noexcept;
        int32_t commit() noexcept;
        int32_t update(const ft_simulation_tick &tick) noexcept;
        int32_t present() noexcept;
        uint64_t active_id() const noexcept;
        uint64_t pending_id() const noexcept;
};

#endif
