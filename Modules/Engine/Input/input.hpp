#ifndef FT_INPUT_HPP
# define FT_INPUT_HPP

#include "../Simulation/simulation.hpp"

constexpr uint32_t FT_INPUT_ACTIONS = 64U;
constexpr uint32_t FT_INPUT_BINDINGS = 128U;

enum ft_input_device : uint8_t
{
    FT_INPUT_KEYBOARD,
    FT_INPUT_MOUSE,
    FT_INPUT_CONTROLLER,
    FT_INPUT_TOUCH
};

struct ft_input_control
{
    ft_input_device device;
    uint32_t instance;
    uint32_t code;
};

struct ft_input_source
{
    ft_input_device device;
    uint32_t instance;
};

struct ft_input_event
{
    ft_input_control control;
    ft_bool down;
};

// Single-threaded. The caller owns the bindings and the simulation lifetime.
class ft_input
{
#ifdef LIBFT_TEST_BUILD
    public:
#else
    private:
#endif
        struct binding
        {
            ft_input_control control;
            uint32_t action;
            ft_bool down;
        };

        uint8_t _initialised_state;
        binding _bindings[FT_INPUT_BINDINGS];
        uint32_t _count;
        ft_simulation_actions _actions;
        ft_input_source _active;

        uint32_t find(ft_input_control control, uint32_t action) const noexcept;
        void refresh() noexcept;

    public:
        ft_input() noexcept;
        ~ft_input() noexcept;
        ft_input(const ft_input &other) = delete;
        ft_input(ft_input &&other) = delete;
        ft_input &operator=(const ft_input &other) = delete;
        ft_input &operator=(ft_input &&other) = delete;

        int32_t initialize() noexcept;
        int32_t destroy() noexcept;
        int32_t move(ft_input &other) noexcept;
        int32_t bind(ft_input_control control, uint32_t action) noexcept;
        int32_t unbind(ft_input_control control, uint32_t action) noexcept;
        int32_t feed(ft_input_event event) noexcept;
        int32_t sample(ft_input_device device, uint32_t instance,
            const uint32_t *down_codes, ft_size_t count) noexcept;
        int32_t disconnect(ft_input_device device, uint32_t instance) noexcept;
        void release_all() noexcept;
        int32_t is_held(uint32_t action, ft_bool &value) const noexcept;
        int32_t was_pressed(uint32_t action, ft_bool &value) const noexcept;
        int32_t was_released(uint32_t action, ft_bool &value) const noexcept;
        ft_simulation_actions pending() const noexcept;
        ft_simulation_actions consume() noexcept;
        ft_input_source active_source() const noexcept;
        int32_t pointer_motion(uint32_t instance, int32_t delta_x,
            int32_t delta_y, int32_t threshold) noexcept;
        int32_t submit(ft_simulation &simulation) noexcept;
};

#endif
